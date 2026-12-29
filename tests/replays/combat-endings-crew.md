# Replay: combat-endings-crew (no crew left: "None of your crew are alive!")

**Status: complete.** `tests/replays/combat-endings-crew.txt` reaches ShowNoCrewEnding (0x5504C) in the automatic combat:
the last apprentices, soldiers and sailors go, and the round's crew test shows "None of your crew are alive!" with a DONE
button. The click on DONE quits to DOS, so the run ends with the DOS exit, not with `end of the replay`.

This is the second ending of `combat-endings.md`, which covers the captain's sinking. Both end the game, so each needs its
own run, and this one is `combat-endings-crew`.

## Command and result

    tools/box python3 tools/replay.py tests/replays/combat-endings-crew.txt --original --twice --functions

Result: `combat-endings-crew: 2349 pictures, 100050 ms: the program exits with 0`, exit 0. `--twice` gives the same lines
(no "two runs give different lines"). Output: `build/replay/combat-endings-crew/` (pictures.txt, the shots as PNG,
console.txt, functions.txt, 175 lines).

## Check

- `--twice`: the two runs give the same `pictures.txt`; exit 0.

## The route

1. The same intro, new English captain, first port, helmsman hired, Leave Port as in `combat-endings.txt`.
2. CANNON on the sea view (`+1000 click 245 194`): the combat is on with no ship chasing.
3. About 60 timed `+0 set` lines for the chasing ship in slot 0 (as in `combat-endings.txt`), with four values changed:
   - **gold** `0xAFEB0` = 0 (not 3000). The round's sink test (gold over 2400, RunAutoCombat's line 604) comes after the crew
     test, but a ship with 3000 gold sinks at the end of the first round ("Boat sunk!"), before any crew is gone.
   - **speed** `0xAFEDF` = float 3.0 (not 1.0). With the player's speed at 0, the round's flee test (sub_512A8 returns 1 once
     no player battery is manned; the loop after it) ends the combat when every ship withdraws. It tests the ship's speed plus
     a roll of 0 to 2 against the player's speed plus a roll of 0 to 2 (`sub_32624(3)`). At 1.0 that is 1 in 9 a round. At 3.0
     the ship's side is always 3 or more, so the test cannot pass.
   - the rest is unchanged; the ship keeps 5, 10, 15 crew, 24 guns, and 30 round, chain and grape ammunition.
4. AUTO (`+500 click 210 194`). RunAutoCombat's first round runs at once: "Calculating Autocombat..." on screen, and the
   ship stays (its gold is low, and the enemy's fire is still on).
5. One second after the click, all in one time, in this order:
   - `0xAFDDF`, `0xAFDEC`, `0xAFDF9`, `0xAFE06`, `0xAFE13`, `0xAFE20`, `0xAFE2D`, `0xAFE3A` = 0: the eight enemy batteries' gunCount.
     FireShipBatteryAtPlayer (0x53CFE) does nothing for a battery with gunCount 0 (its test is `gunCount != 0`).
   - `0xB8B02` (apprentices), `0xB8B06` (soldiers), `0xB8B0A` (sailors) = 0: the player's crew.
6. The next round of RunAutoCombat runs its crew test (line 554), `apprentices + sailors + soldiers < 1`, which calls
   ShowNoCrewEnding (0x5504C). The box shows, with DONE at (136, 20) (WaitForDoneButton, 0x3B7A7). The click at (160, 28) is
   inside the box (x 136 to 183, y 20 to 35) and quits (QuitToDos, 0x366BF).

## Why the crew is set after AUTO, and why the guns go first

- **Not before AUTO.** The sea frame (RunVoyage, `p2FB93/code.c` line 989) tests the same sum and calls ReplaceLostShip(1)
  (the bankruptcy path) at the next sea frame. The sea does not run while RunAutoCombat does, so the set has to come inside
  the combat.
- **The guns first.** The enemy's fire (FireShipBatteryAtPlayer) calls ApplyPlayerShotDamage (0x26FD9, `p26534/code.c`
  line 793 onward). Once a hit leaves the crew at 0, that function shows the same "None of your crew are alive!" box and
  calls ReplaceLostShip(1), the bankruptcy ending (ShowBankruptcyEnding 0x550C9, "Without enough savings...", lose.lbm).
  A first run set the crew to 0 without the gun change. It reached ReplaceLostShip (0x55613) and ShowBankruptcyEnding
  (0x550C9), not ShowNoCrewEnding: the box came 5 ms after the set (96805 ms), and the bankruptcy picture followed. With the guns
  at 0, the enemy's fire does nothing, so the next round goes on to its own crew test.
