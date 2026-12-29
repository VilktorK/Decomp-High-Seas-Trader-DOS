#!/usr/bin/env python3
"""Write src/platform/port/globals.c, the storage of the original's globals in the portable build.

    tools/box python3 tools/gendata.py            # writes globals.c
    tools/box python3 tools/gendata.py --check    # fails when globals.c is not what it would write

The DOS build has the definitions of src/<area>/dos/*_data.c. The portable build takes the values from the same files, but
keeps one block with the layout of the original's data object, and every global without pointers is a second name for a
place in it, so that the views of the source and reads behind the end of an array see the same bytes as in the original.
Globals that hold pointers are variables of their own, because a pointer is not four bytes everywhere.

It compiles the headless game's other sources first and defines what their objects leave undefined.
"""
import csv
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match                                            # noqa: E402

DATA, DATA_END = 0x90000, 0x90000 + 0x2DE10
# Names that the source declares and another name of the port provides.
PORT_NAMES = {"g_textMemory", "g_vgaMemory"}


def sources():
    yield from sorted((ROOT / "src").rglob("*.h"))
    for folder in ("src/game/parts", "src/library/parts", "src/miles/parts", "src/miles"):
        yield from sorted((ROOT / folder).glob("*.c"))


def declarations():
    """name -> the text of its first `extern` declaration or definition."""
    out = {}
    for path in sources():
        text = re.sub(r"/\*.*?\*/", " ", path.read_text(), flags=re.DOTALL)
        for found in re.finditer(r"^\s*extern\s+([^;{}()]*(?:\([^;{}]*\)[^;{}()]*)*);", text, re.MULTILINE):
            words = re.sub(r"\[[^\]]*\]", " ", found[1])
            function = re.search(r"\(\s*(?:__\w+\s+)*\*\s*(\w+)", words)
            names = [function[1]] if function else [re.findall(r"\w+", part)[-1] for part in words.split(",")
                                                   if re.findall(r"\w+", part)]
            for name in names:
                out.setdefault(name, found[1].strip())
    return out


def values():
    """name -> the text of its initial value, from the definitions of the DOS build. Zero is left out."""
    out = {}
    for path in sorted((ROOT / "src").glob("*/dos/*_data.c")):
        text = re.sub(r"/\*.*?\*/", " ", path.read_text(), flags=re.DOTALL)
        for found in re.finditer(r"^[^\n#=;]*?(\w+)\s*(?:\[[^\n=]*\])?\s*=\s*([^;]*);", text, re.MULTILINE):
            if re.search(r"[1-9A-Za-z\"]", found[2].replace("NULL", "")):
                out[found[1]] = found[2]
    return out


def unread(start):
    """[(name, address, declaration)] of the variables with a value that no code reads: only the definitions name them."""
    out = []
    for path in sorted((ROOT / "src").glob("*/dos/*_data.c")):
        for found in re.finditer(r"/\* GLOBAL: HST 0x([0-9A-F]+) \*/\n([^=;\n]*?(\w+)(?:\[\w+\])*) =", path.read_text()):
            if found[3] in start:
                out.append((found[3], int(found[1], 16), found[2]))
    return out


def pointer_types():
    """Typedef names whose values hold a pointer."""
    text = "\n".join(re.sub(r"/\*.*?\*/|//[^\n]*", " ", p.read_text(), flags=re.DOTALL) for p in (ROOT / "src").rglob("*.h"))
    bodies = {m[2]: m[1] for m in re.finditer(r"typedef\s+(?:struct|union)\s*\w*\s*\{((?:[^{}]|\{[^{}]*\})*)\}\s*(\w+)\s*;", text)}
    out = set(re.findall(r"typedef[^;{]*\(\s*(?:__\w+\s*)*\*\s*(\w+)\s*\)", text)) | {"FILE"}
    out |= set(re.findall(r"typedef\s+[\w\s]+\*\s*(\w+)\s*;", text))
    while True:
        more = {name for name, body in bodies.items() if name not in out
                and ("*" in body or any(re.search(rf"\b{t}\b", body) for t in out))}
        if not more:
            return out
        out |= more


