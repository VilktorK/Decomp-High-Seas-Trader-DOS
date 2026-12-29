# Replay: battle-view

**Status: complete.** `tests/replays/battle-view.txt` runs to the end and passes `--twice`. It reaches the four targets
that were missing: `DrawMirroredSprite` 0x67FB2, `FireShipBattery` 0x2EF4E, `DrawShotSpriteUnk` 0x67CE3 and
`DrawSpriteColumn` 0x67C5F. 

## Command and result

    tools/box python3 tools/replay.py tests/replays/battle-view.txt --original --twice --functions

Result: `battle-view: 1698 pictures, 90619 ms: end of the replay`, one line and no difference between the two runs.
Output: `build/replay/battle-view/`.

## Shots that show the scene

Picture numbers are the picture on screen at the shot's time (`pictures.txt`).

| Shot | Time | Picture | What it shows |
|---|---|---|---|
| `sea_start` | 62.5 s | 1587 | the sea after Leave Port, no combat |
| `combat` | 64.8 s | 1600 | the combat panel (SURRENDER, AUTO, CANNON) |
| `damage` | 68.3 s | 1619 | the telescope with "Holland", and the Holland Fluyt sprite mirrored in it (`DrawMirroredSprite`) |
| `damage2`, `damage3` | 70.8 s, 73.3 s | 1629, 1637 | the telescope ring and the sea |
| `enemy_fire`, `enemy_fire2` | 76.3 s, 79.3 s | 1637 | the combat panel. An enemy volley draws no shot sprite: `FireShipBattery` makes no shot record |
| `ammo_menu` | 81.8 s | 1640 | "Select Ammunition type", Round 10, CANCEL |
| `ammo_empty` | 86.3 s | 1660 | "Out of ammo!" with DONE |
| `end_state` | 88.3 s | 1673 | after the DONE click; the combat panel again |
| `shot_a` to `shot_l` | 89.4 to 90.5 s | 1682 to 1696 | the player's broadside to the left: the shot on the horizon in `shot_f` (89.9 s, picture 1689) and `shot_g` (90.0 s, picture 1694) |

## Functions reached (final run)

The four targets:

- **`DrawMirroredSprite` 0x67FB2.** Reached from the telescope branch of `HandleSeaViewClick` (0x2559B) on the click 160 65 at
  68.3 s. The enemy's heading byte is then 6 (the sector in the sight is 4, mirrored: 3 to 8). By 76 s the heading is 5,
  still mirrored.
- **`FireShipBattery` 0x2EF4E.** Reached from `FireShipBroadside` (0x4F91C) in the first ticks after the ship starts to chase,
  before the combat shot (64.8 s), while fire side 2 (batteries 0 to 3) is set. The enemy's round stock goes from 100 to 88 (four batteries of three guns). The volley hits the
  player through `ApplyPlayerShotDamage` (0x26FD9), which is also reached.
- **`DrawShotSpriteUnk` 0x67CE3 and `DrawSpriteColumn` 0x67C5F.** Reached from `DrawVisibleObjects` (0x1555D) for the
  player's round shot: the click 75 150 (`FireCannonGroup` 0x2F483 with group 0xC, which runs `FireCannonBattery` 0x2E553 for
  batteries 0 to 3). The shot is listed by the wall ray (`AddVisibleObject` 0x3909A) and drawn when its delay is 0 (89.8 s).
  `UpdateShots` (0x66F5B) runs its 10 sprite frames, and the record is cleared by 90.1 s.

The other functions of the scene (reached in the same run): `DrawShipDamageChar` 0x2F737, `DrawShipDamage` 0x2F744,
`ReleaseBatteryCrewUnk` 0x4DE34, `FireShipBroadside` 0x4F91C, `SelectAmmunitionType` 0x2DE74, `DrawAmmunitionMenu` 0x2DC6A,
`ShowAmmoMessage` 0x2E410, `FireCannonBattery` 0x2E553, `RunVoyage` 0x2FB93, `RunPortScreen` 0x2306F, `DrawVisibleObjects`
0x1555D, `UpdateHostileShips` 0x18365, `TickHostileShip` 0x517B3, `UpdateShipEngagement` 0x5152C, `EnterCombatMode` 0x50FB3,
`HandleSeaViewClick` 0x2559B, `CastSeaRay` 0x15C9B, `AddVisibleObject` 0x3909A, `UpdateShots` 0x66F5B.

## The gates, and what the scene sets

The enemy's broadside follows `TickHostileShip` (0x517B3): `UpdateShipCombatState`, `UpdateShipEngagement` (fire side and
`canFireUnk`), then `FireShipBroadside`. Each gate below was read at runtime with a trial run, then fixed with a timed or
start-of-scene `set` line. They are in the order the code tests them:

1. **`isStationaryUnk` (0xAFD64) must be 1.** The scene had `conditionUnk[0..2]` (0xAFDC7, 0xAFDCB, 0xAFDCF) at 100. The
   average is 100, above 50, so `IsShipDisabledUnk` returns 1 and `UpdateShipCombatState` sets 3, which it keeps. Fix: 50 each.
2. **`fireSideUnk` (0xAFEEA) must be above 0.** For the bearing 270 from the enemy to the player, `UpdateShipEngagement` gives
   sector A 0 and sector B 6, so the heading byte must be 0 or 6. Heading 9 gave 0, so no battery fired. Fix: heading 6
   (`headingFine` and `targetHeading` 960).
3. **`progressUnk` (0xAFEDB) must be -1 (`FireShipBroadside` returns above -1), and the ship must not be removed.** The sector
   wear sum (1200 a tick) enters the ship's gold in `SettleShipGold` (0x18B64), and a gold above 0x960 makes the ship sink
   (`progressUnk` 0 to 64) and then removes it (`shipType` 0xFF). With the ship removed, the telescope draws no sprite
   (`shipType <= 5` fails). Fix: the gold (0xAFEB0) is set to -2000000000, so it never reaches 0x960 in this scene. The
   sector wear stays, because `ReleaseBatteryCrewUnk` needs it.
4. **The player's broadside.** Batteries 0 to 3 must be manned (0x98D80 and the next records) and reloaded (0). The round
   stock must cover `ammoPerShot` times the gun count (set to 100). The view must face the left ray (heading + 480 units,
   90 degrees to the side), so the shot falls in the forward sea view. The scene sets `g_viewHeading` to 313, and the
   shot (5 cells, the round shot's range) appears on the horizon. Without the turn the shot is outside the view.

**Still open:** `isStationaryUnk` reads 3 again by 65.8 s, even with the conditions at 50, so the enemy stops firing after its
first volley. The likely cause is `engageTicksUnk` (0xAFEED, set to 750) running out: `TickHostileShip` sets 3 when it is
below 1. I did not confirm this, so the enemy's later volleys are not shown. The enemy's heading also turns slowly toward
its target heading in the scene (6 at the sight click, 5 by 76 s), and the sight still mirrors it.

## Notes

- A battery's shot attempt can leave a record with delay 15 and `inUse` 0 (a shot that was not made). It was seen in a trial
  run and is not explained here. The shot that drew is record 0 (`inUse` 1, delay 11 to 0).
- Writes to the sea map use `set *g_seaMapRows[row]+col char value` (the marker at 512, 138 is written so).
- The enemy record (0xAFD1C): heading 6, shipType 0, chasing, `isStationaryUnk` 1 at the start, ratingUnk 80, 8 soldiers,
  8 sailors, eight batteries of 3 guns, sector wear 100 in each of the 12 entries (0xAFD97 to 0xAFDC3), gold -2000000000.
