#!/usr/bin/env python3
"""Put the parts of one unit together in address order: src/<area>/parts/*.c -> src/<area>/<unit>.c.

    tools/box python3 tools/join.py u10B8B            # write the unit and compare it with the original
    tools/box python3 tools/join.py u10B8B --check    # the same in build/try/context, src stays as it is
    tools/box python3 tools/join.py u10B8B --remove   # also delete the parts, when the unit matches

Includes and repeated declarations appear once. Everything else stays in the order of the parts.
"""
import argparse
import csv
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def blocks(text):
    """The source cut at blank lines outside braces."""
    out, current, depth = [], [], 0
    for line in text.split("\n"):
        code = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', "", line)
        depth += code.count("{") - code.count("}")
        if not line.strip() and depth == 0:
            if current:
                out.append("\n".join(current))
            current = []
        else:
            current.append(line)
    if current:
        out.append("\n".join(current))
    return out


def joined_text(paths, unit):
    """The source file UNIT from its parts PATHS, in their order. Its name is defined in front of the headers, which then
    declare the functions that only this file knows."""
    includes, others, seen = [], [], set()
    for path in paths:
        for block in blocks(path.read_text()):
            lines = block.split("\n")
            includes += [l.strip() for l in lines if l.startswith("#include") and l.strip() not in includes]
            block = "\n".join(l for l in lines if not l.startswith("#include"))
            key = re.sub(r"\s+", " ", block).strip()
            if key and key not in seen:
                seen.add(key)
                others.append(block)
    return f"#define FILE_{unit.upper()}\n" + "\n".join(includes) + "\n\n" + "\n\n".join(others) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("unit")
    parser.add_argument("--remove", action="store_true")
    parser.add_argument("--check", action="store_true", help="only compile and compare, in build/try/context")
    args = parser.parse_args()
    with (ROOT / "data/map/parts.csv").open(newline="") as file:
        parts = sorted((r for r in csv.DictReader(file) if r["unit"] == args.unit), key=lambda r: r["first"])
    if not parts:
        sys.exit(f"no unit {args.unit}")
    area = parts[0]["area"]
    paths = [ROOT / f"src/{area}/parts/{r['part']}.c" for r in parts]
    missing = [p.name for p in paths if not p.exists()]
    if missing:
        sys.exit(f"parts without source: {' '.join(missing)}")
    target = ROOT / (f"build/try/context/{args.unit}.c" if args.check else f"src/{area}/{args.unit}.c")
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(joined_text(paths, args.unit))
    done = subprocess.run([sys.executable, str(ROOT / "tools/match.py"), str(target)])
    if done.returncode == 0 and args.remove:
        for path in paths:
            path.unlink()
    elif done.returncode:
        print(f"{target.relative_to(ROOT)} does not match yet; the parts stay")
    sys.exit(done.returncode)


if __name__ == "__main__":
    main()
