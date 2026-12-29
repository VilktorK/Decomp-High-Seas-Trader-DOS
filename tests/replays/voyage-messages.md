# Replay: voyage-messages

**Status: complete.** `tests/replays/voyage-messages.txt` runs to `end of the replay`, and the two runs of `--twice` give the
same lines. All six target functions are reached, and each has its picture (below).

## Command and result

    tools/box python3 tools/replay.py tests/replays/voyage-messages.txt --original --functions --twice

Result: `voyage-messages: 2961 pictures, 177006 ms: end of the replay`. The summary line is the second run's; a
mismatch would print `two runs give different lines` instead. Output: `build/replay/voyage-messages/` (`pictures.txt`,
the shots as PNG, `console.txt`, `functions.txt`).

## The scene

The start is `sailing.txt` up to `sea_start`: the intro, a new English captain (Drake, the ship Hind), the first port, a
helmsman hired, Leave Port. The sea is then used in five steps, with `set` lines for the rare states:

| Step | Lines (in the file) | What it shows |
|---|---|---|
| 1. Rations and complaint at the first turn | `set g_player.rum 0`, `set g_player.morale 20`, `set g_turnTicks 4999` | ShowCurrentRationsMessage, then ShowCrewComplaintMessage |
| 2. Mutiny warning at the 2500 roll | `set g_player.morale 10`, `set g_turnTicks 2499`, then morale 20 | ShowMutinyMessage (the roll missed) |
| 3. Helm click | `click 110 160` | PlayCurrentSound(0x10), sound off |
| 4. Uncharted waters (a leg) | the 20 chart levels at `0xB8BB0` set to 0, then FIRST MATE | WarnUnchartedWaters (the leg stops at the chart check) |
| 5. Short crew (a second leg) | apprentices, soldiers and sailors set to 0, then FIRST MATE | WarnShortCrewForSails (event 0x6B on the first step) |

Each step is a stored picture (shots, time in ms from the start of the replay):

| Shot | ms | What it shows |
|---|---|---|
| `sea_start` | 92 600 | the sea after Leave Port, before the sets |
| `rations` | 95 100 | "You do not have enough supplies to meet your current rations!", DONE at (200, 20) |
| `complaint` | 97 600 | "Your first mate reports that there are complaints among the crew...", DONE at (200, 40) |
| `mutiny` | 103 100 | "Your first mate is alarmed. There is open talk of mutiny among the crew...", DONE at (200, 50) |
| `helm` | 107 600 | the sea after the helm click (no message) |
| `cabin`, `charts`, `course`, `waypoints` | 112 600 to 128 900 | the cabin, the charts, PlotCourse, the two waypoints (as sailing.txt) |
| `first_mate` | 133 400 | after FIRST MATE: the first leg (the uncharted one) starts |
| `uncharted_a` | 144 400 | "Captain, do you know where you're going? The crew thinks it unwise to traverse uncharted waters.", DONE |
| `uncharted_b` | 148 400 | the same message (taken 4 s later) |
| `cabin_2`, `charts_2` | 158 400, 163 400 | the cabin and the charts again, for the second leg |
| `short_crew` | 172 400 | "We don't have enough crew to raise full sails!", DONE at (136, 30) |
| `sea_end` | 176 900 | the sea after the DONE, no message |

## Functions reached (`build/replay/voyage-messages/functions.txt`, 171 functions)

The six targets: `ShowCurrentRationsMessage` 0x5EC8E, `ShowCrewComplaintMessage` 0x5ED14, `ShowMutinyMessage` 0x5EE3B,
`WarnUnchartedWaters` 0x5F0CA, `WarnShortCrewForSails` 0x5F16C, `PlayCurrentSound` 0x1109C. All reached (once each in the
listing).

The chain that calls them: `UpdateCrewTurn` 0x5F389, `ClampRationLevels` 0x5E34C, `RollMutiny` 0x5FAC8,
`CheckUnchartedEventUnk` 0x19FE3, `SailRoute` 0x1B58B, `RunVoyage` 0x2FB93, `UpdateSeaFrame` 0x1A0F7, the turn update
0x672CE, `CheckUnchartedWaters` 0x19E46, `WaitForDoneButton` 0x3B7A7, `AdvanceVoyageTick` 0x1B38F, `HandleSeaViewClick`
0x2559B, `CastSeaRay` 0x15C9B, `RunPortScreen` 0x2306F.

