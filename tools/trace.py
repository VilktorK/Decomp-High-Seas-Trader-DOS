#!/usr/bin/env python3
"""List the values of one function in the order in which Watcom 9.5b gives them registers and stack slots.

    tools/box python3 tools/trace.py 0x4EC20                    # the function as it stands in its part
    tools/box python3 tools/trace.py 0x4EC20 --body FILE        # another body for it, such as a best.c of permute.py
    tools/box python3 tools/trace.py 0x4EC20 --all              # also the values without a name
    tools/box python3 tools/trace.py 0x4EC20 --solve            # which change of the list gives the original's slots:
                                                                # +2 (97%) = two more temporaries, at 97% of all places
    tools/box python3 tools/trace.py 0x4EC20 --first A,B        # which change of the list lets A choose its register
                                                                # before B (names of --all, such as "slot,temporary 23")

Registers go to the values in the order of their savings, stack slots in the order of their size. Both orders come out of
a Shell sort that does not keep ties, over ALL values of the function: its variables and the compiler's temporaries. So
one value more or fewer anywhere can swap two others (docs/codegen.md, Registers and Slots).

The lists come from a copy of the project's own compiler with one hook (tools/tracer/hook.asm), written to
build/trace-cc and run in the sandbox. It is for diagnosis only: match.py never uses it. Its code is compared with the
code of the untouched compiler on every run.
"""
import argparse
import collections
import difflib
import hashlib
import itertools
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import forms                                                # noqa: E402
import match                                                # noqa: E402
import permute                                              # noqa: E402
from mapping import omf                                     # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BOX = ROOT / "build/trace-cc"
COMPILER = ROOT / "toolchain/watcom95b/BINNT/WCC386.EXE"
BASE, HOOK_RVA = 0x400000, 0xC0000
# address: (bytes that must stand there, how many are replaced); each jumps to the next entry of the hook
HOOKS = {0x44C471: ("5156575589e5", 6), 0x44D65C: ("3b153c204900", 6)}
KINDS = {0x43CE14: "savings", 0x4539FD: "service", 0x44D668: "slots", 1: "placed"}
NEEDS_MEMORY, ALIAS, AS_DOUBLE = 0x80, 0x2, 0x200
NOWHERE = 0x7FFFFFFF


