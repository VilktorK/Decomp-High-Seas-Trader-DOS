# Replay: commission-ship

`tests/replays/commission-ship.txt` runs the shipyard of Liverpool's commissions. The first lines are those of
`shipyard.txt` (the captain Gman: gold 50000, rank 2, a Merchant as the starting ship), up to the dock. Then:

- **Path A, no offers** (`set 0x973FA char 0`): BUY SHIP gives "Sorry captain, no ships available." with COMMISSION SHIP
  and DONE. COMMISSION SHIP opens the price list (RunShipyard). The Fluyt row asks "Are you sure?", YES places the order
  for one month, DONE, then CANCEL leaves the list.
- **Path B, offers present, rank 0** (`set 0x973FA char 2`, `set 0xB8D1C char 0`): BUY SHIP lists the Frigate and the
  Merchant. COMMISSION SHIP of that list opens the price list; the Merchant row is refused (RefuseShipSale). CANCEL, then
  Buy on the Frigate: "Are you sure?" with COST 16679, YES, and the refusal again.
- **Path C, arrival** (`set 0xB8D1C char 2`, `set 0xB078D int 0`): SELL SHIP at this dock sells the Merchant (Ship Value
  10000), YES delivers the Fluyt ("Your new ship is waiting for you"), DONE, the name prompt "New ship name: Hind" is
  kept with Return, and DONE leaves the port.

The run ends at 175500 ms with `end of the replay` (2141 pictures).

Run it:

    tools/box python3 tools/replay.py tests/replays/commission-ship.txt --original --functions --twice

The output is in `build/replay/commission-ship/`. `--twice` passes: the second run gives the same `pictures.txt` (no
"two runs give different lines" message).

