# Replay: boarding-won

**Status: complete, with one caveat.** `tests/replays/boarding-won.txt` boards the engaged enemy ship in the sea
combat and wins. The boarding is the one that `RunAutoCombat` (AUTO in combat, 0x55EE9) resolves, not the boarding
screen of `RunBoarding` (0x52BF9), which the sea "Board ship?" prompt starts. That prompt needs a ray that hits the
ship on the map, and no run got it. The win is the plunder screen after the boarding (`RunPlunderScreen`, 0x58C37).

Caveat: the run sets some variables with timed `set` lines (listed below). Those are the conditions the boarding code
tests, set once the game is in the combat. Nothing in the game code was changed.

## Command and result

    tools/box python3 tools/replay.py tests/replays/boarding-won.txt --original --twice --functions

Result: `boarding-won: 2207 pictures, 165300 ms: end of the replay`, and `--twice` gave the same lines (the second run
did not report a difference). Output: `build/replay/boarding-won/` (shots as PNG, `pictures.txt`, `console.txt`,
`functions.txt`, 178 functions).

## What the run does (the timeline of the replay lines)

1. The intro, a new English captain, the first port, the port menu, and Leave Port with YES (no helmsman, the sail
   stays down), as in `start.txt` and `storm.txt`.
2. The gunports warning at about 145 s; DONE at 148.7 s starts the sea combat with an engaged enemy ship (the combat
   panel shows SURRENDER, AUTO and CANNON).
3. At 150.2 s (the time of the AUTO click), in this order: the `set` lines (all at that time), then the click on AUTO
   at (210, 194). The click moves the mouse and presses it; the AUTO check in `RunVoyage` (0x2FB93) runs
   `RunAutoCombat` when the mouse is in the AUTO box and an engaged ship is alive.
4. `RunAutoCombat` picks the engaged ship, passes the boarding tests (`CanPlayerBoardShip` 0x54DA7 true,
   `ShipWinsSpeedRoll` 0x54F88 returns 0, `ResolveBoardingRound` 0x51A1F returns 0), breaks out of the boarding loop
   and calls `RunPlunderScreen`: "After scouring the ship your first mate announces, we've found 44 gold!" (the message
   DONE at (160, 38)).
5. The cargo page: ACCEPT at (223, 184) takes the goods. Then `RunAutoCombat` ends with "Autocombat completed."
   (DONE at (214, 75)). The sea view stays on with the panel; the minimap shows only the player's dot, so the enemy is gone.

## The set lines and why (read from the code)

