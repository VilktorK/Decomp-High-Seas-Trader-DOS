#!/usr/bin/env python3
"""Run replays on the original and on the standalone game.

    tools/box python3 tools/replay.py tests/replays/start.txt --original
    tools/box python3 tools/replay.py tests/replays/start.txt --original --picture 12 --functions
    tools/box python3 tools/replay.py --all --original --twice
    tools/box python3 tools/replay.py --all --both
    tools/box python3 tools/replay.py tests/replays/start.txt --both --binary build/check/clang/hst

--both builds the headless game (unless --binary names one) and compares its pictures.txt with the original's. The
original's run is taken from build/replay when it is newer than the replay file and the emulator; --original runs it
again. The standalone runs go to runs/<name>/ next to the binary.

--sound gives both games a Sound Blaster Pro 2 and compares what it plays too: each register write of the music chip, the
checksum of each block of digital sound, and each call of the Miles library, all with their times. Without it the games
run silent. Its output is build/replay-sound/<name>/: pictures.txt, sound.txt (tools/oracle/sound.py says what its lines
are) and ail.log, the log that the library itself writes.

--state N runs one replay on both games up to picture N and lists the saved globals, screen and palette bytes that
differ there.

The output of one replay is build/replay/<name>/: pictures.txt has one line per picture that differs from the one
before it (number, millisecond, checksum of the screen, of the palette, and of the saved globals, random seed).
"""
import argparse
import concurrent.futures
import csv
import re
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUTPUT, SOUND_OUTPUT = ROOT / "build/replay", ROOT / "build/replay-sound"


def original(path, folder, extra):
    """Run PATH on the original, sandboxed. Returns (exit code, output)."""
    folder.mkdir(parents=True, exist_ok=True)
    done = subprocess.run([str(ROOT / "tools/sandbox.sh"), "--rw", str(folder), "--", sys.executable,
                           str(ROOT / "tools/oracle/run.py"), str(path), str(folder), *extra],
                          cwd=ROOT, capture_output=True, text=True)
    return done.returncode, (done.stdout + done.stderr).strip()


def one(path, args):
    extra = [word for n in args.picture for word in ("--picture", str(n))] + (["--functions"] if args.functions else []) + (["--unpaced"] if args.unpaced else [])
    extra += [word for a in args.pace for word in ("--pace", a)] + (["--sound"] if args.sound else [])
    folder = (SOUND_OUTPUT if args.sound else OUTPUT) / path.stem
    code, text = original(path, folder, extra)
    if args.twice and not code:
        first = (folder / "pictures.txt").read_text()
        code, text = original(path, folder, extra)
        if not code and (folder / "pictures.txt").read_text() != first:
            code, text = 1, "two runs give different lines"
    return path, code, text


def build():
    """Build the headless game. Returns the binary."""
    folder = ROOT / "build/cmake/headless"
    for command in (["cmake", "-S", str(ROOT), "-B", str(folder), "-G", "Ninja", "-DHST_HEADLESS=ON"],
                    ["cmake", "--build", str(folder)]):
        done = subprocess.run(command, capture_output=True, text=True)
        if done.returncode:
            sys.exit("the standalone game does not build:\n" + (done.stdout + done.stderr)[-4000:])
    return folder / "hst"


def first_difference(wanted, got):
    """None when the lines are equal, else where and in what they differ."""
    a, b = [line.split() for line in wanted.splitlines()], [line.split() for line in got.splitlines()]
    if a == b:
        return None
    index = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    where = f"{len(b)} pictures for {len(a)}, first difference at {index}"
    if index >= min(len(a), len(b)):
        return where + " (length)"
    fields = ("number", "ms", "screen", "palette", "globals", "seed")
    what = ",".join(f for f, x, y in zip(fields, a[index], b[index]) if x != y)
    return where + f" ({what}; original ms {a[index][1]})"


NUMBER = re.compile(r"0x[0-9A-F]+|\d+")


