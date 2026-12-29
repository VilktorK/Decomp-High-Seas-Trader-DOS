# Replay: shipyard

`tests/replays/shipyard.txt` enters the dock of Liverpool (the "Which dock?" menu) and then does the following:

1. BUY SHIP: the offer list of two ships, the Frigate (Light damage, 16679) and the Merchant (Negligible, 14399). View on
   the Frigate shows its sections; DONE on the picture closes it.
2. DONE of the list, back to the dock. SELL SHIP: "Merchant, Ship Value: 10000, Do you want to sell?", YES. Funds go
   from 50000 to 60000.
3. BUY SHIP again: Buy the Frigate, "Are you sure?" with COST 16679, YES. The name prompt "New ship name:" is cleared
   and set to "Wren". Funds 43321, the Frigate is aboard.
4. OUTFIT, then CANNON/REPAIR: the Frigate has Light damage, so REPAIR ALL is offered. It asks "Cost: 2604, Are you sure?"
   and YES pays it (Funds 40717). The damage is gone: only UPGRADE ALL is left.
5. DONE of the outfit page (back to the dock), then DONE of the dock (back to the port). The run ends at 154700 ms with
   `end of the replay` (2651 pictures).

The lines up to the port menu are those of `start.txt`, with the captain named **Gman** instead of Drake (see "Why Gman").

Run it:

    tools/box python3 tools/replay.py tests/replays/shipyard.txt --original --functions --twice

The output is in `build/replay/shipyard/`. `--twice` passes: two runs give the same lines.

## Why Gman

- The captain's name Gman is a cheat of the game itself (`ApplyCaptainNameCheat`, 0x35046). It sets gold 50000, rank 2,
  supplies of 20000 and the starting ship to class 2, a Merchant (type 2).
- By the code (not replayed): rank 0 cannot buy a Merchant or a Frigate (`ConfirmBuyShipOffer` refuses types 2 and 3 at
  rank 0), and at rank 0 the dock's sale finds no affordable offer ("stranded", `SellShipAtDock`). So a Drake captain
  could not buy or sell at Liverpool.
- `set g_player.gold int 13000` and `set g_player.rank char 1` at the top of the file did not hold. The first try showed Funds 5000
  at the dock. The likely cause, from the evidence: the new game's setup (`ResetVoyageState`, 0x34A25, which writes
  `g_player.gold = 5000` and `g_player.rank = 0`) runs after the set lines. The rank was not tested on its own.

