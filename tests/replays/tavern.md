# Replay: tavern

**Status: the talk and the news are covered; one news source is set, not played.** `tavern.txt` enters the tavern of
Liverpool from the port, talks to the passenger, opens the bartender's menu and reads the gossip: first the quiet case
("Everything's quiet, Captain."), then the news. The news is put in the state that `ShowGossipScreen` reads with timed
`set` lines in the tavern, because a sea turn that makes news cannot be reached from port yet (see "What is missing").
The run then covers SPEND MONEY (NO, then YES) and leaves.

`tavern.txt` begins with the lines of `start.txt` (intro, new game as an English captain, the first port).

## Command

    tools/box python3 tools/replay.py tests/replays/tavern.txt --original --twice --functions

Last result: `tavern: 2329 pictures, 171200 ms: end of the replay`. `--twice` passed. The output is in
`build/replay/tavern/`. Each shot below is `build/replay/tavern/<name>.png`.

## Shots that show the scene

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu`, `back` | 26000 to 51400 | the intro, the port and its menu, and the port again (the start script) |
| `tavern` | 56900 | the tavern: the bar, the bartender, the sailor, the passenger on the left, "Approach passenger" under the mouse |
| `tavern_later`, `tavern_later2` | 59900, 62900 | the same picture: nothing moves without input (see "Animation") |
| `passenger` | 68400 | the passenger's talk: "I'm offering 150 gold to take my cargo to Marseilles. Have you got room aboard your ship for another 20 tons of Tobacco?" with YES and NO |
| `passenger_no` | 72900 | after NO: the tavern again, the offer is left open |
| `bartender` | 78400 | "What'll it be, captain?" with GOSSIP, SPEND MONEY and DONE |
| `gossip` | 83900 | the quiet case: "Everything's quiet, Captain." with DONE |
| `gossip_done` | 88400 | DONE: the bartender's menu again |
| `news_one` | 95000 | one event (slot 0), two lines: "Storms in North America affect Tobacco." with DONE. Two entries, so `d02.raw` plays |
| `news_one_done` | 99500 | DONE: the bartender's menu again |
| `news_page1` | 109600 | page 1 of 24 entries: the storm, "Locusts in the West Indies affect Sugar.", "Disease affects Coffee and Cotton / in Africa.", "Good harvests of Tea reported in / The Far East.", "Pirates are raiding Boston!"; DONE and NEXT (no PREV) |
| `news_page2` | 114100 | page 2: "Guadeloupe is under attack!", "Storms in the Mediterranean affect Silk / and Spices.", "Locusts in Africa affect Opium / and Grain.", "Disease affects Tobacco in the Mediterranean.", "New York is now a French port."; PREV, DONE and NEXT |
| `news_page3` | 118600 | page 3: "The population of Marseilles has grown! / It is now a City.", "The population of Lisbon has declined. / It is now a Settlement."; PREV and DONE (no NEXT) |
| `news_page2_again`, `news_page1_again` | 123100, 127600 | PREV from page 3, then PREV from page 2: the same pictures as `news_page2` and `news_page1` |
| `news_done` | 132100 | DONE: the bartender's menu again |
| `bartender2` | 136600 | the bartender's menu, still open |
| `spend` | 142100 | "Entertaining the crew will cost 250 gold. Accept?" with YES and NO |
| `spend_no` | 146600 | NO: nothing paid, the bartender's menu again |
| `spend2` | 152100 | the question again |
| `spend_yes` | 156600 | YES: "The crew disperse into the streets of the port, singing the praises of their generous captain." with DONE (250 gold paid, morale raised) |
| `spend_done` | 161100 | DONE: the bartender's menu again |
| `bartender_done` | 165600 | DONE of the bartender's menu: back in the tavern |
| `left` | 171100 | Leave Tavern: back in the port of Liverpool |

Picture numbers of `pictures.txt`: 1880 (53001 ms) is the first still picture of the tavern after its fade-in
(palette steps 1753 to 1879 are the fade). Picture 1881 (64400 ms) is the cursor moving to the passenger. The news
pictures are 1896 (`news_one`), 1902 (`news_page1`), 1905 (`news_page2`), 1907 (`news_page3`) and 1915 (`news_done`).

## Animation

The screen does not change while the player does nothing. From picture 1880 (53001 ms) to picture 1881 (64400 ms)
there is no picture line: 11.4 s of the tavern, all the same pixels.

The loop of `RunTavernScreen` (0x3EBE6) is the animation. Its head is 0x3ECF6. Each pass draws the mouse cursor and
polls the keyboard. Its redraw of the scene (CopySurface of `g_sceneImage`, then `DrawTavernScene`, and the sprite of
`g_personImage4Unk` when the value at 0x9731B is set) runs every 20 passes (`g_animCycleExtraUnk` + 20) when
`g_animationsOn` (0x97232) is set, and at every pass when it is clear. `DrawTavernScene` (0x3DFFF) has no time in it:
it draws the scene and the people and overlays that the state bytes choose. So the redraw gives the same picture and
pictures.txt records nothing. What moves on the screen is the cursor and the hover label, and they move with the
mouse. The animation with `g_animationsOn` clear was not run.

## Talk

- Passenger on the left (x 1 to 50, y 54 to 196): a cargo offer, shown by `ShowPassengerTalk` (0x3C518). NO (x 213 to
  259, y 106 to 120) leaves the slot offered. YES (x 63 to 109) takes the passenger aboard when there is room; not run.
- Bartender (x 69 to 101, y 73 to 104): `RunBartenderMenu` (0x3C0B7). The menu's GOSSIP (x 114 to 176, y 74 to 88),
  SPEND MONEY (y 90 to 104) and DONE (y 106 to 120) were all run.
- SPEND MONEY: `BuyCrewEntertainment` (0x3BA43) asks the cost (250 gold at Liverpool with the crew of the start).
  NO (x 155 to 202, y 98 to 113) pays nothing. YES (x 105 to 152) pays, raises the morale, and shows the crew's
  message, whose DONE (x 137 to 183, y 36 to 50) is clicked at (160 42). The gold of the run is not shown in any
  picture of the tavern; the market replay shows the gold.
- Not run: the gold-short message ("Sorry captain, you haven't the funds"), no crew ("But captain, you haven't got a
  crew"), a passenger refused by reputation, YES to a passenger, the dealer (the painting), Buy Estate.

## News

`GOSSIP` calls `ShowGossipScreen` (0x3ADDF). It builds the lines from the 12 event slots (`g_eventSlots`, 0xB0590, 5
bytes each: eventKind, countdown, port, eventType, secondEventType, 0xFF for none) and from the 62 port records (nation
`sizeUnk` against its saved copy at + 518, size `sizeLevelUnk` against its saved copy at + 517; the record is 519 bytes
at 0xB0814). With no lines it shows "Everything's quiet, Captain." (the quiet case, `gossip` and `gossip_done`). With
lines it plays `d02.raw` for 1 to 4 entries or `d03.raw` for 5 or more, and shows pages of 10 entries with PREV, NEXT
and DONE (DONE at (160 177), NEXT at (208 177), PREV at (112 177)). `DrawGossipPage` (0x3AB5A) draws the pages.

The news run sets the state with `set` lines, after `gossip_done` and before GOSSIP is clicked again. Nothing in port
clears these bytes, and `ShowGossipScreen` writes only the port events table (0xADCEC), not the slots:

- Slot 0: kind 1 (storm), region 0, Tobacco (`set 0xB0590 int 0x0E000301`, `set 0xB0594 char 0xFF`): the one-event page.
- Slots 1 to 8: kind 2 (locusts) with no second type, kind 3 (disease) with one, kind 4 (good harvest), kind 5 (Boston
  raided), kind 6 (Guadeloupe under attack), kind 1 with two goods, kind 2 with two goods, and kind 3 with none. The
  kinds 5 and 6 take a port index, the others a region 0-7.
- Ports: New York (2) has its nation at 1 (French) against the saved 3 (English); Marseilles (26) has its saved size level
  at 5 and its size at 8 (City); Lisbon (27) has its saved size level at 4 and its size at 2 (Settlement). Each changed
  port gives two entries.

The lines the run shows are in the pictures above: every branch of the event switch (kinds 1 to 3 with and without a
second good, and kinds 4 to 6) and both port messages (nation, grown and
declined). By the code, the one-event page takes the `d02.raw` branch (2 entries) and the 24-entry run the `d03.raw`
branch (5 or more); the sound itself was not heard. PREV and NEXT are clicked across the three pages, and DONE on the
first page of the news.

## What is missing

- The news that a sea turn makes is not reached. `RollEventSlot` and the port record updates run in `UpdateTurn`
  (0x672CE), only when the ship is at sea, once per 5000 sea frames (about 90 s of game time). The replay can sail but
  cannot bring the ship back to port (`sailing.md`), and the gossip is in port. So the run sets the values that a turn
  would have written. It does not check that a real turn writes them, nor the effects of the events on the sea.
- `StartNewGame` (0x32FA2) clears the event slots and copies the port records to the saved copies, so a `set` line
  before the first instruction does not survive; the sets are timed, in the tavern, for that reason. A saved game is
  not possible: the replay writes nothing to disk.
- Not run: the sea-side effects of the events (the stock changes of `ApplyRegionShortage` and `ApplyEventGoodsEffects`
  at sea turns) and the port events table's effect on the sea map (`g_portEvents`, 0xADCEC), which is not on the tavern
  screen.

## Game functions reached (`--functions`, 125 game functions in `build/replay/tavern/functions.txt`)

Tavern: `RunTavernScreen` 0x3EBE6, `DrawTavernScene` 0x3DFFF, `RunPassengerOffer` 0x3D23F, `ShowPassengerTalk` 0x3C518,
`RunBartenderMenu` 0x3C0B7, `DrawBartenderMenu` 0x3BFB8, `BuyCrewEntertainment` 0x3BA43, `WaitForDoneButton` 0x3B7A7,
`ShowGossipScreen` 0x3ADDF, `DrawGossipPage` 0x3AB5A, `CopyRegionName` 0x3AAE7, `CopyNationName` 0x3AD0F,
`CopyPortSizeName` 0x3AD62, `CopyGoodName` 0x5843F, `CloseAnimStream` 0x61E87.

Port: `RunPortScreen` 0x2306F, `GeneratePassengers` 0x605B5, `GenerateHelmsmen` 0x210B2, `GeneratePortCharts` 0x21F25,
`GenerateShipOffers` 0x1FF1A, `SettlePassengersAtPort` 0x1F677, `RunTaxCollector` 0x5FE44, `PlaceTavernPeople` 0x32E62,
`LoadPortScene` 0x222F7, `PlayPortMusic` 0x2227B.

Not reached: `RunDockmasterNews` 0x3A42B, `RunCrewHireScreen` 0x39CEF, `OfferEstate` 0x3E2DC, `OfferArtFromPerson` 0x3DB07,
`RunMarketScreen` 0x1E1B9, `WaitForCombatDoneButton` 0x3B8F7.