## Shots that show the scene

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name` | 26000 | 496 | the intro, the captain's name Gman |
| `port`, `moved`, `menu` | 36100 to 48300 | 1032 to 1453 | the port of Liverpool and its menu |
| `back` | 51400 | 1645 | the port after the checkbox of Return to Port |
| `dock` | 56900 | 1752 | "Which dock?" |
| `no_offers` | 63900 | 1755 | OfferCommissionShip: "Sorry captain, no ships available." with COMMISSION SHIP and DONE |
| `price_list` | 69400 | 1757 | RunShipyard: Buy, Type, Cost, Months; Fluyt 3630 (1 month), Corvette 7260 (2), Merchant 12100 (2), Frigate 14520 (3), East Indiaman 18150 (3), Fourth-Rate 24200 (4); CANCEL |
| `fluyt_confirm` | 74900 | 1760 | DrawCommissionConfirm: "Fluyt, COST 3630, Will take 1 months to complete, Are you sure?" with YES and NO |
| `ordered` | 80400 | 1763 | "Your ship will be completed in 1 months." with DONE (TryCommissionShip returned 0) |
| `price_list_after` | 85900 | 1766 | the price list after DONE |
| `dock_ordered` | 91400 | 1769 | the dock menu drawn over the price list after CANCEL (see Findings) |
| `offers_again` | 99900 | 1772 | the offer list: Frigate (Light, 16679), Merchant (Negligible, 14399), Funds 46370, COMMISSION SHIP and DONE |
| `price_list_offers` | 105400 | 1775 | RunShipyard opened from the offer list |
| `refused` | 110900 | 1778 | RefuseShipSale: "Sorry captain, I would love to sell you this ship, but you lack the experience." with DONE |
| `refused_done` | 116400 | 1781 | the price list after DONE of the refusal |
| `offers_back` | 121900 | 1784 | the offer list after CANCEL |
| `frigate_confirm` | 127400 | 1787 | ConfirmBuyShipOffer: Frigate, Damage: light, COST 16679, Funds 46370, "Are you sure?" |
| `frigate_refused` | 132900 | 1790 | the same refusal, after YES on the Frigate's Buy |
| `frigate_done` | 138400 | 1793 | the offer list after DONE of the refusal |
| `dock_refused` | 143900 | 1796 | the offer list closed with DONE: the dock again |
| `sell_prompt` | 152400 | 1799 | "Merchant, Ship Value: 10000, Do you want to sell?" with YES and NO |
| `waiting` | 157900 | 1802 | "Your new ship is waiting for you. All you need to do is outfit her, and you're ready to sail." with DONE |
| `name_prompt` | 163400 | 1806 | "New ship name:" with Hind |
| `named` | 168900 | 1807 | the dock after Return: the default name is kept |
| `left` | 175400 | 2134 | the port of Liverpool after DONE of the dock |

The picture numbers are those of `build/replay/commission-ship/pictures.txt`: the picture on screen at the shot's time.

## Clicks that matter

- Dock: BUY SHIP (216, 48), SELL SHIP (267, 48), DONE (267, 65).
- No offers (OfferCommissionShip): COMMISSION SHIP (120, 38), DONE (200, 38).
- Price list (RunShipyard): a type row at x 18, y 34 + 16k (k = 0 Fluyt to 5 Fourth-Rate: y 34, 50, 66, 82, 98, 114).
  CANCEL (160, 128).
- Price panel (ConfirmShipPurchase): YES (130, 127), NO (180, 127).
- Messages: DONE (160, 28) for "completed in N months", (160, 38) for the refusal, (160, 48) for "waiting for you".
- Offer list: COMMISSION SHIP (100, 101), Buy on the Frigate (23, 34), DONE (205, 101).
- Frigate confirm: YES (136, 177).
- Sell prompt: YES (64, 74).

## Set lines

- `+1500 set 0x973FA char 0`: g_shipOfferCount 0, so BUY SHIP runs OfferCommissionShip (RunDockMenu, p4B02E.c:343).
- `+1500 set 0x973FA char 2`: the two offers are listed again. The offer table was not changed by the first path.
- `+1500 set 0xB8D1C char 0` (g_player.rank) and `... char 2`: the rank 0 refusals, then the rank of the captain back to 2.
- `+1500 set 0xB078D int 0`: the months of the order (g_commission.monthsLeft, an int) are 0 at the order's port. In the
  game, UpdateTurn counts them down. Setting them is the shortcut for the arrival.

## Game functions reached (`--functions`, 135 game functions in `build/replay/commission-ship/functions.txt`)

Commission (the eight targets, all reached): `OfferCommissionShip` 0x4BC31, `RunShipyard` 0x49B13,
`DrawCommissionPriceList` 0x48E8F, `ConfirmShipPurchase` 0x49631, `RefuseShipSale` 0x3258B, `DrawCommissionConfirm` 0x493FD,
`TryCommissionShip` 0x4956A, `ApplyShipTypeStats` 0x4A3A5.

Dock and offers (other functions of the route): `RunDockMenu` 0x4BF55, `DrawDockMenu` 0x4B5D6, `RunBuyShipScreen` 0x4A489,
`DrawShipOfferList` 0x48AF1, `ConfirmBuyShipOffer` 0x4B72D, `ReceiveCommissionedShip` 0x4B02E, `SellShipAtDock` 0x4B183,
`DrawSellShipPrompt` 0x4AAA9, `AddSoldShipToOffers` 0x4AD5B, `ResetPlayerShipState` 0x4AC73, `AskNewShipName` 0x3EB51.

Not reached here: `SellCurrentShip` 0x49D3D (the BUY path's sale of the ship aboard: the buys were refused first),
`TakeOfferedShip` 0x4A20E, `ViewShipOffer` 0x48650.

## Findings

- **The dock over the price list** (`dock_ordered`, picture 1769). After CANCEL on the price list opened from the no-offers
  panel, "Which dock?" is drawn over the price list, not over the port. The reason is in the code: OfferCommissionShip calls
  `RunShipyard(port)` and returns (p4B02E.c:306-307) without `LoadPortScene`, so the price list stays on the surface and
  RunDockMenu's `DrawDockMenu()` draws over it. The offer-list path does reload the port scene and the offer list after
  RunShipyard (p4A489.c:59-62), and its pictures (`offers_back`, `dock_refused`) are clean. The original does this, so the
  standalone game should match it.
- **The rank rule of ConfirmShipPurchase** (p49631.c:43): types 2 to 5 need rank 1, and types 4 and 5 (East Indiaman,
  Fourth-Rate) need rank 2. Rank 0 refuses types 2 to 5. Rank 1 (types 4 and 5 refused) is not run. The same rule is in
  ConfirmBuyShipOffer (p4B02E.c:265-266).
- **SellShipAtDock's stranded test** (p4B02E.c:117-118): when `port == g_commission.port` and `g_commission.monthsLeft == 0`,
  the sale is not stranded, whatever the offers. That is the arrival. Then YES calls ReceiveCommissionedShip, which calls
  ApplyShipTypeStats when the port is the order's port and the months are 0 (p4B02E.c:34-39).
- **The arrival's ship is not pictured.** After ApplyShipTypeStats, no OUTFIT or view shows the Fluyt (its cargo, sail speed
  or crew), so the picture proves the message, not the stats.

## What the scene does not cover

- A second order while one is on the way: TryCommissionShip with g_shipOnOrder at 1 ("Your first mate reminds you that
  you've already commissioned a ship.").
- "Sorry, you haven't the funds." (ConfirmShipPurchase, gold below the price).
- The NO buttons: the price panel, the sell prompt and the Frigate's confirm.
- Rank 1, and the stranded message of SellShipAtDock (the sale away from the order's port).
- The months counting down through turns, and the port's "News from the dock" (AnnounceShipReady) when a ship is ready.
