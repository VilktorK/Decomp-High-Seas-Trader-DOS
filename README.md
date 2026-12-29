# Decomp-High-Seas-Trader-DOS
A byte-accurate decompilation of the classic DOS game High Seas Trader (1995), plus a native port for modern systems with quality-of-life improvements.

This is **Version 1.0**. [Download](#download) it for Linux and Windows.

The full C source was written from the program file `HST.EXE`. It goes through two separate builds:

| Build | Command | Sources | Result |
|---|---|---|---|
| Modern | `cmake --preset <system>` | `src/`, `mods/`, `third_party/` | A standalone game for Linux, Windows and Mac, without DOS and without an emulator |
| Byte-accurate | `tools/build.py` | `src/game`, `src/library`, `src/miles` | The original `HST.EXE`, byte for byte |

## Your copy of the game

**The files of the game are not here, and this project gives no links to them.** You need your own copy of High Seas Trader,
installed. If you have the disks or the CD, install the game first, for example in DOSBox.

| You want to | You need | What happens |
|---|---|---|
| Play the modern game | The folder of your installed game | On its first start the game asks for the folder, checks it and remembers it. It reads the original files as they are: nothing is converted or copied, and it does not need `HST.EXE`. Saved games go into the same folder, as in DOS |
| Build the DOS game | The same files, copied into `original/`, and your own Watcom compilers | The tools check that your `HST.EXE` is the version that this source gives |

The original behind this project is the CD-ROM version 1.00 of the game. Other versions of the original are untested.

## Download

The [newest release](https://github.com/VilktorK/Decomp-High-Seas-Trader-DOS/releases/latest) has the modern game for Linux and Windows.
Unpack it and start `hst`. On its first start, drop the folder of your installed game on the window, or enter its path.

| System | File | On the first start |
|---|---|---|
| Linux, 64-bit x86 | `high-seas-trader-<version>-linux.zip` | It needs a system with glibc 2.38 (2023) or newer |
| Windows 10 or newer | `high-seas-trader-<version>-windows.zip` | Windows warns about an unknown publisher: "More info", then "Run anyway" |

Your version stands at the right end of the bar on F1, and `hst --version` prints it. There is no download for Mac, because nobody
has tested that build. The preset `macos` below is there for you to build it yourself.

## Build the modern game

On Linux you need Git, CMake 3.21 or newer, Ninja, a C and C++ compiler, and SDL2. On Ubuntu:

```sh
sudo apt install git cmake ninja-build build-essential libsdl2-dev
```

Then, in the folder of this project:

```sh
cmake --preset linux
cmake --build --preset linux
build/modern/linux/hst
```

On the first start, drop the folder of your installed game on the window, or enter its path. `hst --game FOLDER` starts with that
folder and asks nothing.

| Preset | Program | Built on |
|---|---|---|
| `linux` | `build/modern/linux/hst` | Linux |
| `windows` | `build/modern/windows/hst.exe`, one file that needs nothing else but the game's files | Linux, with MinGW (on Ubuntu `gcc-mingw-w64-x86-64` and `g++-mingw-w64-x86-64`) |
| `macos` | `build/modern/macos/hst` | a Mac |
| `plain` | `build/modern/plain/hst`, without the mods. It needs no C++ compiler | Linux |

**The Mac build is untested.** It has never been compiled or started it on a Mac yet. It should need the command line tools of Xcode,
CMake and Ninja.

The compiler must be Clang 16 or newer on any processor, or GCC 12 or newer on x86. On other processors GCC cannot compute as the
original does, and CMake says so. CMake downloads SDL2 when the system has none.

### The bar on F1

**F1** opens a bar with three menus. The game goes on while it is open.

| Menu | What you can choose |
|---|---|
| Window | Full screen, the size of the window, and how the picture is scaled |
| Rendering | Text at the resolution of your screen, or the pixels of the original |
| Audio | The music of the Sound Blaster, as in the original, or a SoundFont, and the volumes |

**SoundFonts.** Use your own `.sf2` file. Drop it on the window at any time, or put it into the folder that the button "Open
folder" in the Audio menu opens.

All of this comes from the mods in [mods/](mods/README.md), which change what you see and hear, never how the game plays. You can
leave them out of the build.

## Byte-accurate DOS game

You need

1. the files of your game in `original/`. `HST.EXE` must have 890071 bytes and the SHA-256
   `e8228aff47436fc841c0818e0644cdd71df2d0e68587e1a40320f0163d1b7308`.
2. your own copies of Watcom C/C++ 9.5 with its patches, for the game, and of 10.0, for the Miles sound library.
   [docs/toolchain.md](docs/toolchain.md) tells how to install them.
3. a container with all other tools. `./setup-distrobox.sh` makes it, with [distrobox](https://distrobox.it).
   `tools/box <command>` runs a command in it.

```sh
tools/box python3 tools/build.py --check          # writes build/exe/HST.EXE and compares it with the original
```

`HST.EXE` starts with the DOS/4GW extender, a program of its own that the build copies from your file.

## Checks

```sh
tools/box python3 tools/match.py --area game,library,miles --lint      # every function against the original's bytes
tools/box python3 tools/build.py --check                               # the whole EXE
tools/box python3 tools/replay.py --all --both [--sound]               # the standalone game against the original
tools/box tools/check.sh                                               # all of these, also on ARM64, s390x and Windows
python3 tools/check_modern.py                                          # the window of the modern game, on the desktop
```

## Documents

| Document | Content |
|---|---|
| [mods/README.md](mods/README.md) | The bar on F1, its settings, and how to add a mod |
| [docs/map.md](docs/map.md) | What stands where in `HST.EXE`, and the original source files |
| [docs/source.md](docs/source.md) | Rules for the source |
| [docs/codegen.md](docs/codegen.md), [docs/compiler-patterns.md](docs/compiler-patterns.md) | How Watcom turns C into code |
| [docs/relink.md](docs/relink.md) | How the EXE is put together again |
| [docs/contracts.md](docs/contracts.md) | How the same source runs without DOS |
| [docs/replays.md](docs/replays.md) | Recordings that both games play |
| [docs/accuracy.md](docs/accuracy.md) | What is proven, how, and what is not |

## License

[LICENSE](LICENSE) tells it part by part:

- **The original work of this project is under the MIT License:** the mods, the port's own code, the tools, the tests and the
  documents.
- **The reconstructed code is not.** `src/game`, `src/library`, `src/miles` and some other parts were reconstructed from the
  original program, and nobody has given a license for them.
- **Third-party parts keep their own licenses:** [Dear ImGui](third_party/imgui/LICENSE.txt) and
  [TinySoundFont](third_party/tinysoundfont/LICENSE) (MIT), [Nuked-OPL3](third_party/nuked-opl3/LICENSE) (LGPL 2.1), and the fonts
  [Fira Sans Condensed](mods/core/fonts/OFL.txt) and [Kotta One](mods/text/fonts/OFL.txt) (SIL Open Font License 1.1).

The files of the game are not included. This project is not affiliated with, or endorsed by, the owners of High Seas Trader.
