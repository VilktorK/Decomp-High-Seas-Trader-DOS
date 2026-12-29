# What is proven, and how

## Proven by equal bytes

- Every function of the game (376), of its graphics library (114) and of the Miles sound library (301) compiles to the
  bytes of the original (`tools/match.py`).
- The whole `HST.EXE` comes out byte-identical, with the original's SHA-256 (`tools/build.py --check`).

Three things in that file are not our source:

- the DOS/4GW extender in front of the program, copied from the user's own file;
- the Watcom runtime, which the linker takes from the compiler's libraries;
- 25 padding bytes between two pieces of data (`data/leftovers.csv`). The original's build left them there by chance, and
  nothing reads them.

Equal bytes prove what the source does. They do not prove names: all names are our own, except `animbldr.c`.

## Proven by replays

The standalone game is the same source with another platform layer, so bytes prove nothing about that layer. Recorded inputs
do: 61 replays run in the original, in an emulator, and in the standalone game (`docs/replays.md`). Equal are

- every picture and palette, the millisecond at which it appears, the saved state of the game, and the random seed;
- with sound: each register write of the music chip, each block of digital sound, and each call of the Miles library, to the
  microsecond.

The replays run on 64-bit x86 with GCC and with Clang, on ARM64, on s390x (a big-endian processor), and as a Windows
program under Wine (`tools/check.sh`).

**The mods do not change the game.** The same replays run in a build with the hooks of `mods/text` and `mods/audio`, and give
the same pictures, state and sound (`tools/check.sh mods`). In that build each text that the game draws is also compared with
the letters that the mod noted, and the program stops at a difference. The mod `display` has no code in the game.

The replays run 415 of the 490 functions of the game and its graphics library, among them 99% of the game's own code by size.
Of the other 75, the program never reaches 70. One is the keyboard interrupt handler: on a PC each key press runs it, but it
only passes the key on to DOS, and neither the emulator nor the standalone game has that interrupt. The last four are two for
error messages and two for features that the game's three animations do not use.

Random games add what nobody thought of: 180 games of 100 random clicks and keys each, begun at random places of the replays,
are the same in both, silent and with sound (`tools/random_replays.py --count 180 --seed 7 --inputs 100`).

The SDL game keeps the pace of the reference computer in `docs/timing.md`. This was measured on four of the eight loops: a pass
took 4.80 ms in the port, 2.40 ms in the tavern, 1.60 ms in the cabin and 17.6 ms at sea, which are their times in the table.

`tools/check_own_code.py` finds no machine code of the original in the standalone programs.

## Not proven

- **The window and the audio device.** The replays use the headless build. The SDL build shares everything except its
  backend (`src/platform/sdl`) and the window side of the mods. The backend was checked by playing a battle with real mouse
  and key events and by reading its audio output, not by comparing it with the original.
  - `tools/check_modern.py` checks the window of the Linux build, the Windows build (under Wine) and the build without mods: the
    place of the picture for each scaling, the sizes of the window, full screen, the bar on F1, that the text of the game is
    the same as without mods when the mod is off, the first start without `--game`, and the change to a SoundFont and back.
  - Whether the text at the screen's resolution looks right was judged by eye, on pictures of the port, market, logs, dock,
    tavern, charts, save screen and sea.
  - The sharp picture on a desktop with a scaling of 125 % was measured once, and no test repeats it.
- **The Mac build.** Its preset is written, and nobody has compiled or started it on a Mac.
- **How a SoundFont sounds.** Its notes, instruments and volumes come from the music of the game, but nothing compares the sound
  with an original card. Its loudness was set to that of the music chip, on average over the 20 pieces, with one SoundFont.
- **How a real sound card sounds.** The commands to the card are equal. The music chip is Nuked-OPL3, and the card's mixer and
  filters are not modelled (`src/platform/port/miles_driver.md`).
- **The speed of a real computer.** The original's loops run as fast as the processor lets them. The clock of the replays
  gives each pass a fixed time (`docs/timing.md`), and the standalone game keeps the same paces.
- **The missing files.** The game copy behind this work lacks the spoken lines (`rawdigi`) and `LOGO822.VOC`. The speech was
  compared with other sounds in their place (`tests/replays/speech.txt`).

## Where the standalone game differs on purpose

- Two texts are empty where the original prints whatever a memory address spells: the news of month 255, and the first
  rations screen after the water is gone (`tests/replays/month-255.md`).
- Its sound card is always a Sound Blaster Pro 2, whatever card `SOUND.CFG` names. The original plays the same music with
  other instruments on other cards. Without sound in `SOUND.CFG` it is silent, as the original.
- A ship, a shot or a storm can leave the sea map, and the original then reads the memory beside it. The standalone game gives
  the same values, except where the layout of that memory depends on everything that `malloc` gave before
  (`tests/replays/storm-adrift.md`).
- Reads of memory that the original never set give the value that the original finds there. Each one is marked with
  `HW_LEAVE` and `HW_LEFT`. Such a read outside the replays could still differ: a local variable that is never set reads as 0.
