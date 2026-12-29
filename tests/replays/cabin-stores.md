# Replay: cabin-stores

`tests/replays/cabin-stores.txt` enters the captain's cabin from the port menu (Go to Cabin) and does the following:

1. Repair ship (the cabin's hotspot at x 236 to 264, y 102 to 112): the repair screen, item 1 (the upper hull) picked,
   `>` once, REPAIR, then CANCEL with nothing picked, which returns to the cabin.
2. Rations (the hotspot at x 230 to 272, y 117 to 132): the water and fruit and meat rows changed by one tap each, then
   DONE, which returns to the cabin.

The lines up to the cabin are those of `tests/replays/start.txt` (intro, a new English captain, the first port) and the
menu and Go to Cabin lines of `tests/replays/cabin.txt`.

Run it:

    tools/box python3 tools/replay.py tests/replays/cabin-stores.txt --original --functions --twice

Last result: `cabin-stores: 1873 pictures, 107500 ms: end of the replay` (exit 0). `--twice` passed: two runs give the
same lines. The output is in `build/replay/cabin-stores/` (`pictures.txt`, `console.txt`, `functions.txt`, a PNG for
each shot).

## Set lines (the state the run needs)

| Line | Variable | Why |
|---|---|---|
| `set 0xB8B3C int 5` | g_player.planks | the repair screen runs only while the planks are nonzero (RepairShipIfSupplies) |
| `set 0xB8B40 int 0` | g_player.sailcloth | a new game has 20 sailcloth; at 0 the call goes straight to RunRepairScreen |
| `set 0xB8A64 int 20` | g_player.upperHullDamage[0] (item 1) | the damage of item 1. RunRepairScreen copies this array into its working copy at entry (0x9B92C), so a set on the working copy does nothing |
| `set 0xB8B5C int 50` | g_player.water | 50 servings: one month at Adequate, so the month count is singular |

The repair and ration screens are not open at the time of these lines; each set is made in the cabin.

## Shots that show the scene (`build/replay/cabin-stores/<name>.png`)

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | the intro, the port and its menu (the start script) |
| `cabin` | 54400 | the captain's cabin, after Go to Cabin |
| `repair` | 62200 | the repair screen: "Repairs: Poor", Planks 5, Sailcloth 0, "Select a component to repair.", CANCEL |
| `repair_section` | 66700 | item 1 picked: "Upper hull", Damage 20%, Repairs 0%, the `<` `>` buttons, REPAIR and CANCEL |
| `repair_more` | 69700 | after one `>` click: Repairs 4% (the held press repeats at most up to the planks) |
| `repair_done` | 75200 | after REPAIR: Planks 1 (5 less the 4 repaired, one plank a percent), item 1 damage 20 to 16, component deselected |
| `cabin_repair` | 81700 | the cabin again after CANCEL with nothing picked (no map opened) |
| `rations` | 89300 | "Current Rations for All Crew": Water 50 servings, 1 Month; Meat, Rum and Fruit 200 servings, 4 Months; all Adequate; Health Mediocre, Morale Mediocre; DONE |
| `rations_plus` | 92450 | Water plus: Meager (the level is clamped to what 50 servings support), 2 Months |
| `rations_minus` | 95600 | Water minus: None, 0 Month (the singular word for a count of zero) |
| `rations_fruit` | 98750 | Fruit minus: Meager, 8 Months; Water still None |
| `rations_meat` | 101900 | Meat plus: Extra, 2 Months; Fruit Meager, 8 Months |
| `rations_done` | 107400 | the cabin again after DONE |

The singular word "Month" appears with a count of one (`rations`: "1 Month") and zero (`rations_minus`: "0 Month"); the
plurals "2 Months", "4 Months" and "8 Months" come from the other counts.

## Game functions reached (`--functions`)

The run reached 123 game functions; the list is `build/replay/cabin-stores/functions.txt`. The ones of this scene (names
from `data/symbols/game.csv` and `library.csv`):

| Address | Name | Role in this run |
|---|---|---|
| 0x22820 | RunCabinScreen | the cabin; its hotspots open the repair and rations screens |
| 0x2C450 | RepairShipIfSupplies | the Repair ship hotspot: runs the repair screen while the planks are nonzero |
| 0x447FA | RunRepairScreen | the repair screen: item pick, `>`, REPAIR, CANCEL |
| 0x44403 | DrawRepairPanel | draws the page: Planks, Sailcloth, the item's name and damage, the `<` `>` buttons, REPAIR and CANCEL |
| 0x408F9 | WaitForOutfitClick | the ship picture click: the item from the colour under the mouse in rep_key1.lbm |
| 0x42931 | ReloadShipScreenGraphics | reloads the ship's graphics when the repair screen closes |
| 0x5E567 | RunRationsScreen | the rations screen: plus and minus per row, DONE |
| 0x5E34C | ClampRationLevels | clamps each level to the stock and crew (plus of Water to Meager at 50 servings) |
| 0x5DBBC | DrawRationsScreen | draws the page: the four rows, the months and the health and morale words |
| 0x5DB71 | CopyRationLevelName | copies the level name for each row (None, Meager, Adequate, Extra) |
| 0x64320 | SingularizeWord | drops the last letter of "Months" for a count of one or less |
| 0x3491C | UpdateRateTotalsUnk | the months after each draw and each cabin return |

## Not covered

- The sail and mast repair (the repair of sailcloth). The run has sailcloth at 0, so `RepairShipIfSupplies` takes the
  planks route. With sailcloth nonzero the function's other branch runs (its own copy of the repair set-up in the
  decompile); that branch was not run.
- The `<` button of the repair screen and the cannon sections (the cannons cannot be picked on this screen).
- The plus and minus boxes of the rum and fruit plus, and of the meat minus. Only the water plus and minus, the fruit
  minus and the meat plus were tapped.
- A full repair of item 1 (20%): the held press gave 4%, so the damage was only reduced to 16%.
