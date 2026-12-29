#!/usr/bin/env python3
"""Name the pass of the compiler that decides the first difference of each open function, and the rule for it.

    tools/box python3 tools/diagnose.py --open game,library,miles     # every open function
    tools/box python3 tools/diagnose.py --function 0x6B170 --diff 40   # one, with its differences
    tools/box python3 tools/diagnose.py --file try/x/p22820.c --function 0x22A10

The rules are in docs/codegen.md. The last column names the forms of tools/forms.py that can switch the rule, in the
order in which tools/permute.py --climb tries them.
"""
import argparse
import collections
import concurrent.futures
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match                                            # noqa: E402
import permute                                          # noqa: E402

# pass -> (rule in docs/codegen.md, forms to try first)
PASSES = {
    "same": ("only the joined unit can settle it", []),
    "slots": ("Slots: order of the declarations", ["declare", "scope", "split", "counter", "merge", "type"]),
    "registers": ("Registers: which value is served first", ["inline", "merge", "copy", "split", "counter", "hoist",
                                                             "declare", "statements", "sum", "chain", "type"]),
    "blocks": ("Blocks: order of the arms, exits, and loops", ["exit", "arms", "loop", "tail", "ternary", "truth"]),
    "values": ("Values: a value kept or loaded again", ["inline", "hoist", "merge", "copy", "chain", "step", "split",
                                                       "counter"]),
    "width": ("Values: width and sign of a local or a load", ["type", "cast", "inline", "hoist", "assign"]),
    "order": ("Order: operands, sums, and statements", ["statements", "sum", "order", "assign", "inline", "apart"]),
    "frame": ("Slots: a local in memory that the original has in a register, or the reverse",
              ["inline", "merge", "copy", "split", "counter", "hoist", "scope", "type"]),
    "other": ("no rule fits", []),
}
WIDTH = {"sar", "movsx", "movzx", "cbw", "cwde", "and"}
# The order in which scratch registers go round (docs/codegen.md, "Scratch registers").
RINGS = {"byte": "ah dl dh bl bh cl ch al".split(), "dword": "edx ebx ecx esi edi ebp eax".split()}
REGISTER = re.compile(r"\b(?:[abcd][lh]|e?(?:[abcd]x|[sd]i|bp))\b")


def kind_of(theirs, ours):
    """The pass that explains one place where the instructions differ, by what each side has there."""
    a, b = [l.split()[0] for l in theirs], [l.split()[0] for l in ours]
    jumps = [m for m in a + b if m.startswith("j")]
    if collections.Counter(theirs) == collections.Counter(ours):
        return "order"
    if jumps and [m for m in a if m.startswith("j")] != [m for m in b if m.startswith("j")]:
        return "blocks"
    if WIDTH & (set(a) ^ set(b)):
        return "width"
    if sorted(a) == sorted(b) and len(a) > 1:
        return "order"
    if any("[S]" in l for l in theirs) != any("[S]" in l for l in ours):
        return "frame"
    extra = set(a) ^ set(b)
    if len(a) != len(b) and (not extra or extra <= {"mov", "push", "pop", "lea", "xor", "add", "inc", "cmp", "test"}):
        return "values"
    if extra & {"add", "lea", "sub", "shl", "imul", "neg", "inc", "dec"}:
        return "order"
    return "other"


def compare(theirs, ours):
    """(pass, cost, index of the first difference, counter of the passes at all places) of two instruction lists."""
    a, b = [permute.skeleton(l) for l in theirs], [permute.skeleton(l) for l in ours]
    found, first, cost, registers, slots = collections.Counter(), None, 0, 0, 0
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == "equal":
            for i, (x, y) in enumerate(zip(theirs[i1:i2], ours[j1:j2])):
                if x != y and not x.startswith("push 0x") and not x[5:].isdigit():
                    if permute.REGISTER.findall(x) != permute.REGISTER.findall(y):
                        registers += 1
                    else:
                        slots += 1
                    first = i1 + i if first is None else first
            continue
        cost += max(i2 - i1, j2 - j1)
        found[kind_of(a[i1:i2], b[j1:j2])] += max(i2 - i1, j2 - j1)
        first = i1 if first is None else first
    if found:
        return found.most_common(1)[0][0], cost, first, found, registers, slots
    if registers or slots:
        return "registers" if registers else "slots", 0, first, found, registers, slots
    return "same", 0, None, found, 0, 0


def scratches(lines):
    """{line number: (ring, register)} of the constants that go into memory through a scratch register."""
    found = {}
    for n, (line, following) in enumerate(zip(lines, lines[1:])):
        m = re.match(r"(?:xor (\w+), \1|mov (\w+), (?:0x)?[0-9a-f]+)$", line)
        register = m and (m[1] or m[2])
        if register and re.match(rf"mov (?:byte|dword) ptr \[.*\], {register}\b", following):
            found.update({n: (ring, register) for ring, order in RINGS.items() if register in order})
    return found