Not reached: `ShowMutiny` 0x5EF03 (the roll missed), `ConfirmQuitToDos` 0x1D901, `ShowNoCrewEnding` 0x5504C (only in combat).

## How each message is reached (from the code, and checked in the run)

- **Rations (ShowCurrentRationsMessage).** UpdateCrewTurn calls ClampRationLevels, which returns nonzero when a stock is
  below its level times the crew, halved (`g_player.rum < g_player.rumRation * crew / 2`). With the rum stock at 0 and the rum level at
  2, the level falls to 0 at the first clamp, and not sailing shows the message at once (`g_inVoyageLeg` = 0).
- **Complaint (ShowCrewComplaintMessage).** After the rations change the morale (rum level 0: -2), UpdateCrewTurn shows the
  complaint when morale is 11 to 26. Morale 20 becomes 18. (Queued as event 0x65 while a leg sails; not used here.)
- **Mutiny warning (ShowMutinyMessage).** RollMutiny (2500 frame) does nothing above morale 10. At 10 it rolls
  `RandomBelow(100) + 1 < (11 - 10) * 10`, a mutiny at 9 per cent. The run's roll missed (ShowMutinyMessage shown, ShowMutiny
  not reached). Morale is set back to 20 afterwards.
- **Uncharted waters (WarnUnchartedWaters).** CheckUnchartedEventUnk (a chart check of SailRoute, every 25 to 74 steps)
  finds no owned chart over the cell when all 20 `g_player.chartLevel` ints (0xB8BB0 to 0xB8BFC) are zero. It sets event 0x6A
  (when `g_unchartedEventUnk` is 0) and sets the leg's stop flag, so the leg ends and RunVoyage shows the message.
  CheckUnchartedEventUnk also lowers morale by 5 on each check in uncharted water (here 20 to 15).
- **Short crew (WarnShortCrewForSails).** SailRoute checks each step: apprentices + 2 x (sailors + soldiers) below the
  class's sail-crew byte (0xAFCA4 + class x 22, top byte) raises event 0x6B once per leg (`g_crewShortUnk`). With
  all three counts at 0 the first step of the leg raises it.
- **Helm (PlayCurrentSound).** A click in x 99 to 122, y 135 to 181 of the sea screen (the left helm) calls
  `PlayCurrentSound(0x10)` and turns the course by 2. The body returns at once with sound off (the replay runs with sound
  off, so the function is only entered).

## Deviations and findings

- **One sailor is kept after the short-crew warning.** The first run set the three counts to 0 and kept them so. The
  sea loop (RunVoyage) then showed "None of your crew are alive!" at once after the DONE (`WaitForDoneButton` in the sea
  loop, `ReplaceLostShip` after it), and the replay ended in the sea with that message. The file now sets the sailors to 1
  while the short-crew warning waits (before its DONE click), so no crew-replacement message follows. The crew count
  before the zeroing was not read, so it is not restored: the scene's later state (one sailor, no soldiers or
  apprentices) differs from the original.
- **All 20 chart levels are zeroed** (a shortcut for "no owned chart over the cell"). The zeroing comes before the first
  FIRST MATE, so the charts screen of the second leg (`charts_2`) is drawn with the zeroed table. I did not check what
  that screen shows.
- **DONE positions.** The message boxes are placed by their top-left corner (WaitForDoneButton x, y): rations (200, 20),
  complaint (200, 40), mutiny (200, 50), uncharted (136, 40), short crew (136, 30). The clicks inside them dismissed each
  message (the run went on past each one).
- **The sea click in the drift.** The clicks at (160, 28) before the second leg are DONE clicks for any sea message that may
  wait. Above the sea band (y 55 to 80), they do nothing else.

## What is not done

- The helm body's effect is not verified beyond the call (sound is off in the replay).
