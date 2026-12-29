# Replays: a ship without water

`UpdateCrewTurn` (0x5F389) takes 10 to 15 percent of a crew count that it has not set yet: it multiplies the stack slot at
0x5F3C6 before it stores the count there. So the crew that dies depends on what an earlier call left in that slot. These
replays pin it. They are `wages.txt` with the water taken away.

| What came last in the turn | Slot | Crew lost | Replay |
|---|---|---|---|
| "Nervously, you announce" (`WarnUnpaidWages`) | 12, its saved ECX, or 0 when morale was below 5 | 1, or none | `no-water-unpaid` |
| "Now that you can afford them" | an address | all | `no-water-unpaid` |
| an event that changes goods | 4735 or 8063: the x87 control word that `__chp` pushed | all | `no-water` |
| the end of a port's event (`FinishPortEventUnk`) | 519 times the port | all, or none for port 0 | |
| no new event for slot n | 5 times n | 0 to 8 | `no-water-quiet` |
| a new event for slot n, dropped | n | 0 or 1 | `no-water-dropped` |
| a new event that stays and has no effect yet | 256 times the port or the kind of event 11 | all, or none for 0 | |
| nothing | an address | all | |

The last of these in a turn decides. The rule was checked against the original in 6000 turns with random events, and in 48
replays with chosen ones. The standalone game sets the same value with `HW_LEAVE` and `HW_LEFT` (`src/platform/hw.h`).
