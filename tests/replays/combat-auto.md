# Replay: combat-auto (the automatic combat, RunAutoCombat 0x55EE9)

**Status: complete.** `tests/replays/combat-auto.txt` reaches RunAutoCombat with an AUTO click, runs the combat through
"Calculating Autocombat...", the boarding and the plunder of the ship, and ends on "Autocombat completed." with its DONE
button, then returns to the sea. The run passes `--twice`.

No chasing ship survives the sea until AUTO in play (see the old notes: the first attempt found the warning but no engaged
ship). So the replay writes the chasing ship's record with timed `set` lines, once the game is on the sea view.

## Command and result

    tools/box python3 tools/replay.py tests/replays/combat-auto.txt --original --twice --functions

Result: `combat-auto: 2638 pictures, 114200 ms: end of the replay`, exit 0, the `--twice` runs give the same lines.
Output: `build/replay/combat-auto/` (pictures.txt, the shots as PNG, console.txt, functions.txt).

## What the test needs, and where it comes from (read from the code)

RunVoyage (`build/evidence/p2FB93/code.c`, the block near line 818) calls RunAutoCombat only when:

1. the mouse is at x 195 to 225, y 190 to 198 (the AUTO button, (210, 194)),
2. `g_inCombat` (0x97362) is nonzero,
3. some ship record has `useAltSpeedUnk` (0xAFD53) nonzero and `shipType` (0xAFD1C) not -1.

Out of combat, (210, 194) is CABIN, so the combat must be on first. The CANNON button (245, 194) toggles `g_inCombat` on
at the press (`p2FB93`, the block near code.c 665): it enters combat only when no ship is chasing, which is true at the
start of the sea. Then the chasing ship is written by `set` lines, and AUTO is clicked.

RunAutoCombat reads the ship record in slot 0 (layout in `data/symbols/fields.csv`, 469 bytes from 0xAFD1C):
crew (apprentice 0xAFE49, soldier 0xAFE4D, sailor 0xAFE51, crewCount 0xAFEBC), gold (0xAFEB0), the eight batteries
(gunCount 0xAFDDF + 13k, shotType 0xAFDE3 + 13k, manned 0xAFDEB + 13k), the ammunition (0xAFE93 to 0xAFE9C), the sail
speeds (0xAFE6C to 0xAFE6E), the range row (0xAFE47), the positions (worldRow 0xAFD2B, worldCol 0xAFD2F, and the map
cell 0xAFD4B, 0xAFD4F), the engagement flags (0xAFEE3, 0xAFEEB, 0xAFEED).

## The set lines, and why these values

- **Position**: the English start puts the player at g_playerX 0x8040, g_playerY 0x2200 (`p32FA2`, the 'E' flag path).
  The ship is set 4 cells ahead of the player: worldRow 0x8140 (cell 517), worldCol 0x2200 (cell 136). That is inside the
  combat box of UpdateEngagedShip (13 cells before to 12 after the row) and under 25 cells, so the sea does not remove it.
  The AUTO click comes 0.5 s after the set lines, and the chase is still on when RunVoyage checks it.
- **Chase**: shipType 0 (class 0, the Holland Fluyt in the picture), useAltSpeedUnk 1, engagedUnk 1, engageTicksUnk 750.
- **Crew**: 5 apprentices, 10 soldiers, 15 sailors. RunAutoCombat removes a ship whose crew is under the int at 0xAFC9F
  for its class (6 for class 0; the symbol file calls it cannonCountUnk, the purpose is not proven), and removes it when
  its gold passes 2400. Neither happened here: the ship was taken by boarding.
- **Guns**: 8 batteries of 3 guns each, cannon type 0, all manned. **Ammunition**: 30 round, 10 chain, 10 grape.
- **Nothing else**: the sector damage arrays, the conditions and the boarding party (smallArms) stay at 0 (the memory
  of an unused slot).

These values are chosen, not spawned: `SpawnHostileShip` would roll them, and the spawn chance is 1 in 5000 per tick, so
no spawn is reached in a short run. The fight is what the game computes from these values.

## The line order

