# Contracts of the portable build

The game code is the same source for DOS and for the portable build. The two differ in these headers. Under Watcom 9.5b they compile to the DOS calls, or to nothing; everywhere else they are declarations that the port implements.

| Header | What it is for | Implemented by | Used by |
|---|---|---|---|
| `src/platform/hw.h` | Port I/O, the software interrupt call, the VGA window (`VGA_MEMORY`) and the idle call (`HW_IDLE()`). | `src/platform/vga.c`. | Game code. |
| `src/platform/disk.h` | Binary reads and writes of the data files, with the byte order of the files on every host, and `DISK_LE16` and `DISK_LE32` for a number inside a file in memory. | `src/platform/port/disk.c`. | Game code, load and save, the Miles library. |
| `src/platform/platform.h` | Window, the folder of the game's files, input events, time, the picture and palette, the audio device. | `src/platform/sdl` (SDL2) and `src/platform/headless` (replays). | The main loop of the port. |
| `src/platform/runtime.h` | The C library calls whose results the game depends on: random numbers, formatting, file open, clock. | `src/platform/runtime`. | Game code. |
| `src/sound/sound.h` | `MixJob` and `SoundMix` for the digital voices, and the FM synthesizer `Fm*`. | `src/sound` and `third_party/nuked-opl3` (OPL3 emulator). | The audio callback of the port. |

The sources themselves have an `#ifdef __WATCOMC__` only where the original's bytes ask for something that other compilers do not take:

| Place | Under Watcom | In the portable build |
|---|---|---|
| `TryCommissionShip` (`p48650.c`), and twice in `p49631.c` | A call passes an argument that the function does not read, or leaves out one that the register still holds. | The call has the arguments of the function. |
| `ApplyPlayerShotDamage` (`p26534.c`) | It takes two arguments and reads a third register that its callers left (`HW_SHORT_CALL`). | It takes the third as an argument. |
| `p6803A.c`, three places | The interrupt handlers chain to the old one, and the stack check is off for some functions. | The old handler is a function pointer, and there is no stack check. |
| `NEXT_WORD` (`p6AD8F.c`) | Two reads in one expression, in Watcom's order. | The same order, written out. |
| `types.h` and the headers of the game files | Functions of another file are declared without parameters, or not at all. | Full declarations, packed structures, and `main` named `RunGame` (`u10B8B.h`). |
| `u6803A.h` | Far functions, and the registers that the mouse handler changes. | Plain functions. |
| `ail.h`, `miles.h` | The user value of a timer is an `unsigned int`, and a far pointer of a driver is an address in DOS memory. | The user value holds a pointer of the host, and the address is inside the driver's image. |

## Decisions in these headers

- **`union REGS`** on the portable side has the layout of Watcom's `<i86.h>` for 386 code: `DWORDREGS` 28 bytes, `WORDREGS` 28, `BYTEREGS` 16.
- **`MixJob`** is the input of one call of the Miles mixer (`MssMixSample` in part `p7EC28` calls the routine that `p7CF20` holds). Its fields are the state the routine reads: flags, source, build buffer, fraction and steps, the volume table. `SoundMix` takes a `const` job, so the place where the mix stops is written through `sourceOut` and `buildOut`.
- **Output conversion.** The routines 0 to 127 of `p7CF20` (`MssOutputBuildBuffer` in `p7EC28`) turn the int32 build buffer into device samples. `src/sound/mixer/output.c` does that, called by `src/platform/port/miles_output.c`.
- **FM frames:** `FmFill` writes `count` stereo frames, two shorts each.
- **Event values:** `PLATFORM_EVENT_*` and `PLATFORM_BUTTON_*` in `platform.h`. `key` is the `getch` code.
- **Return values:** functions that return `int` give 1 for yes or success, 0 for no or failure.

## Build settings

