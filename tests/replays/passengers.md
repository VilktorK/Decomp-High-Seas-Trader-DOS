# Replay: passengers (partial)

**Status: partial.** `tests/replays/passengers.txt` reaches the core of the scene: a passenger is offered in the tavern
of Liverpool, the talk shows, NO leaves the passenger in the tavern, YES takes the passenger aboard, and the Records
book shows the passenger manifest. It covers **one** talk (a cargo offer) and **no** refusal, no full ship and no
second passenger. The gaps are listed below.

The file starts with the lines of `tests/replays/start.txt` (intro, a new game as an English captain, the first port),
then `Return to Port`, the tavern, and the passenger.

## Command

    tools/box python3 tools/replay.py tests/replays/passengers.txt --original --functions --twice

Last result: `passengers: 2788 pictures, 144500 ms: end of the replay`. `--twice` passed (no "two runs give different
lines"). The output is in `build/replay/passengers/`; each shot below is `build/replay/passengers/<name>.png`.

## What the replay does

1. Enters the tavern of Liverpool (click `40 80`). The hover label reads "Approach passenger" over the left edge.
2. Approaches the passenger (click `40 80`): the talk, a cargo offer of 20 tons of Tobacco for 150 gold to Marseilles,
   with YES (`86 113`) and NO (`236 113`).
3. NO: the passenger stays in the tavern. Approaches again: the same talk.
4. YES: the passenger is taken aboard. The passenger is gone from the tavern, and the hover label no longer shows.
5. Leaves the tavern (`177 80`), opens the port menu (`160 100`), Go to Cabin (`110 82`), the cabin's logs (`120 84`),
   Records Log (`104 98`), then NEXT twice to the passenger manifest, and DONE (`160 192`).

## Shots that show the scene

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | the intro, the new captain, the port and its menu (the start script) |
| `back` | 51400 | the port again, after the checkbox of Return to Port |
| `tavern` | 58900 | the tavern; a man in red at the left edge with the label "Approach passenger" |
| `talk` | 66400 | "I'm offering 150 gold to take my cargo to Marseilles. Have you got room aboard your ship for another 20 tons of Tobacco? Your first mate notes that the port is present on your charts." with YES and NO |
| `declined` | 73900 | after NO: the passenger is still at the left. The label reads "Approach soldier" because the cursor rests on the NO spot, which is over the tavern's soldier area; the soldier screen did not open |
| `talk_again` | 81400 | the same talk after the second approach |
| `aboard` | 88900 | after YES: the passenger has gone from the left of the tavern |
| `gone` | 93400 | the same place with the mouse on it: no label, no passenger |
| `left_tavern` | 100900 | back in the port of Liverpool |
| `port_menu` | 108400 | the port menu |
| `cabin` | 115900 | the captain's cabin |
| `logs` | 120400 | the cabin's log menu: Trading log, Journal, Events log, Crew log, Records log, DONE |
| `records1` | 127900 | Records page 1, the ledger: Opening 5000 |
| `records2` | 132400 | Records page 2, the cargo manifest, with the tonnage block (the Psgr line) |
| `manifest` | 139900 | Records page 3, the passenger manifest: "Destination: Marseilles, Cargo: 20 tons of Tobacco, Pay: 150" |
| `records_done` | 144400 | the log menu again after DONE |

## Game functions reached (`--functions`)

The run reached 125 game functions. The ones this scene uses:

| Address | Name | Part |
|---|---|---|
| 0x3EBE6 | RunTavernScreen | p3EB51: the tavern loop; the passenger hot areas and the leave area |
| 0x3DFFF | DrawTavernScene | p3D78F: draws the tavern and the passenger sprite |
| 0x3C518 | ShowPassengerTalk | p3C518: the talk text and the YES and NO buttons |
| 0x3D23F | RunPassengerOffer | p3C518: waits for YES or NO; YES takes the passenger aboard |
| 0x605B5 | GeneratePassengers | p6010D: the offers of the port visit |
| 0x2306F | RunPortScreen | p2306F: the port visit, which sets the offers (it calls GeneratePassengers) |
| 0x1F677 | SettlePassengersAtPort | p1F2E3: the passengers at a port (reached in the port visit) |
| 0x11775 | CalcPassengerTons | p10B8B: the passenger tonnage (also used by CalcTotalTons) |
| 0x670F6 | RunPortMenu | p66DDC: the port menu |
| 0x22820 | RunCabinScreen | p22820: the cabin |
| 0x2CF5E | RunCabinLogMenu | p2CF5E: the log menu, Records Log included |
| 0x29D0A | ShowTradingLogPage | p290B7: the trading log pages, page 4 is the Records book |
| 0x5D815 | RunRecordsScreen | p5D815: the Records book pages |
| 0x5B4F4 | DrawRecordsScreen | p5B4F4: one Records page, the passenger manifest at page 2 |

## What is missing

The scene's talk is only partly covered. Not reached in this run:

- **The other talks.** Liverpool's one offer is a cargo offer (kind 2, variant 2). The kind 0 (no gold, "Can you help
  me?"), kind 1 (cargo owner, "I've got ... tons of ..."), kind 3 (prisoner, "Fellow countryman, I was unjustly
  imprisoned") and kind 4 (mission, "Fellow countryman, I am on a mission") talks are not shown, and nor are the other
  variants of kind 2.
- **The refusal.** When the nation of the passenger's destination is hostile, ShowPassengerTalk shows "The reputation of
  ... precedes you. This passenger will not talk to you." and waits on DONE. Not reached: it needs a hostile nation.
- **A full ship.** "you can only hold three passengers" and "there is no room for this passenger" (the tonnage limit)
  need more passengers aboard than this run offers.
- **The second passenger slot.** The right-hand area of the tavern (x 159 to 229, y 93 to 179) did not offer a passenger
  here: the visit made one offer. From the code (not tested), the left slot is the one that the click path checks first.
- **Passengers arriving at a port.** SettlePassengersAtPort is reached but the scene does not show a delivery or a fare.

What was tried:

- Waiting 4 seconds longer at the port before entering the tavern (`key space` and a 4 s wait, one run): the same
  passenger came out, with the same talk. The waits did not change this offer; the run was not tried with other timings.
- Not tried: another nation (the keys `d`, `f`, `s`, `e`, `p` pick the home port in StartNewGame, so another home port
  gives other offers); the voyage to another port. The sailing replay (`sailing.md`) reports that leaving port brings a
  hostile ship at sea within about 7 seconds, which the replay did not get past. The voyage was not tried here.
- Not tried: Restart Game (Game Options in the cabin, p35C67), which would start a new game in the same run and so
  roll the offers again.
