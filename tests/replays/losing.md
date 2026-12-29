# Replay: losing (the bankruptcy ending)

`tests/replays/losing.txt` reaches the bankruptcy ending: "Without enough savings to fund a ship, both your ship and
your career sink without a trace.", with THE END. The route is the player's own SURRENDER button in the sea combat.

1. The intro, a new English captain, and the first port (the lines of `start.txt`).
2. Leave Port without a helmsman (YES), and raise the sail at once, as in `boarding-lost.txt`.
3. Seven DONE clicks on the sea view, 10 s apart. At 128.1 s the captain's message "Captain, we can't get any
   closer! We'll run aground!" is up, and a DONE click follows at 138.1 s.
4. The combat panel is up at 143.1 s: the hostile ship is on the horizon, and the panel has SURRENDER (top of the
   minimap, x 215 to 255, y 128 to 138), AUTO and CANNON.
5. SURRENDER at 143.2 s. The bankruptcy screen is on the picture at 143.2 s with no question before it.

Run it:

    tools/box python3 tools/replay.py tests/replays/losing.txt --original --functions --twice

The output is in `build/replay/losing/`. Result: `losing: 2273 pictures, 147800 ms: end of the replay`. `--twice`
passed: the two runs give the same lines (the tool prints one line and exits 0 only when they match).

## Shots that show the scene

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | | the intro, the new captain, the port and its menu (the start script) |
| `leaving`, `sea_start` | 54400, 54700 | | Leave Port, then the sea view after YES (no helmsman) |
| `sail_up` | 58000 | | the sail is up |
| `turn_1` | 128100 | | "Captain, we can't get any closer! We'll run aground!" |
| `combat_a` | 143100 | about 2143 | the combat panel: SURRENDER, AUTO, CANNON; the hostile ship on the horizon |
| `surrender` | 144700 | 2146 onward | the bankruptcy ending: "Without enough savings to fund a ship..." and THE END |
| `bankrupt` | 147700 | 2146 to 2273 | the same picture, a few seconds later (THE END waits for a click) |

The screen changes to the ending at 143210 ms (picture 2145, 10 ms after the click at 143200); the palette fades in by
picture 2146 (143316 ms). The ending holds to the last picture, so the run ends waiting on THE END, as the mutiny run does.

## Why SURRENDER ends the game

The click at (235, 133) in combat is the SURRENDER button (`build/evidence/p2FB93/code.c`, the branch at
`MOUSE_INSIDE(0xd7, 0xff, 0x80, 0x8a)` with `g_inCombat != 0`). That branch calls `CheckShipAltSpeedUnk` (0x2F827,
p2F483). It finds a ship record in use (shipType not -1) whose chase flag `useAltSpeedUnk` is 1, and then calls
`ReplaceLostShip(1)` (0x55613, p55304). The symbol file says the purpose of the check is not proven. This run shows the
effect: with the chasing ship on the horizon, the surrender loses the ship.

`ReplaceLostShip(1)` looks for a bank with at least 3000 (the player's nation first, then the six nations). None has
money: ResetVoyageState zeroes every `bankBalance` at a new game, and nothing was deposited. So it calls
`ShowBankruptcyEnding` (0x550C9, p53F70) and then QuitToDos. With savings of 3000 or more, the same call would pay for
a new Fluyt and continue (not played here).

## Game functions reached (`build/replay/losing/functions.txt`, 161 functions)

The loss path: `CheckShipAltSpeedUnk` 0x2F827, `ReplaceLostShip` 0x55613, `ShowBankruptcyEnding` 0x550C9.

The sea and combat before it: `RunVoyage` 0x2FB93, `UpdateSeaFrame` 0x1A0F7, `UpdateHostileShips` 0x18365,
`CheckUnchartedWaters` 0x19E46, `EnterCombatMode` 0x50FB3, `SpawnHostileShip` 0x4EC20, `TickHostileShip` 0x517B3,
`UpdateShipEngagement` 0x5152C, `FireShipBroadside` 0x4F91C, `RollMutiny` 0x5FAC8, `WaitForDoneButton` 0x3B7A7.

The port and the start: `RunPortScreen` 0x2306F, `RunGame` 0x31F23, `StartNewGame` 0x32FA2, `RunTitleMenu` and the rest
of the intro.

## What is not covered: the captain lost

The other ending of this scene, "The captain always goes down with his ship..." (ShowCaptainSinkEnding 0x55304, via
AnimateShipSinking 0x554DE), is not reached. It needs `ReplaceLostShip(0)` with no bank of 3000, and that comes from
the gauge `g_player.holdWater` (0xB8CF3). `UpdateGoldAndCrewStatus` (0x18E28) adds the ship's hull wear each turn (100 sea frames),
and the gauge calls the loss at 2400 (`UpdateSeaScreen`, p18B64), or above 2399 in `CheckUnchartedWaters` (p19E46)
and in the automatic combat (`RunAutoCombat` 0x55EE9, p55EE9, after each round). Wear comes from hits and collisions,
and the gauge only grows. Not tried: a fight long enough for the enemy's hits to fill the gauge, which needs an
automatic combat that stays engaged (see `combat-auto.md`, where the chaser left the box before AUTO was clicked).

Other loss endings that exist and are not in this scene:

- No crew left: `ShowNoCrewEnding` (0x5504C, quits the game), or `ReplaceLostShip(1)` after the port's leave or a shot
  (p2306F:455, p26534:587). By my reading of `RollCrewDesertion` (0x5FB43), desertion stops at about two to three
  people (the integer share rounds to zero), so it needs combat casualties.
- Boarding lost: `ResolveBoardingRound` returns 1 and `ReplaceLostShip(1)` runs (p52BF9, p55EE9).
- Sails too damaged after a storm: `ReplaceLostShip(1)` at p2FB93:933 needs the storm meters above 296 (three meters of
  100 at most), which a single storm does not reach.
- Mutiny: `RollMutiny` quits to DOS (`tests/replays/mutiny.txt`). It ends the game, but it is not bankruptcy or a sunk captain.

## Findings

- SURRENDER in the combat panel ends the game with the bankruptcy ending when a ship is chasing (above). The symbol
  file says the purpose of `CheckShipAltSpeedUnk` is not proven. This run shows the effect only, not the intent.
- The replay is deterministic (the timeline of `boarding-lost.txt` gives the same combat), so the lines here are the
  same on every run.