- Watcom compiles with `-5r -zp1 -j` (game and library areas). The portable build is C99 with `-ffp-contract=off`. GCC on x86 adds `-mfpmath=387 -fexcess-precision=standard`, Clang adds `-ffp-eval-method=double`. On x86 `main.c` loads Watcom's x87 control word (`0x127F`, 53-bit). Both then compute `float` expressions in `double`, as Watcom's code does. GCC cannot do that on other processors, so the configure stops there and asks for Clang. Other compilers stop the configure.
- SDL2 is the system package if CMake finds it. Otherwise CMake fetches `release-2.32.10` and links it statically (`HST_HEADLESS=ON` builds without SDL).
- `project()` in `CMakeLists.txt` has the version of the modern game. `main.c` prints it (`hst --version`), `mods/core` shows it in the bar, and `windows.rc` writes it into `hst.exe`. `AGENTS.md` tells how to release a new one.
- `CMakePresets.json` names the builds: `linux`, `windows`, `macos` and `plain` (no mods), all with `Release`.
- `third_party/imgui` is Dear ImGui 1.92.5 at commit `6d910d5487d11ca567b61c7824b0c78c569d62f0`, unmodified, with its MIT `LICENSE.txt`: the library itself, and its backends for SDL2 and `SDL_Renderer`. The fonts in `mods/*/fonts` come from `github.com/google/fonts` with their `OFL.txt`.
- `third_party/nuked-opl3` is Nuked-OPL3 at commit `267ec689abd2792469698a85bec1ebb4d57254ce`, unmodified, with its LGPL 2.1 `LICENSE`.
- `third_party/tinysoundfont` is TinySoundFont (`github.com/schellingb/TinySoundFont`) at commit `790a219810cb0fca5defa8cdbd88e2487e5efc7a`, the header `tsf.h` unmodified, with its MIT `LICENSE`.
- `-ffile-prefix-map` takes the folder of the project out of the programs, so that they do not tell where they were built.

## The port layer (`src/platform/port`)

The game, library and Miles sources compile unchanged with `compat.h` forced in: Watcom's keywords become empty, its library calls map to `Rt*` and `Hst*` functions, structures keep the packing of the DOS build, and `char` has the sign of the original build: signed in the game and the library (`-j`), unsigned in the Miles library.

- **Globals.** `tools/gendata.py` writes `globals.c` from the symbol names, `data/map/globals.csv` and the undefined symbols of the objects (`nm -A`). Globals without pointers are views into `g_image`, so writes past a global reach its neighbour as they do in DOS. The start values come from `src/<area>/dos/*_data.c`, the same files that the DOS build compiles. Run it again after a source change that uses a new global.
- **Byte order.** The files are little-endian. `DISK_READ32` and its siblings turn each scalar on a big-endian host. For a global or a record they know the width of each scalar from its declaration: `tools/gendata.py` writes these layouts into `globals.c`. `DISK_READ_RECORD` and `DISK_WRITE_RECORD` name the type of a record that is no global. Sounds, music and the driver files are read whole, so their readers turn single numbers with `DISK_LE16` and `DISK_LE32`.
- **Data.** The standalone game does not read `HST.EXE`. It reads the game's data files (pictures, maps, sounds, texts) from one folder, which `PlatformFindGame` sets with `RtSetGameFolder` before anything is read.
- **The folder of the game.** `src/platform/sdl/find_game.c` takes the folder of `--game`, or the one in `game-folder.txt` (beside the settings of the mods), the current folder, the folder of the program and `game/` in it, and at last the one that the player gives on the window. Only this last one goes into `game-folder.txt`. It looks for one file of each kind, and writes a `SOUND.CFG` for a Sound Blaster Pro 2 when there is none, because the program that writes it is a DOS program. The headless build takes the folder of `--game` or the current one.
- **Precision.** The x87 keeps a value in a register at 53 bits until the code stores it. Where the original keeps one, the variable has the type `HwFloat`; where it stores and reads back, `HW_STORED(variable);` stands behind the statement (`src/platform/hw.h`). Under Watcom they are `float` and nothing. An int above 16777216 does not fit a `float`, and compilers differ in where they round it: `HW_EXACT`, `HW_ADD_EXACT`, `HW_ADD_FLOAT` and `HW_SUBTRACT_FLOAT` say what the original does with money of that size (`tests/replays/rich.md`).
- **Clock.** The headless build moves its clock as `tools/oracle` does, so `HstTime`, `HstSleep`, `RtClock` and `delay` give the original's values. Its `HwIdle` does nothing; the SDL one polls.
- **Low memory.** `HW_NEAR` maps an address below 64 KB, such as a ship picture that is not loaded, to `g_lowMemory`. The headless build fills it with the program header, environment and descriptor table that `tools/oracle/machine.py` puts there, so such a ship looks the same in both. In the SDL build it starts as zeros.
- **Outside the sea map.** The game reads and writes cells of the map without a check of its edges, so all of its code uses `HW_SEA_CELL(x, y)`. Under Watcom that is `g_seaMapRows[x][y]`. In the portable build `HwSeaCell` (`src/platform/port/sea_map.c`) gives a cell outside the map the value that stands there in the original's memory (`tests/replays/storm-adrift.md`).
- **Unset variables.** Where the original reads a register or stack slot that an earlier function left, `HW_LEAVE` marks where the value is left and `HW_LEFT` where it is read (`src/platform/hw.h`). Both are empty under Watcom. Every other local variable that nobody set starts as 0 (`-ftrivial-auto-var-init=zero` in `CMakeLists.txt`), because the bytes that are there otherwise change from start to start. Change that option to `pattern` and run the replays to find a read that needs the marks. `HW_LEAVE_TEXT` and `HW_LEFT_TEXT` do the same for a text. Two reads print a memory address as text; the portable build leaves that text empty (`tests/replays/month-255.md`).
- **Sound card.** `SOUND.CFG` names the card of the computer that ran `SETUP.EXE`. `HW_SOUND_CARD` stands behind its read: empty under Watcom, and in the portable build any card becomes the one that this build has, a Sound Blaster Pro 2 (`src/platform/port/miles_driver.md`).
- **Writes into constants.** `PlayDigiClip` writes into one of its string constants. `HW_WRITE_TEXT` gives the portable build a copy that it may write, the same one for the same text each time.
- **Memory.** `malloc` is `HstMalloc`, whose blocks start as zeros. `PlaySoundEffect` frees the data of an empty slot, which is address 0 less 42 bytes. `HstFree` ignores it, as Watcom's `free` does.
- **Sorting.** `qsort` is `HstQsort`, which moves equal keys as the original's library does.
- **Sound.** `miles_timer.c` replaces the timer interrupt, and `miles_driver.c` answers the calls of `SBPRO.DIG` and `SBPRO2.MDI` (see `miles_driver.md`). `docs/timing.md` tells how the time of the sound runs.

