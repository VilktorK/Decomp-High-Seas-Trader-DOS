# Replay: winning

`tests/replays/winning.txt` reaches the winning ending, the retirement (ShowEndingAndQuit), which quits to DOS. It
starts a new game as captain `Boost`, English, ship `Hind`, enters the home port Liverpool, and then runs five cycles.
Each cycle is one visit to the home port that grants the next title:

1. Port menu (click `160 100`), then `Go to Cabin` (checkbox `108 83`).
2. In the cabin of the port, press `r`: the cheat Boost.
3. Click the left door of the cabin (`20 80`). The port screen runs again, and its first step is TryGrantNextTitle.
4. The grant shows its title with a DONE button (`160 28`), and the port returns.

The titles are Journeyman (rank 1), Tradesman (2), Merchant (3) and Master merchant (4). The fifth grant, from
Master merchant to Viscount (rank 5), is the retirement ending: the text with the estate, `win.xmi`, and THE END
(`160 68`), which calls QuitToDos and exits with 0.

The run ends at 199350 ms with `the program exits with 0` (5061 pictures). `tools/oracle/run.py` takes that as a
success. The last line of the file, `shot after_end` and `end`, is not reached because the game has exited.

## How the ending is reached

- **TryGrantNextTitle** (0x5822F, p57DE7) runs at the start of every RunPortScreen call (0x2306F) when the port is the
  home port (`g_player.homePort`). Rank 5 calls ShowEndingAndQuit (0x57DE7). Rank 0 to 4 call ShowNewTitle (0x580DF).
- **Conditions for rank 4 to 5**: the four ratings (honor, loyalty, nobility, daring) rounded, summed and divided by 4
  give at least 65; honor, loyalty and nobility are each at least 55; the art count (byte 0xB8D1A) is at least 6; the
  estate level (byte 0xB8D1B) is at least 3. Ratings are capped at 100.
- **Boost**: HandleKeyPress (0x3672E, p35C67) on `r` sets the four ratings to 100.0, the estate level to 3 and the art
  count to 6 when the captain's name is `Boost`. That meets every threshold at every rank.
- **Rank up clears the ratings**: ShowNewTitle zeroes honor, loyalty, nobility and daring. So each cycle presses `r`
  again before the next visit.
- **Why a cycle is needed at all**: the rank (`g_player.rank`, byte 0xB8D1C) is one step per visit, so five visits are needed.
  The `set` lines cannot give a starting rank: ResetVoyageState (0x34A25) sets the rank and the ratings to zero at the
  start of a game, after the replay's `set` lines were applied. A saved game cannot be used either: the game writes its
  saves into memory only.
- **Why the cabin in port**: RunPortMenu's `Go to Cabin` result sets the flag that keeps the voyage loop in the port
  (RunVoyage, p2FB93, calls RunCabinScreen(1) and then RunPortScreen again), so the port is entered again without
  sailing.

## Shots that show the scene

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved` | 26000 to 42200 | the new captain Boost, the English ship Hind, the port of Liverpool |
| `menu1` | 48300 | the port menu: Leave Port, Go to Cabin, Return to Port |
| `cabin1` | 54400 | the captain's cabin, opened from the port |
| `boosted1` | 56000 | the cabin after `r` (the Boost cheat; no visible change) |
| `title1` | 68100 | "You have been granted a new title!": Journeyman |
| `port1` | 74200 | the port again, after DONE |
| `title2` | 100100 | Tradesman |
| `title3` | 132100 | Merchant |
| `title4` | 164100 | Master merchant |
| `ending` | 199100 | "Your success on the high seas brought honor once more ... as Viscount ... Your estate's final value is 825000 gold. Congratulations!" with THE END |

The other cycles' shots (`menu2` to `menu5`, `cabin2` to `cabin5`, `boosted2` to `boosted5`, `port2` to `port4`) show
the same screens.

## Game functions reached (`--functions`)

The run reached 119 functions. The ones that the ending uses:

| Address | Name | Part |
|---|---|---|
| 0x2306F | RunPortScreen | the port visit: runs TryGrantNextTitle at its start |
| 0x5822F | TryGrantNextTitle | the title check and the ending decision |
| 0x580DF | ShowNewTitle | the title picture and the DONE button, then clears the ratings |
| 0x3B7A7 | WaitForDoneButton | the DONE button (`160 28`) |
| 0x57DE7 | ShowEndingAndQuit | the retirement text and the THE END button |
| 0x57DB3 | CalcEstate | the estate value shown (825000 here) |
| 0x366BF | QuitToDos | the exit with 0 |
| 0x3672E | HandleKeyPress | the Boost cheat on `r` |
| 0x22820 | RunCabinScreen | the cabin, run in port (`RunCabinScreen(1)`) |
| 0x2FB93 | RunVoyage | the voyage loop that runs the port and the cabin |
| 0x35046 | ApplyCaptainNameCheat | runs after the new game (no effect for `Boost`) |
| 0x32B85 | ReadTextInput | the captain's name |
| 0x32FA2 | StartNewGame | the new game |
| 0x34A25 | ResetVoyageState | zeroes the rank and the ratings at the start of the game |

## Checks

- `--twice`: two runs give the same lines (5061 pictures, 199350 ms, `the program exits with 0`).

## Not done

- The replay does not play the voyage. Earlier attempts to sail back to the port by a course (the chart's COURSE and
  the port list) did not add a waypoint, so the cabin-in-port route is used instead.
- The ending is not checked in a saved game. The replay starts from a new game each time.

## Run it

    tools/box python3 tools/replay.py tests/replays/winning.txt --original --functions --twice

The output is in `build/replay/winning/`. Each shot is `build/replay/winning/<name>.png`.
