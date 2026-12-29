# Replay: supplies

`tests/replays/supplies.txt` covers the port's SUPPLIES screen, opened from the dock (Dock, then OUTFIT). It is
`RunSuppliesScreen` (0x46D57), and the reading taken here is that "supply requests" are the requests to buy and sell
supplies on that screen. The request screen of a ship at sea (REQUEST SUPP., `RunRequestSuppliesScreen` at 0x66324)
is a different screen and is **not** in this run (see "Not covered" at the end).

The replay does the following in Liverpool, with the start of `start.txt` (intro, a new English captain, the first port):

1. Closes the port menu with Return to Port, then Dock, then OUTFIT: the SUPPLIES screen on the RATIONS page.
2. RATIONS: tries to sell 500 Water while the ship has 200 (refused), then buys 500 Water, Meat, Fruit and Rum (one
   500-unit lot each), then sells 500 Rum.
3. MATERIALS: buys 10 Sailcloth, 10 Planks and 10 Small arms, then sells 10 Small arms.
4. BUY (the ammunition page): buys 50 Round, Chain and Grape shot, sells 50 Round, and DONE goes back to MATERIALS.
5. RATIONS again, then holds the Water buy for 40 s. Each pass buys one 500-unit lot (one ton), until the hold is full
   at 300 tons.
6. DONE leaves the screen; OUTFIT opens it again (the counts were kept); DONE; then the Which dock? menu's DONE.

The run ends at 185700 ms with `end of the replay` (2711 pictures). `--twice` passes: two runs give the same lines.

Run it:

    tools/box python3 tools/replay.py tests/replays/supplies.txt --original --functions --twice

The output is in `build/replay/supplies/`. Each shot below is `build/replay/supplies/<name>.png`.

## Prices and weights seen in the pictures

- Rations are bought and sold by 500 units: Water COST 10, Meat 29, Fruit 48, Rum 96 (the cost of one lot; a sale
  gives back the same amount: Rum sold for 96 in `rum_sold`).
- Materials by 10 units: Sailcloth 20, Planks 39, Small arms 15. Ammunition by 50 units: Round 15, Chain 20, Grape 24.
- Each buy adds one ton to the hold (Tonnage 24 to 25 with the first Water buy), and a sale takes one ton away.
- The Water row's WT is the stock in tons: 700 units is 1.40 tons, 135200 units is 270.40 tons.
- A sale is refused while the ship has less than one lot: `water_refused` keeps Water 200 and Gold 5000.

## Shots that show the scene

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu`, `back` | 26000 to 51400 | the intro, the new captain, the port and its menu, back in the port (the start script) |
| `dock` | 56900 | the Which dock? menu: BUY SHIP, SELL SHIP, OUTFIT, DONE |
| `supplies` | 64400 | the SUPPLIES screen, RATIONS page: Gold-5000, Tonnage 24/300, Water, Meat, Fruit and Rum at 200 |
| `water_refused` | 67550 | the sale of 500 Water is refused: Water 200, Gold-5000 |
| `water_bought` | 70700 | Water 700, Gold-4990, Tonnage 25/300 |
| `rations_bought` | 77150 | Water, Meat, Fruit and Rum at 700, Gold-4817, Tonnage 28/300 |
| `rum_sold` | 80300 | Rum back to 200 after the sale, Gold-4913, Tonnage 27/300 |
| `materials` | 84800 | the MATERIALS page: Sailcloth 20, Planks 20, Small arms 50, Gold-4913 |
| `materials_bought` | 91250 | Sailcloth 30, Planks 30, Small arms 60, Gold-4839, Tonnage 30/300 |
| `materials_sold` | 94400 | Small arms back to 50, Gold-4854, Tonnage 29/300 |
| `ammo` | 98900 | the ammunition page (BUY): Round, Chain and Grape at 100, Gold-4854 |
| `ammo_bought` | 105350 | Round, Chain and Grape at 150, Gold-4795, Tonnage 32/300 |
| `ammo_sold` | 108500 | Round back to 100, Gold-4810, Tonnage 31/300 |
| `materials_again` | 114000 | DONE of the ammunition page: back on MATERIALS, Gold-4810 |
| `rations_again` | 118500 | RATIONS again: Water, Meat and Fruit at 700, Rum 200, Tonnage 31/300 |
| `hold_15s` | 135100 | 15 s of the held Water buy: Water 58200, Gold-3660, Tonnage 146/300 |
| `hold_30s` | 150100 | 30 s: Water 115200, Gold-2520, Tonnage 260/300 |
| `hold_full` | 161600 | the hold at 300/300 (it filled between 30 s and 40 s): Water 135200, Gold-2120, the buy stops |
| `left` | 167100 | DONE left the SUPPLIES screen: the Which dock? menu |
| `supplies_kept` | 174600 | OUTFIT again: the same counts (Water 135200, Gold-2120, Tonnage 300/300) |
| `left_again` | 180100 | DONE again: the dock menu |
| `port_again` | 185600 | DONE of the dock menu: the port of Liverpool |

The hold is the only place with a long run of buys. `hold_full` shows that a buy stops at the hold's capacity
(`g_player.cargoCapacity`, 300): the buy needs the tonnage plus one at most the capacity. Gold stayed above 2000 here, so the
gold limit of a buy was not reached.

## Game functions reached (`--functions`)

The run reached 116 game functions. The ones of this scene (names from `data/symbols/game.csv`):

| Address | Name | Role in this run |
|---|---|---|
| 0x4BF55 | RunDockMenu | the Which dock? menu; OUTFIT opens the SUPPLIES screen |
| 0x4B5D6 | DrawDockMenu | draws the dock menu |
| 0x46D57 | RunSuppliesScreen | the SUPPLIES screen: the RATIONS and MATERIALS pages, BUY, DONE |
| 0x45239 | DrawSuppliesScreen | draws each page with its counts, costs, weights and gold |
| 0x464D4 | RunAmmunitionScreen | the ammunition page under BUY |
| 0x45E5D | DrawAmmunitionScreen | draws the Round, Chain and Grape rows |
| 0x5E45A | UpdateRationLevels | copies the rations after a change |
| 0x3491C | UpdateRateTotalsUnk | the rate totals after the dock menu's OUTFIT |
| 0x118B7 | CalcTotalTons | the tonnage of the hold (the Tonnage line) |
| 0x117CD | CalcCargoTons | the cargo part of the tonnage |
| 0x11659 | CalcSupplyTons | the supply part of the tonnage |
| 0x2306F | RunPortScreen | the port, which opens the dock |

The list is in `build/replay/supplies/functions.txt` (addresses only). The OUTFIT menu's CANNON/REPAIR box
(`RunOutfitScreen`, 0x4315A) and the repair screen were not opened by this run, so they are not in it.

## Not covered

- **REQUEST SUPP. at sea.** `RunRequestSuppliesScreen` (0x66324) is reached from the captain's dialog
  (`RunCaptainDialog`, 0x24D80, which `HailShip`, 0x25346, runs when the hail's left box is clicked). `HailShip` is
  called from a click on a ship in the sea view when the ship is closer than 192 (`g_targetDistance`), no combat runs,
  and `GetNationRelation` for its nation is not 1. Reaching a merchant ship at sea was not attempted in this run: the sailing run met only hostile ships at
  departure. A scene for it needs a sailing run that waits for a friendly ship, or a saved game, which does not
  persist between runs.
- The gold limit of a buy (the last lot when the gold runs out): the hold stopped the buys before the gold did.
