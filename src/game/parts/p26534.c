/* Part p26534 of the area game: the damage that a shot does to a ship (ApplyShotDamage), to the
 * player's ship (ApplyPlayerShotDamage) and the cargo that a hit throws overboard (LoseRandomCargo).
 * The original is the code at 0x26534 to 0x26FD8.
 */
#include "hst.h"

/* FUNCTION: HST 0x00026534 */
int ApplyShotDamage(int shipIndex, int damage, char sector)
{
    int part;
    char loss;
    char pool;
    unsigned char roll;
    char battery;
    int rest;
    char count;
    float factor;
    char i;
    char section;
    float ratio;

    pool = RandomBelow(4);
    if (g_player.ammoType == 2)
        pool *= 2;
    loss = RandomBelow(pool);
    if (loss > 0 && g_ships[shipIndex].soldierCount > 0) {
        pool -= loss;
        g_ships[shipIndex].soldierCount -= loss;
        if (g_ships[shipIndex].soldierCount < 0)
            g_ships[shipIndex].soldierCount = 0;
    }
    loss = RandomBelow(pool);
    if (loss > 0 && g_ships[shipIndex].sailorCount > 0) {
        pool -= loss;
        g_ships[shipIndex].sailorCount -= loss;
        if (g_ships[shipIndex].sailorCount < 0)
            g_ships[shipIndex].sailorCount = 0;
    }
    loss = RandomBelow(pool);
    if (loss > 0 && g_ships[shipIndex].apprenticeCount > 0) {
        g_ships[shipIndex].apprenticeCount -= loss;
        if (g_ships[shipIndex].apprenticeCount < 0)
            g_ships[shipIndex].apprenticeCount = 0;
    }
    if (sector == 0)
        section = RandomBelow(3) + 8;
    if (sector == 1)
        section = RandomBelow(3) + 9;
    if (sector == 2) {
        section = RandomBelow(3) + 10;
        if (section == 12)
            section = 0;
    }
    if (sector == 3) {
        section = RandomBelow(3) + 11;
        if (section == 12)
            section = 0;
        if (section == 13)
            section = 1;
    }
    if (sector == 4)
        section = RandomBelow(3);
    if (sector == 5)
        section = RandomBelow(3) + 1;
    if (sector == 6)
        section = RandomBelow(3) + 2;
    if (sector == 7)
        section = RandomBelow(3) + 3;
    if (sector == 8)
        section = RandomBelow(3) + 4;
    if (sector == 9)
        section = RandomBelow(3) + 5;
    if (sector == 10)
        section = RandomBelow(3) + 6;
    if (sector == 11)
        section = RandomBelow(3) + 7;
    if (sector == 0)
        battery = RandomBelow(4);
    if (sector == 1)
        battery = RandomBelow(3);
    if (sector == 2)
        battery = RandomBelow(2);
    if (sector == 3) {
        roll = RandomBelow(2);
        if (roll == 0)
            battery = 0;
        else
            battery = 4;
    }
    if (sector == 4)
        battery = RandomBelow(2) + 4;
    if (sector == 5)
        battery = RandomBelow(3) + 4;
    if (sector == 6)
        battery = RandomBelow(4) + 4;
    if (sector == 7)
        battery = RandomBelow(3) + 5;
    if (sector == 8)
        battery = RandomBelow(2) + 6;
    if (sector == 9) {
        roll = RandomBelow(2);
        if (roll == 0)
            battery = 7;
        else
            battery = 3;
    }
    if (sector == 10)
        battery = RandomBelow(2) + 2;
    if (sector == 11)
        battery = RandomBelow(3) + 1;
    if (g_ships[shipIndex].levelUnk == 0)
        factor = 1.25;
    if (g_ships[shipIndex].levelUnk == 1)
        factor = 1.0;
    if (g_ships[shipIndex].levelUnk == 2)
        factor = 0.9;
    if (g_ships[shipIndex].levelUnk == 3)
        factor = 0.8;
    if (g_ships[shipIndex].levelUnk == 4)
        factor = 0.75;
    g_ships[shipIndex].altSpriteUnk = 0;
    roll = RandomBelow(10);
    switch (roll) {
    case 0:
    case 1:
    case 2:
        if (roll <= 0) {
            part = damage / 2 * factor;
            g_ships[shipIndex].sectorHitUnk[section] += part;
            g_ships[shipIndex].sectorWearUnk[section] += part;
            if (g_ships[shipIndex].sectorHitUnk[section] > 100)
                g_ships[shipIndex].sectorHitUnk[section] = 100;
            if (g_ships[shipIndex].sectorWearUnk[section] > 100)
                g_ships[shipIndex].sectorWearUnk[section] = 100;
        } else {
            part = damage * factor;
            g_ships[shipIndex].sectorHitUnk[section] += part;
            if (g_ships[shipIndex].sectorHitUnk[section] > 100)
                g_ships[shipIndex].sectorHitUnk[section] = 100;
        }
        break;
    case 3:
    case 4:
    case 5:
        ratio = RandomBelow(51) + 50;
        ratio *= 0.01;
        part = damage * ratio;
        rest = damage - part;
        if (g_player.ammoType == 1)
            part *= 2;
        rest = rest * factor;
        count = RandomBelow(3);
        g_ships[shipIndex].conditionUnk[count] += part;
        g_ships[shipIndex].mastDamage[count] += rest;
        if (g_ships[shipIndex].conditionUnk[count] > 100)
            g_ships[shipIndex].conditionUnk[count] = 100;
        if (g_ships[shipIndex].mastDamage[count] >= 100) {
            g_ships[shipIndex].mastDamage[count] = 100;
            g_ships[shipIndex].conditionUnk[count] = 100;
        }
        g_ships[shipIndex].altSpriteUnk = 1;
        break;
    case 6:
    case 7:
        part = damage * 0.1;
        rest = damage - part;
        g_ships[shipIndex].sectorHitUnk[section] += part;
        if (g_ships[shipIndex].sectorHitUnk[section] > 100)
            g_ships[shipIndex].sectorHitUnk[section] = 100;
        count = rest / 10;
        for (i = 0; i < count; i++) {
            loss = RandomBelow(3);
            if (loss == 0) {
                if (g_ships[shipIndex].sailorCount == 0)
                    loss = 1;
                else
                    g_ships[shipIndex].sailorCount--;
            }
            if (loss == 1) {
                if (g_ships[shipIndex].soldierCount == 0)
                    loss = 2;
                else
                    g_ships[shipIndex].soldierCount--;
            }
            if (loss == 2) {
                if (g_ships[shipIndex].apprenticeCount == 0) {
                    if (g_ships[shipIndex].sailorCount > 0)
                        g_ships[shipIndex].sailorCount--;
                } else {
                    g_ships[shipIndex].apprenticeCount--;
                }
            }
        }
        break;
    case 8:
    case 9:
        part = damage * 0.1;
        rest = damage - part;
        g_ships[shipIndex].sectorHitUnk[section] += part;
        if (g_ships[shipIndex].sectorHitUnk[section] > 100)
            g_ships[shipIndex].sectorHitUnk[section] = 100;
        count = rest / 20;
        for (i = 0; i < count; i++) {
            if (g_ships[shipIndex].batteries[battery].reloadTicksLeft != -1) {
                g_ships[shipIndex].batteries[battery].gunCount--;
                if (g_ships[shipIndex].batteries[battery].gunCount < 1) {
                    g_ships[shipIndex].batteries[battery].reloadTicksLeft = -1;
                    g_ships[shipIndex].batteries[battery].cannonTypeUnk = -1;
                    g_ships[shipIndex].batteries[battery].gunCount = 0;
                }
            }
        }
        break;
    }
    return CalcShipRatingUnk(shipIndex);
}

