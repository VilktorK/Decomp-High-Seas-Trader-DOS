#!/usr/bin/env python3
"""Write docs/progress.md from data/map and data/results. Text below the marker line is kept."""
import collections
import csv
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PAGE = ROOT / "docs/progress.md"
MARKER = "<!-- notes -->"


def rows(path):
    with path.open(newline="") as file:
        return list(csv.DictReader(file))


def main():
    results = {}
    for path in (ROOT / "data/results").glob("*/*.csv"):
        results.update({r["address"]: r["status"] for r in rows(path)})
    totals = collections.defaultdict(collections.Counter)
    for r in rows(ROOT / "data/map/functions.csv"):
        if r["kind"] not in ("game", "miles", "miles-asm"):
            continue
        status = results.get(r["address"], "open")
        totals[r["area"]][status] += 1
        totals[r["area"]]["bytes"] += int(r["size"])
        totals[r["area"]]["done"] += int(r["size"]) if status in ("match", "tail") else 0
    lines = ["# Progress", "", "| Area | Functions | match | tail | open | Bytes matched |", "|---|---|---|---|---|---|"]
    for area, t in sorted(totals.items()):
        count = sum(v for k, v in t.items() if k not in ("bytes", "done"))
        lines.append(f"| {area} | {count} | {t['match']} | {t['tail']} | {count - t['match'] - t['tail']} "
                     f"| {100 * t['done'] / t['bytes']:.1f}% |")
    notes = PAGE.read_text().split(MARKER, 1)[1] if PAGE.exists() and MARKER in PAGE.read_text() else "\n"
    PAGE.write_text("\n".join(lines) + f"\n\n{MARKER}{notes}")
    print("\n".join(lines[2:]))


if __name__ == "__main__":
    main()
