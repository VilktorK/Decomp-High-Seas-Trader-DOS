# Replay: sighting-question

**Status: reached, with one set line that stands in for a state the run did not reach.** `tests/replays/sighting-question.txt`
runs to `end of the replay`, and the sighting question appears: "Captain, I've spotted a ship on the horizon. It appears to be
ignoring us. Should we investigate?" with YES and NO (`sighting`). YES (136 48) closes it (`after_yes`). `AskInvestigateShip`
(0x4FB37) is reached, and `UpdatePassingShip` (0x50BC2) calls it.

The run is not a pure play-through: `set 0x9733B char 1` (g_inVoyageLeg) is set by hand (see "Finding: the leg flag").

## Command and result

    tools/box python3 tools/replay.py tests/replays/sighting-question.txt --original --twice --functions

Result: `sighting-question: 2712 pictures, 129515 ms: end of the replay`. With `--twice` a difference would print
"two runs give different lines" instead; it did not.
Output: `build/replay/sighting-question/` (`pictures.txt`, the shots as PNG, `console.txt`, `functions.txt` with 161 entries).

## The scene

| Item | Value | Why (code) |
|---|---|---|
| Route | the route of `sailing.txt` to Glasgow: start (509, 134), waypoints (505, 132) and (507, 131), FIRST MATE | the leg that sails the course (`SailRoute`, 0x1B58B) |
| Helmsman | hired, as in `sailing.txt` | Leave Port asks for one |
| Turns at sea | not played (`sailing.txt` plays three, 250 s) | the sighting needs only the leg; the cabin and charts run with no voyage frame |
| Passing ship | slot 0, merchant (shipType 2), nation 1 (England, the player's own) | `GetNationRelation` 0: no combat |
| Its cell | (502, 130), centre; MAP.DAT code 0 (open sea) | 8 cells from the start (509, 134): `d` = round(sqrt(7² + 4²)) = 8 |
| Its course | heading sector 3, headingFine 240; target (505, 133) | 3 cells on, south-east, as in `hailing.txt` |
| Sighting flags | `sightingPendingUnk` 1 (0xAFEC0), `useAltSpeedUnk` 0 (0xAFD53) | the two gates of `UpdatePassingShip` (0x50BC2) |
| Combat | `combatSlotUnk` -1, `isPirate` 0, `progressUnk` -1 | no sailing at the player, no combat |
| Leg flag | `g_inVoyageLeg` 1 (0x9733B), by `set` | the third gate; see "Finding: the leg flag" |
| Hostile counter | 3 (0x97398, `g_activeShipCount`) | no spawn, as in `sailing.txt` |

`UpdatePassingShip` (decompiled, `p4FF39`): with `d` < 12, the question is asked when `g_inVoyageLeg` is 1,
`sightingPendingUnk` is 1 and `useAltSpeedUnk` is 0; the flag is cleared first, so the question comes once. A YES sets
`g_voyageStop` (0x97339, the `_2_1_` byte of `g_waveVariantUnk`), which ends the leg.

The merchant is set at one time with `shipType` last (as in `hailing.md`). It is set at 119.9 s, while the route runs.

## The panel (`AskInvestigateShip`, `p4EC20`)

- Text: "Captain, I've spotted a ship on the horizon." / "It appears to be ignoring us. Should we" / "Investigate?"
- YES box: x 113 to 159, y 41 to 55 (`0x70 < x < 0xa0`, `0x28 < y < 0x38`): returns 1.
- NO box: x 161 to 207, y 41 to 55 (`0xa0 < x < 0xd0`): returns 0.
- The click 136 48 is YES. Both boxes were read from the code.

## Shots (`build/replay/sighting-question/<name>.png`)

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu`, `hired` | 26 000 to 77 300 | as in `sailing.txt` |
| `sea_start` | 92 600 | the sea after Leave Port |
| `cabin`, `charts` | 97 600, 103 600 | the cabin; the charts |
| `course` | 109 900 | PlotCourse with its buttons |
| `waypoints` | 113 900 | "Current Waypoint 3", "Waypoints left 7" |
| `first_mate` | 117 900 | the sea view, with "Captain, we can't get any closer! We'll run aground!" (event 9) |
| `dismissed` | 119 400 | the same sea after the click at (160, 28) (the message stays) |
| `sighting` | 122 900 | **the sighting panel**: "Captain, I've spotted a ship on the horizon...", YES and NO |
| `after_yes`, `after_yes_2` | 126 400, 129 400 | the sea after YES (the event-9 message is still on the screen) |

## Functions reached (`build/replay/sighting-question/functions.txt`, 161 entries)

The question: `AskInvestigateShip` 0x4FB37 (`p4EC20`), called by `UpdatePassingShip` 0x50BC2 (`p4FF39`).

Sea and ship: `RunVoyage` 0x2FB93, `UpdateSeaFrame` 0x1A0F7, `UpdateHostileShips` 0x18365, `TickHostileShip` 0x517B3,
`UpdatePassingShip` 0x50BC2, `MoveShip` 0x4FF39, `CalcShipMoveDelay` 0x15292, `AssignShipCrew` 0x4DF11, `SettleShipGold`
0x18D64, `SailRoute` 0x1B58B, `AdvanceVoyageTick` 0x1B38F, `CheckUnchartedEventUnk` 0x19FE3, `SetActiveEvent` 0x3840D,
`DrawEventMessage` 0x37BB3, `TraceSeaLine` 0x38D53, `DrawVisibleObjects` 0x1555D, `DrawSeaMapView` 0x2A897, `PlotCourse` 0x2AFAE.

Panel: `AskInvestigateShip` 0x4FB37, `DrawPanel` 0x37372, `DrawSmallPanel` 0x378C5, `PlayDigiClip`-family 0x66DDC (speech
library, `pv40.raw`), `CloseSoundStream` 0x10C47, `UpdateSoundStream` 0x10BED, `HandleKeyPress` 0x3672E.

Cabin and charts: `RunCabinScreen` 0x22820, `BrowseCharts` 0x2BD43, `DrawSeaButtons` 0x2BC3A, `DrawCourseButtons` 0x2AE65.

## Finding: the leg flag

Without the `set 0x9733B` line, the merchant was processed (`TickHostileShip` 0x517B3, `UpdatePassingShip` 0x50BC2,
`MoveShip` 0x4FF39 are reached) and the question never came. The distance (8), `sightingPendingUnk` and `useAltSpeedUnk` were
all set. The one gate left is `g_inVoyageLeg`, so **the leg was not running** when the merchant was checked. That is an
inference from the code path. I did not read memory to confirm the flag's value.

What I saw of the leg: `SailRoute` (0x1B58B) and `CheckUnchartedEventUnk` ran (so the leg started), the ship's horizon did not
change after FIRST MATE (`first_mate`, `dismissed`, `sighting`, `after_yes` show the same coast), and the message "we can't get
any closer" (event 9) was up from 3 s after FIRST MATE. `sailing.txt` shows the same message at the same point (its
`first_mate` picture matches), and its route went on to Glasgow. `UpdateSeaFrame` runs the uncharted check
(`CheckUnchartedWaters`, 0x19E46) every 25 to 74 frames, and that check is not reached in this run (the sailing run reaches
it in its turns). So the sea loop ran few frames here: the leg ended or stalled early in this run, and I do not know why. The most likely causes are a stop set by an event during the leg (`g_voyageStop` is set by encounters,
the uncharted check and the crew functions), or a difference in state from the three turns this file leaves out. A test
with the turns, as in `sailing.txt`, would tell which.

The `set 0x9733B char 1` line gives the state that the question needs: the leg under way. The question then comes at the
next tick, as the code says. The state is set by hand, so a comparison with the standalone game must set it there too.

## Other findings

- **Event 9 at FIRST MATE.** "Captain, we can't get any closer! We'll run aground!" is up from the start of the route. It is
  not a DONE box: clicks at (160, 28) (the box of `sailing.md`) do not close it, and the picture stays until the sea moves on.
  Its clicks do nothing to the sighting, so the replay does not need them. The click at (160, 28) (`dismissed`) is kept, since
  it was harmless.
- **Uncharted-waters message.** Not seen in this run. Its DONE box is x 137 to 182, y 41 to 54; the click at (160, 47) is kept in
  case it appears. It is outside both boxes of the sighting panel.
- **The cabin exit is not needed.** FIRST MATE opens the sea view itself, so the charts' DONE (300, 184) and the cabin exit
  (20, 30) of `sailing.txt` do nothing here, and were removed. The shot `cabin_again` of `sailing.txt` shows the sea view too.

## What is not done

- The question's NO branch (returns 0) is not recorded; the scene only needs YES.
- The leg's early end is not explained (see "Finding: the leg flag").
