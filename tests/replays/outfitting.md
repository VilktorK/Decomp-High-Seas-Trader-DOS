# Replay: outfitting

`tests/replays/outfitting.txt` takes the ship from the port of Liverpool to the dock and the OUTFIT screen, and does the
following:

1. Rations (SUPPLIES screen, RATIONS page): one sell of 500 Water is refused (the stock is 200), then 500 each of Water,
   Meat, Fruit and Rum are bought.
2. Materials (MATERIALS page): 10 each of Sailcloth, Planks and Small arms are bought.
3. Ammunition (BUY, the ammunition page): 50 each of Round, Chain and Grape shot are bought, then 50 Round shot are sold.
4. Cannon (CANNON/REPAIR, the outfit screen): a hover does not open a battery, so the battery is clicked. The battery
   menu of starboard bank one opens (one cannon of the Saker row, max 1 a battery): the Saker is sold, a Swivel Gun is
   bought, and DONE returns to the outfit screen.
5. The way out: the SUPPLIES tab of the outfit screen, the DONE of the supplies page (the dock menu opens), and the DONE of
   the dock menu (the port).

The lines up to the port are `tests/replays/start.txt`: intro, a new game as an English captain, the first port.

Run it:

    tools/box python3 tools/replay.py tests/replays/outfitting.txt --original --functions --twice

Result: `outfitting: 2350 pictures, 150800 ms: end of the replay`. `--twice` passes: two runs give the same lines.
The output is in `build/replay/outfitting/`. Each shot below is `build/replay/outfitting/<name>.png`.

## Shots that show the scene

The picture is the last one recorded before the shot's millisecond (`pictures.txt`).

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | 497, 1033, 1439, 1454 | the intro, the port and its menu (the start script) |
| `back` | 51400 | 1646 | the port again, after the checkbox of Return to Port |
| `dock` | 56900 | 1753 | "Which dock?" with BUY SHIP, SELL SHIP, OUTFIT and DONE |
| `supplies` | 64400 | 1756 | the SUPPLIES screen, RATIONS page: Water, Meat, Fruit, Rum at 200, Gold 5000, tonnage 24/300 |
| `water_refused` | 67550 | 1759 | the sell of 500 Water refused: Water still 200 |
| `water_bought` | 70700 | 1762 | Water 700 after one buy of 500 |
| `rations_bought` | 77150 | 1771 | Meat, Fruit and Rum at 700 too; Gold-4817, tonnage 28/300 |
| `materials` | 81650 | 1780 | the MATERIALS page: Sailcloth, Planks, Small arms and the BUY box |
| `materials_bought` | 88100 | 1789 | 10 more of each material; Gold-4743, tonnage 31/300 |
| `ammo` | 92600 | 1792 | the ammunition page: Round, Chain and Grape, each with < and >, DONE |
| `ammo_bought` | 99050 | 1801 | Round, Chain and Grape at 150 each; Gold-4684, tonnage 34/300 |
| `ammo_sold` | 102200 | 1804 | 50 Round shot sold: Round 100; Gold-4699, tonnage 33/300 |
| `supplies_again` | 107700 | 1807 | back on the supplies page after the ammunition DONE |
| `outfit` | 114200 | 1939 | the outfit screen: the ship (Fluyt) with its eight cannon batteries, "Select a component..." |
| `battery` | 119700 | 1941 | "Cannons in starboard bank one: 1/1": Saker 1, the others 0; Gold-4699, tonnage 33/300 |
| `saker_sold` | 124200 | 1944 | the Saker sold: "0/1", Gold-4824, tonnage 32/300 |
| `swivel_bought` | 128700 | 1947 | a Swivel Gun bought: "1/1", Gold-4776 |
| `outfit_again` | 134200 | 1950 | back on the outfit screen after the battery DONE, Gold-4776 |
| `supplies_back` | 139700 | 2080 | the SUPPLIES tab of the outfit screen: the supplies page on the materials, Gold-4776 |
| `dock_again` | 145200 | 2083 | "Which dock?" again, after the supplies DONE |
| `left` | 150700 | 2343 | the port of Liverpool, after the dock's DONE (the end) |

