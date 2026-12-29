# Replay: dealer (complete)

**Status: complete.** `tests/replays/dealer.txt` reaches both tavern dealers: the estate dealer of the Liverpool tavern
(Buy Estate, declined with NO, bought with YES) and the art dealer of the Lisbon tavern (Approach dealer, the painting
declined with NO, bought with YES and DONE). After the purchase the tavern has no dealer, and the run leaves the tavern
and ends in the port of Lisbon.

The art dealer is reached without a voyage. At sea, two timed `set` lines put tavern person 0 and the ship into Lisbon
(port 27). The original reaches the same screens by a voyage to a port that holds one of the six tavern people; the
voyage is not played here (see "Why the arrival is forced"). Nothing in the emulator blocked the scene.

## Command

    tools/box python3 tools/replay.py tests/replays/dealer.txt --original --functions --twice

Result: `dealer: 6027 pictures, 206700 ms: end of the replay`. `--twice` passed: the second run gave the same
`pictures.txt`, so the tool printed no difference. The `--functions` list has 145 functions (below).

## The art dealer: the full condition chain (from the code)

Sources: `build/evidence/p3EB51/code.c` (RunTavernScreen), `p2306F/code.c` (RunPortScreen), `p2FB93/code.c` (RunVoyage),
`p3D78F/code.c` (ShowArtOffer, OfferArtFromPerson), `p33DAB/code.c` (LoadPortCoordsAndRegionTables), `p31CCE/code.c`
(PlaceTavernPeople), `p32FA2/code.c` (StartNewGame), `original/PCOORDS.TXT`.

1. **The port screen and its tavern box.** RunPortScreen (p2306F) is called with the port as EAX. Its six hot rectangles
   come from the port's region (`g_regionRects`, set in LoadPortCoordsAndRegionTables; the region of a port is the third
   number of its line of PCOORDS.TXT). The Tavern box is rectangle 0, tested strictly: left < x < right and top < y <
   bottom. The home port (23, Liverpool) uses the region 5 rectangles, as does a port of region 5.
   - Region 5 (Liverpool): x 1 to 77, y 9 to 101.
   - Region 3 (Lisbon, port 27; PCOORDS.TXT line 28 is `499 183 3 2 1 6`): **x 1 to 93, y 81 to 156**. So a click at
     (40, 80) misses it (the top edge is strict), and (40, 100) enters.
   - Region 3 Dock: x 153 to 208, y 123 to 155. The status line of the port reads "Enter Dock" at (190, 130) in the
     picture (`hover_dealer` of the first run; see "What the first run showed").
   The tavern is entered by RunTavernScreen(port, cStack_24) (p2306F code.c line 568).

2. **cStack_24 is the dealer index.** It is -1 at the start (line 67). Inside the arrival block
   (`if (g_visitPortIndex != in_EAX)`, line 235), the loop at lines 345 to 349 takes the first of the six tavern people
   k = 0 to 5 whose port byte (0xB0802 + 3k, `fields.csv`; read at 0x238DE) equals the port; cStack_24 = k, else it stays
   -1. Line 381: if the port is the home port (`g_player.homePort`), cStack_24 is set to -1 again. Line 570: after the
   tavern, if the port byte of person cStack_24 is -1 (bought or gone), cStack_24 = -1.

3. **The tavern box** (RunTavernScreen, p3EB51). The dealer box is x 160 to 229, y 94 to 179 (0x9F < x < 0xE6,
   0x5D < y < 0xB4). Its condition is `cStack_18 >= 0`, the dealer index passed in.
   - hover: the label "Approach dealer" is tested after the sailor, soldier, apprentice and passenger boxes, and before
     Buy Estate, the second passenger and Leave Tavern. So it wins at (190, 130) for any dealer index.
   - click: the dealer test comes before the estate test and the passenger and Leave Tavern tests. A click calls
     `OfferArtFromPerson(port, cStack_18)`; when it returns 1 (bought), cStack_18 = -1.

4. **The offer** (OfferArtFromPerson, p3DB07; ShowArtOffer, p3D78F). It reads art.txt for the painting of the person's
   variant byte and plays the clip of its kind. The price `g_artPrice` is 10000 + RandomBelow(10000) with no painting
   owned (UpdateArtPrice, 0x66E86). The buttons: YES x 113 to 159, y 61 to 75 (click 136, 68); NO x 161 to 207, y 61 to
   75 (click 184, 68). With enough gold (`g_artPrice <= g_player.gold`): the DONE box of WaitForDoneButton(0x78, 0x32)
   at x 121 to 167, y 51 to 65 (click 144, 58); the gold is reduced, the painting goes into `g_player.ownedArt`, and the
   person's port byte is set to -1 (so the dealer leaves). Without enough gold: "I'm sorry, but you don't have enough
   gold." and nothing is bought.

