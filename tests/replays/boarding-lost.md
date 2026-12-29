# Replay: boarding-lost (the enemy boards, the player surrenders)

**Status: complete.** `tests/replays/boarding-lost.txt` reaches the boarding: "You have been boarded! All is lost!", then
the bankruptcy ending that the loss leads to in a new game. The enemy is placed by timed `set` lines, because sailing
does not bring a ship close enough (see the earlier attempts below).

## Command and result

    tools/box python3 tools/replay.py tests/replays/boarding-lost.txt --original --functions --twice

Result: `boarding-lost: 2015 pictures, 69100 ms: end of the replay`, exit 0 with `--twice` (the two runs give the same
lines). Output: `build/replay/boarding-lost/` (`pictures.txt`, the shots as PNG, `console.txt`, `functions.txt` with 155
functions).

## What the code tests, and what the replay sets

The boarding is `UpdateEngagedShip` (0x504A2) calling `BoardShip` (0x50F7C), which runs `RunBoarding(ship, 1)`. In
`TickHostileShip` (0x517B3) the path needs, in order:

1. **The ship is engaged and in the sea view.** `UpdateHostileShips` (0x18365) ticks only slots 0 to 2 (`while (iVar2 < 3)`
   in its decompile), and `TickHostileShip` runs the combat path only when the engaged byte (0xAFD53, offset 55) is 1.
2. **`UpdateShipCombatState` (0x5149F) gives state 2.** That needs the ship not disabled (`IsShipDisabledUnk` 0x5133D:
   average condition under 51, the ship has round, chain or grape shot, a manned battery, and the threat byte at
   0x9ACC1 + 41 * slot under 51) and `IsPlayerOutgunnedUnk` (0x51420) = 1. The last is true when the player's three
   stocks `g_player.roundAmmo`, `g_player.chainAmmo`, `g_player.grapeAmmo` (0xB8BA4, 0xB8BA8, 0xB8BAC) are all below 1.
3. **`UpdateEngagedShip` does not return early.** The crew (apprentices + soldiers + sailors) must be at least 1, and the
   three condition sums at most 296. Also the ship must be within the box round the player while `g_inCombat` is set.
4. **Within 3 cells.** The distance is `ROUND(sqrt)` of the cell deltas between the ship's worldRow/worldCol (>> 6) and
   `g_playerX` / `g_playerY` (>> 6). State 2 (or more than 9 contacts) with a distance below 3 calls `BoardShip`.

The replay does this at 60.0 s, with the sail up (as in `losing.txt`):

| Set | Value | Why |
|---|---|---|
| `g_player.roundAmmo`, `g_player.chainAmmo`, `g_player.grapeAmmo` | 0 | the player is outgunned (step 2) |
| `g_playerX`, `g_playerY`, `g_playerFineX`, `g_playerFineY` | 0x7EC0, 0x2480 (fine: << 8) | the player on sea cell (507, 146): the exe's start value; its byte in `original/MAP.DAT` is 0, the most common value there (63,026 of 448,200 cells) |
| slot 0 (0xAFD1C, 469 bytes per slot) `worldRow`, `worldCol`, the fine values, `mapX`, `mapY` | the same cell | distance 0 (step 4); the fine values are `<< 8`, so `MoveShip` does not snap back |
| slot 0 `shipType` | 0 | an active ship (0xFF is empty) |
| slot 0 `engaged` 0xAFD53 | 1 | step 1 |
| slot 0 `state` 0xAFD64 | 1 | `UpdateShipCombatState` makes it 2 |
| slot 0 conditions (0xAFDC7, 0xAFDCB, 0xAFDCF) | 0 | steps 2 and 3 |
| slot 0 battery 0 manned (0xAFDEB) and round shot (0xAFE94) | 1, 40 | not disabled (step 2) |
| slot 0 apprentices, soldiers, sailors (0xAFE49, 0xAFE4D, 0xAFE51) | 10, 40, 40 | crew (step 3); 170 is above any strike threshold (a 7-bit value, at most 127), so the ship does not strike its colours |
| slot 0 `progress` (0xAFEDB) | -1 | unset |
| slot 0 engage ticks (0xAFEED) | 750 | `TickHostileShip` counts it down and sets state 3 below 1 |
| slot 0 sighting (0xAFEC0) | 0 | no investigate question |
| 0x9ACC1 (threat of slot 0) | 20 | under 51 (step 2) |
| slot 0 small arms, health, morale | 40, 60, 60 | the panel values only |
| slots 1 and 2 `shipType` (0xAFEF1, 0xB00C6) | 0xFF | empty, so no other ship is in the way |

The slot offsets are those of the `Ship` table in `data/symbols/fields.csv` (469 bytes per slot, base 0xAFD1C).

## Shots that show the scene