def traced_compiler():
    """Build the hooked copy when it is missing or older than its parts."""
    target, hook = BOX / "WCC386T.EXE", ROOT / "tools/tracer/hook.asm"
    if target.exists() and target.stat().st_mtime > hook.stat().st_mtime:
        return target
    BOX.mkdir(parents=True, exist_ok=True)
    data = bytearray(COMPILER.read_bytes())
    pinned = dict(line.split("\t")[:2] for line in (ROOT / "tools/toolchain-files.tsv").read_text().splitlines() if "\t" in line)
    if pinned[str(COMPILER.relative_to(ROOT))] != hashlib.sha256(data).hexdigest():
        sys.exit("trace.py: the compiler does not have its pinned SHA-256")
    subprocess.run(["nasm", "-f", "bin", "-o", str(BOX / "hook.bin"), str(hook)], check=True)
    code = (BOX / "hook.bin").read_bytes()
    header = struct.unpack_from("<I", data, 0x3C)[0]
    count, optional = struct.unpack_from("<H", data, header + 6)[0], header + 24
    table = optional + struct.unpack_from("<H", data, header + 20)[0]
    start, size = -(-len(data) // 512) * 512, -(-len(code) // 512) * 512
    data += bytes(start - len(data)) + code + bytes(size - len(code))
    struct.pack_into("<8s6I2HI", data, table + 40 * count, b".trace", 0x1000, HOOK_RVA, size, start, 0, 0, 0, 0, 0xE0000020)
    struct.pack_into("<H", data, header + 6, count + 1)
    struct.pack_into("<I", data, optional + 56, HOOK_RVA + 0x1000)
    for number, (address, (wanted, length)) in enumerate(HOOKS.items()):
        at = address - BASE - 0x10000 + 0x400
        if data[at:at + length] != bytes.fromhex(wanted):
            sys.exit(f"trace.py: other code at {address:#x} than expected")
        data[at:at + length] = b"\xe9" + struct.pack("<i", BASE + HOOK_RVA + 5 * number - address - 5) + b"\x90" * (length - 5)
    partial = target.with_suffix(f".{os.getpid()}")
    partial.write_bytes(data)
    partial.replace(target)
    return target


def run(text, flags, name):
    """(object file, trace) of a source text. The compiler gets its full path as from the compile server: with a relative
    path it gives the stack slots of some functions in another order (0x52BF9)."""
    traced_compiler()
    folder = BOX / f"{name}-{os.getpid()}"
    folder.mkdir()
    (folder / "t.c").write_text(text)
    script = r'''
        if [[ ! -e $WINEPREFIX/dosdevices/p: ]]; then
            wineboot -i >/dev/null 2>&1
            ln -sfn "$1/toolchain" "$WINEPREFIX/dosdevices/t:"; ln -sfn "$1" "$WINEPREFIX/dosdevices/p:"
        fi
        source="P:$(sed 's|/|\\|g' <<<"${2#"$1"}")\\t.c"; cd "$2"; shift 2
        exec timeout 280 wine ../WCC386T.EXE "$source" "$@" '-i=P:\src\include' '-i=P:\src' '-i=P:\src\platform' -fo=t.obj 2>t.trc >t.txt
    '''
    environment = ["env", f"WINEPREFIX={BOX}/wineprefix", "WINEDEBUG=-all", "WINEDLLOVERRIDES=mscoree,mshtml=",
                   "WATCOM=T:\\watcom95b", "INCLUDE=T:\\watcom95b\\H"]
    subprocess.run([str(ROOT / "tools/sandbox.sh"), "--rw", str(BOX), "--", *environment,
                    "bash", "-c", script, "_", str(ROOT), str(folder), *flags], cwd=ROOT, stdin=subprocess.DEVNULL)
    try:
        if not (folder / "t.obj").exists():
            sys.exit("trace.py: does not compile\n" + (folder / "t.txt").read_text(errors="replace")[-1500:])
        return (folder / "t.obj").read_bytes(), (folder / "t.trc").read_bytes()
    finally:
        for file in folder.iterdir():
            file.unlink()
        folder.rmdir()


def read(trace):
    """[(kind, [value])] of every sort, in the order before the sort."""
    out, at = [], 0
    while at < len(trace):
        if trace[at:at + 4] != b"SORT":
            sys.exit(f"trace.py: no record at {at:#x}")
        kind, count = struct.unpack_from("<II", trace, at + 4)
        at += 12
        values = []
        for _ in range(count):
            name, conflict = trace[at:at + 0x40], trace[at + 0x40:at + 0x80]
            at += 0x80
            size, linked, offset, symbol, usage = struct.unpack_from("<IIiIH", name, 8)
            location, number = struct.unpack_from("<ii", name, 0x20)
            block, flags = struct.unpack_from("<HxxH", name, 0x28)
            values.append(dict(size=size, linked=linked != 0, offset=offset, symbol=symbol, usage=usage, location=location,
                               id=number, block=block, flags=flags, savings=struct.unpack_from("<I", conflict, 0x14)[0]))
        out.append((KINDS[kind], values))
    return out


def shell_sort(values, before):
    """SortList of the compiler (bld/cg/c/sortlist.c), which its 9.5b code confirms."""
    values, gap, adjust = list(values), len(values), 1
    if len(values) < 2:
        return values
    while True:
        adjust = not adjust
        gap = gap // 2 + adjust
        swapped = True
        while swapped:
            swapped = False
            for i in range(len(values) - gap):
                if before(values[i + gap], values[i]):
                    values[i], values[i + gap] = values[i + gap], values[i]
                    swapped = True
        if gap == 1:
            return values


def by_size(a, b):
    """TempAllocBefore of 9.5b (0x44D668)."""
    x, y = a["flags"] & AS_DOUBLE, b["flags"] & AS_DOUBLE
    if bool(x) != bool(y):
        return bool(x)
    if a["size"] != b["size"]:
        return a["size"] < b["size"]
    return a["id"] == b["id"] and a["offset"] > b["offset"]


def by_savings(a, b):
    return a["savings"] > b["savings"]


def declared(target, body):
    """[(name, size or None)] of the parameters and locals in the order of their declaration."""
    sizes = {"char": 1, "short": 2, "int": 4, "float": 4, "double": 8, "long": 4}
    tree = forms.Body(body, target.signature, permute.typedef_names(target.path))
    out = []
    for d in [*tree.parameters.values(), *(n for n, _, _ in tree.nodes if type(n).__name__ == "Decl")]:
        text = forms.show(d.type).split()
        kind = type(d.type).__name__
        size = 4 if kind == "PtrDecl" else None if kind == "ArrayDecl" else next((sizes[w] for w in text if w in sizes), None)
        out.append((d.name, size))
    return out


def names(records, variables):
    """{symbol: name}. Symbols are numbered in the order of the declarations, also unused ones; a block leaves a gap."""
    sizes = {}
    for _, values in records:
        for v in values:
            if v["symbol"] and not v["flags"] & ALIAS and not v["offset"]:
                sizes.setdefault(v["symbol"], v["size"])
    symbols, best = sorted(sizes), {-1: (0.0, ())}          # last variable used -> (score, the variable of each symbol)
    for n, symbol in enumerate(symbols):
        step = symbol - symbols[n - 1] if n else 1
        following = {}
        for last, (score, chosen) in best.items():
            for k in range(last + 1, len(variables)):
                fits = 1 if variables[k][1] == sizes[symbol] else 0.2 if variables[k][1] is None else -3
                gained = score + fits - (0.01 * abs(k - last - step) if n else 0)
                if k not in following or gained > following[k][0]:
                    following[k] = gained, (*chosen, k)
        best = following or best
    chosen = max(best.values(), default=(0, ()))[1]
    return {s: variables[k][0] for s, k in zip(symbols, chosen)}


def text_of(target, body):
    return target.prelude + target.signature + "\n" + body + "\n"


def code_of(data):
    module = omf.parse(data)[0]
    return bytes(next(s for s in module.segments if s.name == "_TEXT").data)


def depths(lines):
    """The bytes pushed at each line after the frame was made, so [esp + n] can be compared across a call."""
    out, depth, inside = [], 0, False
    for n, line in enumerate(lines):
        out.append(depth if inside else None)
        if re.match(r"sub esp, ", line) and not inside:
            depth, inside = 0, True
        elif line.startswith("push "):
            depth += 4
        elif line.startswith("pop ") and depth:
            depth -= 4
        elif m := re.match(r"add esp, (0x[0-9a-f]+|\d+)", line):
            depth = max(0, depth - int(m[1], 0))
        elif line.startswith("call") and not (n + 1 < len(lines) and lines[n + 1].startswith("add esp, ")):
            depth = 0
    return out


def slot_pairs(theirs, ours):
    """Counter of (original's slot, our slot) at instructions that agree otherwise."""
    pairs, a, b = collections.Counter(), depths(theirs), depths(ours)
    shape = [[permute.skeleton(l) for l in side] for side in (theirs, ours)]
    slot = re.compile(r"\[esp(?: \+ (0x[0-9a-f]+|\d+))?\]")
    for i, j, n in difflib.SequenceMatcher(None, *shape, autojunk=False).get_matching_blocks():
        for k in range(n):
            x, y = slot.search(theirs[i + k]), slot.search(ours[j + k])
            if x and y and a[i + k] is not None and b[j + k] is not None:
                pairs[int(x[1] or "0", 0) - a[i + k], int(y[1] or "0", 0) - b[j + k]] += 1
    return pairs


def frame_size(lines, parameters):
    """The bytes between esp and the first slot: the frame, and the parameters that are pushed beside it."""
    size, incoming, framed = 0, ("eax", "edx", "ebx", "ecx")[:parameters], False
    for line in lines[:18]:
        if line.startswith("push ") and line[5:] in incoming:
            size += 4
        elif m := re.match(r"sub esp, (0x[0-9a-f]+|\d+)", line):
            size, framed = size + int(m[1], 0), True
        elif framed:
            break
    return size


def solve(values, groups, limit):
    """Changes of the list of values that put the variables of each group, all of one size, in its order (highest first)."""
    present = {v["symbol"] for v in values if v["usage"] & NEEDS_MEMORY and not v["flags"] & ALIAS}
    groups = [[s for s in group if s in present] for group in groups]

    def right(changed):
        placed = [v["symbol"] for v in shell_sort(changed, by_size) if v["usage"] & NEEDS_MEMORY and not v["flags"] & ALIAS]
        return all([s for s in placed if s in group] == group for group in groups)

    if right(values):
        return ["the order is already right"]
    out = []
    for size in (4, 1, 8, 2):
        found = []
        for more in range(1, limit + 1):
            dummy = [dict(size=size, offset=0, symbol=0, usage=5, id=-1 - n, flags=1) for n in range(more)]
            places = sum(right(values[:i] + dummy + values[i:]) for i in range(len(values) + 1))
            if places:
                found.append(f"+{more} ({100 * places // (len(values) + 1)}%)")
        spare = [i for i, v in enumerate(values) if not v["symbol"] and v["size"] == size]
        for fewer in range(1, min(limit, len(spare)) + 1):
            starts = len(spare) - fewer + 1
            places = sum(right([v for k, v in enumerate(values) if k not in spare[i:i + fewer]]) for i in range(starts))
            if places:
                found.append(f"-{fewer} ({100 * places // starts}%)")
        if found:
            out.append(f"temporaries of {size} bytes: " + ", ".join(found))
    return out or [f"no change by up to {limit} temporaries of one size gives it: the savings of the variables differ too"]


def ahead(values, first, second, limit):
    """Changes of the list of round 1 after which the value FIRST gets its register before the value SECOND."""
    def right(changed):
        order = [v["key"] for v in shell_sort(changed, by_savings)]
        return order.index(first) < order.index(second)

    if right(values):
        return ["it is so already"]
    out = []
    for savings in sorted({v["savings"] for v in values}, reverse=True):
        found = []
        for more in range(1, limit + 1):
            dummy = [dict(savings=savings, key=None)] * more
            places = sum(right(values[:i] + dummy + values[i:]) for i in range(len(values) + 1))
            if places:
                found.append(f"+{more} ({100 * places // (len(values) + 1)}%)")
        spare = [i for i, v in enumerate(values) if v["savings"] == savings and v["key"] not in (first, second)]
        for fewer in range(1, min(limit, len(spare)) + 1):
            starts = len(spare) - fewer + 1
            places = sum(right([v for k, v in enumerate(values) if k not in spare[i:i + fewer]]) for i in range(starts))
            if places:
                found.append(f"-{fewer} ({100 * places // starts}%)")
        if found:
            out.append(f"values of savings {savings}: " + ", ".join(found))
    for n, v in enumerate(values):
        other = [s for s in sorted({w["savings"] for w in values}) if s != v["savings"]
                 and right([*values[:n], v | dict(savings=s), *values[n + 1:]])]
        if other and v["key"] not in (first, second):
            out.append(f"{v['key']} with savings {', '.join(map(str, other))} in place of {v['savings']}")
    return out or [f"no change by up to {limit} values gives it"]


def rankings(values, wanted, limit):
    """The savings orders of the variables WANTED that give their slots, the nearest to ours first:
    [(inversions, temporaries more or fewer, the order)]."""
    group = set(wanted)
    now = [v["symbol"] for v in values if v["symbol"] in group and v["usage"] & NEEDS_MEMORY and not v["flags"] & ALIAS]
    if sorted(now) != sorted(wanted):
        return []
    found = {}
    first = next((i for i, v in enumerate(values) if not v["symbol"]), len(values))
    spare = [i for i, v in enumerate(values) if not v["symbol"] and v["size"] == 4]
    for change in range(-limit, limit + 1):
        if change < 0:
            lists = [[v for k, v in enumerate(values) if k not in spare[s:s - change]]
                     for s in range(0, len(spare) + change + 1, max(1, len(spare) // 40))]
        else:
            dummy = [dict(size=4, offset=0, symbol=0, usage=5, id=-1 - n, flags=1) for n in range(change)]
            lists = [values[:s] + dummy + values[s:] for s in range(first, len(values) + 1, max(1, (len(values) - first) // 40))]
        for changed in lists:
            out = [v["symbol"] for v in shell_sort(changed, by_size) if v["symbol"] in group and v["usage"] & NEEDS_MEMORY
                   and not v["flags"] & ALIAS]
            place = dict(zip(out, wanted))          # the variable that must stand where OUT[j] stood before the sort
            needed = tuple(place[s] for s in now)
            rank = {s: n for n, s in enumerate(now)}
            swaps = sum(rank[a] > rank[b] for a, b in itertools.combinations(needed, 2))
            key = swaps, abs(change), change, needed
            found[key] = found.get(key, 0) + 1
    return [(k[0], k[2], k[3], n) for k, n in sorted(found.items())]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("address", type=lambda v: int(v, 16))
    parser.add_argument("--file", help="read the function from this copy of its part")
    parser.add_argument("--body", type=Path, help="the body to trace, with its braces")
    parser.add_argument("--all", action="store_true", help="also the values without a name")
    parser.add_argument("--solve", action="store_true", help="look for changes of the list that give the original's slots")
    parser.add_argument("--first", metavar="A,B", help="look for changes of the list that serve the value A before B")
    parser.add_argument("--limit", type=int, default=8, help="the most values that --solve adds or removes")
    arguments = parser.parse_args()
    target = permute.Target(match.Original(), arguments.address, arguments.file)
    if target.settings[0] != "watcom95b":
        sys.exit("trace.py: only for the files built with Watcom 9.5b")
    body = arguments.body.read_text() if arguments.body else target.body
    text, flags = text_of(target, body), target.settings[1].split()
    data, trace = run(text, flags, f"{arguments.address:05X}")
    check = BOX / f"check-{os.getpid()}.c"
    check.write_text(text)
    try:
        plain, _ = permute.compile_c(check, target.settings[0], flags)
    finally:
        check.unlink()
    if plain is None or code_of(plain) != code_of(data):
        sys.exit("trace.py: the traced compiler gives other code than the project's compiler: do not use this list")
    records = read(trace)
    # A neighbour that has to stand in front of the function leaves its own lists. Each function ends with its slots.
    ends = [n + 1 for n, (kind, _) in enumerate(records) if kind == "placed"]
    records = records[ends[-2] if len(ends) > 1 else 0:]
    known = names(records, declared(target, body))
    title = {"savings": "before register allocation, by savings", "slots": "stack slots"}

    def label(v):
        name = known.get(v["symbol"], f"symbol {v['symbol']:x}" if v["symbol"] else f"temporary {v['id']}")
        return name + (f"{v['offset']:+d}" if v["offset"] else "") + ("'" if v["flags"] & ALIAS else "")

    service = [v for k, v in records if k == "service"]
    print(f"0x{arguments.address:05X} {target.name}: {len(service)} rounds of register allocation")
    first = next((v for k, v in records if k == "savings"), [])
    print(f"\n{len(first)} values {title['savings']} (name savings, = marks a tie with the one before)")
    line, last = [], None
    for v in shell_sort(first, lambda a, b: by_savings(a, b) if a["linked"] and b["linked"] else a["linked"] and not b["linked"]):
        if v["symbol"] and not v["flags"] & ALIAS or arguments.all:
            line.append(("= " if v["savings"] == last else "") + f"{label(v)} {v['savings']}")
            last = v["savings"]
    print("  " + ", ".join(line))
    if service:
        print(f"\norder of service in round 1, {len(service[0])} values with a conflict")
        line, last = [], None
        for savings, tie in itertools.groupby(shell_sort(service[0], by_savings), key=lambda v: v["savings"]):
            tie = list(tie)
            if arguments.all or any(v["symbol"] for v in tie):
                line.append(" = ".join(f"[{len(list(g))} temporaries]" if hidden else " = ".join(label(v) for v in g) for hidden, g in (
                    (h, list(g)) for h, g in itertools.groupby(tie, key=lambda v: not v["symbol"] and not arguments.all)))
                            + f" {savings}")
            else:
                line.append(f"[{len(tie)}: {savings}]")
        print("  " + ", ".join(line))
    if service and arguments.first:
        a, b = (v.strip() for v in arguments.first.split(","))
        listed = [v | dict(key=label(v)) for v in service[0]]
        if missing := {a, b} - {v["key"] for v in listed}:
            sys.exit(f"trace.py: no value with a conflict has the name {', '.join(missing)}")
        print(f"\nwhat serves {a} before {b}:")
        found = ahead(listed, a, b, arguments.limit)
        print("\n".join("  " + line for line in found[:30]))
        if len(found) > 30:
            print(f"  and {len(found) - 30} more")
    values = next((v for k, v in records if k == "slots"), [])
    placed = {v["symbol"]: v["location"] for k, record in records if k == "placed" for v in record
              if v["symbol"] and not v["flags"] & ALIAS and not v["offset"] and v["location"] != NOWHERE and v["location"] < 0}
    count = collections.Counter(v["size"] for v in values if not v["symbol"])
    print(f"\n{len(values)} values at the time of the stack slots; temporaries by size: "
          + ", ".join(f"{n} of {s}" for s, n in sorted(count.items())))
    result = target.evaluate([body], BOX, "-slots", lambda raw, listing: (raw, target.settle(listing)))[0]
    for file in BOX.glob(f"p{os.getpid() % 10000000}-slots.*"):
        file.unlink()
    pairs = slot_pairs(target.theirs, result[1]) if result else {}
    frame = frame_size(result[1] if result else [], len(forms.Body(body, target.signature, permute.typedef_names(target.path)).parameters))
    ours = {frame + at: s for s, at in placed.items()}
    wanted = {}
    for (x, y), n in sorted(pairs.items(), key=lambda p: -p[1]):
        if y in ours:
            wanted.setdefault(ours[y], x)
    print("variables on the stack, highest first (ours, the original's)")
    for at in sorted(ours, reverse=True):
        s = ours[at]
        print(f"  {known.get(s, hex(s)):18} 0x{at:02X}  " + (f"0x{wanted[s]:02X}" if s in wanted else "?")
              + ("" if wanted.get(s, at) == at else "   other"))
    if arguments.solve:
        sizes = {v["symbol"]: v["size"] for v in values if v["symbol"] and not v["flags"] & ALIAS}
        groups = [[s for s in sorted(wanted, key=lambda s: -wanted[s]) if sizes.get(s) == size]
                  for size in sorted({sizes[s] for s in wanted if s in sizes})]
        groups = [g for g in groups if len(g) > 1]
        print("\nwhat gives the original's order" + (" of all groups at once" if len(groups) > 1 else "") + ":")
        for found in solve(values, groups, arguments.limit) if groups else ["there are no two variables of one size"]:
            print("  " + found)
        savings = {v["symbol"]: v["savings"] for v in first if v["symbol"] and v["linked"]}
        for group in groups:
            near = rankings(values, group, arguments.limit)
            if near and near[0][0]:
                print(f"  variables of {sizes[group[0]]} bytes, another order of their savings (now " + ", ".join(
                    f"{known.get(s, '?')} {savings.get(s, 0)}" for s in sorted(group, key=lambda s: -savings.get(s, 0))) + "):")
                for swaps, change, order, _ in near[:4]:
                    print(f"    {swaps} swaps, {change:+d} temporaries: " + ", ".join(known.get(s, "?") for s in order))


if __name__ == "__main__":
    main()
