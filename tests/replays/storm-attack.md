# The storm attack (tests/replays/storm-attack.txt)

**Status: complete.** RollStormAttack (0x18B64) is reached, the file has no `peek` lines, and `--twice` passes.

Run: `tools/box python3 tools/replay.py tests/replays/storm-attack.txt --original --twice --functions`
Result: `storm-attack: 2162 pictures, 99102 ms: end of the replay`. `--twice` printed no "two runs give different lines".
Output: `build/replay/storm-attack/` (pictures.txt, the shots as PNG, console.txt, functions.txt, 155 entries).

## What the run does

1. The intro, a new English captain, and the first port (the lines of `start.txt`).
2. Leave Port, then YES to "leave without a helmsman" (the sail stays down). `set 0x97398 char 3` (no hostile ships).
3. The cabin and its charts; the ship is set on cell (509, 134), open sea west of Liverpool; COURSE; two waypoints,
   (505, 132) and (507, 131).
4. **The storm state is set on the course screen, before FIRST MATE:** `0x97412` 0, `0xB8EC1` 509, `0xB8EC5` 134,
   `0xB8EC0` 1 (g_encounter.active), `0x97377` 1 (g_stormActive), `0x97416` 351 (g_stormRollCountUnk).
5. FIRST MATE. The route leg runs from that click, and its first tick calls RollStormAttack with the flag set.
6. Shots of the storm sea, the lost-control box, its DONE clicks at (160, 38), and the sea after them.

## Why the earlier version failed

The old run set the storm state after the cabin was left, and the leg had already run. **FIRST MATE starts the leg at
once**: RunVoyage calls SailRoute from the click (p2FB93.c:467, `g_routeRequested`), not from the cabin door. In the
old run the ship had sailed both waypoints by the time the set lines came, and ResetRoute cleared g_hasRoute at the end
of the route. So the flag was written when no leg was running, and nothing ever read it.

Evidence (one exploration run, peeks removed afterwards). At the set (88.9 s, after FIRST MATE at 81.8 s):
`g_routeRequested` 0, `g_hasRoute` 0, `g_inVoyageLeg` 0, `g_voyageStop` 0, `g_voyageEvent` -1, `g_isSailingUnk` 1, and the
player's cell X 507. The flag `g_encounter.active` read 1 but no leg ran after it. On the sea the ship then sailed on, and
`RunVoyage` set event 9 "Captain, we can't get any closer! We'll run aground!" (p2FB93, the sea frame; text in p37BB3
case 9). `RunVoyage` sets it at p2FB93.c:801 when the sailing ship's next cell is 254 (cellCode 0xfe). The fix is therefore timing, not a clear: set the state before the click that starts the leg.

## Shots and picture numbers (`pictures.txt`, the last picture at or before each shot)

| Shot | Picture | Time | What it shows |
|---|---|---|---|
| `name` | 497 | 26.0 s | the captain's name |
| `port` | 1033 | 36.1 s | the first port |
| `moved` | 1439 | 42.2 s | the port after the space |
| `menu` | 1454 | 48.3 s | the port menu |
| `leaving` | 1456 | 57.3 s | leaving port |
| `sea` | 1602 | 60.4 s | the sea after leaving port |
| `cabin` | 1737 | 65.5 s | the cabin |
| `charts` | 1739 | 71.5 s | the charts |
| `course` | 1742 | 77.8 s | the course screen |
| `waypoints` | 1746 | 81.8 s | two waypoints set, FIRST MATE offered ("Current Waypoint 3") |
| `first_mate` | 1940 | 85.0 s | **the storm sea** (dark sky and water, the storm palette), 3 s after FIRST MATE |
| `after_roll` | 1964 | 88.0 s | the storm sea; the lost-control box was not yet up (see below) |
| `after_lost` | 2117 | 94.0 s | the calm sea after the DONE clicks |
| `after_3` | 2159 | 99.0 s | the calm sea, no message |

The lost-control box ("Captain, we've lost control of the ship! We'll be blown off course!", DONE at (160, 38), box x 136
to 184, y 30 to 46) is not in any shot of this run. `after_roll` (88 s) shows the storm sea without it, and `after_lost`
(94 s) shows the calm sea without it, after the DONE clicks at 89 s and 91 s. The box's own time was not recorded.
An earlier version of this replay (its DONE clicks and `after_roll` about 0.5 s later) showed that box with its DONE button in `after_roll`.
To put the box in a shot, add a `shot` between the first_mate shot and the first DONE click, and re-run.

## Functions reached (`functions.txt`, 155 entries)

Storm and attack: **`RollStormAttack` 0x18B64** (line 147, reached on the first tick of the leg, between SailRoute and
AdvanceVoyageTick), `UpdateStorm` 0x185F4, `UpdateSeaFrame` 0x1A0F7.

Voyage: `SailRoute` 0x1B58B, `AdvanceVoyageTick` 0x1B38F, `RunVoyage` 0x2FB93, `TraceSeaLine` 0x38D53,
`ResetRoute` 0x2AE0F (from the COURSE screen).

The full list is in `build/replay/storm-attack/functions.txt`.

## What the code shows (for the roll)

- RollStormAttack counts its calls in `g_stormRollCountUnk` (0x97416). With `g_stormActive` set and the count above 350,
  the first call resets the count and applies the morale and crew damage. Then it draws `RandomBelow(100)` against
  `skill + 25` for the sail damage (only while sailing), and against `dist * 10 + skill + 45` for the lost-control result.
- `skill` is `g_player.helmsmanSkill >> 1`, so with no helmsman it is 0. With the encounter at the ship's own cell,
  `dist` is 0, and the lost-control threshold is 45: a lost control in 54 of 100 calls. The test is
  `RandomBelow(100) > dist*10 + skill + 45`.
- The leg's encounter draw: `RandomBelow(3000) == 1` clears `g_encounter.active` on a tick, before RollStormAttack.
  That is a 1-in-3000 chance per tick, and the run did not hit it.
