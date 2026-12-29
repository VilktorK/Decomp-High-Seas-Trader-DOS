# Replay: cabin

`tests/replays/cabin.txt` enters the captain's cabin from the port menu (Go to Cabin) and does the following:

1. Hovers and clicks the cabin's View Titles and Guild Ratings hotspots, and closes each screen with a click.
2. Opens View Logs and goes through each log: the Trading Log (buy and sell prices, a good row, NEXT, PREV, DONE),
   the Journal (three pages), the Events Log (empty at this point), the Crew Log (three wage steppers, DONE), and
   the Records Log (four pages, NEXT and PREV, DONE).
3. Leaves the log menu by a click on the cabin area, then Exit Cabin on the left strip, which returns to the port.

The lines up to the port menu are `tests/replays/start.txt`: intro, a new game as an English captain, the first port.

Run it:

    tools/box python3 tools/replay.py tests/replays/cabin.txt --original --functions --twice

Last result: `cabin: 3385 pictures, 212000 ms: end of the replay` (exit 0). `--twice` passed: two runs give the same
lines. The output is in `build/replay/cabin/` (`pictures.txt`, `console.txt`, `functions.txt` and a PNG for each shot).

## Shots that show the scene (`build/replay/cabin/<name>.png`)

| Shot | ms | What it shows |
|---|---|---|
| `menu` | 48300 | the port menu (the start script) |
| `cabin` | 54400 | the captain's cabin (cabin.lbm); the mouse is still on the Go to Cabin box, so the hover label reads View logs |
| `hover_titles` | 57400 | the label View Titles |
| `cabin_titles`, `titles_closed` | 61900, 66400 | View Titles: the medals screen, then the cabin again |
| `cabin_ratings`, `ratings_closed` | 70900, 75400 | Guild Ratings, then the cabin again |
| `logs_menu` | 80900 | the View Logs menu over the cabin: Trading log, Journal, Events log, Crew log, Records log, DONE |
| `trading_buy` | 88400 | Trading Log, "Buying Coffee, Page 1": the revealed ports with price, aboard, and the 15 goods, BUY and SELL |
| `trading_sell` | 92900 | "Selling Coffee": the SELL sort pressed |
| `trading_good` | 97400 | "Selling Arms": row 4 chosen (Arms highlighted) |
| `trading_next` | 101900 | "Selling Arms, Page 2": two ports on it, so 12 ports are revealed |
| `trading_prev` | 106400 | "Selling Arms, Page 1" again |
| `logs_back1` | 111900 | the log menu again after DONE |
| `journal1` | 118400 | "Journal of Drake", page 0: total wealth 5000, wealth on board 5000, in banks 0, and the national relationships |
| `journal2` | 122900 | journal page 1: relations (Spain with, France with) |
| `journal3` | 127400 | journal page 2: relations (Portugal with, Holland with) |
| `journal2b` | 131900 | journal page 1 again, after PREV |
| `logs_back2` | 137400 | the log menu again |
| `events` | 143900 | Events Log, Page 1: no lines yet (the gossip list is empty), DONE only |
| `events_next`, `events_prev` | 148400, 152900 | the same empty page: NEXT and PREV are not drawn, so these clicks change nothing |
| `logs_back3` | 158400 | the log menu again |
| `crew` | 164900 | Crew Log: apprentices 0 (wage rate 3), sailors 50 (rate 5, sailor wages 250), soldiers 0 (rate 7), helmsman None |
| `crew_wages` | 172400 | after three clicks: apprentice rate 2, sailor rate 6 (sailor wages 300), soldier rate 6 |
| `logs_back4` | 177900 | the log menu again after DONE |
| `records1` | 184400 | Records, Page 1: opening 5000, expenses and income, balance 5000 |
| `records2` | 188900 | Records, Page 2: tonnage, cargo and cannon, the cargo manifest (all 0) |
| `records3`, `records3b` | 193400, 202400 | Records, Page 3: passenger manifest, no passengers |
| `records4` | 197900 | Records, Page 4: bank accounts of five nations, balance 0 |
| `logs_back5` | 207900 | the log menu again after DONE |
| `cabin_after_logs` | 213400 | the cabin, after the log menu is left by the cabin area |
| `left_cabin` | 220900 | the port of Liverpool again (Exit Cabin), the hover label reads Enter Tavern |

## View Titles and Guild Ratings

