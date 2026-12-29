# Replay: market

`tests/replays/market.txt` enters the market of Liverpool from the port and then does the following:

1. Buys goods (1 Coffee and 1 Sugar, then 5 Wool and 5 Silk), and ACCEPTs them.
2. Sells 5 Wool, then tries to sell 5 Coffee with 1 aboard, and ACCEPTs.
3. Tries to buy 50 Ivory (the port has 51), then 50 more (the stock runs out), then 50 Opium (the gold runs out
   after four units).
4. LEAVEs with changes pending: NO stays, CANCEL undoes the pending buys, then one Tea is bought and LEAVE with YES
   drops it.
5. Enters the market again and LEAVEs with no changes.

The run ends at 143000 ms with `end of the replay` (3201 pictures). `--twice` passes: two runs give the same lines.

Run it:

    tools/box python3 tools/replay.py tests/replays/market.txt --original --functions --twice

The output is in `build/replay/market/`. Each shot below is `build/replay/market/<name>.png`.

## Shots that show the scene

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | the intro, the new captain, the port and its menu (the start script) |
| `back` | 51400 | the port again, after the checkbox of Return to Port |
| `market` | 58900 | the market: 15 goods, Gold-5000, tonnage 24/300, nothing aboard |
| `bought1` | 63700 | Coffee 1 and Sugar 1 aboard (pending), Gold-4850 |
| `bought5` | 70000 | Wool 5 and Silk 5 pending, UNIT 5, Gold-4200 |
| `accepted1` | 74500 | after ACCEPT: Wool 5 and Silk 5 stay aboard, Gold-4200 |
| `sold_wool` | 77650 | Wool sold, Gold-4470, Wool 0 aboard |
| `sold_coffee` | 80800 | 5 Coffee asked for, 1 was there, the sale stops at Coffee 0 aboard |
| `accepted2` | 85300 | after the second ACCEPT |
| `ivory50` | 91450 | 50 Ivory bought; the port has 1 left, Gold-1033 |
| `ivory_stock` | 94600 | the last Ivory bought: the port's stock is 0, Gold-963 |
| `opium_gold` | 97750 | 4 Opium bought at 240; the tap stops there with Gold-3, because 3 gold is less than the next unit's price |
| `leave_prompt` | 102250 | "Leave without finishing this transaction?" with YES and NO |
| `stays` | 106750 | NO: the market stays with the changes pending |
| `cancelled` | 111250 | CANCEL: the pending buys are undone, Gold-4533 |
| `tea` | 115900 | one Tea pending, Gold-4453 |
| `leave_prompt2` | 120400 | the question again, with the Tea pending |
| `left` | 127900 | YES: back in the port; the pending Tea is dropped |
| `market_again` | 135400 | the market opened again: Gold-4533, Silk 5 and Sugar 1 aboard, no Tea |
| `left_again` | 142900 | LEAVE with no changes: back in the port, no question |

## Game functions reached (`--functions`)

The run reached 113 game functions. The ones that the market uses:

| Address | Name | Part |
|---|---|---|
| 0x2306F | RunPortScreen | the port, which calls the market from its hot rectangles |
| 0x1E1B9 | RunMarketScreen | the market loop: goods rows, UNIT, ACCEPT, CANCEL, LEAVE |
| 0x1D685 | ResetTransaction | the start of a transaction (copies the stocks and gold) |
| 0x4C32F | DrawPortGoodsTable | the goods table of the market |
| 0x1BCFF | TradeGoodUnit | one unit bought or sold (the gold, hold and stock limits) |
| 0x1DED7 | ConfirmLeaveTransaction | the "Leave without finishing" prompt |
| 0x118B7 | CalcTotalTons | the tonnage of the hold |

Other reached functions are the port's own (LoadPortScene, PlayPortMusic, GeneratePortCharts, LoadPortTable and the
rest of the day setup), which the port screen runs when it is entered.