## The mods (`mods/`)

`HST_MODS` lists the folders of `mods/` to build in: `display;text;audio` by default, nothing in the headless build. With an empty list the build has no mod code and needs no C++ compiler. `tools/build.py` and `tools/match.py` never read `mods/`. `mods/README.md` tells what the mods do and how to add one.

- **From the window to the mods.** `src/platform/sdl/mods.h` declares the calls that `backend.c` makes: start and stop, each event, the picture before it is shown, the size of the window, the place of the picture, and the drawing. `find_game.c` calls `ModsAskFolder`, the screen of the first start. `mods/core` implements them and passes them on to each mod. In a build without mods they are macros that do nothing.
- **From the game to the mods.** A hook is a name. `MOD_HOOKS` compiles the file that defines `DrawText` with `-DDrawText=HstOriginal_DrawText`, and the mod defines `DrawText`, which calls the original. No source of the game changes, and any linker can do it. It works only for a function that its own file does not call.
- **Pixels.** The window asks for the pixels of the monitor (`SDL_WINDOW_ALLOW_HIGHDPI`), so a desktop at 125 % does not enlarge the picture a second time. The size of the window is worked out in pixels and set in the units of the desktop. This also holds without mods.
- **Text.** The mod `text` notes each letter that the game draws and the pixels below it (`runs.c`). Before a picture is shown, it looks which letters still stand in it, puts back the pixels below them, and draws them with a font at the resolution of the window. A letter that it does not find stays as the game drew it.
- **Music.** The mod `audio` hooks `FmChannelMessage` and `FmFill` (`src/sound/fm`), and always calls the originals first. So the music chip gets the same commands at the same times, whoever is heard, and the Miles library sees no difference. A SoundFont takes over the instruments and volumes that the music has set so far, so the change works in the middle of a piece. The two volumes are `g_musicVolume` and `g_effectsVolume` of `miles_driver.c`: at 100 % the sum is that of the replays.