Picture numbers are from this run (`build/replay/boarding-lost/pictures.txt`).

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name`, `port`, `moved`, `menu`, `leaving`, `sea_start` | 26000 to 54700 | | the intro, the port and its menu, Leave Port (as `losing.txt`) |
| `sail_up` | 58000 | 1687 (57983) | the sea with the sail up |
| `panel` | 60600 | 1881 (60335) | the boarding panel: SURRENDER, PAUSE, AUTO; Hind small arms 50, the Fluyt 40 |
| `boarded` | 62500 | 1884 (61650) | "You have been boarded! All is lost!" with DONE |
| `bankrupt` | 66000 | 2014 (64657) | "Without enough savings to fund a ship, both your ship and your career sink without a trace.", THE END |
| `later` | 69000 | 2014 | the same picture; THE END waits for a click, and the run ends there |

The clicks: SURRENDER at (160, 130) at 61.5 s (picture 1882), DONE at (133, 58) at 64.5 s (picture 1885).

## Why SURRENDER, and why the loss ends the game

`RunBoarding` (0x52BF9) tests the SURRENDER box (x 129 to 191, y 122 to 144) on every pass. A click there prints "You have
been boarded! All is lost!", waits for DONE (`WaitForDoneButton` 0x3B7A7, box x 110 to 157, y 50 to 65) and calls
`ReplaceLostShip(1)` (0x55613). The auto rounds (`ResolveBoardingRound` 0x51A1F) run only after the loop's 3000th pass,
about 3 s after the panel comes up (in the trial without a click, the panel was up from about 60.1 s and the rounds
changed the picture at 63.3 s), so SURRENDER must come before that. It did: `ResolveBoardingRound` is not in
`functions.txt`.

`ReplaceLostShip` pays 3000 from the player's savings for a new Fluyt when a bank holds 3000 or more. In a new game none
does (`ResetVoyageState` zeroes the balances, as `losing.txt` shows), so it calls `ShowBankruptcyEnding` (0x550C9),
which waits for THE END and then quits. The scene therefore ends on the bankruptcy screen. The new-ship path would
need a bank balance of 3000 or more (`g_bankAccounts`, 5 bytes per nation at 0xB07C2): it was not set here, and not
played.

## Game functions reached (`build/replay/boarding-lost/functions.txt`, 155 functions)

The sea and the set-up: `RunVoyage` 0x2FB93, `UpdateSeaFrame` 0x1A0F7, `UpdateHostileShips` 0x18365, `TickHostileShip`
0x517B3, `EnterCombatMode` 0x50FB3, `DrawVisibleObjects` 0x1555D, `DrawSeaMinimap` 0x38667.

The boarding: `UpdateShipCombatState` 0x5149F, `IsShipDisabledUnk` 0x5133D, `IsPlayerOutgunnedUnk` 0x51420,
`UpdateShipEngagement` 0x5152C, `UpdateEngagedShip` 0x504A2, `BoardShip` 0x50F7C, `RunBoarding` 0x52BF9,
`DrawBattleStatusPanel` 0x520F8, `WaitForDoneButton` 0x3B7A7, `ReplaceLostShip` 0x55613, `ShowBankruptcyEnding` 0x550C9.

Not reached: `ResolveBoardingRound` 0x51A1F (SURRENDER came first), `RunAutoCombat` 0x55EE9 (AUTO was not clicked),
`SpawnHostileShip` 0x4EC20 (the ship is placed by hand), `CheckShipAltSpeedUnk` 0x2F827 (the losing path of
`losing.txt`), `HandleSeaViewClick` 0x2559B, `RunPlunderScreen` 0x58C37, `MoveShip` 0x4FF39 and `FireShipBroadside`
0x4F91C. The last two run after `BoardShip` returns, and this run stays inside `ShowBankruptcyEnding`.

## Earlier attempts (not kept)

1. **Sail-up start with the enemy on the horizon** (the previous version of this file): the enemy stayed 12 or more
   cells away, and no boarding came. Sailing cannot be steered to the enemy within the replay budget, so the enemy is set
   by hand.
2. **Set lines at 60 s, no click** (a scratch copy): the boarding panel comes up at about 60.1 s, and with no click the
   auto rounds resolve the fight at about 63.3 s (`ResolveBoardingRound` reached). This confirmed the 3000-pass timing.
   No loss in that run.
3. **Set lines at 60 s, SURRENDER at 61.5 s** (this file): the loss, as above.

## What is not covered

- The enemy is a set record, not a ship the game spawned; the sea around it is the start cell.
- The loss with savings of 3000 or more (a new Fluyt, the `ReplaceLostShip` new-ship screen and the travel) is not played.
- AUTO (the rounds) is not played: the outcome there depends on the random rounds.