def sound_difference(wanted, got):
    """None when both games played the same, else the first line of sound.txt that differs."""
    a, b = wanted.splitlines(), got.splitlines()
    if not a:
        return "the original played nothing"
    if a == b:
        return None
    index = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    at = lambda lines: lines[index] if index < len(lines) else "nothing"
    return f"{len(b)} sounds for {len(a)}, first difference at {index} (original {at(a)}, standalone {at(b)})"


def call_difference(wanted, got):
    """None when the library's logs show the same calls. Addresses are the only numbers that may differ, since each game
    has its own memory: the object that a call works on (its first argument) must be the one that the same earlier result or
    argument stood for in both games."""
    a, b = ([line for line in text.replace("\r", "").split("\n") if not line.startswith("Start time")]
            for text in (wanted, got))
    forward, back = {}, {}
    for index, (x, y) in enumerate(zip(a, b)):
        if NUMBER.sub("#", x) != NUMBER.sub("#", y):
            return f"call log line {index + 1}: original {x.strip()}, standalone {y.strip()}"
        # The object is behind the four numbers of a time. A result, a file image and the first call of a new driver (0x300)
        # name something new, which may stand where something else did.
        new_object = "Result = " in x or "AIL_install_driver(" in x or "AIL_call_driver(" in x and ",0x300," in x
        first = None if new_object else 4 if x.startswith("[") else 0
        for place, (v, w) in enumerate(zip(*(NUMBER.findall(line) for line in (x, y)))):
            old, new = (int(n, 16) if n.startswith("0x") else int(n) for n in (v, w))
            if old != new and min(old, new) < 0x10000 \
                    or place == first and (forward.get(old, new) != new or back.get(new, old) != old):
                return f"call log line {index + 1}: original {x.strip()}, standalone {y.strip()}"
            if min(old, new) >= 0x10000:
                forward[old], back[new] = new, old
    return None if len(a) == len(b) else f"{len(b)} lines of the call log for {len(a)}"


def standalone(path, binary, extra=(), keep=False, sound=False):
    """Run PATH on the standalone game and compare with the stored original. Returns (exit code, output)."""
    folder = binary.parent / ("runs-sound" if sound else "runs") / path.stem
    if not keep:
        shutil.rmtree(folder, ignore_errors=True)
    (folder / "out").mkdir(parents=True)
    shutil.copytree(ROOT / "original", folder / "game")
    for file in [folder / "game", *(folder / "game").rglob("*")]:
        file.chmod(file.stat().st_mode | 0o200)
    command = [str(binary), "--game", "game", "--replay", str(path), "--out", "out", *extra]
    environment = None
    if sound:
        command.append("--sound")
        environment = {**os.environ, "AIL_DEBUG": "AIL.LOG", "AIL_SYS_DEBUG": "1"}
    try:
        done = subprocess.run(command, cwd=folder, capture_output=True, text=True, errors="replace", timeout=900,
                              env=environment)
        code, log = done.returncode, done.stdout + done.stderr
    except subprocess.TimeoutExpired as expired:
        code, log = 124, str(expired)
    (folder / "log.txt").write_text(log)
    stored_folder = (SOUND_OUTPUT if sound else OUTPUT) / path.stem
    text = lambda file: file.read_text(encoding="latin-1") if file.is_file() else ""
    difference = first_difference(text(stored_folder / "pictures.txt"), text(folder / "out/pictures.txt"))
    if sound:
        logs = [text(stored_folder / "ail.log"), text(folder / "game/AIL.LOG")]
        parts = [difference, sound_difference(text(stored_folder / "sound.txt"), text(folder / "out/sound.txt")),
                 call_difference(*logs)]
        difference = "; ".join(p for p in parts if p) or None
    if difference is None and not code:
        shutil.rmtree(folder / "game")
        return 0, "same"
    reason = [line for line in log.splitlines() if "headless:" in line or "stop" in line]
    return 1, f"DIFFERENT, exit {code}: {difference}; {reason[:2]}"


