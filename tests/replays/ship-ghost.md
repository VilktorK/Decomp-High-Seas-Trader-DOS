# Replay: a ship's mark without a ship (complete)

`tests/replays/ship-ghost.txt` is `ship-collision.txt` with the ship's slot emptied while its code 100 is still in the sea
map. In play this needs a load: a game saved at sea before the ship came is loaded while the ship is in sight.

`ResolveShipEncounterUnk` (0x163AF) sets its class factor for ship types 0 to 5 only. For the empty slot (0xFF) it reads
`[esp + 8]`, where `CalcPlayerMoveDelay` (0x153F2) stored the sail condition factor just before: (300 - storm damage) / 300,
the value of `g_playerConditionFactorUnk` (0xB06F8). The replay sets the storm damage to 60, so the factor is 0.8. The
standalone game takes the factor from that global with `HW_LEFT` (`src/platform/hw.h`).
