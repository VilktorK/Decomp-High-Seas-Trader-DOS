/* Part p55EE9 of the area game (unit u53AA1): RunAutoCombat, the automatic sea fight of one turn. The player's
 * batteries and the ships in combat fire at each other with a roll for the sail speed of each side; then the
 * ships that outrun the player withdraw, the boarding rounds run, the crews are counted and the ships that are
 * out of crew or gold sink. The original is the code at 0x55EE9 to 0x57160.
 */
#include <conio.h>
#include <i86.h>

#include "hst.h"

/* FUNCTION: HST 0x00055EE9 */
void RunAutoCombat(void)
{
    char playerManned;
    int j;
    float playerSpeed;
    int rollD;
    int minVolley;
    int outran;
    float shipSpeedB;
    char best;
    int rollC;
    char enemy;
    int i;
    int rangeLimit;
    char playerHasCannons;
    char result;
    int shipRange;
    int playerRange;
    int rollB;
    int ships;
    int damage;
    char slot;
    int rollA;
    char boardTurn;
    char playerFires;
    int relation;
    char anyManned;
    float speedRoll[7];             /* the ships, and the player in 6 */
    int target;                     /* a die, then who fires (6 is the player), then a number of rounds */
    int left;
    char wage;
    int b;
    char sector;

    playerRange = 10000;
    shipRange = 10000;
    for (i = 0; i < 8; i++)
        g_playerBatteries[i].manned = 1;
    AssignPlayerCrew();
    LoadLbm("auto.lbm", g_sceneImage, 0);
    DrawAutocombatScreen(0);
    g_isSailingUnk = 1;
    for (i = 0; i < 8; i++) {
        if (g_playerBatteries[i].cannonTypeUnk != -1
            && g_cannonTypes[g_playerBatteries[i].cannonTypeUnk].rangeCells < playerRange)
            playerRange = g_cannonTypes[g_playerBatteries[i].cannonTypeUnk].rangeCells;
    }
    for (i = 0; i < 3; i++) {
        if (g_ships[i].useAltSpeedUnk != 0) {
            if (g_cannonTypes[g_ships[i].ratingRowUnk].rangeCells < shipRange)
                shipRange = g_cannonTypes[g_ships[i].ratingRowUnk].rangeCells;
            g_ships[i].isSailingUnk = 1;
        }
    }
    if (playerRange < shipRange)
        rangeLimit = (int)(playerRange * 0.75);
    else
        rangeLimit = (int)(shipRange * 0.75);

    for (;;) {
        playerManned = 0;
        for (i = 0; i < 8; i++) {
            if (g_playerBatteries[i].manned != 0)
                playerManned = 1;
        }
        playerHasCannons = 0;
        for (i = 0; i < 8; i++) {
            if (g_playerBatteries[i].cannonTypeUnk > -1)
                playerHasCannons = 1;
        }

        minVolley = 1000000;
        for (i = 0; i < 8; i++) {
            if (g_playerBatteries[i].cannonTypeUnk != -1) {
                if (g_cannonTypes[g_playerBatteries[i].cannonTypeUnk].ammoPerShot * g_playerBatteries[i].gunCount < minVolley)
                    minVolley = g_cannonTypes[g_playerBatteries[i].cannonTypeUnk].ammoPerShot * g_playerBatteries[i].gunCount;
            }
        }
        if (minVolley > g_player.grapeAmmo && minVolley > g_player.chainAmmo && minVolley > g_player.grapeAmmo)
            g_player.ammoType = -1;

        target = RandomBelow(12) + 1;
        if (g_isSailingUnk != 0) {
            speedRoll[6] = GetPlayerSailSpeed();
            speedRoll[6] += target;
        } else {
            speedRoll[6] = target;
        }

        for (i = 0; i < 3; i++) {
            if (g_ships[i].useAltSpeedUnk != 0) {
                target = RandomBelow(12) + 1;
                if (g_ships[i].isSailingUnk != 0) {
                    speedRoll[i] = GetShipSailSpeed(i);
                    speedRoll[i] += target;
                } else {
                    speedRoll[i] = target;
                }
            }
        }

        target = 0;
        best = -1;
        for (i = 0; i < 3; i++) {
            if (g_ships[i].shipType > -1 && g_ships[i].useAltSpeedUnk != 0) {
                if (best < speedRoll[i]) {
                    target = i;
                    best = speedRoll[i];
                }
            }
        }
        if (best < speedRoll[6] && playerHasCannons != 0 && playerManned != 0
            && g_player.ammoType > -1)
            target = 6;

        best = enemy = '*';
        for (i = 0; i < 3; i++) {
            if (g_ships[i].useAltSpeedUnk != 0 && g_ships[i].shipType > -1) {
                if (best > g_ships[i].shipType) {
                    enemy = i;
                    best = g_ships[i].shipType;
                }
            }
        }
        if (enemy == '*') {
            cprintf("ERROR -- autocombat 1\n\r");
            QuitToDos();
        }

        playerFires = 0;
        if (target == 6)
            playerFires = 1;
        if (playerFires != 0) {
            if (g_ships[enemy].engagedUnk == 0) {
                if (g_ships[enemy].isPirate != 0) {
                    g_player.scoreUnk++;
                    g_ships[enemy].engagedUnk = 1;
                } else {
                    relation = GetNationRelation(g_ships[enemy].nation,
                                                 g_player.nation);
                    if (relation == 2)
                        g_player.scoreUnk = g_player.scoreUnk + -6.0f;
                    if (relation == 3)
                        g_player.scoreUnk = g_player.scoreUnk + -10.0f;
                    if (relation == 1)
                        g_player.scoreUnk++;
                    if (g_player.scoreUnk < 0.0)
                        g_player.scoreUnk = 0.0;
                }
            }

            sector = RandomBelow(12);
            if (speedRoll[6] / speedRoll[enemy] >= 1.5f && minVolley < g_player.grapeAmmo)
                g_player.ammoType = 2;
            else if (speedRoll[6] / speedRoll[enemy] < 0.75f && minVolley < g_player.chainAmmo)
                g_player.ammoType = 1;
            else if (minVolley < g_player.roundAmmo)
                g_player.ammoType = 0;
            else if (minVolley < g_player.grapeAmmo)
                g_player.ammoType = 2;
            else if (minVolley < g_player.chainAmmo)
                g_player.ammoType = 1;
            else
                g_player.ammoType = -1;

            if (RandomBelow(100) < 50 && g_player.ammoType != -1) {
                FireCannonBatteryAtShip(enemy, rangeLimit, sector, 4);
                FireCannonBatteryAtShip(enemy, rangeLimit, sector, 5);
                FireCannonBatteryAtShip(enemy, rangeLimit, sector, 6);
                FireCannonBatteryAtShip(enemy, rangeLimit, sector, 7);
            } else if (g_player.ammoType != -1) {
                FireCannonBatteryAtShip(enemy, rangeLimit, sector, 0);
                FireCannonBatteryAtShip(enemy, rangeLimit, sector, 1);
                FireCannonBatteryAtShip(enemy, rangeLimit, sector, 2);
                FireCannonBatteryAtShip(enemy, rangeLimit, sector, 3);
            }
        } else {
            sector = RandomBelow(12);
            if (speedRoll[target] / speedRoll[6] >= 1.5f && g_ships[target].grapeAmmo > 0)
                g_ships[target].ammoType = 2;
            else if (speedRoll[target] / speedRoll[6] < 0.75f && g_ships[target].chainAmmo > 0)
                g_ships[target].ammoType = 1;
            else if (g_ships[target].roundAmmo > 0)
                g_ships[target].ammoType = 0;
            else if (g_ships[target].grapeAmmo > 0)
                g_ships[target].ammoType = 2;
            else if (g_ships[target].chainAmmo > 0)
                g_ships[target].ammoType = 1;
            else
                g_ships[target].ammoType = -1;

            if (RandomBelow(100) < 50 && g_ships[target].ammoType != -1) {
                FireShipBatteryAtPlayer(target, rangeLimit, sector, 4);
                FireShipBatteryAtPlayer(target, rangeLimit, sector, 5);
                FireShipBatteryAtPlayer(target, rangeLimit, sector, 6);
                FireShipBatteryAtPlayer(target, rangeLimit, sector, 7);
            } else if (g_ships[target].ammoType != -1) {
                FireShipBatteryAtPlayer(target, rangeLimit, sector, 0);
                FireShipBatteryAtPlayer(target, rangeLimit, sector, 1);
                FireShipBatteryAtPlayer(target, rangeLimit, sector, 2);
                FireShipBatteryAtPlayer(target, rangeLimit, sector, 3);
            }
        }

        for (j = 0; j < 3; j++) {
            CheckShipWithdraws(j);
            if (g_ships[j].isStationaryUnk == 3) {
                playerSpeed = GetPlayerSailSpeed();
                shipSpeedB = GetShipSailSpeed(j);
                rollA = RandomBelow(3);
                if (g_isSailingUnk != 0) {
                    playerSpeed += rollA;
                } else {
                    playerSpeed = rollA;
                }
                rollB = RandomBelow(3);
                if (g_ships[j].isSailingUnk != 0) {
                    shipSpeedB += rollB;
                } else {
                    shipSpeedB = rollB;
                }
                if (shipSpeedB > playerSpeed) {
                    g_ships[j].combatState = 1;
                    g_ships[j].shipType = -1;
                    g_ships[j].useAltSpeedUnk = 0;
                    g_activeShipCount--;
                    HW_SEA_CELL(g_ships[j].worldRow >> 6, g_ships[j].worldCol >> 6) = g_ships[j].savedSeaCellUnk;
                }
            }
        }

        if (IsPlayerDisabledUnk() == 1) {
            outran = 0;
            ships = 0;
            for (j = 0; j < 3; j++) {
                if (g_ships[j].shipType > -1 && g_ships[j].useAltSpeedUnk != 0)
                    ships++;
            }
            for (j = 0; j < 3; j++) {
                if (g_ships[j].shipType != -1 && g_ships[j].useAltSpeedUnk != 0) {
                    playerSpeed = GetPlayerSailSpeed();
                    shipSpeedB = GetShipSailSpeed(j);
                    rollC = RandomBelow(3);
                    if (g_isSailingUnk != 0) {
                        playerSpeed += rollC;
                    } else {
                        playerSpeed = rollC;
                    }
                    rollD = RandomBelow(3);
                    if (g_ships[j].isSailingUnk != 0) {
                        shipSpeedB += rollD;
                    } else {
                        shipSpeedB = rollD;
                    }
                    if (playerSpeed > shipSpeedB)
                        outran++;
                }
            }
            if (ships == outran) {
                for (i = 0; i < 3; i++) {
                    if (g_ships[i].useAltSpeedUnk != 0 && g_ships[i].shipType != -1) {
                        g_ships[i].shipType = -1;
                        g_ships[i].useAltSpeedUnk = 0;
                        HW_SEA_CELL(g_ships[i].worldRow >> 6, g_ships[i].worldCol >> 6) = g_ships[i].savedSeaCellUnk;
                        g_activeShipCount--;
                    }
                }
                DrawAutocombatScreen(2);
                LoadLbm("buf4.lbm", g_sceneImage, 0);
                return;
            }
        }

        playerSpeed = GetPlayerSailSpeed();
        shipSpeedB = GetShipSailSpeed(enemy);
        if (g_isSailingUnk == 0)
            playerSpeed = 0.0f;
        if (g_ships[enemy].isSailingUnk == 0)
            shipSpeedB = 0.0f;
        if (shipSpeedB * 2.0f < playerSpeed) {
            boardTurn = 0;
            if (CanPlayerBoardShip(enemy) == 1 && ShipWinsSpeedRoll(enemy) == 0) {
                g_ships[enemy].combatState = 1;
                for (;;) {
                    result = ResolveBoardingRound(enemy, boardTurn);
                    boardTurn = 1 - boardTurn;
                    DrawAutocombatScreen(0);
                    delay(100);
                    if (result == 0)
                        break;
                    result = ResolveBoardingRound(enemy, boardTurn);
                    boardTurn = 1 - boardTurn;
                    DrawAutocombatScreen(0);
                    delay(100);
                    if (result == 1) {
                        ShowMouseCursor();
                        LoadLbm("buf4.lbm", g_sceneImage, 0);
                        ReplaceLostShip(1);
                        return;
                    }
                }
                RunPlunderScreen(enemy);
                g_ships[enemy].shipType = -1;
                g_ships[enemy].useAltSpeedUnk = 0;
                HW_SEA_CELL(g_ships[enemy].worldRow >> 6, g_ships[enemy].worldCol >> 6) =
                    g_ships[enemy].savedSeaCellUnk;
                g_activeShipCount--;
                AddDaringForShip(enemy);
                DrawAutocombatScreen(0);
                FadeInPalette(g_palette, 0);
            }
        }

        for (b = 0; b < 3; b++) {
            if (g_ships[b].shipType != -1 && g_ships[b].useAltSpeedUnk != 0) {
                playerSpeed = GetPlayerSailSpeed();
                shipSpeedB = GetShipSailSpeed(b);
                if (g_isSailingUnk == 0)
                    playerSpeed = 0.0f;
                if (g_ships[b].isSailingUnk == 0)
                    shipSpeedB = 0.0f;
                if (playerSpeed * 1.5 < shipSpeedB) {
                    boardTurn = 1;
                    if (CanShipBoardPlayer(b) == 1 && ShipWinsSpeedRoll(b) != 0) {
                        g_ships[b].combatState = 1;
                        for (;;) {
                            result = ResolveBoardingRound(b, boardTurn);
                            boardTurn = 1 - boardTurn;
                            DrawAutocombatScreen(0);
                            delay(100);
                            if (result == 0)
                                break;
                            result = ResolveBoardingRound(b, boardTurn);
                            boardTurn = 1 - boardTurn;
                            DrawAutocombatScreen(0);
                            delay(100);
                            if (result == 1) {
                                g_ships[b].combatState = 3;
                                ShowMouseCursor();
                                LoadLbm("buf4.lbm", g_sceneImage, 0);
                                ReplaceLostShip(1);
                                return;
                            }
                        }
                        g_ships[b].combatState = 2;
                        AddDaringForShip(b);
                    }
                }
            }
        }

        for (b = 0; b < 3; b++) {
            if (g_ships[b].shipType != -1 && g_ships[b].useAltSpeedUnk != 0) {
                AssignShipCrew(b);
                target = RandomBelow(3) + 1;
                for (i = 0; i < target; i++) {
                    damage = 0;
                    for (j = 0; j < 12; j++)
                        damage += g_ships[b].sectorWearUnk[j];
                    for (j = 0; j < 12; j++)
                        damage += g_ships[b].sectorHitUnk[j] >> 4;
                    g_ships[b].gold += damage;
                    wage = g_shipClasses[g_ships[b].shipType].crewWage;
                    g_ships[b].gold -= wage * g_ships[b].crewCount;
                    if (g_ships[b].gold < 0)
                        g_ships[b].gold = 0;
                    if (g_ships[b].sailorCount + g_ships[b].soldierCount + g_ships[b].apprenticeCount > 0) {
                        for (;;) {
                            anyManned = 0;
                            if (wage * g_ships[b].crewCount >= damage)
                                break;
                            for (i = 0; i < 8; i++) {
                                if (g_ships[b].batteries[i].manned != 0)
                                    anyManned = 1;
                            }
                            if (anyManned == 0) {
                                g_ships[b].isStationaryUnk = 3;
                                break;
                            }
                            slot = RandomBelow(8);
                            while (g_ships[b].batteries[slot].manned == 0)
                                slot = RandomBelow(8);
                            g_ships[b].batteries[slot].manned = 0;
                            g_ships[b].crewCount += g_cannonTypes[g_ships[b].batteries[slot].cannonTypeUnk].classByte18Unk
                                * g_ships[b].batteries[slot].gunCount;
                        }
                    }
                }
            }
        }

        AssignPlayerCrew();
        if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1) {
            ShowMouseCursor();
            LoadLbm("buf4.lbm", g_sceneImage, 0);
            ShowNoCrewEnding();
        }

        target = RandomBelow(3) + 1;
        for (i = 0; i < target; i++) {
            damage = 0;
            for (j = 0; j < 12; j++)
                damage += g_player.lowerHullDamage[j];
            for (j = 0; j < 12; j++)
                damage += g_player.upperHullDamage[j] >> 4;
            g_player.holdWater += damage;
            wage = g_shipClasses[g_player.shipType].crewWage;
            g_player.holdWater -= wage * g_player.spareCrewUnk;
            if (g_player.holdWater < 0)
                g_player.holdWater = 0;
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount > 0) {
                for (;;) {
                    anyManned = 0;
                    if (wage * g_player.spareCrewUnk >= damage)
                        break;
                    for (i = 0; i < 8; i++) {
                        if (g_playerBatteries[i].manned != 0)
                            anyManned = 1;
                    }
                    if (anyManned == 0)
                        break;
                    slot = RandomBelow(8);
                    while (g_playerBatteries[slot].manned == 0)
                        slot = RandomBelow(8);
                    g_playerBatteries[slot].manned = 0;
                    g_player.spareCrewUnk += g_playerBatteries[slot].gunCount
                        * g_cannonTypes[g_playerBatteries[slot].cannonTypeUnk].classByte18Unk;
                }
            }
        }
        if (g_player.holdWater > 0x960) {
            DrawAutocombatScreen(0);
            ShowMouseCursor();
            LoadLbm("buf4.lbm", g_sceneImage, 0);
            ReplaceLostShip(0);
        }

        for (b = 0; b < 3; b++) {
            if (g_ships[b].shipType > -1 && g_ships[b].useAltSpeedUnk != 0) {
                if (g_ships[b].gold > 0x960
                    || g_ships[b].apprenticeCount + g_ships[b].soldierCount + g_ships[b].sailorCount
                        < g_shipClasses[g_ships[b].shipType].cannonCountUnk) {
                    AddDaringForShip(b);
                    DrawAutocombatScreen(0);
                    ShowBoatSunkMessage(b);
                    g_ships[b].shipType = -1;
                    g_ships[b].useAltSpeedUnk = 0;
                    HW_SEA_CELL(g_ships[b].worldRow >> 6, g_ships[b].worldCol >> 6) =
                        g_ships[b].savedSeaCellUnk;
                    g_activeShipCount--;
                }
            }
        }

        left = 0;
        for (b = 0; b < 3; b++) {
            if (g_ships[b].useAltSpeedUnk == 1 && g_ships[b].shipType > -1)
                left++;
        }
        if (left == 0)
            break;
        DrawAutocombatScreen(0);
        delay(300);
        delay(g_delayTable[DELAY_COMBAT]);
    }
    LoadLbm("auto.lbm", g_sceneImage, 0);
    DrawAutocombatScreen(1);
    LoadLbm("buf4.lbm", g_sceneImage, 0);
}
