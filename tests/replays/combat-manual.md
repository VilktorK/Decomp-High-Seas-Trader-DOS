# Replay: combat-manual

**Status: complete for the surrender path; the sinking is not reached.** `tests/replays/combat-manual.txt` fires the
cannon by hand, the shots hit an enemy ship (`ApplyShotDamage`, 0x26534, is reached), and the enemy strikes its colours
("They're striking their colors, captain!"). After that the plunder screen (`RunPlunderScreen`, 0x58C37) runs.

## Command and result

    tools/box python3 tools/replay.py tests/replays/combat-manual.txt --original --twice --functions

Result: `combat-manual: 1808 pictures, 85000 ms: end of the replay`. `--twice` printed that one line and no difference.
Output: `build/replay/combat-manual/` (pictures.txt, the shots as PNG,
console.txt, functions.txt with 160 lines).

## How the scene is reached

The lines up to Leave Port are those of `storm.txt` without its set line: the intro, a new English captain, the first
port, then Leave Port and YES to "You do not have a helmsman" (the sail stays down, so the ship keeps its place). The
`sea_start` shot is at 62.5 s.

Then the scene's state is set with timed `set` lines, all at the same time and in order. A ship that is merely
"chasing" would not be on a beam, and it would sail away. These are the reads of the code behind the choices:

1. **The hit test** is `SimulateShipEncounters(-1)` (0x17D07), called from `FireCannonBattery` (0x2E553) with the ray
   angle in EBX: `g_leftAngleUnk` (0xB0524, heading + 480) for batteries 0 to 3 (key `d`, group 12), and
   `g_rightAngleUnk` (0xB0528, heading - 480) for batteries 4 to 7 (key `a`, group 13). The ray starts at the player's
   cell (`g_playerX`, `g_playerY`) and takes `g_volleyRange` cells of 64 steps. A step is one unit of 1/64 cell:
   `original/TRIG.DAT` is `g_raySteps`, and angle 480 is (0, 255) and angle 1440 is (0, -255). So with heading 0 the left
   ray goes to +y and the right ray to -y. A ship is hit when its x and y are within the encounter radius (2 to 8
   units, growing along the ray) of a ray step. Then `ApplyShotDamage` runs on it.
2. **The surrender test** is in `UpdateHostileShips` (0x18365): a ship with `useAltSpeedUnk` (0xAFD53 + 469 * slot)
   set to 1 strikes its colours when `apprentices + 2 * (sailors + soldiers)` is below half of its class's
   `crewRequiredUnk` (class 0 is 24, so below 12). The crew counts are at +301, +305 and +309 of the record, and
   `ApplyShotDamage` takes crew from them.
3. **Why the ships must not move.** A chasing ship is moved by `UpdateEngagedShip` (0x504A2) each tick. It steers about
   45 degrees away from the player, out of the hit box within about a second. `UpdateEngagedShip` returns before it
   moves the ship when the sum of the three condition values (+171, +175, +179 of the record) is above 296, so those
   are set to 100 each.

The set lines (all `+0`, after `shot sea_start`):

| Address | What it is | Value |
|---|---|---|
| 0x97341 | `g_playerHeading` | 0 |
| 0x97366, 0x9736E | `g_playerX` and its fine value (x 256) | 19200 (cell 300) and 4915200 |
| 0x9736A, 0x97372 | `g_playerY` and its fine value | 9600 (cell 150) and 2457600 |
| 0xB89D5, 0xB89D9 | `g_player.lastCellX` and `Y` (so no cell event runs) | 300, 150 |
| 0xB8BA4 | `g_player.roundAmmo` | 400 (no "Out of Round shot" message) |
| 0xAFD1C record (slot 0) | shipType 0, x 19200, y 9792 (3 cells on the left ray), mapX 300, mapY 153, chase 1, apprentices 0, soldiers 8, sailors 8, conditions 100 each | |
| 0xAFEF1 record (slot 1) | the same, but y 9408 (3 cells on the right ray), mapX 300, mapY 147 | |

