# Replays: text that the original leaves unset (complete)

These four replays pin strings that the original draws without setting them. The value is what an earlier call left on the
stack, measured on the original at the read.

| Replay | Read | Text |
|---|---|---|
| `month-255.txt` | `DrawSeaDate` 0x3853A | "0" at sea, the colour 0x30 that `FillSurfaceRect` pushed; in `UpdateTurn` the crew count's low byte (50 is "2") |
| `month-255-save.txt` | the same, after a load | "0" |
| `month-255-route.txt` | `DrawSeaMapView` 0x2ADD0 | empty at the first draw, the year at the second ("16501650"), then empty: `ceil` in `CalcPlayerMoveDelay` stores a double there |
| `boarding-surrender.txt` | `DrawBattleStatusPanel` 0x52275 | the character of the mouse row at the DONE button |

Two more such reads show a memory address as text: the month of `DrawNewsPage` (0x3A2DF) and the water level of the first
`DrawRationsScreen` with less than no water. Their glyphs come from outside the font and differ between machines. The
standalone game draws nothing there.
