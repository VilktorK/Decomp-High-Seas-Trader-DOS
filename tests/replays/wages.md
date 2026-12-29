# Replay: wages and tax (complete)

**Status: complete.** `tests/replays/wages.txt` shows the wages and the tax falling due, paid and unpaid, in one run:
the port (the owed wages and the tax the collector asks for, first unpaid, then paid), the sea turns (the wage paid, two
turns unpaid, then the owed wages paid), the year's end (the tax assessed) and the year's ledger (the Wages row). It
passes `--twice`.

## Command and result

    tools/box python3 tools/replay.py tests/replays/wages.txt --original --functions --twice

Result: `wages: 3356 pictures, 195414 ms: end of the replay`. The two runs gave the same lines. The output is in `build/replay/wages/`, shot by shot as `<name>.png`.

## What the game does (from the code, checked in the run)

- **A turn is 5000 sea frames.** `UpdateSeaFrame` (0x1A0F7) counts `g_turnTicks` (0x97349); at 5000 it calls `UpdateTurn`
  (0x672CE). The replay sets `g_turnTicks` to 4999 to make the next frame a turn, so each turn comes at once. Combat
  stops the count.
- **The wage** is `PayCrewWages` (0x5F1E6): sailors × 5, soldiers × 7 and apprentices × 3 (the rates in the Crew Log),
  each divided by 12 separately, plus the helmsman's wage divided by 12. In this scene: 50 sailors, rate 5, so
  250 / 12 = **20 gold a month** (the `crew_log` shot: "Sailor Wages: 250", "Helmsman: None").
