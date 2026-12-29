# Replay: charting

`tests/replays/charting.txt` is a new English captain in Liverpool who goes to the charthouse and buys two of the
seven charts the port offers (after one NO), goes to the cabin of the port and looks at the world map, leaves the
port, and at sea opens the cabin, browses the charts (the port list of the revealed ports, then the world map, which
sets the view with a left click), and leaves the cabin. The lines up to the port menu are `tests/replays/start.txt`.

Run it:

    tools/box python3 tools/replay.py tests/replays/charting.txt --original --twice --functions

Result: `charting: 4741 pictures, 189614 ms: end of the replay`. `--twice` passed (the two runs give the same lines).
The output is in `build/replay/charting/`; each shot is
`build/replay/charting/<name>.png`.

## Shots that show the scene

Picture numbers are the last picture of `pictures.txt` at or before the shot's millisecond.

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name`, `port`, `moved`, `menu`, `back` | 26000 to 51400 | 497 to 1646 | the intro, the new captain, the port and its menu, and the port again (the start script) |
| `charthouse` | 58900 | 1879 | the charthouse of Liverpool: the world map with the offered charts outlined, "Chart 1/7 Western Europe" selected, COST 190, Funds 5000, Helmsmen 1 |
| `buy_prompt` | 63400 | 1882 | "Are you sure?" with YES and NO, after BUY |
| `declined` | 67900 | 1885 | after NO: nothing bought, Funds 5000, no chart outlined as owned |
| `buy_prompt2` | 72400 | 1888 | the question again |
| `bought1` | 76900 | 1891 | Western Europe bought: Funds 4810, 6 charts offered, the selection moves to "American Colonies Chart 6/6" |
| `next1` | 81400 | 1894 | NEXT wraps around to "Far East Chart 1/6" |
| `buy_prompt3` | 85900 | 1897 | the question for Far East |
| `bought2` | 90400 | 1900 | Far East bought: Funds 4620, "American Colonies Chart 5/5" selected |
| `left_charthouse` | 97900 | 2420 | DONE: back in the port of Liverpool |
| `menu2` | 105400 | 2528 | the port menu (Leave Port, Go to Cabin, Return to Port) |
| `cabin` | 112900 | 2657 | the captain's cabin in port (the "View logs" label shows because the mouse rests on that hotspot) |
| `worldmap` | 120400 | 2785 | the world map from the port's cabin: "Right click to cancel", the owned charts outlined with their age (0) |
| `cabin_back` | 125900 | 2913 | after the right click: back in the cabin |
| `left_cabin` | 133400 | 3435 | Exit Cabin: back in the port |
| `menu3` | 140900 | 3543 | the port menu before leaving |
| `leaving` | 145400 | 3545 | "You do not have a helmsman. Are you sure you want to leave the port?" with YES and NO |
| `sea` | 146500 | 3680 | the sea after leaving, with the CABIN button in the panel |
| `sea_cabin` | 150000 | 3813 | the cabin at sea |
| `browse` | 156500 | 3815 | Browse charts at sea: the chart window of the sea map, and the buttons WORLD, COURSE, LIST and DONE |
| `port_list` | 162000 | 3818 | the revealed ports sorted by name (Amsterdam to Tangiers, 15 names, among them Macao, Rangoon and Singapore), CANCEL |
| `browse_list` | 167500 | 3821 | after CANCEL: back in Browse charts |
| `sea_world` | 173000 | 4463 | WORLD from Browse charts: the world map, a left click sets the view |
| `browse_moved` | 178500 | 4591 | after the left click at (150, 100) on the world map: the chart window has moved to the place picked there |
| `cabin_sea` | 184000 | 4594 | after DONE: back in the cabin at sea |
| `sea_after` | 189500 | 4739 | Exit Cabin: back at sea, the run ends at 189614 ms |

## Game functions reached (`--functions`, 153 in `build/replay/charting/functions.txt`)

Charthouse and charts (part p217DE, p2055F):

| Address | Name | Role in this run |
|---|---|---|
| 0x21AF0 | RunCharthouse | the charthouse loop: PREV, NEXT, BUY, DONE |
| 0x2055F | DrawCharthouseScreen | the charts, COST, Funds, Helmsmen, the buttons |
| 0x20ACD | DrawAreYouSurePrompt | the "Are you sure?" panel |
| 0x20BA2 | ConfirmBuyChart | the purchase: YES buys, NO leaves it |
| 0x21F25 | GeneratePortCharts | the 7 charts that Liverpool offers, the helmsman count |

World map, cabin and browse charts (p217DE, p22820, p2BD43, p2A09C, p2A897):

| Address | Name | Role in this run |
|---|---|---|
| 0x22820 | RunCabinScreen | the cabin in port and at sea |
| 0x22543 | ShowWorldMap | the world map (from the port cabin, and WORLD of Browse charts) |
| 0x2BD43 | BrowseCharts | the sea chart with its buttons |
| 0x2BC3A | DrawSeaButtons | the WORLD, COURSE, LIST, DONE buttons |
| 0x2A897 | DrawSeaMapView | the 196 by 200 chart window |
| 0x2A547 | ShowPortInfoAt | the port panel of the selected port (called by BrowseCharts) |
| 0x2A09C | RunPortListScreen | the revealed ports, CANCEL |
| 0x29EF2 | DrawPortListPage | one page of the port list |
| 0x5A4FF | BuildRevealedPortList | the names of the revealed ports |
| 0x5A4E5 | ComparePortNames | the sort of the list |

Port and sea (shared with the other scenes): `RunPortScreen` 0x2306F, `RunPortMenu` 0x670F6, `RunVoyage` 0x2FB93,
`SetupStartingChart` 0x35478, `StartNewGame` 0x32FA2, `RunGame` 0x31F23.

The full list is in `build/replay/charting/functions.txt`.

## Not covered

- **Funds short.** `ConfirmBuyChart` shows "Sorry, you haven't the funds" when the gold is below COST (190 here).
  The run never reaches it: the gold is 5000 after the new game and only two charts (380) are bought. Reaching it
  needs a long spend first (the market scene spends gold on goods), so it is not in this run.
- **HIRE** (`HireHelmsman` 0x217DE, `ConfirmHireHelmsman`): not reached. `sailing.txt` covers it.
- **COURSE** (`PlotCourse` 0x2AFAE): not reached. `Browse charts` has COURSE at x 235 to 264, y 178 to 191.
- **The port panel.** A click on the chart window (`ShowPortInfoAt` on a port icon) is not in this run; the function
  is reached from `BrowseCharts` only.
- **Owned chart already in the list.** Whether the port offers a chart that is already owned is not checked.

## Timing and the sea

- The cabin at sea is clicked 1.5 s after the leave YES (the `sea` shot is at 146.5 s, the click at 147 s, `sea_cabin`
  at 150 s). No gunport warning came in the run. The sea was on screen for about 6 s in total (145.5 to 147 s and
  185.5 to 189.6 s); the sailing scene's warning comes about 7 s after leaving, so this run does not test that.
