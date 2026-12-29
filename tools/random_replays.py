"""Write replays with random input. They find differences that no chosen scene shows (docs/replays.md).

    tools/box python3 tools/random_replays.py build/random --count 116 --seed 1 --inputs 60
    tools/box bash -c 'python3 tools/replay.py build/random/*.txt --both'

Each one starts as a replay of tests/replays, stops at a random line, sets a new random seed, and goes on with random
clicks and keys. The same numbers give the same files.
"""
import argparse
import random
import re
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
KEYS = ["space", "enter", "up", "down", "left", "right", "f1", "f2", *"adwsqeyncmrpb123"]
NEW_GAME = 14                                   # the lines of a replay up to the first port
RAND_SEED = "0x97A7C"


def beginning(replay, rng):
    """The lines of REPLAY up to a random one. A shot becomes a move, so that the times of the later lines stay."""
    settings, lines = [], []
    for line in replay.read_text().splitlines():
        line = line.split("#")[0].rstrip()
        if re.match(r"\+?\d", line):
            # Lines with a full time stand at the end of a file, and a pointer may be free before its line comes.
            if line.startswith(("+", "15000 ")) and " set *" not in line and not line.endswith(" end"):
                lines.append(re.sub(r" shot .*", " move 160 100", line))
        elif line:
            settings.append(line)
    return settings + lines[:rng.randrange(min(NEW_GAME, len(lines) - 1), len(lines))]


def inputs(count, rng):
    for _ in range(count):
        wait, x, y = rng.choice((250, 400, 600, 900, 1500, 2500)), rng.randrange(320), rng.randrange(200)
        kind = rng.choices(("click", "right", "move", "hold", "key"), (72, 4, 4, 4, 16))[0]
        if kind == "key":
            yield f"+{wait} key {rng.choice(KEYS)}"
        elif kind == "hold":
            yield from (f"+{wait} move {x} {y}", "+100 down", f"+{rng.choice((400, 1500, 4000))} up")
        else:
            yield f"+{wait} {'move' if kind == 'move' else 'click'} {x} {y}{' right' if kind == 'right' else ''}"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("folder", type=Path)
    parser.add_argument("--count", type=int, default=100)
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--inputs", type=int, default=60, help="random clicks and keys of each replay")
    args = parser.parse_args()
    rng = random.Random(args.seed)
    scenes = sorted((ROOT / "tests/replays").glob("*.txt"))
    args.folder.mkdir(parents=True, exist_ok=True)
    for file in (ROOT / "tests/replays").iterdir():     # the saved games that `file` lines name
        if file.suffix not in (".txt", ".md"):
            shutil.copy(file, args.folder)
    for number in range(args.count):
        scene = scenes[number % len(scenes)]
        lines = [*beginning(scene, rng), f"+2000 set {RAND_SEED} int {rng.randrange(1 << 31)}", *inputs(args.inputs, rng), "+500 end"]
        (args.folder / f"random-{args.seed}-{number:03d}-{scene.stem}.txt").write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
