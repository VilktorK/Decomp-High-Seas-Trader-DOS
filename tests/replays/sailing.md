# Replay: sailing

**Status: complete.** `tests/replays/sailing.txt` runs to `end of the replay` and arrives at Glasgow: the sea view opens
"Enter port?" (Glasgow, Neutral), YES is clicked, and the Glasgow town picture follows (`arrived`, `arrived_2`). The
route (two waypoints) keeps off land and off the coast. One warning does show: after the route the ship sails on and
is stopped by the coast beside Glasgow, so "Captain, we can't get any closer! We'll run aground!" (event 9) appears
(`sailing_1`). The ship does not run aground: it is stopped by the sea code, and the arrival follows.

## Command and result

    tools/box python3 tools/replay.py tests/replays/sailing.txt --original --functions --twice

Result: `sailing: 4922 pictures, 464500 ms: end of the replay`; `--twice` passes (the two runs give the same lines).

## Why the old run stopped, and what changed

The old route went to Bordeaux (524, 166). Its second waypoint (521, 164) was a shallows cell (250) three cells from
the port, and the straight leg before it crossed the coast. After the route, the ship kept sailing on its last heading
and met the coast (254): event 9. The arrival scan found nothing, because the ship never came within range.

The new route goes to Glasgow (port 22, cell (509, 128)). Its legs were chosen from `original/MAP.DAT` with the sea
code (below), and the arrival was checked the same way:

| Item | Value |
|---|---|
| Ship at the start (`set` lines) | cell (509, 134), fine centre (509.5, 134.5), open sea (0) |
| Waypoint 1, chart pixel (94, 81) | cell (505, 132), open sea (0); TraceSeaLine from the ship: 0 |
| Waypoint 2, chart pixel (96, 80) | cell (507, 131), shallows (250); TraceSeaLine from waypoint 1: 0 |
| Route | 172 moves (about 1 cell in 32 moves); the cells on the way are only 0 and 250 |
| Heading at the end | 1680 (north-east, 315 degrees) |
| After the route | the ship sails on at the last heading; after 44 moves its next cell is 254 and it is stopped (event 9) |
| Arrival | the ray of any column 55 to 153 hits Glasgow (code 3) within 234 to 275 steps (the limit is 320); column 104 is used |
| Port | Glasgow, nation 5 (Neutral): GetNationRelation(English, 5) = 0, not an enemy |

The chart: pixel (x, y) is cell (x + 411, y + 51), because the chart's origin is the ship's cell minus (98, 83)
(PlotCourse, asm 0x2B99D). The waypoint check (TraceSeaLine from the previous point) is the same as in SailRoute.

## What the replay does now