/* FUNCTION: HST 0x00026DA3 */
void LoseRandomCargo(void)
{
    int total;
    int goods;
    int roll;
    int count;
    int i;
    float totalTons;
    float goodsTons;

    total = CalcTotalTons();
    totalTons = total;
    if (totalTons >= 1.0) {
        goods = CalcCargoTons();
        goodsTons = goods;
        roll = RandomBelow(100);
        if (roll < goodsTons / totalTons * 100.0) {
            count = RandomBelow(5) + 1;
            for (i = 0; i < count; i++) {
                switch (RandomBelow(15)) {
                case 0:
                    if (g_player.cargo[0] > 0)
                        g_player.cargo[0] = g_player.cargo[0] - 1;
                    break;
                case 1:
                    if (g_player.cargo[1] > 0)
                        g_player.cargo[1] = g_player.cargo[1] - 1;
                    break;
                case 2:
                    if (g_player.cargo[2] > 0)
                        g_player.cargo[2] = g_player.cargo[2] - 1;
                    break;
                case 3:
                    if (g_player.cargo[3] > 0)
                        g_player.cargo[3] = g_player.cargo[3] - 1;
                    break;
                case 4:
                    if (g_player.cargo[4] > 0)
                        g_player.cargo[4] = g_player.cargo[4] - 1;
                    break;
                case 5:
                    if (g_player.cargo[5] > 0)
                        g_player.cargo[5] = g_player.cargo[5] - 1;
                    break;
                case 6:
                    if (g_player.cargo[6] > 0)
                        g_player.cargo[6] = g_player.cargo[6] - 1;
                    break;
                case 7:
                    if (g_player.cargo[7] > 0)
                        g_player.cargo[7] = g_player.cargo[7] - 1;
                    break;
                case 8:
                    if (g_player.cargo[8] > 0)
                        g_player.cargo[8] = g_player.cargo[8] - 1;
                    break;
                case 9:
                    if (g_player.cargo[9] > 0)
                        g_player.cargo[9] = g_player.cargo[9] - 1;
                    break;
                case 10:
                    if (g_player.cargo[10] > 0)
                        g_player.cargo[10] = g_player.cargo[10] - 1;
                    break;
                case 11:
                    if (g_player.cargo[11] > 0)
                        g_player.cargo[11] = g_player.cargo[11] - 1;
                    break;
                case 12:
                    if (g_player.cargo[12] > 0)
                        g_player.cargo[12] = g_player.cargo[12] - 1;
                    break;
                case 13:
                    if (g_player.cargo[13] > 0)
                        g_player.cargo[13] = g_player.cargo[13] - 1;
                    break;
                case 14:
                    if (g_player.cargo[14] > 0)
                        g_player.cargo[14] = g_player.cargo[14] - 1;
                    break;
                }
            }
        }
        total = CalcTotalTons();
        g_player.cargoLoad = total;
    }
}

