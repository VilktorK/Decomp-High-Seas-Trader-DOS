# Replay: combat-endings (a sunk ship, then the captain goes down)

**Status: complete for the captain's ending.** `tests/replays/combat-endings.txt` sinks the chasing ship in the automatic combat
("Boat sunk!"), returns to the sea, and then the captain goes down with his ship ("The captain always goes down with his
ship...", THE END). The click on THE END quits to DOS, so the run ends with the DOS exit, not with `end of the replay`. The
run passes `--twice`.

**Not in this file: the no-crew ending** (`ShowNoCrewEnding` 0x5504C, "None of your crew are alive!"). It also ends with
`QuitToDos`, so one run can hold only one of the two endings. It needs a run of its own (see "Not reached").

## Command and result

    tools/box python3 tools/replay.py tests/replays/combat-endings.txt --original --twice --functions

Result: `combat-endings: 2768 pictures, 118158 ms: the program exits with 0`, exit 0. `--twice` gives the same lines.
Output: `build/replay/combat-endings/` (pictures.txt, the shots as PNG, console.txt, functions.txt, 184 functions).

## The route

1. The first lines of `combat-auto.txt`: the intro, a new English captain, the first port, a helmsman hired, Leave Port.
2. CANNON on the sea view (`+1000 click 245 194`): the combat is on with no ship chasing.
3. About 60 timed `+0 set` lines: slot 0 of the ship table (0xAFD1C) is the chasing ship. It is 4 cells ahead of the player,
   with crew 5, 10, 15 (30 with the crew count) and 24 guns in 8 batteries, as in `combat-auto.txt`. Four values differ (below).
4. AUTO (`+500 click 210 194`). RunAutoCombat (0x55EE9) runs one round:
   - the second loop calls `CanShipBoardPlayer` (0x54C51) for the ship, because the ship is faster than 1.5 times the player;
   - the ship does not board (its boarding party is 0, see below);
   - the round's end finds the ship's gold over 2400 and calls `ShowBoatSunkMessage` (0x55E8E): "Boat sunk!", a 3 s wait;
   - no ship is left, so the combat completes: "Autocombat completed.", DONE at (214, 75).
5. On the sea view the combat panel stays on (g_inCombat is still 1). `set 0x97333 int 99` (g_turnTick) and
   `set 0xB8CF3 int 3000` (g_player.holdWater). The next sea frame, UpdateSeaScreen (0x19437), counts 100, calls
   UpdateGoldAndCrewStatus, and `ReplaceLostShip(0)` (0x55613) finds no bank with 3000, so it calls
   `AnimateShipSinking` (0x554DE): deep1 and deep2 scroll in 275 steps with `CopyPictureRect` (0x66D52), 30 ms each, then a
   3 s sleep, then `ShowCaptainSinkEnding` (0x55304): THE END (DrawSmallPanel at 136, 30). The click at (160, 38) returns,
   `FadeOutPalette` runs, and `QuitToDos` (0x366BF) exits.

## The four set values that differ from combat-auto, and why

- **Speed**: `0xAFEDF` (scaledSailSpeedUnk, a float) = 1.0 and `0xB066C` (g_playerScaledSailSpeedUnk) = 0. The second loop
  calls CanShipBoardPlayer only when the player's speed times 1.5 is below the ship's (RunAutoCombat, the block near
  `p55EE9/code.c` line 461). With the player at 0 and the ship at 1.0 that holds, so the call is reached.
- **Boarding party**: `0xAFEA9` (the ship's smallArms) = 0. CanShipBoardPlayer counts the boarding party from smallArms, so
  with 0 nobody is counted and the function returns 0. No boarding, no `ShipWinsSpeedRoll`, no `ReplaceLostShip(1)`.
- **Gold**: `0xAFEB0` (the ship's gold) = 3000. The round's end sinks a ship whose gold is over 2400 (or whose crew is under
  its class limit). 3000 leaves margin for the wear the round adds and the cost it takes off (both read from the code,
  not measured).
- **Crew**: not 0. Leaving the crew at 0 failed in the first try: UpdateHostileShips (p17797, 0x18365, "They're striking
  their colors, captain!") makes a chasing ship strike its colors on the sea, with a DONE and a plunder screen, once
  `apprentices + 2 x (sailors + soldiers)` is under 12 (the class's crewRequired halved). The sea's test is weighted, so
  any crew low enough to sink the ship by its unweighted count would strike first. The gold route avoids that.

## The turn counter and the gold: what was tried

- g_turnTick (0x97333) is counted by two functions. In combat mode (g_inCombat set, which stays set after the combat)
  RunVoyage calls UpdateSeaScreen only, and that checks 100 (`p2FB93/code.c` near line 464). Outside combat it calls
  UpdateSeaFrame, which checks 50 and calls ReplaceLostShip(0) above 2399 (p19E46, line 487). So in combat mode the set
  value is 99.
- Three tries on the sea after the combat:
  1. counter 99, gold 2500: no captain sink. The cause was not measured. UpdateGoldAndCrewStatus takes the spare-crew
     wages off g_player.holdWater before its clamp to 0 to 2401, so 2500 may have fallen under 2400.
  2. counter 49, gold 2500: no captain sink. UpdateSeaFrame does not run in combat mode, so 49 is the wrong value here.
  3. counter 99, gold 3000: the captain sinks. This is the replay as written. The clamp gives 2401, which passes
     `0x95f < g_player.holdWater`.

## Shots that show the scene

Times are the run's clock (`build/replay/combat-endings/pictures.txt`).

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `sea_start` | 92300 | 2329 | the sea after Leave Port |
| `combat_on` | 95300 | 2339 | the combat panel (SURRENDER, AUTO, CANNON), CANNON pressed |
| `sunk_msg` | 97800 | 2345 (95905 to 98900) | "Boat sunk!" over "Calculating Autocombat..." (3 s, no click) |
| `completed_wait` | 100800 | 2346 (98900 to 100900) | "Autocombat completed." with DONE at (214, 75) |
| `after_done` | 103900 | 2363 | the sea again; the combat panel is still on |
| `sinking_1` | 106900 | 2463 (the scroll is pictures 2364 to 2638) | the deep picture scrolls up (AnimateShipSinking) |
| `sinking_2` | 112900 | 2638 (the scroll ends at 112122 ms, then 3 s) | the scroll is done, the sea is under the water picture |
| `the_end` | 117900 | 2702 (115150 ms) | "The captain always goes down with his ship...", THE END |
| (the click at 118000) | 118000 | 2703 | the box pressed; the program exits at 118158 (picture 2767) |

The "Boat sunk!" message uses the same panel as the autocombat screen; the sea's ring on the horizon in `sinking_1` and
`the_end` is the mouse cursor (as in `boarding-won.txt`), not a ship.

## Functions reached (`build/replay/combat-endings/functions.txt`, 184 functions)

The targets: `CanShipBoardPlayer` 0x54C51, `ShowBoatSunkMessage` 0x55E8E, `ShowCaptainSinkEnding` 0x55304,
`AnimateShipSinking` 0x554DE, `CopyPictureRect` 0x66D52, `ReplaceLostShip` 0x55613, and `QuitToDos` 0x366BF.

The combat: `RunAutoCombat` 0x55EE9, `DrawAutocombatScreen` 0x5446B, `DrawAutocombatShipDamage` 0x53F70,
`AssignShipCrew` 0x4DF11, `AssignPlayerCrew` 0x4E3A3, `GetPlayerSailSpeed` 0x17B68, `GetShipSailSpeed` 0x17B8A,
`WaitForCombatDoneButton` 0x3B8F7, `WaitForDoneButton` 0x3B7A7, `AddDaringForShip` 0x4FE7C.

The sea: `RunVoyage` 0x2FB93, `UpdateSeaScreen` 0x19437, `UpdateSeaFrame` 0x1A0F7, `UpdateGoldAndCrewStatus` 0x18E28,
`UpdateHostileShips` 0x18365, `TickHostileShip` 0x517B3, `UpdateShipEngagement` 0x5152C, `UpdateEngagedShip` 0x504A2.

Of the 137 functions in `unreached.md`, this run reaches five: CanShipBoardPlayer, ShowBoatSunkMessage,
ShowCaptainSinkEnding, AnimateShipSinking and CopyPictureRect.

## Not reached

- **ShowNoCrewEnding** 0x5504C. RunAutoCombat's round check (`p55EE9/code.c` line 555) calls it when
  `apprentices + sailors + soldiers < 1` after AssignPlayerCrew, which does not change the crew counts. It is not in this
  file because it ends the run with QuitToDos as well. Not tried: the sea has the same test (RunVoyage, `p2FB93/code.c`
  near line 992), which, when it finds no crew, calls `ReplaceLostShip(1)` after its own "None of your crew are alive"
  message. Without a bank that is the bankruptcy ending, not this panel. So the crew must reach 0 during the combat, after
  the sea frames that would test it have passed. A separate run is needed for this (not written here).
- **The combat's own gauge** (`0x960 < g_player.holdWater` in RunAutoCombat, `p55EE9/code.c` line 604, which calls ReplaceLostShip(0)
  inside the round). It was not used: the gauge is checked before the sunk test in the same round, so a high gold there
  sinks the captain before "Boat sunk!" can show.
- **UpdateSeaFrame's 50-tick check** (p19E46): the same gauge, used only outside combat mode. Not used here.
- **ReplaceLostShip(0) with a bank of 3000**: a replacement ship. Not tried.

## Notes

- The replay is deterministic: `--twice` gives the same lines.
- The run has no `+100 end` line: the program exits at the click. Taking the shot
  before the click is the only way to show the THE END panel.