| Line | Address or name | What it does |
|---|---|---|
| `g_playerScaledSailSpeedUnk` = 20.0 (bits 0x41A00000) | 0xB066C | `RunAutoCombat` boards only when `2 * shipSpeed < playerSpeed` (its `local_40 * 2.0 < local_64`). The player's speed is 0 with the sail down. |
| `g_player.apprenticeCount` 20, `g_player.soldierCount` 40, `g_player.sailorCount` 40, `g_player.smallArms` 40 | 0xB8B02, 0xB8B06, 0xB8B0A, 0xB8B44 | `CanPlayerBoardShip` needs the boarding strength (the crew, weighted and limited by the small arms) to reach the threshold for the enemy's class. |
| `g_player.morale` 100, `g_player.crewHealth` 100 | 0xB8B20, 0xB8B1C | Their factors `(x + 550) / 600` are 1 at 100 (the thresholds of the boarding strength). |
| enemy sail speed -10.0 (bits 0xC1200000) in slots 0 to 2 | 0xAFEDF, 0xB00B4, 0xB0289 | `ShipWinsSpeedRoll` gives the ship a roll of 0 to 5 plus -10, so the player always wins the roll (the sum must be above the player's roll plus 20 for the ship to win). |
| enemy health -550 in slots 0 to 2 | 0xAFE62, 0xB0037, 0xB020C | `ResolveBoardingRound` takes the enemy's strength as `(health + 550) / 600` times `(morale + 550) / 600` times the enemy's crew. At -550 that is 0, so the first check (`0.0 >= local_20`) returns 0: the boarding is won at once. |

Not set: the enemy's crew. Setting the enemy's crew low (tried in trial 1) makes the sea tick `UpdateHostileShips`
(0x18365) report "They're striking their colors, captain!" before the AUTO click is handled. That ends the fight as a
surrender with plunder, not a boarding, so the crew stays as the game made it. The health and speed are set instead,
and the surrender check in `UpdateHostileShips` does not read them.

## Shots that show the scene

| Shot | About s | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu`, `leaving` | 26 to 55 | the intro, the port and its menu, Leave Port (as `storm.txt`) |
| `sea_start` | 55 | the sea after leaving port |
| `t145` | 145 | "The approaching ship has just opened it's gunports!", DONE box |
| `combat_start` | 149.7 | the combat panel (SURRENDER, AUTO, CANNON) and the minimap with the enemy's dot |
| `before_sets` | 150.2 | the combat, before the set lines |
| `auto_1` | 152.2 | the plunder message "After scouring the ship your first mate announces, we've found 44 gold!" (win) |
| `cargo` | 155.2 | the cargo page of the plunder (STRAND, ACCEPT, CANCEL) |
| `after_plunder` | 159.2 | "Autocombat completed." (DONE at (214, 75)) |
| `sea_after` | 165.2 | the sea view after the autocombat, the enemy gone from the minimap |

Shot times are the replay's plan: the time of the line plus the `+N` delays, and the run ends at 165.3 s.

## Game functions reached (`build/replay/boarding-won/functions.txt`, 178 functions)

Combat and boarding: `EnterCombatMode` 0x50FB3, `UpdateShipCombatState` 0x5149F, `UpdateEngagedShip` 0x504A2,
`RunAutoCombat` 0x55EE9, `FireCannonBatteryAtShip` 0x53AA1, `CanPlayerBoardShip` 0x54DA7, `ShipWinsSpeedRoll` 0x54F88,
`ResolveBoardingRound` 0x51A1F, `RunPlunderScreen` 0x58C37, `SpawnHostileShip` 0x4EC20, `MoveShip` 0x4FF39,
`UpdateShipEngagement` 0x5152C, `TickHostileShip` 0x517B3.

Not reached: `RunBoarding` 0x52BF9, `BoardShip` 0x50F7C, `HandleSeaViewClick` 0x2559B (the "Board ship?" prompt, so the
boarding screen with its panel buttons is not shown), `ReplaceLostShip` 0x55613 (no loss).

## Findings

- **The AUTO boarding needs the mouse click, not only a move.** A `move 210 194` alone (trial 2) did not run
  `RunAutoCombat`; the `click 210 194` (move, press, release) did (trial 3). The cause was not checked.
- **A low enemy crew makes a surrender, not a boarding** (`UpdateHostileShips`, 0x18365: a chasing ship whose
  `apprentice + 2 * (sailor + soldier)` is under half its class's crew need "strikes its colors", then `RunPlunderScreen`).
  Trial 1 showed this: the message came before the AUTO click was handled.
- **The speed sets may not last.** `g_playerScaledSailSpeedUnk` is written by `CalcPlayerMoveDelay` (0x153F2), which
  `AdvanceVoyageTick` calls when the move countdown runs out, so a sea tick could rewrite it between the set and the
  AUTO check. The set lines and the click share one time, and the win came in this run; whether a tick ran in between
  was not checked.
- **The previous attempts** (the sea watch without a helmsman, the column sweep at y 60) found no ship within the
  ray's distance. The boarding prompt needs `g_targetDistance` under 128 on the ray, and the enemy's map cell in the
  ray. A ship that is engaged but not on the ray cannot be boarded that way. Getting the prompt would need the helmsman
  and a turn toward the enemy (not tried here).

## Not done / next steps

1. The boarding screen (`RunBoarding`, with "You boarded the enemy ship!") is not in this run. To reach it, the ray
   from a click in the sea view must hit the enemy within 127 cells (`HandleSeaViewClick` 0x2559B), then YES at (104, 16)
   on "Board ship?", and the auto button in that screen (x 129 to 191, y 170 to 232) or the rounds.
