# Replay: passing-hail

**Status: complete**, with one set line beyond the starting information (see "The scene") and one finding from a trial
(see "Findings"). `passing-hail.txt` makes a merchant of the player's own nation one cell from the player on the course.
No click starts the hail: the sea tick calls `RunShipHail` (0x643E0) on its own, the ship is within 3 cells, its request
is planks (`combatSlotUnk` 0), and the ship is not in combat and not sailing. The hail shows "Captain, the Merchant is
hailing us!", then the planks request with SELL SUPPLIES and IGNORE REQUEST. The run sells the planks (SELL SUPPLIES, then
DONE), the sale is paid, and the sea resumes. `SingularizeWord` (0x64320) is called for the tons text ("ton" for 1).

## Command and result

    tools/box python3 tools/replay.py tests/replays/passing-hail.txt --original --twice --functions

- `--twice --functions`: `passing-hail: 1649 pictures, 72710 ms: end of the replay`, exit 0. The two runs give the same lines.
- Output: `build/replay/passing-hail/` (`pictures.txt`, the shots as PNG, `console.txt`, `functions.txt` with 149 entries).

## The scene (what the set lines make, from the code)

The lines up to "Leave Port" and YES are those of `hailing.txt` and `start.txt`: a new English captain, the first port, and the
sea without a helmsman, so the sail stays down. The set lines are at one time (`+1000` for the first, `+0` for the rest),
and `shipType` is written last. The merchant is the one of `hailing.txt`: slot 0, cell (111, 221), course 240, nation 1
(England, the player's own), 1 cell from the player at (110, 220).

| What | Value | Why (code) |
|---|---|---|
| Request byte `combatSlotUnk` 0xAFEC1 | 0 (planks) | `UpdatePassingShip` (0x50BC2) tests the byte: -1 never hails, and `RunShipHail` switches on it (case 0 is planks) |
| Player's planks `g_player.planks` 0xB8B3C | 30 | the sale pays 10 planks per ton; 30 covers up to 3 tons |
| Sector damage `sectorHitUnk[0]` 0xAFD67 | 5 (**one line beyond the starting information**) | the request is `tons = factor × (sum of sectorHitUnk + sectorWearUnk) / 10`; with the arrays at zero (as in `hailing.txt`) it is 0 tons, see Findings. 5 gives 1 ton |
| Ship's stock `supplyUnk[1]` 0xAFEC7 | 30 | as `hailing.txt` (the ship's stock, not the player's planks) |
| Not sailing, no combat | `g_inVoyageLeg` 0x9733B = 0, `g_inCombat` 0x97362 = 0 | the sail stays down; the hail is called only then (`UpdatePassingShip` tests both) |
| Distance | `d` = 1 | `round(sqrt(1 + 1))`: the ship's cell (111, 221) against the player's (110, 220); the test is `d < 4` |

Everything else in the ship record is as in `hailing.txt`. The ship moves on its course, but the hail is held while it waits
for DONE, so the ship does not move during it.

### The trigger

- `UpdatePassingShip` (0x50BC2) runs once per tick for each ship. With `d < 4`, a request byte that is not -1, `g_inCombat` 0 and
  `g_inVoyageLeg` 0, it calls `RunShipHail(slot)` (0x643E0). In the picture log the hail appears at 58 511 ms, one tick after
  the set (picture 1606).
- `RunShipHail` shows the telescope card, writes "Captain, the Merchant is hailing us!" and waits for DONE (`WaitForDoneButton`
  0x3B7A7 with (255, 8)). Then it writes the request for the slot's request byte (planks here): "If you have N ton(s) of planks,
  I'd gladly pay you P gold. Can you help us?", and "Your first mate privately notes that you have enough supplies to give
  them" (or "do not have all of the supplies they want" when the player has fewer planks than the request).
- SELL SUPPLIES: a click in x 97 to 159, y 89 to 103 sells. The sale is the enough branch: the planks drop by 10 per ton, the
  player's gold rises by P, and DONE (`WaitForDoneButton` with (136, 30)) ends it. Afterwards the request byte is set to -1
  (no more hails) and the function returns, so `MoveShip` runs for the ship.
- IGNORE REQUEST (x 161 to 223, y 89 to 103, from the code) is not clicked in this run. Both of its branches also set the request
  byte to -1.

### The arithmetic (checked on the run)

- Tons: `iStack_28 = factor × (sum of sectorHitUnk[0..11] + sectorWearUnk[0..11]) / 10`, with the merchant's factor 2 (from
  the run: a sum of 20 gave 4 tons). A sum of 5 gives 1 ton.
- Price: `P = round(tons × _DAT_000955a4 × r × _DAT_00095554)` with `r = RandomBelow(11) + 5`. The run gives P = 32.
- `SingularizeWord(&"tons", count)` strips the last character when the count is below 2. So 1 ton is "ton" and 2 or more is
  "tons" (the function then changes nothing). For 0 it also gives "ton" (see Findings).

