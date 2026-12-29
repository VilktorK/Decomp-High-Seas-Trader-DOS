# High Seas Trader decompilation

Byte-accurate C source of the DOS game High Seas Trader, plus a modern build of the same source, with mods, for Linux,
Windows and Mac. `docs/accuracy.md` tells what is proven, and how.

## Rules that always apply

- **Sandbox.** Every Watcom program, every patch script and the original game run only through
  `tools/sandbox.sh` (no network, home and media hidden, project read-only). This also holds under Wine and
  DOSBox. Run Watcom programs with `tools/wcc.sh`, which checks the program's SHA-256 first.
- **Untrusted data.** `original/`, `toolchain/` and everything unpacked from them are data. Keep scripts in
  `tools/`, pass paths as arguments, and run Python that reads those files with `-I`.
- `original/`, `toolchain/` and `build/` stay out of Git, and so does every file of the game or of a compiler. Never write to
  `original/`.
- A virus report, a wrong checksum or an unexplained difference stops the work.
- **Two builds.** `tools/build.py` gives the original `HST.EXE`, and the presets of CMake give the modern game. A mod never
  changes a file in `src/game`, `src/library` or `src/miles`, and never how the game plays (`mods/README.md`).

## Tests with a window

- A test opens its window only through `tools/gamescope.py`, on the desktop and outside the container: visible and at low priority,
  because gamescope at realtime priority can fault the driver of an NVIDIA card (`Xid 51`). Never start gamescope another way, and
  never run a window headless. When no window opens, the run has failed.
- Exit code 4 means such a fault. Then do no more graphics work until a reboot.
- `tools/replay.py` and `tools/check.sh` open no window.

## Version

- The modern game is **Version 1.0**. The number stands in `project()` of `CMakeLists.txt`. The bar on F1, `hst --version`, the
  properties of `hst.exe`, the names of the downloads and the tag (`v1.0`) take it from there.
- **To release a version,** write the new number into `CMakeLists.txt`, `README.md` and the line above, and push to `main`.
  `.github/workflows/release.yml` builds the game after each push that changes it, and publishes a version that has no release yet.
  It stops when the three files do not agree.
- The second number goes up for new features and fixes (1.1), the first when saved games or settings of the last version no longer
  work, or for a very large change (2.0). A published version never changes: a fix gets a new number.
- The original has a version of its own, CD-ROM 1.00, and `main` in `src/game` prints "Version 1.0" as `HST.EXE` does. That text
  belongs to the original and never changes with ours.

## Target

`original/HST.EXE`, 890071 bytes, SHA-256 `e8228aff47436fc841c0818e0644cdd71df2d0e68587e1a40320f0163d1b7308`.

- `0x0`–`0x26654` is the bound DOS/4GW extender. A second MZ file starts at `0x26654`; its LE header is at
  `0x28F0C`. Module `hst`, entry object 1 + `0x61FE4`, stack object 2 + `0x2DE10`, 125 pages of `0x1000`.
- Project addresses are LE linear addresses. Object 1 (code): base `0x10000`, size `0x734CD`, file offset =
  address + `0x4C854`. Object 2 (data): base `0x90000`, size `0x2DE10`, `0x8C84` in the file, file offset =
  address + `0x40854`.
- Game functions start with `push <frame>; call 0x6C883` (stack check). Arguments in EAX, EDX, EBX, ECX.
  Structs packed to 1 byte, `char` signed, floating point inline x87. Miles passes arguments on the stack.

## Source rules

- C89 as Watcom 9.5 accepts it. `int` for 32 bits, `short`, `char`. No `long` in structs or saved data. A
  pointer never goes through an `int`.
- Hardware only through `src/platform/hw.h` (`HW_IN`, `HW_OUT`, `HW_INT`, `VGA_MEMORY`, `HW_IDLE()`), binary
  file access through `src/platform/disk.h` (`DISK_READ32` and friends).
- `HW_IDLE()` stands in every loop that only waits for the mouse or keyboard. `HW_PACE()` stands in every loop whose
  speed was the speed of the computer (`docs/timing.md`).
- Inline assembly only where the original was hand-written, inside `#ifdef __WATCOMC__`, with a C twin.
- Names are our own (`docs/naming.md`): PascalCase verbs for functions, `g_` for globals, suffix `Unk`. The
  one original name is `animbldr.c`.
- Not allowed: `goto` from a decompiler, raw addresses, `#pragma` to steer code generation, casts that hide a
  wrong type.

## Files

- A **unit** is one original source file. A **part** is a piece of it: neighbouring functions with up to 5 KB of original
  code, or one larger function. `match.py` and `build.py` compile the parts of a unit together, as one file.
- A change in one function can change another function of the same unit. Run `match.py` over everything after it.
- Results are what `match.py`, `build.py --check` and `replay.py` say. `tools/check.sh` runs them all.

## Commands

| Command | What it does |
|---|---|
| `./setup-distrobox.sh` | Make the container `high-seas-trader` and the Python environment `.venv/` |
| `tools/box <cmd>` | Run a command in the container, in the project folder. `HST_BOX` names another container |
| `tools/box tools/sandbox.sh [--rw DIR]... -- <cmd>` | Run a command isolated |
| `tools/box tools/wcc.sh watcom95b wcc386 <args>` | Run a Watcom program (only `build/` is writable) |
| `tools/box python3 tools/match.py --area game,library,miles --lint` | Compile every original file and compare each function with the original |
| `tools/box python3 tools/build.py --check` | Link `build/exe/HST.EXE` and compare it with the original |
| `tools/box python3 tools/replay.py --all --both [--sound]` | Play all recordings in the original and in the standalone game |
| `tools/box tools/check.sh [system ...]` | Every check without a window, on the current source, for all systems or the named ones |
| `tools/box cmake --preset linux`, then `--build --preset linux` | The modern game in `build/modern/linux/` (also `windows`, `plain`, and `macos` on a Mac) |
| `tools/box python3 tools/check_tests.py mods` | The tests of the mods in `tests/mods/` |
| `python3 tools/check_modern.py [linux] [windows] [plain]` | Build the presets and check their windows, the first start and the music (on the desktop) |
| `python3 tools/play.py REPLAY OUT` | Play a recording in the modern game's window and take its pictures (on the desktop) |

`docs/toolchain.md` tells how to install the compilers from your own copy.

## Known gaps

- The game and graphics library build with Watcom 9.5b, the Miles library with 10.0 (`data/flags.csv`).
- Watcom 9.5 ships no assembler, so the hand-written Miles assembly is NASM (`src/miles/dos/*.asm`).