Both screens stay until a mouse button is pressed anywhere (`ShowTitles` at 0x2C5C0 and `ShowGuildRatings` at 0x2CD8E):

    do { ... kbhit ... } while ((g_mouseLeftHeld == 0) && (g_mouseRightHeld == 0));

`cabin_titles` shows the medals screen with "Click to Exit" in a red frame and no medal (rank 0). `cabin_ratings` shows
"Peddler", Daring, Honor and Loyalty at 0, Nobility at 1, the needed values and AVERAGE NOW 0. The second click of each closes
the screen: `titles_closed` and `ratings_closed` show the cabin again.

## Game functions reached (`--functions`)

140 game functions were reached; the list is `build/replay/cabin/functions.txt`. The ones of this scene, with names
from `data/symbols/game.csv` (or the evidence files where the CSV row is missing):

| Address | Name | Role in this run |
|---|---|---|
| 0x2306F | RunPortScreen | the port, then Go to Cabin and its return |
| 0x670F6 | RunPortMenu | the port menu: Go to Cabin is the middle box |
| 0x67015 | DrawPortMenu | the port menu |
| 0x2FB93 | RunVoyage | calls RunCabinScreen(1) from the port |
| 0x22820 | RunCabinScreen | the cabin and its hotspots |
| 0x2C479 | ShowTitles | View Titles (until a click) |
| 0x2C63B | ShowGuildRatings | Guild Ratings (until a click) |
| 0x57D53 | CopyRankTitle | the title "Peddler" |
| 0x2CF5E | RunCabinLogMenu | the View Logs menu |
| 0x2CDDD | DrawLogMenu | the log menu's picture |
| 0x29D0A | ShowTradingLogPage | the log pages (page 0 to 4) |
| 0x29663 | RunPriceListScreen | Trading Log: the price list, SELL, a good row, NEXT, PREV, DONE |
| 0x29622 / 0x2964D | SortPortsByBuyPrice / SortPortsBySellPrice | the sort of the port list |
| 0x290B7 / 0x291EB | CollectPortBuyPrices / CollectPortSellPrices | the prices of the ports |
| 0x295C9 | ComparePortPrices | the sort comparison |
| 0x278F3 | DrawMarketScreen | the price list's picture |
| 0x5843F | CopyGoodName | the goods names |
| 0x5A176 | RunJournalScreen | Journal: pages 0 to 2, PREV, NEXT, DONE |
| 0x598AF | DrawJournalPage | a journal page |
| 0x597B3 / 0x59812 / 0x3574C | CopyCapturedNationName / DescribeNationRelation / GetNationRelation | the relations on the journal pages |
| 0x5A7AF | RunEventsLogScreen | Events Log, DONE (NEXT and PREV without lines) |
| 0x5A595 | DrawEventsLogPage | an events page |
| 0x5B037 | RunCrewLogScreen | Crew Log: the wage steppers, DONE |
| 0x5AAA8 | DrawCrewLogPage | the crew page |
| 0x5D815 | RunRecordsScreen | Records Log: pages 1 to 4, PREV, NEXT, DONE |
| 0x5B4F4 | DrawRecordsScreen | a records page |
| 0x60DF9 / 0x60DA6 | DrawShipPanel / LoadShipClassImageUnk | the ship panel and the class image on Exit Cabin |
| 0x37372 / 0x378C5 / 0x377E9 | DrawPanel / DrawSmallPanel / DrawTileStripUnk | the panels and the hover strip |
| 0x3672E | HandleKeyPress | the keyboard poll of each loop |
| 0x10BED / 0x10E3F / 0x11257 | UpdateSoundStream / PlayMusic / PlaySoundEffect | the music and the clicks |

Not reached, so not covered by this scene: BrowseCharts (0x2BD43), ShowWorldMap (0x22715), RunGameOptions (0x35C67),
RunRationsScreen (0x5E567) and RepairShipIfSupplies (0x2C450), which are the cabin's other hotspots.

## Notes

- A `+100 move 200 150` line right after the Go to Cabin click (during the click's 200 ms hold) made the click do
  nothing: the port menu stayed open. Without that move, Go to Cabin works. Put a move after the click's 200 ms.
- The events log was empty in this run. NEXT and PREV on it need gossip lines, which this run did not produce.
- Nothing in this scene is saved to a file, so the replay starts from the new game.
