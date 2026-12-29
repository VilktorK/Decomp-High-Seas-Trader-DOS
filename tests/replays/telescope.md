# Replay: telescope

**Status: complete.** `telescope.txt` shows the telescope for the two ports (Glasgow, far; Liverpool, near, with the
"Enter port?" prompt) and for a ship at sea: the passive ship telescope with the ship's picture, its nation and class
("France     Merchant"), held and released. Every input of the ship part is a `set` line or a click; the ship and the
sea run as the original's own code.

## Command and result

    tools/box python3 tools/replay.py tests/replays/telescope.txt --original --twice --functions

- `--twice --functions`: `telescope: 1739 pictures, 109050 ms: end of the replay`. The two runs give the same lines.
- Output: `build/replay/telescope/` (`pictures.txt`, the shots as PNG, `console.txt`, `functions.txt` with 147 entries).

## The condition chain (from the scene function back to the input)

The scene is the ship branch of `HandleSeaViewClick` (0x2559B, `src/game/parts/p2559B.c`). Its condition is
`g_targetCode` between 100 and 109 (`g_targetCode > 0x63 && < 0x6e`): the ray hit a sea-map marker 100 + slot. The
passive telescope is then the `else` branch: not the hail (`g_targetDistance < 0xC0` and not an enemy and not in combat),
not the board prompt (`g_inCombat != 0`, `g_targetDistance < 0x80`, `progressUnk == -1`). The branch shows the picture
(`btele1.lbm` when `shipType < 4`, else `btele2.lbm`) and the text, and it holds the screen while `g_buttonHeld` is 1.

Backwards, from the scene:

1. **Click (the sea screen, the caller).** `RunVoyage` (0x2FB93, `p2FB93.c` around line 787): `g_mouseLeftHeld != 0`,
   `g_buttonHeld == 0`, the pointer in the sea band `0 < x < 319` and `54 < y < 81` (the replay presses at (160, 65)),
   then `HandleSeaViewClick(g_mouseXInt + 7)`. `g_inCombat` is 0 (the sea screen, not a combat).
2. **View column to ray.** `viewX = x + 7 + g_viewHeading`, wrapped at 0x780. The replay sets `g_viewHeading` to 57, so
   the click at x 160 reads ray 224.
3. **The ray (`CastSeaRay` 0x15C9B).** It walks up to 0x480 (1152) steps from the player's fine position. The first cell
   with a value 1 to 199 or 255, other than 21 to 24, gives `g_targetCode` (the cell value) and `g_targetDistance` (the step).
   The player is at cell (110, 220). The cells of ray 224 are open sea (0 or 200 to 254) up to step 867, which enters cell
   (120, 229). That cell holds marker 100, so the hit is step 867, 14 cells out (867 is at least 192, so the telescope is
   passive). A map check found the sea clear for 18 cells on this ray; the picture of `ship_held`
   confirms the hit (the ship is drawn in the ring).
4. **The marker.** `MoveShip` (0x4FF39) writes `shipIndex + 100` into the cell the ship has just entered
   (`g_seaMapRows[worldRow >> 6][worldCol >> 6]`). The other writers (the spawn, `InitShipNearPlayer` 0x4E4E4, and the
   combat start, `EnterCombatMode` 0x50FB3) were not reached in this run, so `MoveShip` is the only one here.
5. **MoveShip is called by `UpdatePassingShip` (0x50BC2)** in its last `else` (the call at 0x50F26). That branch runs when
   the ship is not removed and its target is not (-1, -1). The removal test is `dist > 25` (0x50C4D, cells from the
   player). The sighting question (only on a voyage leg, `g_inVoyageLeg` 1), the hail (only with a combat slot) and the
   random target (`targetMapX == -1 && targetMapY == -1`) are not taken: the slot has no combat slot (`combatSlotUnk` 0xFF,
   at 0x50DEC) and the target is (133, 240).
6. **UpdatePassingShip is called by `TickHostileShip` (0x517B3)** when `useAltSpeedUnk` (0xAFD53) is 0 (the `else` at
   the top of the function).
7. **TickHostileShip is called by `UpdateHostileShips` (0x18365)** for every slot whose `shipType` (0xAFD1C) is not -1. Slot 0 is the
   record at 0xAFD1C (469 bytes).
8. **UpdateHostileShips is called by `UpdateSeaFrame` (0x1A0F7)**, unconditionally near its end (`p19E46.c` line 315,
   no early return before it). `RunVoyage` calls `UpdateSeaFrame` on every frame while `g_inCombat` is 0.
9. **The record and the player are set by the replay**, all at one time (see the ship part of `telescope.txt`): the
   player cell (110, 220) (`g_playerX` 0x1B80, `g_playerY` 0x3700, with the fine values), `g_viewHeading` 57, and slot 0:
   `shipType` 2, `heading` 2, `headingFine` and `targetHeading` 224, `worldRow` 7701 and `worldCol` 14678 (with the fine
   values), `mapX` 120 and `mapY` 229, `useAltSpeedUnk` 0, `hullMaxUnk` 24, `targetMapX` 133 and `targetMapY` 240,
   `isStationaryUnk` 0, `nation` 3, `baseSailSpeedUnk` 1 (the move countdown: `MoveShip` decrements it, 0x4FF60, and moves
   when it is below 1), `savedSeaCellUnk` 0, `combatSlotUnk` -1, `sightingPendingUnk` 0, `isPirate` 0, `gold` 0, and
   `g_activeShipCount` 1. The record offsets are those of `types.h` (`struct Ship`, 469 bytes) and `data/symbols/fields.csv`.
   `shipType` is written last.