- **Paid.** The whole wage is booked to the Wages expense (the ledger's `expense5Unk`, 0x99600) and taken from gold
  (`g_player.gold`, 0xB8A38). In the unpaid case only the part gold paid is booked (see the ledger below).
- **Unpaid.** When gold is short, the shortfall is set as `g_player.wagesOwed` (0xB8B78), morale drops by 5, the wage booked
  is only what gold paid, and `WarnUnpaidWages` (0x5EFE1) shows "Nervously, you announce ..." at sea (not in a voyage
  leg). Two unpaid turns in a row show the warning twice, and the Wages row gains nothing for them (see below).
- **Owed wages paid.** A later turn pays the owed amount once gold covers it: "Now that you can afford them, you pay the
  wages you owe your crew", morale up 3. In port, `RunPortScreen` (0x2306F) does the same on leaving, and asks first
  when gold is short: "You still owe N in wages to your crew. Are you sure you want to leave without enough gold to pay
  them?" (YES leaves, morale down 20; NO stays).
- **Tax on leaving.** `RunTaxCollector` (0x5FE44) runs when the player leaves, or enters, a port of the player's nation.
  With tax owed it shows "The tax collector jumps aboard your ship ... you owe N in taxes", takes the tax from gold and
  clears `g_player.taxOwed` (0xB8D0B), or keeps the ship in port when gold is short ("You cannot leave port until you have
  raised sufficient funds to pay him").
- **Tax assessed at the year's end.** `UpdateTurn` runs `AssessMonthlyTax` (0x5FFC4) only when `g_month` (0x973AC)
  passes 11, so it runs once a year, not monthly (the symbol note in `data/symbols/game.csv` says "Once a month" and is
  wrong). It adds round(net × `g_player.taxRate`) to `g_player.taxOwed` when this year's net (incomes minus expenses) is positive.
  The same year's end also runs `RollYearLedger`, `UpdateMonthlyRatingUnk` and `UpdateBankRatesUnk`.

## Set lines used (why each is needed)

| Line | Why |
|---|---|
| `set g_player.wagesOwed int 150`, `set g_player.taxOwed int 200`, `set g_player.gold int 100` (port) | the owed wages and the tax are more than the gold, so both are unpaid on leaving |
| `set g_player.gold int 1000` (port) | gold covers both, so the owed wages and the tax are paid on the second leave |
| `set g_player.water`, `g_player.meat`, `g_player.rum`, `g_player.fruitStock` int 100000 (port) | with the crew's rations short, `ShowNextRationsMessage` (0x5EDC4) waits for DONE on every turn from the second, which stops the turns. The supplies are a scene of their own, so the stocks are raised here |
| `set g_turnTicks int 4999` (sea) | the next frame is a turn (`UpdateTurn`), without waiting 83 s |
| `set g_player.gold int 0` / `500` (sea) | turns 2 and 3 with no gold (unpaid); turn 4 with gold for the wage and the owed amount |
| `set g_month char 11` and `set 0x99620 int 2000` (sea) | the next turn is the year's end, and the year's passenger income (`passengerIncomeUnk`, 0x99620) makes this year's net positive so the tax is assessed (the net is 2000 − 230 = 1770) |

## Shots that show the scene (`build/replay/wages/<name>.png`)

| Shot | What it shows |
|---|---|
| `name`, `port`, `moved`, `menu`, `back` | the intro, the captain, the port and its menu, Return to Port (as `start.txt`) |
| `menu_due` | the port menu before the owed wages and the tax are set on leaving |
| `owed_prompt` | "You still owe 150 in wages to your crew. Are you sure you want to leave ...?" with YES and NO |
| `owed_no` | after NO: "The tax collector jumps aboard your ship ... Drake, you owe 200 in taxes ... You cannot leave port until you have raised sufficient funds to pay him." |
| `tax_blocked` | after its DONE: the port, the ship still in harbour |
| `menu_paid`, `owed_paid_port` | the second leave with gold 1000: "Now that you can afford them, you pay the wages you owe your crew" |
| `helmsman_again` | "You do not have a helmsman ... leave the port?" |
| `tax_paid_prompt` | "... you owe 200 in taxes ... He withdraws 200 gold from your coffers and leaves whistling" |
| `sea_start` | the sea after the port, Jan 1650 |
| `cabin_sea`, `logs_menu`, `crew_log`, `logs_back1`, `cabin_back`, `sea_1` | the cabin, View Logs, the Crew Log ("Sailors: 50", "Wage Rate: 5", "Sailor Wages: 250", "Helmsman: None") |
| `turn1_paid` | after turn 1 (gold 630 covers the 20 wage): no warning, Feb 1650 |
| `turn2_unpaid` | "Nervously you announce to your crew that you do not have enough gold to pay their wages for the past month." |
| `after2` | the same box dismissed (DONE), Mar 1650 |
| `turn3_unpaid`, `after3` | the warning again on turn 3 (still no gold), Mar 1650 and then Apr 1650 |
| `turn4_owed_paid` | "Now that you can afford them, you pay the wages you owe your crew." (gold 500), Apr 1650 |
| `after4` | the sea after it, May 1650 |
| `year_end` | after the year's end: Jan 1651 |
| `cabin_sea2`, `logs_menu2`, `records_ledger`, `logs_back2`, `cabin_back2`, `sea_end` | the Records Log: "Records of the Hind", Last yr. column: Opening 5000, Passengers 2000, Wages −230, Taxes 0, Profit 1770; Curr. Opening and Balance 440 |

Checked by the ledger (Last yr. column of `records_ledger`): the Wages row is 230 = 150 (owed, paid in port) + 20 (turn 1)
+ 20 (turn 4, this month) + 20 (turn 4, the owed amount) + 20 (the year's end turn). The two unpaid turns (2 and 3) add
nothing, because `PayCrewWages` books only what gold paid.

## Game functions reached (`build/replay/wages/functions.txt`, 164 functions)

`PayCrewWages` 0x5F1E6, `WarnUnpaidWages` 0x5EFE1, `RunTaxCollector` 0x5FE44, `AssessMonthlyTax` 0x5FFC4,
`UpdateTurn` 0x672CE, `UpdateSeaFrame` 0x1A0F7, `UpdateCrewTurn` 0x5F389, `RollCrewDesertion` 0x5FB43, `RollMutiny`
0x5FAC8, `RollYearLedger` 0x11927, `UpdateMonthlyRatingUnk` 0x151B3, `UpdateBankRatesUnk` 0x38566, `RunPortScreen`
0x2306F, `DrawCrewLogPage` 0x5AAA8, `DrawRecordsScreen` 0x5B4F4.

Not reached: `ShowNextRationsMessage` 0x5EDC4 (the stocks are raised), `ShowMutiny`.

## Findings to check against the standalone game

1. **The tax paid to the collector is not in the ledger's Taxes row.** `RunTaxCollector` takes the 200 from gold and clears
   `g_player.taxOwed`, but the Records Log shows Taxes 0 for the year (the Wages row does show the wages). Check the standalone
   gives the same.
2. **Owed wages are replaced, not added to** (`PayCrewWages` at 0x5F28F assigns `g_player.wagesOwed`). This comes from the code
   only: the replay does not show the owed amount after the two unpaid turns, since the owed amount is visible only in
   port. A port visit after two unpaid turns would show it ("You still owe N").
3. **The tax assessed at the year's end is not visible on screen.** The amount is round(1770 × `g_player.taxRate`) added to
   `g_player.taxOwed`; no port follows, so it is not collected in this replay. The `pictures.txt` line of `year_end` has a
   changed saved-globals checksum, which shows the change but not its value.
4. **The helmsman question did not show after the owed-wages NO.** On the first leave, the NO on the owed question was
   followed straight by the tax message. The NO click is held for 200 ms, and the helmsman question seems to take it
   (not verified). The result is the same (the port does not leave); the scene does not click the helmsman question there.
5. **A DONE box ends when the pointer is inside it**, not on a click (`WaitForDoneButton`, 0x3B7A7: the loop runs while
   the pointer is outside the box). In the replay, a click on the wages warning followed 100 ms later by a move away did
   not dismiss it; leaving the pointer there for 3 seconds did. The scene keeps the pointer on each DONE for the shot and
   moves it away afterwards (`move 300 120`). A pointer left on a box ends the next box with the same place at once.
   This is a point about the replay tool, not the game.
6. The rations warning (`ShowNextRationsMessage`) comes from the second turn with 50 sailors and the starting stocks, and
   waits for DONE at (200 to 248, 20 to 36). It is left out of this scene by raising the stocks.

## Not done

- The owed amount after two unpaid turns and the tax amount are not shown on screen (findings 2 and 3).