/* FUNCTION: HST 0x00026FD9 */
#ifdef __WATCOMC__
void ApplyPlayerShotDamage(int damage, char sector)
#else
void ApplyPlayerShotDamage(int damage, char sector, char attackerUnk)
#endif
{
    int part;
    float upperFactor;
    int rest;
    char i;
    float lowerFactor;
    char pool;
    char loss;
    char index;
    char pct;
    char battery;
    char lossCount;
    char choice;
    float ratio;
    char section;
    unsigned char roll;

    /* The original reads i before a loop sets it: it holds what the caller left in EBX. */
    HW_LEFT(i, attackerUnk);
    pool = RandomBelow(4);
    if (g_ships[i].ammoType == 2)
        pool *= 2;
    loss = RandomBelow(pool);
    if (loss > 0 && g_player.soldierCount > 0) {
        pool -= loss;
        g_player.soldierCount -= loss;
        if (g_player.soldierCount < 0)
            g_player.soldierCount = 0;
    }
    loss = RandomBelow(pool);
    if (loss > 0 && g_player.sailorCount > 0) {
        pool -= loss;
        g_player.sailorCount -= loss;
        if (g_player.sailorCount < 0)
            g_player.sailorCount = 0;
    }
    loss = RandomBelow(pool);
    if (loss > 0 && g_player.apprenticeCount > 0) {
        g_player.apprenticeCount -= loss;
        if (g_player.apprenticeCount < 0)
            g_player.apprenticeCount = 0;
    }
    if (sector == 0)
        section = RandomBelow(3) + 8;
    if (sector == 1)
        section = RandomBelow(3) + 9;
    if (sector == 2) {
        section = RandomBelow(3) + 10;
        if (section == 12)
            section = 0;
    }
    if (sector == 3) {
        section = RandomBelow(3) + 11;
        if (section == 12)
            section = 0;
        if (section == 13)
            section = 1;
    }
    if (sector == 4)
        section = RandomBelow(3);
    if (sector == 5)
        section = RandomBelow(3) + 1;
    if (sector == 6)
        section = RandomBelow(3) + 2;
    if (sector == 7)
        section = RandomBelow(3) + 3;
    if (sector == 8)
        section = RandomBelow(3) + 4;
    if (sector == 9)
        section = RandomBelow(3) + 5;
    if (sector == 10)
        section = RandomBelow(3) + 6;
    if (sector == 11)
        section = RandomBelow(3) + 7;
    if (sector == 0)
        battery = RandomBelow(4);
    if (sector == 1)
        battery = RandomBelow(3);
    if (sector == 2)
        battery = RandomBelow(2);
    if (sector == 3) {
        roll = RandomBelow(2);
        if (roll == 0)
            battery = 0;
        else
            battery = 4;
    }
    if (sector == 4)
        battery = RandomBelow(2) + 4;
    if (sector == 5)
        battery = RandomBelow(3) + 4;
    if (sector == 6)
        battery = RandomBelow(4) + 4;
    if (sector == 7)
        battery = RandomBelow(3) + 5;
    if (sector == 8)
        battery = RandomBelow(2) + 6;
    if (sector == 9) {
        roll = RandomBelow(2);
        if (roll == 0)
            battery = 7;
        else
            battery = 3;
    }
    if (sector == 10)
        battery = RandomBelow(2) + 2;
    if (sector == 11)
        battery = RandomBelow(3) + 1;
    roll = RandomBelow(10);
    switch (roll) {
    case 0:
    case 1:
    case 2:
        if (roll <= 0) {
            if (g_player.upperHullQualityUnk[section] == 0)
                upperFactor = 1.25;
            if (g_player.upperHullQualityUnk[section] == 1)
                upperFactor = 1.0;
            if (g_player.upperHullQualityUnk[section] == 2)
                upperFactor = 0.9;
            if (g_player.upperHullQualityUnk[section] == 3)
                upperFactor = 0.8;
            if (g_player.upperHullQualityUnk[section] == 4)
                upperFactor = 0.75;
            if (g_player.lowerHullQualityUnk[section] == 0)
                lowerFactor = 1.25;
            if (g_player.lowerHullQualityUnk[section] == 1)
                lowerFactor = 1.0;
            if (g_player.lowerHullQualityUnk[section] == 2)
                lowerFactor = 0.9;
            if (g_player.lowerHullQualityUnk[section] == 3)
                lowerFactor = 0.8;
            if (g_player.lowerHullQualityUnk[section] == 4)
                lowerFactor = 0.75;
            part = damage / 2 * upperFactor;
            rest = damage / 2 * lowerFactor;
            g_player.upperHullDamage[section] += part;
            g_player.lowerHullDamage[section] += rest;
            LoseRandomCargo();
        } else {
            if (g_player.upperHullQualityUnk[section] == 0)
                upperFactor = 1.25;
            if (g_player.upperHullQualityUnk[section] == 1)
                upperFactor = 1.0;
            if (g_player.upperHullQualityUnk[section] == 2)
                upperFactor = 0.9;
            if (g_player.upperHullQualityUnk[section] == 3)
                upperFactor = 0.8;
            if (g_player.upperHullQualityUnk[section] == 4)
                upperFactor = 0.75;
            part = damage * upperFactor;
            g_player.upperHullDamage[section] += part;
            LoseRandomCargo();
        }
        break;
    case 3:
    case 4:
    case 5:
        if (g_player.componentQualityUnk[section] == 0)
            upperFactor = 1.25;
        if (g_player.componentQualityUnk[section] == 1)
            upperFactor = 1.0;
        if (g_player.componentQualityUnk[section] == 2)
            upperFactor = 0.9;
        if (g_player.componentQualityUnk[section] == 3)
            upperFactor = 0.8;
        if (g_player.componentQualityUnk[section] == 4)
            upperFactor = 0.75;
        pct = RandomBelow(51) + 50;
        ratio = pct * 0.01;
        part = damage * ratio;
        rest = damage - part;
        if (g_player.ammoType == 1)
            part *= 2;
        rest = rest * upperFactor;
        index = RandomBelow(3);
        g_player.stormDamage[index] += part;
        g_player.mastDamage[index] += rest;
        if (g_player.mastDamage[index] >= 100) {
            g_player.mastDamage[index] = 100;
            g_player.stormDamage[index] = 100;
        }
        break;
    case 6:
    case 7:
        part = damage * 0.1;
        rest = damage - part;
        g_player.upperHullDamage[section] += part;
        lossCount = rest / 10;
        for (i = 0; i < lossCount; i++) {
            choice = RandomBelow(3);
            if (choice == 0) {
                if (g_player.sailorCount == 0)
                    choice = 1;
                else
                    g_player.sailorCount--;
            }
            if (choice == 1) {
                if (g_player.soldierCount == 0)
                    choice = 2;
                else
                    g_player.soldierCount--;
            }
            if (choice == 2) {
                if (g_player.apprenticeCount == 0) {
                    if (g_player.sailorCount > 0)
                        g_player.sailorCount--;
                } else {
                    g_player.apprenticeCount--;
                }
            }
        }
        break;
    case 8:
    case 9:
        part = damage * 0.1;
        rest = damage - part;
        g_player.upperHullDamage[section] += part;
        lossCount = rest / 20;
        for (i = 0; i < lossCount; i++) {
            if (g_playerBatteries[battery].reloadTicksLeft != -1) {
                g_playerBatteries[battery].gunCount--;
                if (g_playerBatteries[battery].gunCount < 1) {
                    g_playerBatteries[battery].reloadTicksLeft = -1;
                    g_playerBatteries[battery].cannonTypeUnk = -1;
                    g_playerBatteries[battery].gunCount = 0;
                }
            }
        }
        break;
    }
    for (i = 0; i < 12; i++) {
        if (g_player.lowerHullDamage[i] < 0)
            g_player.lowerHullDamage[i] = 0;
        if (g_player.lowerHullDamage[i] > 100)
            g_player.lowerHullDamage[i] = 100;
        if (g_player.upperHullDamage[i] < 0)
            g_player.upperHullDamage[i] = 0;
        if (g_player.upperHullDamage[i] > 100)
            g_player.upperHullDamage[i] = 100;
    }
    for (i = 0; i < 3; i++) {
        if (g_player.stormDamage[i] < 0)
            g_player.stormDamage[i] = 0;
        if (g_player.stormDamage[i] > 100)
            g_player.stormDamage[i] = 100;
        if (g_player.mastDamage[i] < 0)
            g_player.mastDamage[i] = 0;
        if (g_player.mastDamage[i] > 100)
            g_player.mastDamage[i] = 100;
    }
    g_seaScreenDirty = 1;
    CalcPlayerShipRatingUnk();
    if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1) {
        LoadLbm("buf4.lbm", g_sceneImage, 0);
        if (g_inCombat != 0)
            UpdateSeaScreen();
        else
            UpdateSeaFrame();
        DrawPanel(0, 0, 20, 3, 1);
        DrawText("None of your crew are alive!", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        WaitForDoneButton(0x88, 0x14);
        ReplaceLostShip(1);
    }
}