# The ship table, which data/symbols/fields.csv does not list.
SHIPS, SHIP_SIZE = 0xAFD1C, 469
DATA = 0x90000


def symbol_names():
    out = {}
    for area in ("game", "library", "miles"):
        with (ROOT / f"data/symbols/{area}.csv").open(newline="") as file:
            for row in csv.DictReader(file):
                out.setdefault(int(row["address"], 16), row["name"])
    return out


def field_names():
    """address of a record array -> (record size, [(offset, name)])."""
    out = {}
    with (ROOT / "data/symbols/fields.csv").open(newline="") as file:
        for row in csv.reader(file):
            if len(row) > 3 and row[0].startswith("0x") and row[1].isdigit() and row[2].isdigit():
                out.setdefault(int(row[0], 16), (int(row[1]), []))[1].append((int(row[2]), row[3]))
    return out


def described(address, names, fields):
    """The name of ADDRESS: a global, or a record and its field."""
    if SHIPS <= address < SHIPS + 4 * SHIP_SIZE:
        index, offset = divmod(address - SHIPS, SHIP_SIZE)
        return f"ship record {index}, offset {offset} (struct Ship, src/include/types.h)"
    below = max((a for a in names if a <= address), default=None)
    for base, (size, members) in fields.items():
        if base <= address < base + size * 128 and (below is None or below <= base):
            index, offset = divmod(address - base, size)
            member = max((m for m in members if m[0] <= offset), default=(0, "?"))
            return f"{names.get(base, hex(base))}[{index}].{member[1]}+{offset - member[0]} (record offset {offset})"
    return "?" if below is None else f"{names[below]}+{address - below}"


def differences(title, places, a, b, names, fields):
    """The runs of bytes that differ between A and B, which hold the PLACES (address, size) one after the other."""
    at, runs = 0, []
    for address, size in places:
        for i in range(size):
            if a[at + i] != b[at + i]:
                if runs and runs[-1][0] + len(runs[-1][1]) == address + i:
                    runs[-1][1].append(a[at + i])
                    runs[-1][2].append(b[at + i])
                else:
                    runs.append((address + i, bytearray([a[at + i]]), bytearray([b[at + i]])))
        at += size
    lines = [f"{title}: {sum(len(r[1]) for r in runs)} bytes differ"]
    for address, x, y in runs[:60]:
        lines.append(f"  0x{address:05X} {described(address, names, fields)}: original {x[:12].hex()} standalone {y[:12].hex()}")
    return lines