## What the run shows that the standalone game must match

- The sell of 500 Water with a stock of 200 is refused and changes nothing. A tap buys 500 rations, 10 materials or 50
  ammunition, and the gold and tonnage change by the amounts in the table above.
- Battery menu: a sale returns gold (Gold-4699 to Gold-4824 for the Saker) and a purchase takes it (Gold-4824 to
  Gold-4776 for the Swivel Gun). The battery holds one cannon, so the Swivel Gun can be bought only after the Saker is sold.
- Tonnage: after the Saker is sold the display reads 32 (33 less 0.3), and after the Swivel Gun is bought it still reads
  32, where 33 is expected. The tonnage is a float and the screen shows its integer part, so the stored value may be a
  little under 33. Not checked further: the standalone game must show the same.

## Game functions reached (`--functions`)

The run reached 126 game functions. The ones that the outfitting uses:

| Address | Name | Part |
|---|---|---|
| 0x4BF55 | RunDockMenu | the "Which dock?" menu (OUTFIT calls the supplies screen from here) |
| 0x46D57 | RunSuppliesScreen | the SUPPLIES screen: RATIONS, MATERIALS, the CANNON/REPAIR, SUPPLIES and DONE boxes |
| 0x45239 | DrawSuppliesScreen | the supplies page, rations or materials |
| 0x5E45A | UpdateRationLevels | the ration levels after the stores change |
| 0x464D4 | RunAmmunitionScreen | the ammunition page: the < and > of Round, Chain and Grape, DONE |
| 0x45E5D | DrawAmmunitionScreen | the ammunition page |
| 0x4315A | RunOutfitScreen | the outfit screen (CANNON/REPAIR), the SUPPLIES tab and DONE |
| 0x40021 | DrawOutfitScreen | the outfit screen: the ship, gold, tonnage, the REPAIR ALL and UPGRADE ALL summary |
| 0x3F745 | DrawShipClassPanel | the ship's sections and batteries on the outfit screen |
| 0x408F9 | WaitForOutfitClick | the picked section: a click on battery 0 to 7 (pixels 25 to 32 of rep_key1.lbm) returns it |
| 0x41721 | RunBatteryCannonMenu | the battery menu: the six cannon types, sell and buy, DONE |
| 0x40A55 | DrawCannonRepairScreen | the battery menu's picture |
| 0x416A8 | AddCannonToBattery | the buy of one cannon |
| 0x416DA | RemoveCannonFromBattery | the sale of one cannon |
| 0x42931 | ReloadShipScreenGraphics | frees and rebuilds the ship's sprite lists when the outfit screen leaves for the supplies page or the port |

Not in this scene: the REPAIR and UPGRADE buttons of a picked hull, sail or mast section (a picked Upper hull was shown in a
trial run, but its buttons were not pressed), REPAIR ALL and UPGRADE ALL (`RepairAllAtPort`, `UpgradeAllAtPort`), the Culverin,
DemiCulverin, DemiCannon and Cannon rows of the battery menu, the sale of Chain and Grape shot, and the purchases of the
rations and materials beyond one tap each. BUY SHIP and SELL SHIP are not in this scene.

## The mouse in this scene

The trial runs show that a `move` alone does not change the mouse position the game reads here: with the ship's outfit
screen up, a hover over the upper hull (pixel 1) or the battery (pixel 25) picked nothing, and a click on the
same place picked it. So each place is a `click`, or a tap (`move`, `down` 100 ms later, `up` 50 ms later). A battery
can be opened only when no section is picked (`g_outfitItem` is -1): after a click on the hull, the battery click does
nothing until the picked section is cleared.
