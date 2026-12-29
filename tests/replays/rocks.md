# Replay: rocks and a sandbar

**Status: finished.** `tests/replays/rocks.txt` runs to `end of the replay`, `--twice` passes (both runs give the same
`pictures.txt`), and the file has no `peek` lines.

    tools/box python3 tools/replay.py tests/replays/rocks.txt --original --twice --functions
    last result: rocks: 3100 pictures, 147307 ms: end of the replay (exit 0)

## Pictures (shot names in build/replay/rocks/)

- **"We've hit rocks!"** (event 2, the box is drawn by the sea view): `rock_box_200`, `rock_box_250`, `rock_box_300`,
  `rock_box_350`, `rock_box_400`. The drift re-rolls the rock once more, so the box comes back in `rock_box_1000`,
  `rock_box_1050`, `rock_box_1100`. `rock_box_250` and `rock_box_350` were checked by eye. The other shots were checked by
  a panel brightness test that matched those two.
- **"We've hit a sandbar!"** (event 3): `sandbar_box_200` to `sandbar_box_400` (`sandbar_box_250` checked by eye), and again
  `sandbar_box_1000` to `sandbar_box_1100`.
- No box: `rock_box_100` and `rock_box_150` (the chart is still on screen, with the route panel), and `rock_box_450` to
  `rock_box_600` and `rock_box_1150` onward. The sandbar shots follow the same pattern.
- The course, the waypoints and the cabin are in `course`, `waypoints`, `cabin`, `charts`, `course_2`, `waypoints_2`.

## Functions reached (functions.txt of the `--twice` run)

SailRoute (0x1B58B), AdvanceVoyageTick (0x1B38F), TraceSeaLine (0x38D53), RunVoyage (0x2FB93), HandleSeaCellEventUnk
(0x2D2A0), SetActiveEvent (0x3840D), DrawEventMessage (0x37BB3), UpdateSeaFrame (0x1A0F7).

## What was wrong, and the fix

A diagnostic run (the same course with peeks, run once and then removed) found the gates in this order.

1. **Waypoint**: accepted. `g_hasRoute` (0x973B2) goes 0 to 1 after the waypoint click, and route point 2 is the rock cell.
   Route record 1 already held the ship's cell (509, 134), so no set on it is needed. Not a gate.
2. **Zone arrival, roll and box**: the ship reaches the zone cell. At 210 ms after FIRST MATE the ship is in cell 141 and
   `g_eventType` (0x971FF) is 2, with the timer (0x97200) at 12. The counter (0x9742F) had stood at 20, rolled to 0 and
   counted one. The sandbar does the same at (508, 140), with `g_eventType` 3. The rolls work.
3. **Box lifetime**: the box is drawn only in the sea view, for 15 sea frames. Its timer ran 12, 1, 0 at 210, 403 and 614 ms
   after FIRST MATE. The route runs on the chart screen, so the box is on screen only from about 200 to 500 ms. The earlier
   shots were taken at the cabin exit, 8 s later, when the box had gone. This was the reason no box showed, not a gate
   that was closed.
4. **Overwrite (the gate that was wrong in the old course)**: the old course's `first_mate` shot showed event 10, "the water
   is getting very shallow". The drift after the stop went west from the rock at (505, 131) onto (503, 131), which is 250
   in MAP.DAT. The new cells drift over sea: south from (509, 141) through (509, 142 to 166), and south-south-west from
   (508, 140). All these cells are 0 in MAP.DAT. In the diagnostic run `g_eventType` took only the values -1, 2 and 3, so
   no 250 or 254 event overwrote a box. The fix is the choice of cells, with no `set` line on the event.
5. **Re-roll by drift**: the ship stays in the zone cell for about 1 s of free sailing, and each tick there adds one to the
   counter. At 21 it rolls again, which shows the box at about 1000 to 1100 ms.
6. **Counter width**: `set 0x9742f int 20` writes 4 bytes, but the counter is 2 bytes (the next global, at 0x97431, is 3
   bytes). The replay now uses `set 0x9742f short 20`.

## Course in rocks.txt

- Course 1: the rock is cell (509, 141), 7 cells south of the ship at (509, 134). The waypoint is chart pixel (98, 90),
  because COURSE centres the chart on the ship.
- Course 2: the sandbar is cell (508, 140), from the same start (509, 134). The waypoint is chart pixel (97, 89).
- The skill byte is -100 (0xB8B1A), so both rolls always hit. The counter is set to 20 before each zone cell.
- The three turns at sea (about 250 s of game time) are gone: the ship is placed after the charts, so no sea time is needed.
- Hostile ships are kept away by the counter `set 0x97398 char 3`.

## Earlier record

The old course ran to Glasgow, with the rock at (505, 132) and the sandbar at (507, 131). Its `first_mate` picture showed
event 10 from the shallows (250) right after the stop, and its later pictures showed event 9 from the coast. The
waypoint was accepted there too.
