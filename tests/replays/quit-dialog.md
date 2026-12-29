# Replay: quit-dialog

`tests/replays/quit-dialog.txt` takes a new English captain (the lines of `start.txt`) into the first port, then presses
Alt+X: the prompt "Quit to Dos, captain?" (ConfirmQuitToDos, 0x1D901) opens on the top 16 rows. NO closes it and the
port goes on. Alt+X opens it again and YES exits: QuitToDos (0x366BF) ends the program with code 0.

Run it:

    tools/box python3 tools/replay.py tests/replays/quit-dialog.txt --original --functions --twice --picture 1574 --picture 1920

The output is in `build/replay/quit-dialog/`.

Last result: `quit-dialog: 1921 pictures, 49460 ms: the program exits with 0`. `--twice` passed (the two runs gave the same
lines). The run's end is the program's exit, so there is no `end` line after the YES: a run that did not exit would not
pass as `end of the replay`.

## What the run does

1. The start route: intro, the captain Drake (English, the ship Hind), the first port, space (as `start.txt`).
2. `move 295 8` puts the pointer on NO (x 273 to 318, y 1 to 15). `key alt_x` (the scan code 0 then 45) is read by
   HandleKeyPress (0x3672E), which calls ConfirmQuitToDos. `down` at the same millisecond gives the press (see "Why the
   press is at the key's millisecond"). The prompt draws NO pressed, waits 50 ms (`__delay_(50)`), and returns 0 (NO):
   it restores the top rows from g_quitStripBackup. `up` 200 ms later releases the press.
3. `move 248 8` puts the pointer on YES (x 225 to 271, y 1 to 15). The second `key alt_x` and `down` open the prompt, which
   draws YES pressed, waits 50 ms and returns 1. HandleKeyPress calls QuitToDos, which calls ShutdownGraphics (0x68945),
   and DOS function 4Ch exits with code 0 (the emulator stops with `the program exits with 0`, at 49460 ms).

## Why the press is at the key's millisecond

The first version used `click 295 8` after the prompt opened. It did not get past the prompt: the run stopped at
43700 ms with `a loop around 0x6BB6D does not move the clock` (DrawMouseCursor, the prompt's loop). This is an emulator limit that the code explains:

- The prompt's wait loop is at 0x1D9ED to 0x1DA2A (`build/evidence/p1D685/code.asm`). It calls DrawMouseCursor (0x6BB6D)
  and UpdateSoundStream (0x10BED) and nothing else. It tests the word 0x976CE and g_buttonHeld (0x973A7), and it leaves
  only when 0x976CE is nonzero and g_buttonHeld is 0.
- 0x976CE is the left-button word of the mouse callback HandleMouseEvent (0x6849C, part p672CE): it is set to 1 at 0x685BF
  when the left-down bit is in the event, and cleared at 0x685DE when the left-up bit comes with DI zero. The name
  `g_mouseLeftHeld` in `data/symbols/game.csv` and in the C of the prompt does not fit the code (see the findings).
- The emulator delivers mouse events only inside `advance()` (`tools/oracle/machine.py`), and the clock moves only through
  a delay, a DOS keyboard or clock call, an int 33h state read, a VGA status read, or a row of `waits.csv`. The prompt's
  loop makes none of these calls, so the clock stands still and no click can arrive. `WaitForDoneButton` (0x3B7A7) is
  not like this: its loop calls `kbhit_` (0x3B808).
- The remedy that `docs/timing.md` gives for such a loop (a `waits.csv` row and `HW_PACE` in the source) is not
  needed here.

The workaround keeps the press a real mouse event: `+0 down` comes after `key alt_x` in the file, so the port loop's
keyboard poll (0x23AF0, a 1 ms advance) applies both at the same millisecond, the key first. The press word is set before
HandleKeyPress reads the key, so the prompt's first test passes at once and it answers from g_mouseX and g_mouseY, which
the earlier `move` lines set through the callback (0x684D0, 0x684DF). The press comes from the replay's own timeline, not
from a `set` line. The prompt takes it as a click at that pointer position. A human would press after the prompt opened, so
the press here is at the earliest millisecond the emulator can give it.

After NO the port loop still sees the press until `up`, and it does nothing while g_buttonHeld is set (0x23B18 to
0x23B33, 0x23B9A). The `up` clears 0x976CE, and the port clears g_buttonHeld (0x23B22 to 0x23B2D), so the second prompt
starts with both words clear.

## Pictures and shots

The picture number is the line of `pictures.txt` (the record at that millisecond). The prompt is on screen only during its
50 ms delay, so the pictures and the shots taken within it show it; the unpressed prompt is never on screen at a clock
time (the first draw and the press come at the same millisecond).

| Picture or shot | ms | What it shows |
|---|---|---|
| `1574` | 44200 | the prompt "Quit to Dos, captain?" over the top rows, answered NO (the code draws NO at its pressed style, 0x1DB45 to 0x1DB58); `1574.png` |
| `quit_no` | 44210 | the same frame, from the shot |
| `quit_no_after` | 47400 | the port again: the top rows are restored after NO |
| `1920` | 49410 | the prompt over the port, answered YES; `1920.png` |
| `quit_yes` | 49410 | the same frame, from the shot; the program exits at 49460 ms |

The shots `name`, `port` and `moved` are the start route (as in `start.txt`).

## Game functions reached (`--functions`)

110 functions in the run. The ones of the scene:

| Address | Name | Part | Note |
|---|---|---|---|
| 0x2306F | RunPortScreen | p2306F | the port loop; its keyboard poll is at 0x23AF0 |
| 0x3672E | HandleKeyPress | p35C67 | Alt+X: scan code 0x2D after a 0 code |
| 0x1D901 | ConfirmQuitToDos | p1D685 | the prompt, called twice: NO, then YES |
| 0x366BF | QuitToDos | p35C67 | the exit: ShutdownGraphics, then DOS 4Ch with 0 |
| 0x68945 | ShutdownGraphics | p68664 | restores the vectors and the mouse |
| 0x66DDC | PlayDigiClip | p66DDC | `pv38.raw`; the run goes on past it (the game has no sound driver) |
| 0x6849C | HandleMouseEvent | p672CE | the mouse callback that sets 0x976CE and g_mouseX/Y |
| 0x6BB6D | DrawMouseCursor | p6AD8F | the prompt's loop |
| 0x68EEF | ShowSurface | p68664 | each prompt frame |
| 0x31F23 | RunGame | p31CCE | the start |
| 0x32FA2 | StartNewGame | p32FA2 | the new captain |
| 0x32B85 | ReadTextInput | p2FB93 | the name and the ship's name |

HandleKeyPress does not reach WaitForKey (0x3671F): no `p` key in this run.

## Findings

- Emulator limit: a prompt's wait loop that calls no clock function cannot receive a click made after it opens (0x1D9ED).
  The replay delivers the press at the key's millisecond instead. The run's first version (`click 295 8` after the prompt)
  stopped at 43700 ms, as described above.
