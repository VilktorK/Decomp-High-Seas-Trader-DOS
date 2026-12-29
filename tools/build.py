#!/usr/bin/env python3
"""Rebuild HST.EXE from the source in src/, with the original's compilers, libraries and linker.

    tools/box python3 tools/build.py            # build/exe/HST.EXE and what differs from the original
    tools/box python3 tools/build.py --check    # fail unless the output is the original
    tools/box python3 tools/build.py --clean    # remove the output and the linker's folder first

Each original source file becomes one object: its code, and its variables from src/<area>/dos/<unit>_data.c. The Miles
objects go into a library, as in the original, and wlink takes the modules it needs from there and from the Watcom
libraries. Nothing of the original goes into the link. In front comes the DOS/4GW extender, copied from the original.
docs/relink.md explains the order of variables and data/leftovers.csv.
"""
import argparse
import bisect
import concurrent.futures
import functools
import hashlib
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/mapping"))
sys.path.insert(0, str(ROOT / "tools"))

import match                                            # noqa: E402
import omf                                              # noqa: E402
from image import CODE, DATA, MZ, SHA256                # noqa: E402
from join import joined_text                            # noqa: E402

LINK = ROOT / "build/link"
OUTPUT = ROOT / "build/exe/HST.EXE"
RUNTIME = "watcom95b"
LOADER = "m10010"                       # Miles code that the game links as an object of its own, not from the library
DIRECTIVES = """format os2 le
option osname='Rational Systems'
option stub=T:\\BINB\\wstub.exe
option quiet
option map
name hst.exe
segment class 'CODE' preload
segment class 'DATA' preload
segment class 'BSS' preload
segment class 'STACK' preload
libpath T:\\LIB386;T:\\LIB386\\DOS
"""
LIBRARIES = ["miles.lib", "T:\\LIB386\\DOS\\CLIB3R.LIB", "T:\\LIB386\\MATH387R.LIB", "T:\\LIB386\\DOS\\EMU387.LIB"]


def compile_unit(text, name, settings, short):
    """The module of a C text. The compiler sees the stand-in names of SHORT, and the module gets ours back.

    Watcom ends an object record when the names that it mentions first fill a buffer of 192 bytes, and the linker keeps
    the relocations of a record together. The original's names are unknown, but its records show that they were short."""
    whole = text + "".join(headers())
    fixed = set(re.findall(r"#define (\w+)", whole)) | set(re.findall(r"\w+", "".join(re.findall(r"#pragma aux.*", whole))))
    used = set(re.findall(r"\w+", whole)) - fixed              # the compiler replaces no macros in a pragma
    lines = [f"#define {ours} {stand_in}\n" for ours, stand_in in short.items() if ours in used]
    data, messages = match.compile_c(write(ROOT / f"build/try/{name}.c", "".join(lines) + text), *settings)
    if data is None:
        sys.exit(f"{name} does not compile\n{messages}")
    module, back = omf.parse(data)[0], {stand_in: ours for ours, stand_in in short.items()}

    def restore(symbol):
        base = match.Unit.base(symbol)
        return symbol.replace(base, back[base]) if base in back else symbol

    module.externals = [restore(n) for n in module.externals]
    for public in module.publics:
        public.name = restore(public.name)
    for fixup in (f for s in module.segments for f in s.fixups if f.target_kind == "ext"):
        fixup.target = restore(fixup.target)
    return module


@functools.cache
def headers():
    return [path.read_text() for path in sorted((ROOT / "src").glob("*/*.h"))]


def stand_ins(names):
    """{our name of a variable: a short one}. Our function names are not longer than the original's records allow."""
    return {name: f"z{i:03x}" for i, name in enumerate(sorted(n for n in names if n.startswith("g_")))}


def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)
    return path


def assemble(path):
    """The module of a NASM file, with the names as the C compiler spells them."""
    data, messages = match.assemble(path, "--gprefix", "_")
    if data is None:
        sys.exit(messages)
    module = omf.parse(data)[0]
    original_records(path, module)
    return module


