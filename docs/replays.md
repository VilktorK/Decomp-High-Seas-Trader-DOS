# Writing a replay

A replay is a list of input events. The original game plays it in an emulator with a virtual clock, so it gives the same
pictures on every run, and the standalone game plays it to be compared (the last section).

    tools/box python3 tools/replay.py tests/replays/<scene>.txt --original [--twice] [--functions]
    tools/box python3 tools/replay.py tests/replays/<scene>.txt --original --picture 12 --picture 40

The output folder is `build/replay/<scene>/`:
`pictures.txt` (one line per picture that differs from the one before: number, millisecond, checksums of the
screen, palette and saved globals, random seed), `<name>.png` for each `shot` line, `<n>.png` for each
`--picture n`, `console.txt`, and with `--functions` the game functions reached.

## Lines

    15000 key space             # at millisecond 15000
    +3000 click 222 83          # 3000 ms after the line before; `click x y right` for the right button
    +100 move 10 10
    +100 down                   # and `up`; `down right`
    +1000 key enter             # enter esc space backspace tab up down left right home pgup pgdn alt_x f1..f10, or one character
    +1000 type Drake            # one character every 100 ms
    +3000 shot port             # stores port.png
    +100 end                    # every replay ends with this
    set g_name int 5000         # before the first instruction: a name of data/symbols or an address; char short int
    +2000 set g_name int 5      # a `set` with a time changes the variable at that moment
    +2000 set *g_rows[5]+12 char 21   # through a pointer variable: 12 bytes into what element 5 points to
    file SAVE.SAV scene.sav     # the game reads this file of tests/replays/ under that name
    option -p                   # a command-line option of the game

Coordinates are screen pixels, 320 by 200. `#` starts a comment.

## How to find the way

1. Start from the lines of `tests/replays/start.txt`: intro, main menu, new game, first port.
2. Add a few events and a `shot` after them, run, and look at the picture. Then add the next events. A run takes
   seconds to minutes.
3. Wait long enough: screens fade and animate. Three to six seconds between steps is safe.
4. A rare event (storm, mutiny, estate) is easier from a saved game or with `set` lines than by playing to it.

## What earlier recordings learned

- A `click` holds the button 200 ms, and a goods row repeats on every pass while it is held: for one unit use `move`,
  then `down` and `up` 50 ms apart.
- The status line at the bottom names what the mouse is over. Click areas are compares in the screen's function
  (`build/evidence/<part>/code.asm`); `PCOORDS.TXT` and `P_AREAS.TXT` are not their source.
- `start.txt` ends with the port menu open (click `160 100`). Close it with Return to Port (`110 101`); the checkbox
  column (x 103 to 117) reacts, not the label. Clicks behind an open menu do nothing, silently.
- Liverpool: Tavern `40 80`, Market `30 150`, Bank `100 120`, Dock `240 105`, Charthouse `200 175`, Leave Port
  `110 63` in the menu. Leave Port asks for a hired helmsman.
- A click before a button appears is lost. A last picture that never changes means the game waits for input.
- A rare situation (a ship close by, boarding, rocks ahead, a mutiny, wages due) is reached with timed `set` lines
  once the game is on the right screen: read the function that triggers it, then set the positions, distances,
  counters or flags it tests. Records are addressed by hex address (base + index * size + offset,
  `data/symbols/tables.csv` and `fields.csv`).
- Every port visit clears the storm and encounter state, so `set` lines on them do nothing in a replay that starts in
  port. `set 0x971F4 char 1` (a close encounter) does work; `storm.txt` uses it.
- `build/replay/<scene>/` is not cleared between runs: delete old pictures yourself. Keep your experiments in
  `build/replay/<scene>-try*/`, and delete only your own folders.

## Loops that run too fast

    tools/box python3 tools/replay.py tests/replays/<scene>.txt --original --unpaced
    tools/box python3 tools/replay.py tests/replays/<scene>.txt --original --pace <loop head>

`--unpaced` names places where much work goes by for each millisecond of game time (`docs/timing.md`). Run it once
on your finished replay. For a new place whose screen animates or whose events depend on the number of passes,
measure the loop head with `--pace` and give it a pace (`docs/timing.md`, which lists the paced loops).

The game writes its files into memory only. Nothing on disk changes, and a saved game lasts for one run.

## Rules

- The pictures show the scene that the file name says.
- Two runs give the same lines (`--twice`).
- `<scene>.md` says how the scene is reached and what its shots show. It was written when the replay was
  recorded: its picture numbers and paces belong to that run. Read the current ones from
  `build/replay/<scene>/pictures.txt` and `docs/timing.md`.
- A run that stops with anything else than `end of the replay` or the end of the program has found a gap: the emulator
  may lack a DOS, video or port call.

## Reading memory while finding the way

`<time> peek NAME KIND` prints `peek <ms> ms NAME = <value>` at that time. NAME takes the same forms as in a timed
`set`, including `*NAME[INDEX]+OFFSET`, and `<name>+<offset>` needs the pointer form. KIND is `char`, `short`, or `int`.
Use it to see whether a flag or a counter has the value that a branch needs. The standalone game does not read `peek`
lines, so remove them from a replay before you finish it.


## Sound

    tools/box python3 tools/replay.py --all --both --sound

Without `--sound` both games find no sound card. With it both have a Sound Blaster Pro 2. In the emulator the game's own
driver files run as 16-bit code (`tools/oracle/sound.py`), and the standalone game answers their calls itself
(`src/platform/port/miles_driver.md`). Three things must then be equal, besides the pictures:

- **The FM chip:** each register write with its microsecond.
- **The DAC:** the checksum, rate and time of each block that it plays.
- **The Miles library:** its own log of every call, with times, arguments and results. Only addresses may differ, and one address
  must stand for one object in both games.

The files are `pictures.txt`, `sound.txt` and `ail.log` in `build/replay-sound/<scene>/`. A run takes about twice as long as
a silent one.

## Finding where the standalone game differs

    tools/box python3 tools/replay.py tests/replays/<scene>.txt --both
    tools/box python3 tools/replay.py tests/replays/<scene>.txt --state <picture> [--port-picture <picture>]

`--both` compares the two `pictures.txt` files and names the first differing picture. `--state` runs both games up
to that picture and lists the saved globals that differ, with their names, and the extent of any screen or palette
difference. It leaves `state.bin`, `screen.bin` (320x200 palette indices) and `palette.bin` of both sides in
`runs/<scene>/original/` and `runs/<scene>/out/` next to the standalone binary. Give an earlier picture to find where
a value first parts. The standalone game takes the same option (`--state <picture>`).

## Random games

    tools/box python3 tools/random_replays.py build/random --count 116 --seed 1 --inputs 60
    tools/box bash -c 'python3 tools/replay.py build/random/*.txt --both [--sound]'

Each file starts as one of the replays, stops at a random line and goes on with random clicks and keys. They find what no
chosen scene shows, such as the end of a game without a sound card (`quit-options`). Make a replay of `tests/replays` from
a new find. To find bad memory accesses of the standalone game, build it with `-DCMAKE_C_FLAGS="-fsanitize=address"` and give
that binary to `--both`.