1. Intro, a new English captain (Drake, ship Hind), the first port, the helmsman hire, Leave Port (as before).
2. `set 0x97398 char 3` in port and at sea: no hostile ship spawns (as before).
3. Three turns at sea (`turn_3`), the cabin and its charts (as before).
4. The ship is set on cell (509, 134), fine centre (`set` lines on 0x97366, 0x9736E, 0x9736A, 0x97372).
5. COURSE, then the two waypoints at chart pixels (94, 81) and (96, 80) (`waypoints`: "Current Waypoint 3, Waypoints left
   7"), FIRST MATE (258, 104) (`first_mate`), DONE of the charts (300, 184) (`cabin_again`).
6. The cabin is left at (20, 30). This was (20, 60) at first: see "Finding" below.
7. The route runs. DONE clicks at (160, 28) and (224, 27) are repeated, in case a message waits; they do nothing else in
   the sea view. `sailing_1` (36 s after the cabin) shows event 9 after the route and the drift.
8. Arrival scan: clicks at y 65 and columns 104, 90, 120, 75, 135, 60 and 150, with DONE clicks between. The first
   click whose ray hits Glasgow opens "Enter port?" (`enter_prompt`); the later clicks at y 65 are ignored by the
   prompt (its boxes are at y 4 to 27).
9. YES (104, 16) (`arrived`), DONE clicks, `arrived_2`.

## Shots (`build/replay/sailing/<name>.png`)

| Shot | What it shows |
|---|---|
| `name`, `port`, `moved`, `menu`, `hired` | as before (checked earlier) |
| `sea_start`, `turn_3`, `cabin`, `charts` | as before |
| `course` | PlotCourse with its buttons |
| `waypoints` | "Current Waypoint 3", "Waypoints left 7": both waypoints accepted |
| `first_mate` | after FIRST MATE |
| `cabin_again` | the cabin, after the charts |
| `sailing_1` | "Captain, we can't get any closer! We'll run aground!" (event 9), 36 s after the cabin |
| `enter_prompt` | "Enter port?" with "Glasgow - Neutral - Town" in the status line |
| `arrived`, `arrived_2` | the Glasgow town picture (the port screen) |

## Event 9: what sets it

- `RunVoyage` (p2FB93, asm 0x31735 to 0x3174D): while the ship is sailing (g_isSailingUnk, 0x97399, set by
  SailRoute), it calls SetActiveEvent(9) when the cell it last tried to enter is 254, and SetActiveEvent(10) for 250.
- The sailing move (asm 0x31889 to 0x318D6) reads the cell the ship moves onto and undoes the move when that cell is
  1 to 20, 31 to 199, or 212 to 255 except 250. Cells 0, 21 to 30, 200 to 211 and 250 are not blocked. So the ship
  stops at the coast, and event 9 is the message for it.
- SailRoute (p1B10F) does not check land while it moves the ship along the route. It only checks cells 21 to 30
  (HandleSeaCellEventUnk), and at the end it steps back while the cell is 254. The route therefore has to keep off
  land and 254 by its own legs, which the replay does.
- After SailRoute returns, RunVoyage keeps moving the ship on g_playerHeading (the last route heading), one move per
  countdown, with the rule above. That drift is what met the coast beside Glasgow here (44 moves after the route). The
  arrival came after it, from a position that is still in range.

## Rules used (read from the code, and checked in the run)

- **Heading.** SailRoute (asm 0x1B72E to 0x1B7BD): heading = round(float32(atan2(dy, dx) in degrees × 57.2884) × 5.333333),
  with 360 added when negative. dx and dy are the waypoint's cell minus the ship's cell (integers). The x87 code swaps
  the two values before fpatan (`if@datan2` at 0x7142B, fxch and fpatan), so the argument order is atan2(dy, dx). 0 is
  east (+x), 480 is south (+y, down the chart). The heading is recomputed on every frame.
- **Movement.** Each move: fine X += 2 × rowStep, fine Y += 2 × colStep, from `TRIG.DAT` (1920 records of 12 bytes; the
  table at 0x9CBAC). Cell = fine >> 14. At the end of the route the fine position is snapped to the cell (`g_playerX << 8`).
- **TraceSeaLine** (p38D53, asm 0x38D53): Bresenham from the start to the end, both included; blocked by 1 to 19 and
  251 to 255 (here 254 and the land values 1, 5, 9, 13, 17); 0, 20 to 250 pass. The stop-at-port flag (0x97360) is 0.
- **Port marks.** LoadSeaMap (p31CCE, asm 0x32644) turns each 0 cell in the 4 × 4 box (x port-2 to port+1, y port-2 to
  port+1) into 21 (ports 0 to 29) or 22 (ports 30 to 59). LoadPortCoordsAndRegionTables (p33DAB) turns each port's cell
  from 1, 5, 9, 13, 17 into 3, 7, 11, 15, 19. Glasgow's cell is 3; its 4 × 4 box holds no sea cell (values 1, 3 and
  254 only), so no 21 or 22 mark is near the port. The route's cells are 0 and 250 only.
- **Port entry** (HandleSeaViewClick, p2559B). The click is at y 55 to 80 and x 1 to 318 in the sea view (RunVoyage,
  asm 0x316B3). The ray angle is g_viewHeading + x + 7 (mod 1920), with g_viewHeading = heading − 160. CastSeaRay
  (p1555D, asm 0x15C9B) steps 1/64 cell per step (rowStep 255 is 1/64 cell) for up to 1152 steps, and stops at the first
  value 1 to 20, 25 to 199 or 255. The port code must be 3, 7, 11, 15 or 19, and the step count below 320 (5 cells).
  Then GetNationRelation(player, port nation) must not be 1 (war); `g_nationRelation` (0xB04AC) is a 4 × 5 table,
  with index 5 × min + max. Glasgow's nation is 5, so the index is 10, which is in column 0 (zeroed): relation 0.
  The status line says "Neutral" in the run, which agrees.

## Finding: a sea-view click left in the mouse state

The first run (cabin exit at (20, 60)) opened "Enter port?" by itself, about 36 s after the cabin, before the scan.
(20, 60) is inside the sea-view click box (x 1 to 318, y 55 to 80), and the mouse state stayed there after the cabin
returned. When the route and the drift had brought the ship into range, RunVoyage read that position and called
HandleSeaViewClick. This is how the original works (the click box is read from the mouse state each time), so it is
kept as a finding: the cabin exit is now at (20, 30), outside the box, and the scan does the arrival.

## What is not done

- The event 9 warning after the route stays in the replay (see above). A replay with no warning would need the arrival
  scan to start within about 44 moves (about 5 s) of the route's end, which the virtual clock does not show here.
- Random close encounters (1 in 8000 per route frame, `RandomBelow(8000)`, sets g_voyageStop) could stop the route.
  None happened in the four runs (the first two, and the two of `--twice`). The replay is deterministic, so a stop would
  show in every run at the same place.

## Earlier attempts (kept for the record)

The Bordeaux route (waypoints (511, 155) and (521, 164)) reached event 9 and no arrival (see above). The first
Glasgow run (cabin at (20, 60)) arrived, through the stale click described in the finding.