def state(path, binary, picture, port_picture):
    """Compare the saved globals, the screen and the palette of both games at one picture."""
    folder = binary.parent / "runs" / path.stem
    wanted = folder / "original"
    shutil.rmtree(folder, ignore_errors=True)
    wanted.mkdir(parents=True)
    code, text = original(path, wanted, ["--state", str(picture)])
    if code or not (wanted / "state.bin").is_file():
        return 1, "the original did not reach the picture: " + text[-2000:]
    standalone(path, binary, ["--state", str(port_picture)], keep=True)
    got = folder / "out"
    if not (got / "state.bin").is_file():
        return 1, "the standalone game did not reach the picture; see " + str(folder / "log.txt")
    names, fields = symbol_names(), field_names()
    with (ROOT / "data/map/globals.csv").open(newline="") as file:
        saved = [(int(r["address"], 16), int(r["size"])) for r in csv.DictReader(file) if r["saved"] == "1"]
    a, b = (wanted / "state.bin").read_bytes(), (got / "state.bin").read_bytes()
    lines = differences("saved globals", saved, a, b, names, fields)
    data = [(wanted / "data.bin").read_bytes(), (got / "data.bin").read_bytes()]
    starts = sorted(names)
    pointers = set()                # the standalone game keeps these outside its copy of the data
    for m in re.finditer(r'\{ 0x([0-9A-Fa-f]+), "\w+", \(void', (ROOT / "src/platform/port/globals.c").read_text()):
        start = int(m[1], 16)
        pointers |= set(range(start, next((n for n in starts if n > start), start + 4)))
    known = {i for address, size in saved for i in range(address, address + size)} | pointers
    with (ROOT / "data/map/globals.csv").open(newline="") as file:
        others = [(int(r["address"], 16), int(r["size"])) for r in csv.DictReader(file) if r["units"].startswith("u")]
    rest = [(i, 1) for i in sorted({i for address, size in others for i in range(address, address + size)
                                    if DATA <= address < DATA + len(data[0])} - known)]
    pick = [bytes(d[i - DATA] for i, _ in rest) for d in data]
    lines += differences("other globals (pointers left out)", rest, *pick, names, fields)
    for name, width in (("screen.bin", 320), ("palette.bin", 3), ("low.bin", 256)):
        x, y = (wanted / name).read_bytes(), (got / name).read_bytes()
        different = [i for i in range(min(len(x), len(y))) if x[i] != y[i]]
        if different:
            columns, rows = [i % width for i in different], [i // width for i in different]
            lines.append(f"{name}: {len(different)} bytes differ, columns {min(columns)}-{max(columns)}, rows {min(rows)}-{max(rows)}")
        else:
            lines.append(f"{name}: same")
    lines.append(f"files: {wanted}/ and {got}/ (state.bin, data.bin, low.bin, screen.bin, palette.bin)")
    return 0, "\n".join(lines)


def stored(path, sound):
    """Whether the original's lines for PATH are newer than what they came from."""
    lines = (SOUND_OUTPUT if sound else OUTPUT) / path.stem / "pictures.txt"
    inputs = [path, *(ROOT / "tools/oracle").glob("*.py"), *(ROOT / "tools/oracle").glob("*.csv")]
    return lines.is_file() and lines.stat().st_mtime >= max(p.stat().st_mtime for p in inputs)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("replays", nargs="*", type=Path)
    parser.add_argument("--all", action="store_true", help="all replays of tests/replays")
    parser.add_argument("--original", action="store_true")
    parser.add_argument("--both", action="store_true", help="compare the standalone game with the original")
    parser.add_argument("--sound", action="store_true", help="give both games a sound card and compare what it plays")
    parser.add_argument("--state", type=int, help="compare saved globals, screen and palette at this picture of one replay")
    parser.add_argument("--port-picture", type=int, help="the standalone game's number of that picture, if it differs")
    parser.add_argument("--binary", type=Path, help="the headless game of --both; without it, it is built")
    parser.add_argument("--twice", action="store_true", help="run each twice and compare")
    parser.add_argument("--picture", type=int, action="append", default=[], help="store this picture as PNG")
    parser.add_argument("--functions", action="store_true", help="list the game functions that the run reached")
    parser.add_argument("--unpaced", action="store_true", help="name heavy loops that the clock does not pace (slow)")
    parser.add_argument("--pace", action="append", default=[], help="measure the loop at this address, such as 23A6E")
    args = parser.parse_args()
    if not args.original and not args.both and args.state is None:
        sys.exit("give --original or --both")
    paths = [p.resolve() for p in args.replays] + (sorted((ROOT / "tests/replays").glob("*.txt")) if args.all else [])
    if not paths:
        sys.exit("no replay files")
    if args.state is not None:
        binary = args.binary.resolve() if args.binary else build()
        code, text = state(paths[0], binary, args.state, args.state if args.port_picture is None else args.port_picture)
        print(text)
        sys.exit(code)
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        wanted = paths if args.original else [p for p in paths if not stored(p, args.sound)]
        for path, code, text in pool.map(lambda p: one(p, args), wanted):
            if args.original and not args.both or code:
                print(f"{path.stem}: {text}")
            failed += bool(code)
        if args.both:
            binary = args.binary.resolve() if args.binary else build()
            for path, (code, text) in zip(paths, pool.map(lambda p: standalone(p, binary, sound=args.sound), paths)):
                print(f"{path.stem}: {text}")
                failed += bool(code)
            print(f"{len(paths)} replays, {failed} different or failed")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
