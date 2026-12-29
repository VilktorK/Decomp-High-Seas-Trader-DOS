# Replay: hailing

**Status: complete.** `hailing.txt` places a merchant of the player's own nation one cell ahead on the course, clicks it
in the sea view, and goes through the hail prompt ("Hail ship?"), the captain dialog ("The captain welcomes you aboard with
a bottle of rum in his outstretched hand.", REQUEST SUPP., UPDATE CHARTS, SAIL AWAY), a supply request (REQUEST SUPP.:
planks, 2 tons, price 96, "Deal.") and SAIL AWAY back to the sea. The passing-ship hail (`RunShipHail`, 0x643E0) is not part
of this scene and is not reached.

The earlier version of this file was partial: the ship was removed before `MoveShip` ran, so no marker was written and the
ray found nothing. The cause was the write order of its set lines (see "Why the ship now exists").

## Command and result

    tools/box python3 tools/replay.py tests/replays/hailing.txt --original --twice --functions

- `--twice --functions`: `hailing: 1818 pictures, 80106 ms: end of the replay`, exit 0. The two runs give the same lines.
- Output: `build/replay/hailing/` (`pictures.txt`, the shots as PNG, `console.txt`, `functions.txt` with 160 entries).

## The scene (what the set lines make, from the code)

The lines up to "Leave Port" and YES to the helmsman question are the same as before (the start of `storm.txt`; the sail
stays down, as in the earlier replays, so the player does not move). Then all the set lines are at one time (`+1000` for the first, `+0` for the rest), and the ship's
`shipType` is written last.

| What | Value | Why (code) |
|---|---|---|
| Player cell | (110, 220) | the open sea of MAP.DAT (code 203 all around); `g_playerX` 0x1B80, `g_playerY` 0x3700 and the fine values |
| Course `g_playerHeading` | 240 | "straight ahead" is the course: the view centre (x 160) reads `160 + 7 + g_viewHeading` |
| View `g_viewHeading` | 73 | so a click at x 160 is the ray at 240 (`HandleSeaViewClick` adds 7 to the column) |
| Ship slot 0 | merchant (shipType 2), cell (111, 221) | 1 cell from the player; fine position on the ray at step 110 |
| Ship nation | 1 (England) | `GetNationRelation` returns 0 for the same nation; the hail test needs `!= 1` |
| Not hostile, no combat | `isPirate` 0, `useAltSpeedUnk` 0, `combatSlotUnk` -1, `progressUnk` -1 | no combat; no request from the ship |
| Ship course | heading 3, headingFine 240, target (114, 224) | 3 cells on, away from the player |
| Stock | planks 30 tons (`supplyUnk[1]`, offset 427) | the other goods are 0 |

The ray (`CastSeaRay` 0x15C9B) from (110, 220) at angle 240 (`g_raySteps[240]` = (180, 181) per step, 1/64 cell per step)
enters (110, 221) at step 91, then the ship's cell (111, 221) at **step 92**. The marker 100 is there after the first
`MoveShip`, so `g_targetDistance` is 92, below 0xC0 (192). The cells on the ray before it are sea (203), so nothing else is hit.

### Why the ship now exists

- `MoveShip` (0x4FF39) writes the marker only when `UpdatePassingShip` (0x50BC2) calls it. That function first removes a
  slot whose cell is more than 25 cells from the player (0x50C4D). The old `hailing.txt` wrote `shipType` 10 ms before the
  position, so a tick saw the slot with its old (zero) position and removed it. `telescope.md` found the same thing.
- This file sets every field at one time and writes `shipType` last, so no tick sees a live slot with a bad position.
- With the ship 1 cell away (`dist` 1, below 3), `UpdatePassingShip` sets its target 3 cells beyond the player
  (`TraceSeaLine` 0x38D53, `CalcShipTargetHeading` 0x4FA79, both reached), and then `MoveShip` runs each tick it is due.
- The ship's `savedSeaCellUnk` is 203 (the map value under the cell), so the map is not changed when the ship moves on.
- Slots 1 and 2 are set empty (`shipType` -1). A zeroed record would count as a live ship (`shipType` 0). I did not test
  without this line, so I do not know what the game would do with the zeroed records.

### The timing (it matters)

The ship sails on along its course, 2 steps per move, a move every 9 or 10 ticks (`CalcShipMoveDelay` 0x15292), about
0.18 s a move at the sea's 17.6 ms tick. Its cell is hit by the ray at a step below 192 until its fine position reaches
step 272 (cell (112, 223), entered at step 272): that is about 80 moves, roughly 13 to 14 s of sea time after the first
move (the uncharted message stops the sea while it is up). The click is at 62.8 s, 4.3 s after the set at 58.5 s, at most
24 moves in (fewer, since the message stopped the sea for a while), so the hail holds with a margin of about 10 s. The window is computed from the ray and the step count; a late
click was not run to confirm where it stops.