5. **Where the person's port comes from.** PlaceTavernPeople (p31CCE, 0x32E62) sets the six ports at random: person 0
   in 0 to 5, person 1 in 26 to 34 except 27, person 2 in 54 to 59, person 3 in 36 to 45, person 4 in 46 to 53, person 5
   in 6 to 19. It is called by StartNewGame (p32FA2), after the ship name, and by ReplaceLostShip (p55304 line 150).
   None of these ranges holds 23 (Liverpool), so the home port never has a dealer, whatever the set lines do.

So a dealer shows when RunPortScreen arrives at a port P other than the home port, some person k has port byte P at
that arrival, the Tavern box of P is clicked, and (190, 130) is over the dealer box.

## Why the arrival is forced

- **Set lines before the arrival at the start do not work.** PlaceTavernPeople is the last call StartNewGame makes
  (p32FA2), and the port's arrival search comes straight after it. No clock advance was measured between
  them: their timed sets after the ship name's Enter all showed Buy Estate. A set before PlaceTavernPeople is overwritten by it.
- **A voyage is not used.** An arrival at another port is RunVoyage's port block (p2FB93) or the "Enter port" of the sea
  view (HandleSeaViewClick, p2559B line 449). `sailing.md` records that the first gunports warning comes about 83 s
  after leaving port and that the combat did not end in that replay. Not tried here.
- **The route used.** RunVoyage tests `g_inPortUnk` (0xB8EDF) at the top of each pass (0x2FBE0). When it is above 0, the
  port block calls `RunPortScreen` with EAX = that byte (0x2FBFD: `mov eax, [0xB8EDC]` then `sar eax, 0x18`). So setting
  `g_inPortUnk` to 27 at sea enters Lisbon. RunVoyage clears `g_inPortUnk` when the sea starts (0x2FCD9), so the set
  comes a few seconds after the Leave Port click, and it comes long before the first warning (about 83 s).
- The person's port is set to the same port just before it (`set 0xB0802 char 27`), so the arrival search finds person 0
  and cStack_24 = 0.

This is a state change by set lines, which the replay rules allow. Because the standalone game is run with the same
lines, the comparison is like for like, but the arrival is a teleport: the ship at sea was still near Liverpool, and the
port is entered without the Enter port prompt.

## Shots (`build/replay/dealer/<name>.png`)

