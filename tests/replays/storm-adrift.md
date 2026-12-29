# Replay: storm-adrift

When a storm wins, "We'll be blown off course!" and `UpdateStorm` (0x185F4) looks for the ship's new place. It takes random
steps of up to 24 cells, each from the last cell it tried, until it finds a sea cell that the ship can see. It does not check
the edges of the map, so it reads memory outside it, and the ship can end there. `RunVoyage` puts such a ship back on the
edge. This is a bug of the original, and it is not rare: from the sea next to Liverpool, about one storm in four leaves
the map.

What the game reads there (`src/platform/port/sea_map.c`):

- **Above and below the map** stand the columns before and after it, because `malloc` gave their memory one after another.
- **Left and right of the map** the game takes the numbers beside `g_seaMapRows` for addresses. They are small, so it reads
  the low DOS memory.
- **Where there is no memory** a PC without paging reads 255, and so does the emulator (`tools/oracle/machine.py`).

| Storm | Ship | What the search does |
|---|---|---|
| 1 | near the lower edge | one step out below the map, which is a cell of the next column |
| 2 | near the right edge | ends at column 1006 |
| 3 | near the left edge | ends at column -5 |
| 4 | near the lower edge | 45 steps, all below the map |
| 5 | near the upper edge | 6 steps, all above the map |
| 6 | next to Liverpool | 369 steps, 208 of them above the map |
| 7 | next to Liverpool | 49208 steps, up to thousands of cells away on all sides |

`lost_1` to `lost_7` show the message with its DONE button, `adrift_1` to `adrift_7` the calm sea at the new place.

## What can still differ

The standalone game puts the columns 456 bytes apart. `malloc` does so for about 98 of 100 columns; at the others one of its
blocks ends, and other data stands behind the column. Where, depends on everything that the game allocated before. Two bytes
behind each column are never set and keep what freed memory left there. In 960 random storms with the silent game's true
columns, 958 were equal, and the other two looked across such a gap.
