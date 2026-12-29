# Replay: port-spawn-news

**Status: complete.** `RunDockmasterNews` (0x3A42B) and `DrawNewsPage` (0x3A1DB) are reached, the pictures show the
news, the file has no `peek` lines, and `--twice` passes (1979 pictures, 63800 ms: end of the replay).

    tools/box python3 tools/replay.py tests/replays/port-spawn-news.txt --original --twice --functions

## The way in (no sea)

The port's news gate is `if (!g_inPortUnk) RunDockmasterNews();` in `RunPortScreen` (p2306F.c). The flag is the port index
while the ship is docked and 0 at sea, so the news needs RunPortScreen to be entered with the flag at 0.

The port menu's "Go to Cabin" (menu case 1, y 75 to 89) makes `RunPortScreen` set `g_departurePortUnk` to the port and return.
`RunVoyage` (p2FB93.c) then runs the cabin, and on Exit Cabin it calls `RunPortScreen(idx)` again, with `idx` a local. So
the flag is read at the re-entry, after the cabin. The replay sets it to 0 while the cabin is shown:

1. Start a new English captain, the first port, open the port menu (as `start.txt`).
2. Go to Cabin (`110 82`).
3. In the cabin: `set 0xB8EDF char 0` (g_inPortUnk), and one relation for `RunDockmasterNews`: `0xB04DD char 2` (g_lastNationRelation
   at row 0 Holland, column 1 England: peace) and `0xB04AD char 1` (g_nationRelation: war). The table is `char[4][5]`, index
   5 * row + column (`data/symbols/game.csv` 0xB04AC and 0xB04DC), so these are the first cell the news loop visits: it is the one
   news item and it is news[0].
4. Exit Cabin (`20 80`): RunPortScreen runs with the flag 0, the news gate opens, and the news page shows. DONE (`206 81`).

The earlier sea approach (sailing, then a click in the sea view with a ray to the port) is not used. The note that the
ray misses the port is still unexplained; the cabin route does not need it.

## Peek results (run 1, with the peek lines, now removed)

| Address | Name | Value before the set | Value after |
|---|---|---|---|
| 0x97203 (54500 ms) | g_departurePortUnk | 23 | (not changed by the replay) |
| 0xB8EDF (54600 ms) | g_inPortUnk | 23 | 0 (55000 ms, after the set) |
| 0xB04DD (55100 ms) | g_lastNationRelation[0][1] | | 2 |
| 0xB04AD (55200 ms) | g_nationRelation[0][1] | | 1 |

The assumptions held: the port index is in the flag while docked, the cabin re-entry is armed by the departure byte, and the
two relation bytes hold the values the news needs.

## Pictures (run 1, `build/replay/port-spawn-news/`, `--functions`)

| Shot | Picture | What it shows |
|---|---|---|
| `port`, `moved`, `menu` | as `start.txt` | the port, and the port menu |
| `cabin` | picture 1519 (48557 ms, the cabin palette f5a0f415) | the cabin after Go to Cabin |
| `news` (shot at 59200 ms) | picture 1711 (screen from 56300 ms) | "The Dockmaster has news! January, 1650 / Minor hostilities between England and Holland have erupted into war!" with PREV, NEXT, DONE |
| `news_done` (shot at 64200 ms) | pictures 1971 and 1972 (64190 and 64205 ms) | Liverpool, the port's animated view with "Leave Port" under the mouse |

Picture 1584 (56200 ms) is the Exit Cabin click; 1648 (56300 ms) still has the cabin palette f5a0f415 fading out; 1712 (60200 ms)
is the DONE click, after which the port's animation is shown again.

## Run

- `--functions` with the peek lines: `1979 pictures, 64300 ms: end of the replay`. `functions.txt` lists
  `0x22820` (RunCabinScreen), `0x2306F` (RunPortScreen), `0x3A42B` (RunDockmasterNews), `0x3A1DB` (DrawNewsPage).

## Known gaps

- The first picture of the news page (1711) relies on the shot timing.
- The gold and wage lines of the old notes (the dock's UPGRADE ALL and the spawn) are not part of this route: the replay
  no longer buys or leaves port, so the spawn of a hostile ship is not in this scene any more.