10. **The uncharted-waters message** (`CheckUnchartedWaters` 0x19E46, shown at the new cell): `WaitForDoneButton` waits
    for its DONE box (x 137 to 182, y 41 to 54). The replay clicks (160, 47), which is outside the sea band (y 55 to 80).

The held telescope is the passive branch's last loop, `do { DrawMouseCursor; UpdateSoundStream; kbhit; ... } while
(g_mouseLeftHeld == 0 || g_buttonHeld != 0)`. It ends with the release of the button, and the picture stays after it.

## Shots that show the scene (`build/replay/telescope/<name>.png`)

The port part (`name` to `after_no`) is unchanged from the earlier run and still shows what it showed. The ship part:

| Shot | ms | What it shows |
|---|---|---|
| `ship_set` | 81050 | the sea, the message "do you know where you're going" (uncharted waters), DONE |
| `ship_done` | 94050 | after DONE: the sea view, no telescope (a small sprite at the pointer is the sight cursor, not a ship) |
| `ship_try1` | 95950 | the press at (160, 65), no press at (24, 60) before it: the telescope, a merchant, "France     Merchant" |
| `ship_try1_released` | 97550 | after the release: the telescope stays on the screen |
| `ship_cleared` | 99000 | after a press at (24, 60): a sea click with no hit, the sea is drawn again |
| `ship_held` | 100900 | the press at (160, 65) again: the telescope, the same merchant and nation |
| `ship_released` | 102500 | after the release: the telescope stays |
| `ship_cleared2` | 103950 | after the press at (24, 60): the sea again |
| `ship_held2` | 107350 | held 3 s: the telescope, still the merchant on the same ray |
| `ship_released2` | 108950 | after the release: the telescope stays |

The press at (24, 60) is a sea click on ray 88 (no ship): it draws the sea again and does not need to come first. The
first held click after DONE (`ship_try1`) already works.

## Game functions reached (`--functions`, 147 entries in `build/replay/telescope/functions.txt`)

Ship and sea: `RunVoyage` 0x2FB93, `UpdateSeaFrame` 0x1A0F7, `UpdateHostileShips` 0x18365, `TickHostileShip` 0x517B3,
`UpdatePassingShip` 0x50BC2, `MoveShip` 0x4FF39 (new in this run), `CalcShipMoveDelay` 0x15292, `AssignShipCrew` 0x4DF11,
`SettleShipGold` 0x18D64, `CheckUnchartedWaters` 0x19E46, `WaitForDoneButton` 0x3B7A7, `DrawVisibleObjects` 0x1555D,
`DrawSeaMinimap` 0x38667.

Telescope: `HandleSeaViewClick` 0x2559B, `CastSeaRay` 0x15C9B, `GetNationRelation` 0x3574C (the port branch), `DrawPanel`
0x37372, `DrawSmallPanel` 0x378C5, `LoadLbm` 0x6B1F1, `CopySurfaceRectTransparent` 0x692ED, `DrawText` 0x6A6BE,
`DrawMouseCursor` 0x6BB6D, `ShapeCursor` 0x6BA4C, `UpdateSoundStream` 0x10BED.

Not reached in this run, and not needed for this scene: `TraceSeaLine` 0x38D53 (the random target of `UpdatePassingShip`,
never taken: the target is set), `CalcShipTargetHeading` 0x4FA79, `HailShip` 0x25346 and `RunShipHail` 0x643E0 (the hail
needs a ship within 192 steps; `hailing.txt` covers it), `RunBoarding` and the board prompt (combat only), and the combat
damage display (`DrawShipDamageChar`, combat only).

## What failed first, and what the trials showed

The first version of the ship part (the earlier run, 1784 pictures, 109408 ms) set the record in steps of 10 ms: the
player's cell, then the view, then `shipType` 2, then the position. `MoveShip` was never reached, and the held click showed
only the sea. Four trials sort out the cause:

| Trial | Ship part | `MoveShip` (0x4FF39) reached |
|---|---|---|
| first version (earlier run) | 10 ms steps, `shipType` set before the position | no |
| `telescope-try-a` (deleted) | first version, and `shipType` and the ship count set again every 200 ms after DONE | yes |
| `telescope-try-b` (deleted) | 10 ms steps, `shipType` set last | yes |
| final `telescope.txt` | all sets at one time, `shipType` last | yes, and the held telescope shows the ship |

The mechanism: the game ticks between two sets 10 ms apart. A tick that saw `shipType` 2 with the old position
computed `dist` from that position. A slot that is more than 25 cells from the player is removed by `UpdatePassingShip`
before it reaches `MoveShip` (the `dist > 25` branch at 0x50C4D to 0x50C76 clears `shipType` and `useAltSpeedUnk` and
decrements `g_activeShipCount`). After that the later sets cannot restore it, because `UpdateHostileShips` skips a slot
with `shipType` -1. That is the only way in `UpdatePassingShip` to lose the slot before `MoveShip`, so the removal explains
the missing call. The removal itself is not visible in the outputs; `try-a` shows that the slot is alive as soon as the
type is set again, and `try-b` shows that the order alone decides the result.

The held click also works without the press at (24, 60). That press only redraws the sea, so it is kept as a harmless
step between the two holds.