## Shots that show the scene (`build/replay/passing-hail/<name>.png`)

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `sea` | 57 500 | | the sea after Leave Port, no ship |
| `ship_set` | 60 000 | 1606 (58 511) | "Captain, the Merchant is hailing us!" with DONE at the top right. The hail started on its own (no click) |
| `offer` | 64 000 | 1609 (61 650) | "Captain, my ship is leaking badly. If you have 1 ton of planks, I'd gladly pay you 32 gold. Can you help us?" and "Your first mate privately notes that you have enough supplies to give them." SELL SUPPLIES and IGNORE REQUEST |
| `sold` | 66 800 | 1612 (64 450) | "You exchange the supplies for 32 gold." with DONE (x 137 to 183, y 31 to 45) |
| `after_sale` | 69 600 | 1631 (68 658) | "Captain, do you know where you're going? The crew thinks it unwise to traverse uncharted waters." with DONE (the first chart check of the game, after the sale) |
| `back_at_sea` | 72 600 | 1647 (72 605) | the sea after that DONE, with the sight cursor |

The clicks, in order: DONE of the hail's first message at (279, 16) at 61 500 (box x 256 to 302, y 9 to 23); SELL SUPPLIES at (120, 96)
at 64 300; DONE after the sale at (160, 38) at 67 100 (box x 137 to 183, y 31 to 45); DONE of the uncharted-waters message at (160, 47)
at 71 100 (box x 137 to 182, y 41 to 54). The times are the file's offsets: the emulator's end is at 72 710 ms.

## Functions reached (`build/replay/passing-hail/functions.txt`, 149 entries)

New against `hailing`, and reached by no other scene:
`RunShipHail` 0x643E0 and `SingularizeWord` 0x64320. These are the only two of the 137 unreached entries this scene reaches.

The hail path: `UpdatePassingShip` 0x50BC2, `WaitForDoneButton` 0x3B7A7 (twice, with the sale's DONE), `PlayDigiClip` 0x66DDC,
`CloseSoundStream` 0x10C47, `UpdateSoundStream` 0x10BED, `RandomBelow` 0x32624, `CalcTotalTons` 0x118B7, `LoadShipClassImageUnk`
0x60DA6, `CalcShipTargetHeading` 0x4FA79, `MoveShip` 0x4FF39, `DrawPanel` 0x37372, `DrawSmallPanel` 0x378C5, `DrawText` 0x6A6BE,
`DrawTextInColor` 0x6AAC1, `CopySurface` 0x68ECA, `ShowSurface` 0x68EEF, `HandleKeyPress` 0x3672E, `DrawMouseCursor` 0x6BB6D.

The sea and the uncharted check: `RunVoyage` 0x2FB93, `UpdateSeaFrame` 0x1A0F7, `CheckUnchartedWaters` 0x19E46, `DrawVisibleObjects`
0x1555D. Not reached here (they are in `hailing`): `HandleSeaViewClick` 0x2559B, `CastSeaRay` 0x15C9B, `HailShip` 0x25346,
`RunCaptainDialog` 0x24D80, `RunRequestSuppliesScreen` 0x66324, `DrawRequestPanel` 0x65EC8.

## Findings

- **With the starting information alone the request is 0 tons.** A trial with only `combatSlotUnk` 0 and `g_player.planks` 30 (no
  sector damage) gave "If you have 0 ton of planks, I'd gladly pay you 0 gold" and "You exchange the supplies for 0 gold". The
  arrays are the ship's damage counters (`sectorHitUnk`, `sectorWearUnk`), and the request is priced from them. So 0xAFD67 is
  set to 5 here.
- **A hang in the game's planks sale.** With sector damage 20 (a request of 4 tons, more than the player's 3), SELL SUPPLIES led into the
  non-enough branch. The player's 3 tons (30 units) are offered, and the loop at 0x6596D to 0x65A22 (the planks branch of
  `RunShipHail`) counts them down only on the passes where a damage counter is above zero, lowering each counter by one per pass. With
  20 damage only 20 units can be taken, the loop never reaches zero, and it never ends. The emulator stopped there at 66 750 ms: `passing-hail: a loop around 0x659FB does not move the clock: docs/timing.md`
  (the run stopped, not `end of the replay`). I did not check whether normal play can reach this state. The 1-ton version takes the
  enough branch, which has no such loop.
- **The uncharted-waters message comes after the sale, not before.** It is the first chart check of the game (`g_unchartedWarned`),
  so in this run it appears about 1.5 s after the sale's DONE (picture 1631). In `hailing` it came at 60 s. Its DONE is clicked, the
  sea resumes, and the replay ends on the clear sea.
- **The merchant is not drawn in the sea view**, as `hailing.md` found; `back_at_sea` shows only the sight cursor.
- **IGNORE REQUEST is not run.** Its box (x 161 to 223, y 89 to 103) is traced from the code (`0xA0 < X < 0xE0`, `0x58 < Y < 0x68`),
  not clicked.
- No emulator fault other than the hang above: the final run ends with `end of the replay`, and the two runs give the same lines.