## Shots that show the scene

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name` | 26000 | 496 | the intro, the captain's name Gman |
| `port`, `moved`, `menu` | 36100 to 48300 | 1032 to 1453 | the port of Liverpool and its menu |
| `back` | 51400 | 1645 | the port again, after the checkbox of Return to Port |
| `dock` | 56900 | 1752 | "Which dock?" with BUY SHIP, SELL SHIP, OUTFIT and DONE |
| `offers` | 62400 | 1755 | the list: Frigate (Light, 16679), Merchant (Negligible, 14399), Funds 50000 |
| `view_frigate` | 67900 | 1885 | the View of the Frigate: Section upper hull, Damage 0% |
| `view_done` | 73400 | 2015 | the list again, after DONE of the picture |
| `dock_again` | 78900 | 2018 | the dock again |
| `sell_prompt` | 84400 | 2021 | "Merchant, Ship Value: 10000, Do you want to sell?" with YES and NO |
| `sold` | 89900 | 2024 | the dock after the sale; Funds 60000 |
| `offers2` | 95400 | 2027 | the list: Funds 60000, still two offers (the sold Merchant is not listed, see findings) |
| `buy_confirm` | 100900 | 2030 | Frigate, Damage light, COST 16679, Funds 60000, "Are you sure?" |
| `name_prompt` | 106400 | 2034 | "New ship name:" with the default Hind |
| `name_typed` | 109100 | 2042 | "New ship name: Wren_" before Return |
| `bought` | 114100 | 2043 | the list with the Merchant only; Funds 43321 |
| `dock_bought` | 119600 | 2046 | the dock |
| `outfit` | 126100 | 2049 | the supplies page: "Repairs: excellent", Gold 43321, Tonnage 5/350, CANNON/REPAIR, SUPPLIES, DONE |
| `outfit_repair` | 131600 | 2181 | the CANNON/REPAIR page of the FRIGATE, "Select a component to repair", UPGRADE ALL and REPAIR ALL |
| `repair_confirm` | 137100 | 2184 | "Cost: 2604, Are you sure?" with NO and YES |
| `repaired` | 142600 | 2187 | Gold 40717; REPAIR ALL is gone, only UPGRADE ALL is left |
| `after_outfit` | 148100 | 2317 | the dock again (the outfit DONE returns to it) |
| `left` | 154600 | 2644 | the port of Liverpool after DONE of the dock |

The picture numbers are those of `build/replay/shipyard/pictures.txt`: the picture on screen at the shot's time.

## Clicks that matter

- Dock: BUY SHIP (216, 48), OUTFIT (216, 65), SELL SHIP (267, 48), DONE (267, 65).
- Offer list: Buy boxes at x 23, View boxes at x 53, rows at y 34, 50, 66. DONE (205, 101).
- Outfit picture (View): DONE (82, 98). A click closes it; a move onto it alone does not (see findings).
- Sell prompt: YES (64, 74). Buy confirm: YES (136, 177). Name prompt: the old name is cleared with four Backspace presses, then "Wren".
- Outfit page: CANNON/REPAIR (30, 66), REPAIR ALL (84, 184), DONE (147, 66). Cost confirm: YES (112, 160), NO (49, 160).

## Game functions reached (`--functions`, 140 game functions in `build/replay/shipyard/functions.txt`)

Dock and shipyard: `RunDockMenu` 0x4BF55, `DrawDockMenu` 0x4B5D6, `RunBuyShipScreen` 0x4A489, `DrawShipOfferList` 0x48AF1,
`ViewShipOffer` 0x48650, `DrawShipClassPanel` 0x3F745, `DrawSectionInfo` 0x3FE66, `SellShipAtDock` 0x4B183,
`DrawSellShipPrompt` 0x4AAA9, `ResetPlayerShipState` 0x4AC73, `AddSoldShipToOffers` 0x4AD5B, `ReceiveCommissionedShip`
0x4B02E, `ConfirmBuyShipOffer` 0x4B72D, `SellCurrentShip` 0x49D3D, `TakeOfferedShip` 0x4A20E, `AskNewShipName` 0x3EB51,
`GenerateShipOffers` 0x1FF1A (the port's first visit), `CalcPlayerShipRatingUnk` 0x1FE06.

Supplies, outfit and repair: `RunSuppliesScreen` 0x46D57, `DrawSuppliesScreen` 0x45239, `RunOutfitScreen` 0x4315A,
`DrawOutfitScreen` 0x40021, `RepairAllAtPort` 0x42DA6, `ConfirmCost` 0x42A6A, `ReloadShipScreenGraphics` 0x42931.

Port and setup: `RunPortScreen` 0x2306F, `LoadPortScene` 0x222F7, `ApplyCaptainNameCheat` 0x35046, `CalcTotalTons` 0x118B7,
`CalcCargoTons` 0x117CD.

Not reached: `RunShipyard` 0x49B13 (COMMISSION SHIP), `OfferCommissionShip` 0x4BC31, `TryCommissionShip` 0x4956A,
`ConfirmShipPurchase` 0x49631, `RefuseShipSale` 0x3258B, `RepairShipIfSupplies` 0x2C450 (the cabin's repair).

## What the scene does not cover

- The refusals: "Sorry, you don't have enough money" (BUY), `RefuseShipSale` (rank), and the "stranded" message of a sale.
  At the start they need the normal Drake captain, and the rank refusal needs rank 0. The run uses only the Gman captain.
- The buy that sells a ship first: the BUY path asks "Do you want to sell?" for the ship aboard. Here the Merchant was sold
  first, so `SellCurrentShip` returned at once.
- The View of the Merchant (only the Frigate was viewed), the SUPPLIES page, the COMMISSION SHIP (a new ship on order), and
  the cabin's repair.

## Findings

- A click, not a move, closes the outfit picture of View. In a first try, `move 82 98` alone left the picture open, and
  the next click on DONE closed it (`ReloadShipScreenGraphics` ran). `docs/replays.md` gives the DONE as (58, 90); the
  code's exit area is x 59 to 105, y 91 to 105, and (82, 98) works.
- A ship sold at the dock is not listed afterwards. After the YES of the Merchant's sale, the list still had two offers.
  `AddSoldShipToOffers` (p4A489, the code around line 262 to 282) writes the ship at the index of the count, and raises
  the count only when it is 0. Seen in this run; the standalone game should match it.
- `0x60100` is named too (128 polls). It is inside a jump table of p6010D (`jmp dword ptr cs:[eax*4 + 0x600f1]`, map
  table 0x600F1 to 0x6010D), so I could not tell which screen calls it. It is not in the shipyard functions above.
- `docs/timing.md` lists `ConfirmCost` at `0x42B82`. The function starts at `0x42A6A` (symbol table); 0x42B82 is a loop
  inside it.
