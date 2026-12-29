# The storm (tests/replays/storm.txt)

Run: `tools/box python3 tools/replay.py tests/replays/storm.txt --original --twice --functions`
Result: `storm: 1939 pictures, 59800 ms: end of the replay`. The two runs give the same lines (`--twice`).
Output: `build/replay/storm/` (pictures.txt, the shots as PNG, console.txt, functions.txt).

## What the run does

1. The intro, a new game as an English captain, and the first port (the lines of `start.txt`).
2. Leave Port, then YES to the "You do not have a helmsman" question. The sail stays down, so the ship holds its place.
3. `set 0x971F4 char 1` sets `g_closeEncounterUnk`. On the first sea frame, `UpdateSeaFrame` places a storm centre
   within 3 cells of the ship, and `UpdateStorm` starts the storm at once (about 54.7 s of the run).
4. The captain reports the storm; the sea turns to the storm palette; "Captain, we've lost control of the ship!"
   waits for DONE. DONE ends the storm (the calm palette returns about 57.5 s). The lost-control branch of
   `UpdateStorm` then blows the ship off course by the code; the pictures do not show the new position.
   Its damage and morale effects are not checked in the pictures either.

## Shots that show the scene

| Shot | Time | What it shows |
|---|---|---|
| `sighting.png` | 54.7 s | "Captain, there's a storm sighted to the southwest", the storm begins |
| `prompt.png` | 55.7 s | the storm sea, "Captain, we've lost control of the ship! We'll be blown off course!", DONE |
| `blown.png` | 59.7 s | the calm sea again, after DONE (the ship's new position is not visible here) |

The shots before the storm are `name`, `port`, `moved`, `menu` and `leaving`.

Picture numbers in `pictures.txt`: the storm palette (STORM.PAL) from picture 1589 (54698 ms) to 1638 (56850 ms);
the calm palette from picture 1765 (57492 ms).

## Functions the run reached (--functions, 139 game functions in build/replay/storm/functions.txt)

Storm and sea: `UpdateStorm` 0x185F4, `UpdateSeaFrame` 0x1A0F7, `RunVoyage` 0x2FB93, `SetActiveEvent` 0x3840D,
`DrawEventMessage` 0x37BB3, `UpdateHostileShips` 0x18365, `CheckUnchartedWaters` 0x19E46, `RollMutiny` 0x5FAC8,
`CalcPlayerMoveDelay` 0x153F2, `DrawWindIndicator` 0x19C73, `DrawPlayerShipStatus` 0x3950C,
`DrawSeaMinimap` 0x38667, `DrawVisibleObjects` 0x1555D, `WaitForDoneButton` 0x3B7A7.

Port: `RunPortScreen` 0x2306F, `RunPortMenu` 0x670F6, `DrawPortMenu` 0x67015, `ConfirmPortPrompt` 0x2207E,
`StartNewGame` 0x32FA2, `RunTitleMenu` 0x3370E, `LoadPortScene` 0x222F7.

Game and screen: `RunGame` 0x31F23, `PlayIntro` 0x32D42, `HandleKeyPress` 0x3672E, `UpdateTurn` 0x672CE,
`UpdateSoundStream` 0x10BED, `PlaySoundEffect` 0x11257, `PlayDigiClip` 0x66DDC, `LoadSeaMap` 0x32644.

The full list is in `build/replay/storm/functions.txt`.
