# The mutiny (tests/replays/mutiny.txt)

Run: `tools/box python3 tools/replay.py tests/replays/mutiny.txt --original --twice --functions`
Result: `mutiny: 1734 pictures, 59800 ms: end of the replay`. The two runs give the same lines (`--twice`).
Output: `build/replay/mutiny/` (pictures.txt, the shots as PNG, console.txt, functions.txt, and `1670.png`, `1733.png`).

The run shows the mutiny picture: "Unable to bear the inhumane condition aboard ship, your crew surrounds you. The
mutineers take over the ship!" with the DONE button (plank.lbm, `mutiny.png`). ShowMutiny (0x5EF03) then waits on DONE.
The run ends there, and QuitToDos (the end of the game after the picture) is not reached.

## What the scene tests, and what the run sets

`RollMutiny` (0x5FAC8) is called by `UpdateSeaFrame` (0x1A0F7) in two places (`data/symbols/game.csv`, the sea frame):
when `g_turnTicks` (0x97349) reaches 0x9C4 (2500), and again at 5000 after `UpdateTurn`. It returns at once while
`g_player.morale` (0xB8B20) is above 10. Otherwise it rolls a mutiny at 10 times (11 minus morale) percent; with no leg sailing
(`g_inVoyageLeg`, 0x9733B, is 0) a mutiny calls `ShowMutiny` and then `QuitToDos`. At morale 0 the roll is certain (110
percent).

The run does not play to a mutiny. Once the ship is at sea it sets two variables with timed lines:

    +100 set g_player.morale int 0        # morale 0: the roll is certain
    +100 set g_turnTicks int 2499  # the next sea frame is the 2500 roll, before any turn (5000) can change morale

The turn at 5000 would have raised morale again: the rum ration at its default level 2 adds 5 each turn, and a turn
also shows the crew complaints. Setting the count to 2499 avoids that: the roll is the first sea event after the set.

## Shots and pictures

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | the start script (intro, new captain, port, port menu) |
| `leaving` | 52400 | "You do not have a helmsman. Are you sure you want to leave the port?" |
| `sea` | 56500 | the sea view, before the sets (picture 1606) |
| `mutiny` | 59700 | the mutiny picture with DONE, waiting (picture 1733, the last one) |

Picture numbers in `pictures.txt` (all at 56714 ms, since the fades take no clock time, see below):

- 1607 to 1669: the sea palette fades out (FadeOutPalette, 64 steps); the screen is still the sea.
- 1670: the plank picture is drawn (ShowSurface), the palette is dark.
- 1671 to 1732: the palette fades in (FadeInPalette, 63 steps).
- 1733: the final picture: the text and the DONE button (WaitForCombatDoneButton). `1670.png` and `1733.png` are stored.

## Functions the run reached (`build/replay/mutiny/functions.txt`, 137 functions)

Sea and mutiny: `RunVoyage` 0x2FB93, `UpdateSeaFrame` 0x1A0F7, `RollMutiny` 0x5FAC8, `ShowMutiny` 0x5EF03,
`WaitForCombatDoneButton` 0x3B8F7, `FadeOutPalette` 0x68CC3, `FadeInPalette` 0x68C55.
Port and start: `RunPortScreen` 0x2306F, `RunPortMenu` 0x670F6, `StartNewGame` 0x32FA2, `PlayIntro` 0x32D42.

## What changed from the earlier attempt

The earlier version tried to reach the mutiny by a crew wipe at the second turn, which never reached ShowMutiny: the
wipe runs `ReplaceLostShip`, which sets morale back to 50 (p55304). The timed `set` of morale and `g_turnTicks` above
avoids that path entirely.
