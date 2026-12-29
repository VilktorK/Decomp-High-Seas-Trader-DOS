# Replay: estate (partial)

**Status: partial.** `tests/replays/estate.txt` reaches the estate of the home port (Liverpool) in three ways: it buys
the small estate in the tavern, opens it from the port (Visit Estate), and then makes it the large estate with six
pieces of art through the game's debug key. It does not reach the medium house, the "no room" message, the offers
for the medium and the most extravagant estates, the collection lines for one to five pieces, or the art from a dealer.
See "What is missing".

The run starts with the lines of `start.txt` (intro, a new game, the first port), as `tavern.txt` does, with two
changes that are listed under "Two changes to the game's own path".

## Command

    tools/box python3 tools/replay.py tests/replays/estate.txt --original --functions --twice

Last result: `estate: 4216 pictures, 116000 ms: end of the replay`. `--twice` passed (two runs give the same lines).
The output is in `build/replay/estate/`. Each shot below is `build/replay/estate/<name>.png`.

## Lines of the scene

1. The tavern of Liverpool, from the port (Tavern at 40 80). Buy Estate is the box x 160 to 229, y 94 to 179. It is
   offered only when the gold reaches the price, and only at the home port (`RunTavernScreen`, p3EB51).
2. Buy Estate at (190 130): `OfferEstate` (0x3E2DC) asks "Captain, you look like you need a place to rest between long
   voyages ... only cost 1060 gold. Will you buy it?" YES (x 113 to 159, y 71 to 85) pays, sets the estate level to 1,
   blocks tier 0 and shows the estate screen (`RunEstateScreen`, 0x6010D): the small house with "You have no treasures."
   DONE at (296 112) (`WaitForDoneButton`, x 273 to 319, y 105 to 119).
3. Leave Tavern (177 80), then the port: Visit Estate (x 131 to 169, y 147 to 174) at (150 160) shows the small house
   again, with no treasures.
4. The debug key R, with the captain named Boost (see below): the estate becomes the large one with six pieces. Visit
   Estate again: "Arriving home, you bring new mementos of your many voyages to the estate." (DONE at 160 168), then the
   large house with six pieces and "You are the toast of the elite." (DONE at 296 112), then the port.

## Shots that show the scene

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name`, `port`, `moved`, `menu`, `back` | 26000 to 51400 | 497, 1033, 1439, 1454, 1646 | the intro, the new captain (Boost), the port and its menu, and the port again |
| `tavern` | 56900 | 1880 | the tavern of Liverpool, after the fade-in |
| `buy_hover` | 59900 | 1881 | the hover label of the box at (190 130): Buy Estate |
| `offer` | 65400 | 1882 | the offer: "only cost 1060 gold", YES and NO |
| `bought` | 70900 | 2012 | the small estate screen, "You have no treasures.", right after YES (the gold is paid, the offer is gone) |
| `estate` | 76400 | 2142 | the tavern again, after DONE of the estate screen (the Buy Estate box is no longer offered) |
| `left` | 81900 | 2531 | the port of Liverpool, after Leave Tavern |
| `visit_hover` | 84900 | 2732 | the port with the hover label Visit Estate |
| `visit` | 90400 | 2966 | the small estate again, from the port, "You have no treasures." |
| `visit_done` | 94900 | 3285 | the port after DONE |
| `boost` | 99400 | 3585 | the port after R: no visible change (the estate is set in memory) |
| `large` | 104900 | 3819 | "Arriving home, you bring new mementos of your many voyages to the estate." with DONE |
| `large_home` | 110400 | 3822 | the large house with six pieces, "You are the toast of the elite." |
| `large_done` | 115900 | 4208 | the port after the estate: the run ends here |

The picture numbers are those of `pictures.txt`: the last picture at or before the shot's millisecond.

## Two changes to the game's own path

1. **The price of the small estate is set to 1000:** `set g_estatePriceUnk0 int 1000` (the base price, 0x9731F, before
   the first instruction). With the game's own value the Buy Estate box did not show with the 5000 gold of a new game,
   so the game's tier 0 price is above 5000 (its value was not read in this run). `ResetVoyageState` raises the base by
   0 to 6 percent, so the offer costs 1060 here (roll 6). Tier 1 and tier 2 keep the game's values. They are above the
   5000 gold too: `RunPortScreen` (p2306F, 0x239F4) offers the highest tier that is affordable and unblocked, checking
   tier 2, then 1, then 0, and the offer was tier 0.
2. **The captain is named Boost, for the debug key R.** `HandleKeyPress` (p35C67, 0x3672E) has a key R that, when
   the captain's name is "Boost", sets the encounter score, honor, nobility and daring to 100, sets the estate level to
   3 and the number of owned art pieces to 6, and plays a sound. The run uses it once, in the port, to reach the large
   house. The port and the tavern loops poll the keyboard, so R is read there. The ratings are raised too.
   The run never enters the home port again after R, so `TryGrantNextTitle` (which grants a title on entering the home
   port, and ends the game at the top rank) does not run.

The captain's name appears on the intro and port pictures as Boost. The other replays use Drake.

## Game functions reached (`--functions`, 115 game functions in `build/replay/estate/functions.txt`)

Estate: `OfferEstate` 0x3E2DC, `RunEstateScreen` 0x6010D, `RunTavernScreen` 0x3EBE6, `DrawTavernScene` 0x3DFFF,
`WaitForDoneButton` 0x3B7A7, `CloseAnimStream` 0x61E87, `TryGrantNextTitle` 0x5822F (on the port entry).

Port and start: `RunPortScreen` 0x2306F, `PlayIntro` 0x32D42, `StartNewGame` 0x32FA2, `ResetVoyageState` 0x34A25,
`RaiseEstatePricesUnk` 0x11A2A, `UpdateTurn` 0x672CE, `PlayAnimation` 0x616FD.

Not reached, as the shots show: `RunMarketScreen` 0x1E1B9, `RunBartenderMenu` 0x3C0B7, `RunCrewHireScreen` 0x39CEF,
`RunDockMenu` 0x4BF55.

## What is missing

- **The medium house (level 2, `medium.lbm`).** The tier 1 offer needs gold >= price 1 at a home-port visit, and the
  start gold of 5000 is below the game's own price 1 (the tier 0 offer shows that tier 1 was not affordable). The tier 1
  text is an upgrade text ("your current estate hardly suits your rising status"). A `set` line on price 1 would make
  that upgrade the first offer, which a new captain does not get in the game. A second estate offer needs a second visit
  to the home port: Leave Port (with a helmsman prompt), the sea, and the return. `tavern.md` says the sailing replay did
  not get past a hostile ship's combat, so this route is not run.
- **The tier 2 offer ("the most extravagant estate in the nation").** It needs gold >= price 2, also above 5000 at the
  start. Not run.
- **The "no room" message.** It shows when the owned pieces are more than the house's slots (small 2, medium 4, large 6).
  The only house with more than two pieces here is the large one, which holds six. Not run.
- **The collection lines for one to five pieces** ("Your collection is quite small.", "small but growing.", "quite
  impressive.", "often spoken of in high society."). Only zero ("You have no treasures.") and six ("You are the toast of
  the elite.") are shown.
- **Art from a dealer.** The home port has no dealer: `RunPortScreen` sets the tavern person to -1 there, so the
  dealer's art is not offered at Liverpool. Art comes from another port, which needs the sea. The six pieces of this
  run come from R.

Tried: the honest purchase with the game's own price (no Buy Estate at the start: the first run's shots show the sailor
hire screen, not the offer); the `set` price of the small estate (it works, and it is in this replay); the debug key R
(it works in the port, with the name Boost).