def symbols():
    """The lines of `nm -A` for the objects of the headless game without globals.c, which this program writes."""
    folder = ROOT / "build/gendata"
    shutil.rmtree(folder, ignore_errors=True)
    subprocess.run(["cmake", "-S", str(ROOT), "-B", str(folder), "-G", "Ninja", "-DHST_HEADLESS=ON"], check=True, capture_output=True)
    targets = subprocess.run(["ninja", "-C", str(folder), "-t", "targets", "all"], check=True, capture_output=True, text=True).stdout
    objects = [n for n in re.findall(r"^(\S+\.o): C_COMPILER", targets, re.MULTILINE) if not n.endswith("/globals.c.o")]
    done = subprocess.run(["ninja", "-C", str(folder), *objects], capture_output=True, text=True)
    if done.returncode or not objects:
        sys.exit("the sources do not compile:\n" + (done.stdout + done.stderr)[-4000:])
    return subprocess.run(["nm", "-A", *objects], cwd=folder, check=True, capture_output=True, text=True).stdout.splitlines()


WIDTHS = {"char": 1, "short": 2, "int": 4, "float": 4}


def records():
    """{record type: [(width, count expression)]} of the scalars of each record without pointers, in their order."""
    text = "\n".join(re.sub(r"/\*.*?\*/|//[^\n]*", " ", p.read_text(), flags=re.DOTALL)
                     for area in ("include", "game", "library") for p in sorted((ROOT / "src" / area).glob("*.h")))
    out = {}
    for body, name in re.findall(r"typedef\s+struct\s*\w*\s*\{([^{}]*)\}\s*(\w+)\s*;", text):
        fields = [scalars(field, out) for field in body.split(";") if field.strip()]
        if None not in fields:
            out[name] = [unit for field in fields for unit in field]
    return out


def scalars(declaration, types):
    """[(width, count expression)] of `type name[n][m]`, or None when it holds a pointer or a type that TYPES lacks."""
    found = re.fullmatch(r"\s*(?:volatile\s+|const\s+)*(?:(?:un)?signed\s+)?(\w+)\s+\w+\s*((?:\[[^\]]+\]\s*)*)", declaration)
    if not found:
        return None
    count = "*".join(f"({n.strip()})" for n in re.findall(r"\[([^\]]+)\]", found[2]))
    if found[1] in WIDTHS:
        return [(WIDTHS[found[1]], count or "1")]
    if found[1] not in types:
        return None
    if not count:
        return types[found[1]]
    try:                                                    # an array of records inside a record: written out
        return types[found[1]] * eval(count, {})
    except NameError:
        return None


def layouts(image, declared):
    """The C text of the tables that give the width of every scalar, for hosts with the other byte order."""
    types, out, rows = records(), [], []
    out += ["/* The scalars of each record type: width and count. */"]
    for name, units in types.items():
        out.append(f"static const HstUnits g_units{name}[] = {{ {', '.join(f'{{ {w}, {n} }}' for w, n in units)}, {{ 0, 0 }} }};")
        total = " + ".join(f"{w} * {n}" for w, n in units)
        out.append(f"typedef char CheckUnits{name}[sizeof({name}) == {total} ? 1 : -1];")
    out += [f"static const HstUnits g_units{w}[] = {{ {{ {w}, 1 }}, {{ 0, 0 }} }};" for w in (1, 2, 4)]
    out += ["", "const HstRecordType g_recordTypes[] = {"]
    out += [f'    {{ "{name}", sizeof({name}), g_units{name} }},' for name in types]
    out += ["};", "const int g_recordTypeCount = (int)(sizeof g_recordTypes / sizeof g_recordTypes[0]);", "",
            "/* The globals of the data object: address, size, size of one element, its scalars. */", "const HstLayout g_layouts[] = {"]
    left = []
    for name, address in sorted(image, key=lambda x: x[1]):
        text = re.sub(r"^\s*extern\s+", "", declared[name]) if name in declared else ""
        found = re.match(r"\s*(?:volatile\s+|const\s+)*(?:(?:un)?signed\s+)?(\w+)\s+(?:\w+\s*,|\w+\s*(?:\[|$))", text)
        kind = found and found[1]
        if kind in WIDTHS:
            rows.append(f"    {{ {address:#x}, sizeof {name}, {WIDTHS[kind]}, g_units{WIDTHS[kind]} }},")
        elif kind in types:
            rows.append(f"    {{ {address:#x}, sizeof {name}, sizeof({kind}), g_units{kind} }},")
        else:
            left.append((name, text))
    out += rows + ["};", "const int g_layoutCount = (int)(sizeof g_layouts / sizeof g_layouts[0]);", ""]
    return out, left