The times are the cumulative times of the replay lines. The run's clock ended at 206700 ms while the lines add to
203700 ms, so the times may be up to 3 s off.

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | the intro, the new captain Koomey, the port and its menu (the start script) |
| `back` | 51400 | the port again, after the checkbox of Return to Port |
| `market` | 58900 | the market with Gold 1000000 (the cheat's gold) |
| `left_market` | 66400 | the port again after LEAVE with no changes |
| `tavern` | 73900 | the Liverpool tavern; the label is the passenger box (the mouse is still at 40 80) |
| `hover` | 76900 | the box at x 160 to 229, y 94 to 179 reads **Buy Estate** |
| `offer` | 82400 | "Captain, it is time to rise to the pinnacle of your class ... the most extravagant estate in the nation for only 714000 gold. Will you buy it?" with YES and NO |
| `declined` | 86900 | NO: the tavern stays. The label reads Leave Tavern because the NO centre (184, 78) is on the edge of the Leave Tavern box (x 172 to 184) |
| `offer_again` | 93900 | the same offer, shown again |
| `estate` | 100400 | the estate house after YES: gold paid, "You have no treasures", DONE at the right (about 296, 112) |
| `estate_done` | 105900 | the tavern again after DONE (the mouse is on the apprentice box) |
| `hover_after` | 108900 | the box is empty: no Buy Estate after the purchase |
| `left` | 116400 | the port, the label reads Leave Port |
| `market_after` | 123900 | the market with Gold 286000 (1000000 minus 714000) |
| `left_again` | 131400 | the port again, after LEAVE with no changes |
| `menu_leave` | about 138900 | the Liverpool port menu before Leave Port |
| `sea` | about 148400 | the sea after Leave Port, date box Jan 1650, CABIN and CANNON |
| `lisbon` | about 154600 | the port of Lisbon after the arrival |
| `tavern_lisbon` | about 162100 | the tavern of Lisbon with the dealer (the woman in the yellow hat, at the centre) |
| `hover_dealer` | about 165100 | the dealer box at (190, 130) reads **Approach dealer** |
| `art_offer` | about 170600 | "I have obtained one of the strange head dresses that the natives use in their rituals. Would you like to buy it for 15344 gold?" with YES and NO |
| `art_declined` | about 175100 | after NO: the tavern again, the dealer still there |
| `art_offer_again` | about 182100 | the same offer, shown again |
| `art_paid` | about 187600 | "This will make a wonderful addition to your collection. Your standing among the elite is sure to rise." with DONE |
| `art_done` | about 193100 | the tavern after DONE: the dealer is gone from the tavern |
| `hover_after_art` | about 196100 | the box is empty: no label |
| `lisbon_left` | about 203600 | the port of Lisbon after Leave Tavern (the label reads Lisbon Leave Port) |

## Game functions reached (`--functions`, `build/replay/dealer/functions.txt`, 145 functions)

Art dealer: `OfferArtFromPerson` 0x3DB07, `ShowArtOffer` 0x3D78F, `UpdateArtPrice` 0x66E86, `RunTavernScreen` 0x3EBE6,
`DrawTavernScene` 0x3DFFF, `WaitForDoneButton` 0x3B7A7.

Port and sea: `RunGame` 0x31F23, `StartNewGame` 0x32FA2, `PlaceTavernPeople` 0x32E62, `ApplyCaptainNameCheat` 0x35046,
`RunVoyage` 0x2FB93, `RunPortScreen` 0x2306F, `RunMarketScreen` 0x1E1B9, `GeneratePassengers` 0x605B5.

Estate: `OfferEstate` 0x3E2DC, `RunEstateScreen` 0x6010D, `RaiseEstatePricesUnk` 0x11A2A, `ResetVoyageState` 0x34A25.

Not reached: `HandleSeaViewClick` 0x2559B (the sea-view arrival).

## What the first run showed (fixed in the scene file)

The first run clicked (40, 80) for the tavern at Lisbon. That is on the top edge of Lisbon's Tavern box (y must be above
80), so nothing happened. The next click, (190, 130), was then in Lisbon's Dock box, and the port opened "Which dock?"
(RunDockMenu). The scene file now clicks (40, 100). The sequence after that matched the design. The region table
(LoadPortCoordsAndRegionTables, region 3) gives the box; the first run's pictures showed the miss.

## Estate tiers (kept from the earlier run)

- The box offers the estate tier that the home port computed when it was entered (p2306F, around 0x239F4): tier 2 when
  the gold is at least the tier 2 price and the tier 2 flag is clear, else tier 1, else tier 0, else no box. The
  offer text shows 714000 for tier 2 here; the other two prices are not known.
- Only tier 2 was reached. At the first visit the gold is 5000 (Drake): no box. With Gman (a name cheat that sets 50000
  gold) there is no box either, so the tier 0 and tier 1 prices are above 50000. Between 50000 and 714000 there is no
  gold value the name cheats give, so tier 0 and tier 1 were not seen, and their texts are not in these pictures.
- After the purchase the tier byte is set to -1 (the tavern code, p3EB51), and the box is gone (`hover_after`).

## Other findings

- The helmsman: Koomey's cheat sets `g_player.hasHelmsman` (p35046 line 60), so Leave Port asks nothing. Without a helmsman, the
  port asks "You do not have a helmsman" (p2306F line 495), with YES at about (120, 48).
- The `g` cheat (HandleKeyPress, p35C67, +100000 gold) needs a zero key code and then `g`. The replay tool's named keys
  send only the scan codes they list, so this cheat cannot be typed. `key g` on the title screen did nothing.
- The name cheats used here: `Gman` (gold 50000, no estate box at Liverpool) and `Koomey` (gold 1000000, the estate box and
  the offer above). Koomey also gives a class 4 ship, hull 10000, a helmsman of skill 10 and every chart.
- Earlier attempt not used: save and load from the title menu, after setting the port byte. The decompiled title branch
  does not set EAX before RunPortScreen, so the arrival port of a load was not established. This replay does not use it.
