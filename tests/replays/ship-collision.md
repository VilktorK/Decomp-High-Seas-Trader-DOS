# Replay: ship-collision

**Status: runs to `end of the replay` (`--twice`, exit 0). The collision is reached: `ResolveShipEncounterUnk` (0x163AF) and
`GetLevelFactorUnk` (0x162BB) are in `functions.txt`.** The collision is not a picture of its own. Its evidence is the
function list and the picture log: the sea freezes at the collision (the sail is down, so the player stops), and the
merchant then strikes its colours. The run ends on the plunder screen, which the collision leads to (see below).

`tests/replays/ship-collision.txt` starts from `hailing.txt` (the intro, the first port, the port menu). It sets the merchant
(slot 0, cell (111, 221)) and the player (cell (110, 220), course 240) in port, leaves the port without a helmsman, sails with
the sail up, and the player's 46th move reads code 100 in the merchant's cell.

## Command and result

    tools/box python3 tools/replay.py tests/replays/ship-collision.txt --original --twice --functions

- Result: `ship-collision: 1883 pictures, 81400 ms: end of the replay`, exit 0.
- Output: `build/replay/ship-collision/` (`pictures.txt`, the shots as PNG, `console.txt`, `functions.txt` with 160 entries).

## The scene (what the lines make, from the code)

| What | Value | Why (code) |
|---|---|---|
| Player cell and course | (110, 220), heading 240, view 73 | the same as `hailing.txt`; set in port, before departure |
| Merchant, slot 0 | cell (111, 221), nation 1, not chasing, `isStationaryUnk` 1 | the ray at 240 enters it at step 92; `isStationaryUnk` keeps it on its cell |
| Code of the cell | 100 (= 100 + slot 0), written at departure | `RunPortScreen`'s leave branch (`cVar3 + 'd'`, `p2306F`, line 538) |
| Sail | up by a click at (177, 157) | the wind gauge (x 155 to 199, y 133 to 181); the leave sets it to 0 |
| Move | 2 steps per move; a move every 10 ticks at sail speed 0 (`CalcPlayerMoveDelay`) | the 46th move is at step 92, the first cell that is (111, 221) |
| Hostile spawns | not blocked | with this random seed none comes (`SpawnShipGroup` is not reached) |
| Uncharted message | blocked by `set g_unchartedWarned char 1` | `CheckUnchartedWaters` shows it in uncharted waters only, once |

The collision: `RunVoyage` (0x2FB93) reads the code 100 at the new cell and calls `ResolveShipEncounterUnk(0, 1)`. From the code
(`p163AF`, not checked in the pictures):

- the collision sound (`PlaySoundEffect(0x21)`);
- the merchant's `useAltSpeedUnk` is set to 1 (it engages);
- hull, cargo and crew damage, each by `RandomBelow` times the factor from `GetLevelFactorUnk` (6 calls: `(0,1)`, `(1,1)`, `(0xB,1)`,
  `(0,0)`, `(1,0)`, `(0xB,0)`), capped at 100;
- the merchant's heading (`headingFine`, `targetHeading`) turns by 120 to 240, either way (`RandomBelow(0x79) + 0x78`);
- the player's course and view turn by 80 to 319, either way (`RandomBelow(0xF0) + 0x50`);
- the sail goes down (`g_isSailingUnk = 0`).

The bounce: the player's step is undone (`fine -= raySteps * 2`), so the player is back at step 90, cell (110, 220). The picture
log stops changing at about 63.7 s, which fits a sail that is down and a player that no longer moves.

## What the run shows

1. The leave (YES) and the sea. The merchant is in slot 0 at departure (the leave writes code 100 at its cell).
2. The sail goes up; the player moves; the collision has happened by 8 s after the click (`before_collision`).
3. The merchant engages and, with no crew (the set lines give it none), strikes its colours: "They're striking their colors,
   captain!" with DONE and the combat panel (SURRENDER, AUTO, BANKS).
4. DONE (160, 28): the plunder screen, "After scouring the ship your first mate announces, we've found 216 gold!", with the cargo
   list (Ivory 15, tonnage used 24 of 300) and STRAND, ACCEPT, CANCEL. The replay ends here: the last picture waits for a click.

## Shots (`build/replay/ship-collision/<name>.png`)

| Shot | Checked? | What it shows |
|---|---|---|
| `leaving` | no | the port's Leave Port screen (the helmsman question follows YES) |
| `sea` | no | the sea from Liverpool, after YES |
| `ship_ahead` | no | the sea before the sail goes up |
| `sail_up` | no | the sea with the sail up (in an earlier run, before the flag was set, it showed the uncharted message) |
| `approach` | no | the sea about 5 s after the sail goes up |
| `before_collision` | yes | the colours message: "They're striking their colors, captain!" (the collision had already happened by 8 s after the click) |
| `collision` | no | the state after the collision, expected: the message with DONE |
| `after_done` | yes | the plunder screen: "we've found 216 gold!" |
| `collided` | yes | the same plunder screen at the end of the run |

The pictures marked "no" are written by the run but I have not looked at them.

## Functions reached (`build/replay/ship-collision/functions.txt`)

Collision: `RunVoyage` 0x2FB93, `ResolveShipEncounterUnk` 0x163AF, `GetLevelFactorUnk` 0x162BB.
Ship: `UpdatePassingShip` 0x50BC2, `MoveShip` 0x4FF39, `TraceSeaLine` 0x38D53, `CalcShipTargetHeading` 0x4FA79,
`TickHostileShip` 0x517B3, `UpdateHostileShips` 0x18365.
Sea and port: `UpdateSeaFrame` 0x1A0F7, `CheckUnchartedWaters` 0x19E46, `RunPortScreen` 0x2306F.

Not reached: `SpawnShipGroup` 0x4EA10 (no spawn at departure), `InitShipNearPlayer` 0x4E4E4, `HandleSeaViewClick` 0x2559B (no hail
click), `RunAutoCombat` 0x55EE9 (the strike ends the combat without it).

## Findings

- **The ship must exist before the first sea tick.** `UpdatePassingShip` removes a slot more than 25 cells from the player.
  When the merchant was set after departure, the first tick removed it (the Liverpool cell is far away), and `MoveShip` never ran.
  Setting the player in port (before Leave Port) fixed it: `RunPortScreen` reads `g_playerX` and `g_playerY` and never writes them,
  and the leave keeps the heading.
- **The uncharted-waters message stops the sail.** In an earlier version it appeared during the sail, so the sail click was
  ignored (its `sail_up` picture showed the message). `g_unchartedWarned` (0x9741E) set to 1 in port avoids it.
- **The collision leads to a plunder.** `ResolveShipEncounterUnk` sets the merchant's `useAltSpeedUnk`, so it engages. A ship with
  no crew strikes its colours at once. The replay accepts this as the game's path; a scene that must stay on the sea would need a
  crewed merchant.
- **The screen freezes at the collision.** The sail is down and the player stops: there is no picture change after 63.7 s until
  the DONE click.