The player's cell is not checked against the sea map: the hit test does not look at terrain, and the replay does not
move the ship. `g_player.roundAmmo` is raised so that the volleys are not limited by the stock (in the earlier run the stock ran
out after about four pairs of volleys).

Then comes a shot, a click at (160, 38) for DONE of the gunports warning ("The approaching ship has just opened it's
gunports!"; the combat starts with it, and the picture shows its DONE button there), and the volleys: `key d` and
`key a` in turn, 1.5 s apart, with shots between them.

## Shots that show the scene

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `sea_start` | 62 500 | 1624 | the sea after Leave Port, no combat |
| `placed` | 63 000 | 1626 | the set lines have run: the gunports warning, waiting for DONE; the combat has started |
| `volley_1` | 64 900 | 1636 | after DONE and the first pair of volleys (`d` at 63.7 s, `a` at 63.9 s): the combat panel with SURRENDER, AUTO and CANNON |
| `volley_2` | 68 900 | 1650 | after the second pair (`d` at 66.4 s, `a` at 67.9 s) |
| `volley_3` | 72 900 | 1669 | after three pairs (the last `key a` at 71.9 s): still no message |
| (the message) | 74 412 | 1677 | "They're striking their colors, captain!" with its DONE box (x 136 to 184, y 20 to 36), right after the fourth `key d` (74.4 s, the seventh volley). The first ship has fallen below its strike threshold |
| `volley_4`, `volley_5` | 76 900, 80 900 | 1677 | the same message still waiting; keys pressed behind it do nothing |
| `struck`, `plunder` | 82 900, 84 900 | 1807 | the plunder screen: "After scouring the ship your first mate announces, we've found 34 gold!" with DONE. The message's DONE is clicked at (160, 28) at 81.4 s |

The strike message's DONE is `WaitForDoneButton(0x88, 0x14)` in `UpdateHostileShips`: box x 136 to 184, y 20 to 36, so
(160, 28). The gunports warning's DONE was clicked at (160, 38), where its picture shows the button.

## Functions the run reached (`build/replay/combat-manual/functions.txt`)

Hit and surrender: `ApplyShotDamage` 0x26534, `RunPlunderScreen` 0x58C37, `SimulateShipEncounters` 0x17D07,
`FireCannonBattery` 0x2E553, `FireCannonGroup` 0x2F483, `UpdateHostileShips` 0x18365, `TickHostileShip` 0x517B3,
`UpdateShipEngagement` 0x5152C, `UpdateEngagedShip` 0x504A2, `FireShipBroadside` 0x4F91C, `EnterCombatMode` 0x50FB3,
`WaitForDoneButton` 0x3B7A7, `DrawSeaMinimap` 0x38667.

Not reached: `ApplyPlayerShotDamage` 0x26FD9 (no hit on the player), `FireShipBattery` 0x2EF4E (the enemy has no guns in
this run), `ShowAmmoMessage` 0x2E410 (ammo was raised), `RollBroadsideHit` 0x2E212 (no caller in the units),
`RunBoarding` 0x52BF9, `RunAutoCombat` 0x55EE9, `FireCannonBatteryAtShip` 0x53AA1, `FireShipBatteryAtPlayer` 0x53CFE.

## What is missing

1. **Sinking.** The scene allows "its sinking or surrender". Only the surrender is reached. A sinking would need the
   hull damage to remove the ship; no code path for it was followed.
2. **The number of hits.** Each volley that hits calls `ApplyShotDamage`, which takes crew at random. The run does not
   count the hits: the strike message came after seven volleys (four `key d`, three `key a`).
3. **The enemy is not drawn.** The set ships have no sea-cell marker (100 + slot), and `DrawSeaMinimap` draws only the
   marked cells, so the minimap shows only the player's dot. The sea view in these pictures does not show the ships.

## Notes

- The set lines put the ships on the player's beams by address, so the replay is not a real encounter; the player's
  position is also set, not reached by sailing.
- The first `key d` is at 63.7 s, 1.2 s after the set lines, which is within the time the ships need to leave the beam.