def original_records(path, module):
    """Give the relocations of a NASM file the records of the original's assembler, from two marks in the source.

    `; RECORD: HST 0x...` is a place where the original began a new record. `; ROUTINES: HST 0x... 256` is a table whose
    entries the original wrote one by one, each behind the routine that it points to."""
    text, places = path.read_text(), match.marks(path, match.FUNCTION_MARK)
    public = next(p for p in module.publics if match.Unit.base(p.name) in places)
    base, segment = places[match.Unit.base(public.name)] - public.offset, module.segments[public.segment]
    borders, starts = [int(m[1], 16) - base for m in re.finditer(r"; RECORD: HST (0x\w+)", text)], [0]
    while starts[-1] < segment.size:                        # a record holds 1024 bytes of code
        starts.append(min([b for b in borders if b > starts[-1]] + [starts[-1] + 1024]))
    for f in segment.fixups:
        f.record = bisect.bisect_right(starts, f.offset), 0
    for m in re.finditer(r"; ROUTINES: HST (0x\w+) (\d+)", text):
        first = int(m[1], 16) - base
        entries = [f for f in segment.fixups if first <= f.offset < first + 4 * int(m[2])]
        routines, order = sorted(e.displacement for e in entries), {}
        for number, entry in enumerate(entries):
            order[entry.displacement] = number
            entry.record = number, 1
        for f in segment.fixups:
            if f not in entries:
                f.record = order[routines[bisect.bisect_right(routines, f.offset) - 1]], 0
        segment.fixups.sort(key=lambda f: f.record)


def order_variables(module, addresses):
    """Put the variables without a value into the order of their address marks.

    Watcom sorts them by size group and then by a hash of their names. The original names are not known, so ours give
    another order inside a group."""
    publics = [p for p in module.publics if module.segments[p.segment].name == "_BSS"]
    places = {p.name: addresses[match.Unit.base(p.name)] for p in publics}
    for p in publics:
        p.offset = places[p.name] - min(places.values())


def merge(name, modules):
    """One module from the modules of an original source file. References between them become its own."""
    out, places, first = omf.Module(name, keep_order=True), {}, 0
    for module in modules:
        for public in module.publics:
            public.segment += first
            places[public.name] = public
        first += len(module.segments)
    out.externals = list(dict.fromkeys(n for m in modules for n in m.externals if n not in places))
    first = 0
    for module in modules:
        for segment in module.segments:
            segment.fixups = omf.linker_order(segment)
            for f in segment.fixups:
                if f.target_kind == "seg":
                    f.target_index += first
                elif f.target in places:
                    public = places[f.target]
                    f.target_kind, f.target_index = "seg", public.segment
                    f.displacement = f.displacement + public.offset & 0xFFFFFFFF
                else:
                    f.target_index = out.externals.index(f.target)
            out.segments.append(segment)
        out.publics += module.publics
        first += len(module.segments)
    out.groups = [("FLAT", []), ("DGROUP", [i for i, s in enumerate(out.segments) if s.class_name != "CODE"])]
    return out


def unit_object(original, addresses, short, unit, area, parts):
    """The object file of one original source file."""
    folder = ROOT / "src" / area
    if (folder / f"dos/{parts[0]}.asm").exists():
        return omf.write(merge(unit, [assemble(folder / f"dos/{p}.asm") for p in parts]))
    whole = folder / f"{unit}.c"
    text = whole.read_text() if whole.exists() else joined_text([folder / f"parts/{p}.c" for p in parts], unit)
    release, flags = match.settings_of(original, [a for a, f in original.functions.items() if f[2] == parts[0]])
    settings = release, shlex.split(flags)
    modules, variables = [compile_unit(text, unit, settings, short)], folder / f"dos/{unit}_data.c"
    if variables.exists():
        modules.insert(0, compile_unit(variables.read_text(), f"{unit}_data", settings, short))
        order_variables(modules[0], addresses)
    return omf.write(merge(unit, modules))


def units():
    """(unit, area, parts) of the original source files in link order."""
    table = {}
    for r in sorted(match.rows(ROOT / "data/map/parts.csv"), key=lambda r: int(r["first"], 16)):
        table.setdefault((r["unit"], r["area"]), []).append(r["part"])
    return [(unit, area, parts) for (unit, area), parts in table.items()]


