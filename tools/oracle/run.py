"""Run one replay on the original. Started by tools/replay.py inside the sandbox.

    run.py <replay file> <output folder> [--picture N]... [--functions] [--unpaced] [--sound]
"""
import argparse
import csv
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from machine import ROOT, Machine                       # noqa: E402
from replay_file import Replay                          # noqa: E402


def waits():
    """(address, microseconds, microseconds in combat) of the paced loops of docs/timing.md, less the 1 ms that the clock
    moves at each keyboard poll of a pass."""
    path = ROOT / "tools/oracle/waits.csv"
    if not path.exists():
        return []
    with path.open(newline="") as file:
        return [(int(r["address"], 16), *(max(0, int(r[c]) - 1000 * int(r["polls"])) for c in
                 ("microseconds", "combat_microseconds"))) for r in csv.DictReader(file)]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("replay", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--picture", type=int, action="append", default=[])
    parser.add_argument("--functions", action="store_true")
    parser.add_argument("--unpaced", action="store_true")
    parser.add_argument("--state", type=int)
    parser.add_argument("--sound", action="store_true")
    parser.add_argument("--pace", type=lambda t: int(t, 16), action="append", default=[])
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    machine = Machine(Replay(args.replay), ROOT / "original", args.output, waits=waits(), pictures=args.picture,
                      sound=args.sound)
    machine.state_at = args.state
    if args.functions:
        for row in Machine.rows("data/map/functions.csv"):
            if row["kind"] == "game":
                address = int(row["address"], 16)
                machine.hook(address, lambda a=address: a in machine.reached or machine.reached.append(a))
    for address in args.pace:
        machine.pace(address)
    if args.unpaced:
        machine.watch_unpaced()
    reason = machine.run()
    for address, counts in machine.paces.items():
        if counts:
            middle, mean = sorted(counts)[len(counts) // 2], sum(counts) / len(counts)
            # DOSBox runs about 26800 instructions per millisecond at the speed of a 486DX2-66.
            print(f"loop 0x{address:05X}: {len(counts)} passes, median {middle} instructions, {middle / 26800:.1f} ms,"
                  f" mean {mean / 26800:.2f} ms, most {max(counts) / 26800:.1f} ms")
        else:
            print(f"loop 0x{address:05X}: not reached")
    for site, (passes, seconds) in sorted((machine.unpaced or {}).items()):
        if passes >= 20:
            print(f"unpaced: called from 0x{site:05X}: {passes} polls after {1000 * seconds / passes:.1f} ms of host CPU;"
                  " measure the loop there with --pace")
    (args.output / "pictures.txt").write_text("".join(l + "\n" for l in machine.lines))
    (args.output / "console.txt").write_bytes(bytes(machine.console))
    if args.sound:
        (args.output / "sound.txt").write_text("".join(l + "\n" for l in machine.sound.lines))
        (args.output / "ail.log").write_bytes(machine.sound.calls())
    if args.functions:
        (args.output / "functions.txt").write_text("".join(f"0x{a:05X}\n" for a in machine.reached))
    print(f"{len(machine.lines)} pictures, {machine.us // 1000} ms: {reason}")
    sys.exit(0 if reason in ("end of the replay", "the state of the wanted picture is written") or reason.startswith("the program exits with 0") else 1)


if __name__ == "__main__":
    main()