def places_of(target):
    """The address of each line of TARGET.theirs. A jump out of the function stands there as the ending that it reaches."""
    image, md, start, end = target.original.image, target.original.md, target.address, target.address + target.length
    found = []
    for ins in md.disasm(bytes(image.read(start, target.length)), start):
        lines = 1
        if ins.mnemonic == "jmp" and ins.op_str.startswith("0x") and not start <= int(ins.op_str, 16) < end:
            to = int(ins.op_str, 16)
            ending = [more.mnemonic for more in md.disasm(bytes(image.read(to, 120)), to)]
            lines = next((n for n, m in enumerate(ending, 1) if m in ("ret", "jmp")), len(ending))
        found += [f"0x{ins.address:05X}"] * lines
    return found if len(found) == len(target.theirs) else [f"instruction {n}" for n in range(len(target.theirs) + 1)]


def ring(theirs, ours, places):
    """Where a scratch register first goes another way, and how many memory operations the source has there. PLACES
    are the addresses of the original's instructions."""
    shape = [[REGISTER.sub("r", re.sub(r"\s*;.*", "", l)) for l in side] for side in (theirs, ours)]
    a, b, last, out = scratches(theirs), scratches(ours), {}, []
    for block in difflib.SequenceMatcher(None, *shape, autojunk=False).get_matching_blocks():
        for n in range(block.size):
            x, y = a.get(block.a + n), b.get(block.b + n)
            if not x or not y or x[0] != y[0] or x[0] in out:
                continue
            order = RINGS[x[0]]
            if x[1] != y[1]:
                steps = (order.index(x[1]) - order.index(y[1])) % len(order)
                out += [x[0], f"{x[0]} ring: the original has {steps} more (or {len(order) - steps} fewer) {x[0]} "
                        f"operations on memory between {places[last.get(x[0], 0)]} and {places[block.a + n]} "
                        f"({x[1]}, ours {y[1]}: {theirs[block.a + n + 1]})"]
            last[x[0]] = block.a + n
    return out[1::2]


def diagnose(target, body=None):
    """The diagnosis of a permute.Target, or None when it does not compile."""
    folder = ROOT / f"build/try/permute/{target.address:05X}"
    folder.mkdir(parents=True, exist_ok=True)
    result = target.evaluate([body or target.body], folder, "-diagnose", lambda raw, listing: (raw, target.settle(listing)))[0]
    return None if result is None else (*compare(target.theirs, result[1]), result[1])


def report(address, source=None, lines=0):
    try:
        target = permute.Target(match.Original(), address, source)
        found = diagnose(target)
    except Exception as error:                  # noqa: BLE001
        return address, "other", 9999, f"0x{address:05X} cannot be read: {type(error).__name__}: {str(error)[:90]}"
    if found is None:
        return address, "other", 9999, f"0x{address:05X} {target.name}: does not compile alone"
    decided, cost, first, places, registers, slots, ours = found
    rule, forms = PASSES[decided]
    others = ", ".join(f"{n} {k}" for k, n in places.most_common())
    text = (f"0x{address:05X} {target.name} ({target.part}, {target.length} bytes): {decided}: {rule}\\n"
            f"    {cost} instructions differ ({others or 'none'}), {registers} by register, {slots} by slot; "
            f"try {' '.join(forms) or '-'}").replace("\\n", "\n")
    if first is not None:
        text += f"\n    first: {target.theirs[first] if first < len(target.theirs) else 'the end'}"
    text += "".join("\n    " + note for note in ring(target.theirs, ours, places_of(target)))
    if lines:
        delta = list(difflib.unified_diff(target.theirs, ours, "original", "ours", lineterm="", n=2))
        text += "\n" + "\n".join("    | " + l for l in delta[:lines])
    return address, decided, cost, text


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--open", help="every open function of these areas, comma-separated")
    parser.add_argument("--function", action="append", default=[])
    parser.add_argument("--file", help="read the functions from this copy of their part")
    parser.add_argument("--diff", type=int, default=0, help="lines of difference")
    args = parser.parse_args()
    addresses = [int(a, 16) for a in args.function]
    if args.open:
        addresses += permute.open_functions(args.open.split(","))
    if not addresses:
        parser.error("--open or --function")
    with concurrent.futures.ProcessPoolExecutor(10) as pool:
        results = list(pool.map(report, addresses, [args.file] * len(addresses), [args.diff] * len(addresses)))
    totals = collections.Counter()
    for _, decided, _, text in sorted(results, key=lambda r: (r[2], r[0])):
        totals[decided] += 1
        print(text)
    print(f"{len(results)} functions: " + ", ".join(f"{n} {k}" for k, n in totals.most_common()))


if __name__ == "__main__":
    main()