def link(objects):
    shutil.rmtree(LINK, ignore_errors=True)
    LINK.mkdir(parents=True)
    for name, data in objects.items():
        (LINK / f"{name}.obj").write_bytes(data)
    library = [name for name in objects if name.startswith("m") and name != LOADER]
    (LINK / "library.lbc").write_text("".join(f"+{name}.obj\n" for name in library))
    (LINK / "hst.lnk").write_text(DIRECTIVES + "".join(f"file {n}.obj\n" for n in objects if n not in library)
                                  + "".join(f"library {n}\n" for n in LIBRARIES))
    subprocess.run([str(ROOT / "tools/wlink.sh"), RUNTIME, str(LINK), "hst.lnk"], check=True)
    log, made = (LINK / "WLINK.LOG").read_text("cp437"), LINK / "HST.EXE"
    if "Error" in log or "Warning" in log or not made.exists():
        sys.exit(f"wlink:\n{log}")
    return bytearray(made.read_bytes())


def place(original, address):
    """Where the byte for ADDRESS stands in the linked file."""
    number = address >= DATA
    return original.image.objects[number].offset - MZ + address - (DATA if number else CODE)


def set_leftovers(original, made):
    """Write the padding bytes of data/leftovers.csv. Each must stand between the end of a text and the next one."""
    count = 0
    for r in match.rows(ROOT / "data/leftovers.csv"):
        address, data = int(r["address"], 16), bytes.fromhex(r["bytes"])
        at = place(original, address)
        if made[at - 1] or (address + len(data)) % 4 or len(data) > 3:
            sys.exit(f"data/leftovers.csv: {r['address']} is not padding behind a text")
        made[at:at + len(data)] = data
        count += len(data)
    return count


def differences(original, made):
    """Lines that name what differs from the original."""
    image = original.image
    theirs, out = image.data[MZ:], []
    if len(made) != len(theirs):
        out.append(f"{len(made)} bytes, not {len(theirs)}")
    entries, functions = sorted(original.entries), {}
    for number, base in enumerate((CODE, DATA)):
        start, size = place(original, base), image.objects[number].stored
        for i in range(size):
            if made[start + i:start + i + 1] != theirs[start + i:start + i + 1]:
                address = base + i
                key = f"data 0x{address & ~15:05X}" if number else \
                    f"function 0x{entries[bisect.bisect_right(entries, address) - 1]:05X}"
                functions[key] = functions.get(key, 0) + 1
    out += [f"{key}: {n} other bytes" for key, n in functions.items()]
    if not out and bytes(made) != theirs:
        out.append("a header or table of the linker")
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--clean", action="store_true")
    args = parser.parse_args()
    if args.clean:
        shutil.rmtree(LINK, ignore_errors=True)
        shutil.rmtree(OUTPUT.parent, ignore_errors=True)
    original, addresses = match.Original(), {}
    for path in sorted((ROOT / "src").glob("*/*.h")) + sorted((ROOT / "src").glob("*/dos/*_data.c")):
        addresses.update(match.marks(path, match.GLOBAL_MARK))
    short = stand_ins(set(addresses) | set(original.names))
    ours = [u for u in units() if u[1] in ("game", "library", "miles")]
    with concurrent.futures.ThreadPoolExecutor(8) as pool:
        objects = dict(zip((u for u, _, _ in ours), pool.map(lambda u: unit_object(original, addresses, short, *u), ours)))
    made = link(objects)
    leftovers = set_leftovers(original, made)
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT.write_bytes(original.image.data[:MZ] + made)
    print(f"{len(objects)} original source files linked; {leftovers} padding bytes set from data/leftovers.csv")
    same = hashlib.sha256(OUTPUT.read_bytes()).hexdigest() == SHA256
    if same:
        print(f"{OUTPUT.relative_to(ROOT)} is the original")
    else:
        lines = differences(original, made)
        print("not the original:\n  " + "\n  ".join(lines[:20]) + (f"\n  ... {len(lines) - 20} more" if len(lines) > 20 else ""))
    sys.exit(1 if args.check and not same else 0)


if __name__ == "__main__":
    main()
