# Replays: a very rich captain

A `float` holds an int exactly only up to 16777216. The original computes with money in `float` and in x87 registers, so
above that sum the last digits depend on where a value is rounded. Modern compilers round at other places than Watcom.
These replays give the captain more money than that, in scenes of other replays.

| Replay | Scene | Money above 16777216 | Function |
|---|---|---|---|
| `rich-market` | `market.txt`, then the ammunition page of `supplies.txt` | gold | `TradeGoodUnit` (0x1BCFF), `RunAmmunitionScreen` (0x464D4), `RunSuppliesScreen` (0x46D57) |
| `rich-bank` | `wages.txt`, a voyage over the end of the year | six bank balances, the interest paid so far, the year's income, the tax owed | `UpdateBankRatesUnk` (0x38566), `AssessMonthlyTax` (0x5FFC4) |
| `rich-hail` | `passing-hail.txt`, with fewer planks than the ship asks for | gold, the year's sales | `RunShipHail` (0x643E0) |

The source marks these places with `HW_EXACT`, `HW_ADD_EXACT`, `HW_ADD_FLOAT` and `HW_SUBTRACT_FLOAT`
(`src/platform/hw.h`). Without the marks the build with GCC fails `rich-bank` and `rich-hail`, and the build with
Clang fails `rich-bank` and `rich-market`.
