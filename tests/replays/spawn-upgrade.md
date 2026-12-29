# Replay: spawn-upgrade

`tests/replays/spawn-upgrade.txt`: a new English captain in Liverpool, the outfit screen (Dock, OUTFIT, CANNON/REPAIR),
UPGRADE ALL with its YES, then Leave Port with the tavern outcome 0, which spawns ships. The run ends at the sea, where
the spawned ship has opened its gunports (the replay stops there: a sea cabin is blocked by that ship).

Run it:

    tools/box python3 tools/replay.py tests/replays/spawn-upgrade.txt --original --twice --functions

Result: `spawn-upgrade: 2197 pictures, 94100 ms: end of the replay`, `--twice` run (the two runs give the same lines).
Output: `build/replay/spawn-upgrade/`.

## Functions reached (`--functions`)

| Address | Name | Reached by |
|---|---|---|
| 0x42F23 | UpgradeAllAtPort | UPGRADE ALL (x 53 to 115, y 161 to 175) in RunOutfitScreen; it asks "Cost: 1944 Are you sure?" and YES upgrades |
| 0x4EA10 | SpawnShipGroup | RunPortScreen, Leave Port with g_tavernOutcomeUnk (0xB8EE1) set to 0 |
| 0x4E4E4 | InitShipNearPlayer | SpawnShipGroup, once per new ship |

FadePalette (0x622E3) is not reached: it runs only from ApplySequencePalette (0x61ECC) on an animation sequence record
(PlayAnimation, from PlayIntro and ShowEndingAndQuit). No route here sets such a record.

## Shots

| Shot | What it shows |
|---|---|
| `upgrade_prompt` | "Cost: 1944 Are you sure?" with NO and YES, after the UPGRADE ALL click |
| `upgraded` | the outfit screen after YES; "Repairs: excellent" |
| `leaving` | the helmsman question (YES and NO) |
| `sea` | the sea, with the gunports message: "The approaching ship has just opened its gunports!" |

## Notes

- `set 0xB8AE4 char 0` makes the upper hull sector 0 quality 0, so the UPGRADE ALL test passes against the port's
  repairQuality (excellent here).
- `set 0xB8EE1 char 0` (g_tavernOutcomeUnk) is set in port before Leave Port. RunPortScreen sets it to -1 on each entry.
- The sea chart list (PlacePortPopup) cannot follow a spawn in this run: the cabin at sea is blocked by the ship that
  has opened its gunports. It is in `port-popup.txt`, which leaves port with no spawn.