## Shots that show the scene (`build/replay/hailing/<name>.png`)

| Shot | ms | What it shows |
|---|---|---|
| `sea` | 57 500 | the sea after Leave Port, no ship, the ring is the sight cursor |
| `ship_set` | 60 000 | the uncharted-waters message ("Captain, do you know where you're going? ... uncharted waters.") with DONE |
| `ship_ahead` | 62 500 | the sea after DONE. The merchant is not drawn in this sea view (see findings) |
| `hail_prompt` | 64 300 | "Hail ship?" with YES and NO, over a telescope card: "England     Merchant" and the ship's picture |
| `captain` | 67 100 | the captain dialog: "The captain welcomes you aboard with a bottle of rum in his outstretched hand.", REQUEST SUPP., UPDATE CHARTS, SAIL AWAY |
| `supplies` | 69 900 | the REQUEST SUPP. screen before any choice: "Requesting:", Tons 0, REQUEST and CANCEL |
| `tons` | 71 100 | the planks chosen and 2 tons: "Requesting: Planks", "Tons: 2", "Price: 96" |
| `deal` | 73 900 | "Deal." with DONE (the stock of 30 covers the 2 tons) |
| `after_request` | 76 700 | the captain dialog again, after DONE |
| `back_at_sea` | 80 000 | the sea after SAIL AWAY (the small shape at the top right is the sight cursor at (210, 56)) |

The clicks, in order: the sea at (160, 65) (the hail), YES at (104, 16), REQUEST SUPP. at (95, 56), the planks icon at
(95, 40), the `>` button at (227, 74) twice, REQUEST at (136, 113), DONE at (160, 28), SAIL AWAY at (210, 56). The
uncharted message's DONE is clicked at (160, 47), which is outside the sea band (55 to 80). In `ship_ahead` the sea
is unchanged apart from the cursor.

## Functions reached (`build/replay/hailing/functions.txt`)

Sea and ship: `RunVoyage` 0x2FB93, `UpdateSeaFrame` 0x1A0F7, `UpdateHostileShips` 0x18365, `TickHostileShip` 0x517B3,
`UpdatePassingShip` 0x50BC2, `MoveShip` 0x4FF39, `TraceSeaLine` 0x38D53, `CalcShipTargetHeading` 0x4FA79,
`CalcShipMoveDelay` 0x15292, `CheckUnchartedWaters` 0x19E46, `WaitForDoneButton` 0x3B7A7, `DrawVisibleObjects` 0x1555D.

Hail: `HandleSeaViewClick` 0x2559B, `CastSeaRay` 0x15C9B, `GetNationRelation` 0x3574C, `HailShip` 0x25346,
`RunCaptainDialog` 0x24D80, `DrawCaptainDialog` 0x249C1, `RunRequestSuppliesScreen` 0x66324, `DrawRequestPanel` 0x65EC8.

Not reached: `RunShipHail` 0x643E0 (the passing-ship hail needs a combat slot), `SpawnHostileShip` 0x4EC20,
`InitShipNearPlayer` 0x4E4E4, `EnterCombatMode` 0x50FB3 (the ship never chases).

## Findings

- **The merchant is not drawn in the sea view.** `ship_ahead` and `back_at_sea` show only the sight cursor, although the
  ship is one cell straight ahead and the telescope card shows it when clicked. `telescope.md` also saw no ship drawn at 14
  cells. I did not trace why the view's object list skips it, so I cannot say whether DOS draws it at this range.
- **The uncharted-waters message** appears at the first chart check after the set (`CheckUnchartedWaters` 0x19E46, every
  25 to 74 turns). It waits for DONE and the ship does not move while it is up. It shows once per game (`g_unchartedWarned`).
- **The supply request** reads its goods from the ship's stock (planks: `supplyUnk[1]`, offset 427). The screens show
  "Requesting: Planks", "Tons: 2", "Price: 96" and "Deal."; the gold and the player's planks count are not read from memory,
  so the gold charge is by the code (`g_player.gold -= price`), not by a picture.
- **The hail follows from the ray.** The card at `hail_prompt` is the ship's ("England     Merchant", its picture), which comes
  from the marker the click's ray hit. The prompt then comes from the hail test (`g_targetDistance` < 192, relation not war,
  not in combat).
- No emulator fault or stop appeared: the run ended with `end of the replay`, and the two runs gave the same lines. The
  screens were read from the pictures; they were not compared with DOS, since no DOS run is available here.
