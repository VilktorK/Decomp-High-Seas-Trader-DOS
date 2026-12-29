#!/usr/bin/env python3
"""Try many ways to write one function, and rank them by how much they match.

    tools/box python3 tools/variants.py build/try/fade.c --function 0x68CC3

Write alternatives in the source as {{first|||second|||third}}. An alternative can be empty and can span lines. Every
combination is compiled (at most --limit of them), in parallel, with the declarations of its place in the original file.
The best ones are compiled again inside that whole file, which decides. They are listed with their choices, and the best
source is written next to the input as <name>.best.c. The input is a copy of the whole part in src/<area>/try/<part>/.
"""
import argparse
import concurrent.futures
import difflib
import itertools
import math
import random
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match                                            # noqa: E402

BLOCK = re.compile(r"\{\{((?:(?!\{\{).)*?\|\|\|(?:(?!\{\{).)*?)\}\}", re.DOTALL)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("file", type=Path)
    parser.add_argument("--function", required=True)
    parser.add_argument("--limit", type=int, default=600)
    parser.add_argument("--top", type=int, default=5)
    parser.add_argument("--version")
    parser.add_argument("--flags")
    args = parser.parse_args()
    address = int(args.function, 16)
    text = args.file.resolve().read_text()
    pieces = BLOCK.split(text)                  # text, block, text, block, ..., text
    fixed, choices = pieces[0::2], [p.split("|||") for p in pieces[1::2]]
    if not choices:
        sys.exit("no {{a|||b}} block in the file")
    total = math.prod(len(c) for c in choices)
    picker = random.Random(1)
    if total <= args.limit:
        picks = list(itertools.product(*(range(len(c)) for c in choices)))
    else:
        picks = {tuple(picker.randrange(len(c)) for c in choices) for _ in range(args.limit)}
        picks = sorted(picks)
        print(f"{total} combinations, trying {len(picks)} of them")
    original = match.Original()
    folder = ROOT / "build/try/variants" / f"{args.file.stem}-{address:05X}-{random.randrange(1 << 32):08x}"
    folder.mkdir(parents=True)

    def render(pick):
        return "".join(f + (c[i] if c else "") for f, c, i in
                       itertools.zip_longest(fixed, choices, pick, fillvalue=None) if f is not None)

    def try_one(numbered, whole=False):
        number, pick = numbered
        path = folder / f"v{number}.c"
        path.write_text(render(pick))
        results, unit, messages = match.compare_file(original, path, args.version, args.flags, whole)
        path.unlink()
        c = results.get(address)
        if c is None:
            sys.exit(f"no mark for 0x{address:05X} in the source")
        likeness = 0.0
        if unit is not None and address in unit.offsets:
            theirs = original.image.read(address, original.functions[address][0])
            ours = bytes(unit.text.data[unit.offsets[address]:unit.offsets[address] + len(theirs) + 16])
            likeness = difflib.SequenceMatcher(None, theirs, ours[:len(theirs)], autojunk=False).ratio()
        return match.ORDER.index(c.status), -likeness, number, pick, c.status, messages

    with concurrent.futures.ThreadPoolExecutor(20) as pool:
        found = sorted(pool.map(try_one, enumerate(picks)))
        # Endings that the file shares, and calls of its other parts, only show in the whole file.
        again = [f for f in found[:40] if f[4] in ("match", "tail")][:12] or found[:args.top]
        again += [f for f in found[:args.top] if f not in again]
        checked = sorted(pool.map(lambda f: try_one(f[2:4], True), again))
        found = checked + [f for f in found if f not in again]
    folder.rmdir()
    for _, likeness, _, pick, status, messages in checked[:args.top]:
        chosen = ", ".join(f"{n}:{choices[n][i].strip()[:40]!r}" for n, i in enumerate(pick))
        print(f"in the whole file: {status:8} likeness {-likeness:.3f}  {chosen}")
        if status == "compile":
            print(messages[-800:])
    best = args.file.resolve().with_suffix(".best.c")
    best.write_text(render(found[0][3]))
    print(f"best source: {best.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