1. The intro, a new English captain, the first port, a helmsman hired, Leave Port (the start of `sailing.txt`).
2. `+1000 click 245 194` (CANNON), then `shot combat_on` (the panel with AUTO and CANNON).
3. Forty-odd `+0 set` lines: slot 0 of the ship table (the list above). They all apply at the same time.
4. `+500 click 210 194` (AUTO). RunAutoCombat starts at about 95.8 s.
5. The boarding of the ship, then the plunder: the message box with its DONE at (160, 38) (`WaitForDoneButton(0x88, 0x1E)`,
   box x 137 to 183, y 31 to 45), then the trade table, whose DONE is at (223, 184) (the picture labels it ACCEPT, box
   x 209 to 237, y 180 to 188).
6. "Autocombat completed." with its DONE at (214, 75) (`WaitForCombatDoneButton(0xBE, 0x43)`, box x 191 to 237, y 68 to 82).

Important: `WaitForDoneButton` and `WaitForCombatDoneButton` wait for the **mouse to be inside the box** (a hover; the
button is not checked). So the mouse must stay outside a box until its message is on the screen, and the click must
come after the message. The AUTO click leaves the mouse at (210, 194), which is outside all three boxes.

## Shots that show the scene

| Shot | ms (the run's clock) | Picture (about) | What it shows |
|---|---|---|---|
| `sea_start` | 92300 | 2329 | the sea after Leave Port, CABIN and CANNON |
| `combat_on` | 95300 | 2339 | the combat panel (SURRENDER, AUTO, CANNON), CANNON pressed |
| `auto_1` | 98800 | 2350 | "Calculating Autocombat...", heading "Attacking Holland Fluyt", its damage pictures |
| `plunder_msg` | 104800 | 2489 (changes from 2361) | "After scouring the ship your first mate announces, we've found 214 gold!", DONE |
| `plunder_table` | 108000 | 2492 | the trade table (the goods list, STRAND, ACCEPT, CANCEL) |
| `completed_wait` | 111000 | 2619 (from 108101) | "Autocombat completed.", DONE at (214, 75) |
| `after_done` | 114100 | 2637 | the sea again, the combat panel still on (`g_inCombat` stays 1) |

The picture numbers come from `build/replay/combat-auto/pictures.txt`. The ring on the horizon in `after_done` is the
mouse cursor, not a ship (as in `boarding-won.txt`).

## Functions the run reached (`build/replay/combat-auto/functions.txt`, 185 functions)

The automatic combat: `RunAutoCombat` 0x55EE9, `DrawAutocombatScreen` 0x5446B, `DrawAutocombatShipDamage` 0x53F70,
`FireCannonBatteryAtShip` 0x53AA1, `FireShipBatteryAtPlayer` 0x53CFE, `WaitForCombatDoneButton` 0x3B8F7,
`WaitForDoneButton` 0x3B7A7, `RunPlunderScreen` 0x58C37, `AwardPlunderGold` 0x58AE6.

The sea, which runs the chasing ship before AUTO: `RunVoyage` 0x2FB93, `TickHostileShip` 0x517B3, `UpdateShipEngagement`
0x5152C, `UpdateEngagedShip` 0x504A2, `FireShipBroadside` 0x4F91C, `IsPlayerDisabledUnk` 0x512A8.

**Not reached:** `ReplaceLostShip` 0x55613 and `ShowCaptainSinkEnding` 0x55304 (no sinking of the player), `ShowBankruptcyEnding`
0x550C9, `ShowNoCrewEnding` 0x5504C, and `RunBoarding` 0x52BF9 (the plunder came from RunAutoCombat's own boarding
branch, which calls RunPlunderScreen directly; the boarding screen was not used). `TryGrantNextTitle` 0x5822F is reached
by the port visits, as in the other runs.

## Notes

- The sea combat with this chaser reached the AUTO check in the first run, so the position 4 cells ahead of the player holds.
  The earlier runs (the warning at about 172 s, then AUTO) never found a chasing ship that survived to the click.
- The replay is deterministic: `--twice` gives the same lines.