def main():
    check = sys.argv[1:] == ["--check"]
    if sys.argv[1:] and not check:
        sys.exit(__doc__)
    original = match.Original()
    defined, undefined = set(), set()
    for line in symbols():
        words = line.split(":", 1)[1].split()
        kind, name = words[-2], words[-1]
        if not words[0].isalpha() or len(words) == 3:
            kind = words[1]
        (undefined if kind == "U" else defined if kind.isupper() else set()).add(name)
    defined.discard("_GLOBAL_OFFSET_TABLE_")

    addresses = dict(original.names)
    for path in sources():
        addresses.update(match.marks(path, match.GLOBAL_MARK))
    declared, holders, start = declarations(), pointer_types(), values()

    # Also every declared global in the data object, so that a later source change finds its name already there. Only
    # those without pointers: an alias needs no type.
    spare = {n for n, text in declared.items() if n in addresses and DATA <= addresses[n] < DATA_END
             and addresses[n] not in original.functions and "*" not in text
             and not any(re.search(rf"\b{t}\b", text) for t in holders)}
    missing = sorted(n for n in (undefined | spare) - defined - PORT_NAMES if n in addresses)
    image, native, alias, unknown = [], {}, [], []
    for name in missing:
        address = addresses[name]
        text = declared.get(name, "")
        holds = "*" in text or any(re.search(rf"\b{t}\b", text) for t in holders)
        if DATA <= address < DATA_END and address not in original.functions:
            if not holds:
                image.append((name, address))
            elif address in native:
                alias.append((name, native[address]))
            else:
                native[address] = name
        else:
            unknown.append((name, address))
    extra = unread(start)
    image += [(name, address) for name, address, _ in extra]
    # A view without pointers of a variable that holds pointers is that variable.
    for entry in list(image):
        if entry[1] in native:
            image.remove(entry)
            alias.append((entry[0], native[entry[1]]))

    saved = []
    with (ROOT / "data/map/globals.csv").open(newline="") as file:
        rows = [(int(r["address"], 16), int(r["size"]), r["saved"] == "1") for r in csv.DictReader(file)]
    by_address = {}
    for name, address in list(original.names.items()) + sorted(addresses.items()):
        by_address.setdefault(address, name)

    out = ["/* Written by tools/gendata.py. Do not edit: run the generator again. */",
           '#include "hst.h"', '#include "../../miles/miles.h"', '#include "image.h"', "",
           "#define HST_STRING(x) #x", "#define HST_PREFIXED(prefix, name) HST_STRING(prefix) name",
           "#define HST_SYMBOL(name) HST_PREFIXED(__USER_LABEL_PREFIX__, name)",
           "#ifdef __APPLE__",
           "/* Apple's linker moves the parts behind each symbol on their own, except behind an alternate entry. */",
           '#define HST_VIEW(name) ".globl " HST_SYMBOL(#name) "\\n.alt_entry " HST_SYMBOL(#name) "\\n"',
           "#else",
           '#define HST_VIEW(name) ".globl " HST_SYMBOL(#name) "\\n"',
           "#endif",
           '#define HST_ALIAS(name, target) __asm__(HST_VIEW(name) ".set " HST_SYMBOL(#name) ", " target "\\n")', ""]
    out += [f"extern {declaration};" for _, _, declaration in extra] + [""]
    out += [f"__typeof__({name}) {name}" + (f" = {start[name]};" if name in start else ";")
            for _, name in sorted(native.items())]
    filled = sorted((a, n) for n, a in image if n in start)
    out += ["", "/* The data object of the original. The members are the globals that start with a value. */",
            "#pragma pack(push, 1)", "typedef struct {"]
    out += [f"    char before_{n}[{a:#x} - {'0x90000' if i == 0 else f'{filled[i - 1][0]:#x} - sizeof({filled[i - 1][1]})'}];\n"
            f"    __typeof__({n}) v_{n};" for i, (a, n) in enumerate(filled)]
    out += [f"    char rest[HST_DATA_SIZE - ({filled[-1][0]:#x} - 0x90000) - sizeof({filled[-1][1]})];", "} HstImage;", "#pragma pack(pop)",
            "typedef char CheckImage[sizeof(HstImage) == HST_DATA_SIZE ? 1 : -1];", "",
            "HstImage g_imageValues __attribute__((aligned(16))) = {"]
    out += [f"    .v_{n} = {start[n]}," for _, n in filled]
    out += ["};", 'HST_ALIAS(g_image, HST_SYMBOL("g_imageValues"));']
    out += [f'HST_ALIAS({n}, HST_SYMBOL("g_imageValues") " + {a - DATA:#x}");' for n, a in image]
    out += [f'HST_ALIAS({n}, HST_SYMBOL("{t}"));' for n, t in alias]
    tables, untyped = layouts(image, {**declared, **{name: text for name, _, text in extra}})
    out += [""] + tables
    out += ["/* Globals that hold pointers, so the loader and the replays find their storage. */",
            "const HstPointerGlobal g_pointerGlobals[] = {"]
    out += [f'    {{ {a:#x}, "{n}", (void *)&{n}, sizeof {n} }},' for a, n in sorted(native.items())]
    out += ["};", "const int g_pointerGlobalCount = (int)(sizeof g_pointerGlobals / sizeof g_pointerGlobals[0]);", "",
            "/* The globals of data/map/globals.csv, for the replays: address, size, saved, name. */",
            "const HstMapGlobal g_mapGlobals[] = {"]
    for address, size, keep in rows:
        name = by_address.get(address)
        out.append(f'    {{ {address:#x}, {size}, {int(keep)}, {chr(34) + name + chr(34) if name else "NULL"} }},')
        if keep:
            saved.append(address)
    out += ["};", "const int g_mapGlobalCount = (int)(sizeof g_mapGlobals / sizeof g_mapGlobals[0]);", ""]
    text = "\n".join(out)
    path = ROOT / "src/platform/port/globals.c"
    current = path.read_text() == text
    if check:
        print("src/platform/port/globals.c " + ("is current" if current else "must be written again (tools/gendata.py)"))
        sys.exit(0 if current else 1)
    if not current:
        path.write_text(text)

    print(f"{len(image)} in the image, {len(filled)} of them with a value, {len(native)} with pointers, {len(alias)} aliases")
    print("without a known layout:", [f"{name}: {text}" for name, text in untyped])
    print("saved globals with pointers:", [n for a, n in sorted(native.items()) if a in saved])
    if unknown:
        print("unknown:", [(n, hex(a)) for n, a in unknown])
    left = sorted(undefined - defined - PORT_NAMES - set(addresses))
    print("undefined without an address:", left)


if __name__ == "__main__":
    main()