- **The timing.** The set is made at +1000 ms after the click. The rounds repeat every 300 ms (`__delay_(300)` at the end of
  the loop), so the next round after the set is the one that tests the crew. Those numbers are from the code and the run,
  not measured for each round.

## Shots that show the scene

Times are the run's clock (`build/replay/combat-endings-crew/pictures.txt`). Each row gives the picture that is on screen at the
shot's time.

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `sea_start` | 92300 | 2329 | the sea after Leave Port |
| `combat_on` | 95300 | 2339 | the combat panel (SURRENDER, AUTO, CANNON), CANNON pressed |
| `round_1` | 96300 | 2345 (95905 to 96805) | "Calculating Autocombat..." over "Attacking Holland Flyt": the ship, after the first round |
| `no_crew` | 99800 | 2346 (96805 to 99900) | "None of your crew are alive!" with DONE at the top left |
| (the click at 99900) | 100000 | 2348 | DONE pressed; the program exits at 100050 (picture 2349) |

The first picture change after the set is 96805 (picture 2346), so the ShowNoCrewEnding box appeared 5 ms after the
set. The stretch from 96805 to 99900 is the replay's own wait for the click (the `+3000 shot` line and the `+100` lines), not
a game delay.

## Functions reached (`build/replay/combat-endings-crew/functions.txt`, 175 lines)

The targets: `ShowNoCrewEnding` 0x5504C, `WaitForDoneButton` 0x3B7A7 and `QuitToDos` 0x366BF.

The combat: `RunAutoCombat` 0x55EE9, `DrawAutocombatScreen` 0x5446B, `DrawAutocombatShipDamage` 0x53F70,
`FireShipBatteryAtPlayer` 0x53CFE, `ApplyPlayerShotDamage` 0x26FD9, `CheckShipWithdraws` 0x511DD, `IsPlayerDisabledUnk`
0x512A8 (the flee test's helper), `CanShipBoardPlayer` 0x54C51, `GetPlayerSailSpeed` 0x17B68, `GetShipSailSpeed` 0x17B8A.

## Not reached in this run (and why)

- **ShowBankruptcyEnding** 0x550C9 and **ReplaceLostShip** 0x55613: the bankruptcy path. The run reaches neither (checked in
  `functions.txt`). Only the first, failed route (no guns set to 0) reached them.
- **ShowBoatSunkMessage** 0x55E8E and **ShowCaptainSinkEnding** 0x55304: the ship never sinks here (gold 0).
- **The flee exit** (sub_512A8 == 1 with every ship withdrawing, `goto LAB_00057142`). With the ship at 3.0 it cannot pass,
  as the header of the replay explains.

## Notes

- The run has no `+100 end` line: it ends with QuitToDos (the DONE click), as the captain's ending does.
- The enemy's guns are set to 0 for the rest of the run, and the ship's speed is 3.0. Both are set lines of the route; a
  real run of this fight would not show either change. The ending itself is reached by the code path that the original
  takes when the crew is 0 at the round's test.
- The sea's own no-crew test (RunVoyage, p2FB93 line 989) and the broadside's (ApplyPlayerShotDamage) both lead to the
  bankruptcy ending, not to this panel. ShowNoCrewEnding is reached only from the round's test.
