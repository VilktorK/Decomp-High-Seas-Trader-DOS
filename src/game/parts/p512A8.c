/* Part p512A8 of the area game: the combat state of the player and of the hostile ships (IsPlayerDisabledUnk,
 * IsShipDisabledUnk, IsPlayerOutgunnedUnk, UpdateShipCombatState), the engagement of a hostile ship with the
 * player (UpdateShipEngagement), its turn (TickHostileShip) and the boarding round (ResolveBoardingRound).
 * The original is the code at 0x512A8 to 0x520DD.
 */
#include <math.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x000512A8 */
int IsPlayerDisabledUnk(void)
{
    int found;
    int i;

    found = 0;
    if ((g_player.stormDamage[0] + g_player.stormDamage[1] + g_player.stormDamage[2]) / 3 > 0x32)
        return 1;
    if (g_player.roundAmmo < 1 && g_player.chainAmmo < 1 && g_player.grapeAmmo < 1)
        return 1;
    if (g_player.ratingUnk > 0x32)
        return 1;
    for (i = 0; i < 8; i++) {
        if (g_playerBatteries[i].cannonTypeUnk != -1 && g_playerBatteries[i].manned != 0)
            found = 1;
    }
    if (found == 0)
        return 1;
    return 0;
}

/* FUNCTION: HST 0x0005133D */
char IsShipDisabledUnk(int shipIndex)
{
    char i;

    if (g_ships[shipIndex].shipType == -1)
        return 0;
    if ((g_ships[shipIndex].conditionUnk[0] + g_ships[shipIndex].conditionUnk[1] +
        g_ships[shipIndex].conditionUnk[2]) / 3 > 0x32)
        return 1;
    if (g_ships[shipIndex].roundAmmo < 1 && g_ships[shipIndex].chainAmmo < 1 && g_ships[shipIndex].grapeAmmo < 1)
        return 1;
    if (g_shipOffers[shipIndex].ratingUnk > 0x32)
        return 1;
    for (i = 0; i < 8; i++) {
        if (g_ships[shipIndex].batteries[i].manned != 0)
            return 0;
    }
    return 1;
}

/* FUNCTION: HST 0x00051420 */
char IsPlayerOutgunnedUnk(int shipIndex)
{
    if (g_ships[shipIndex].shipType == -1)
        return 0;
    if ((g_player.stormDamage[0] + g_player.stormDamage[1] + g_player.stormDamage[2]) / 3 > 0x32)
        return 1;
    if (g_player.roundAmmo < 1 && g_player.chainAmmo < 1 && g_player.grapeAmmo < 1)
        return 1;
    if (g_player.ratingUnk > 0x32)
        return 1;
    return 0;
}

/* FUNCTION: HST 0x0005149F */
void UpdateShipCombatState(int shipIndex)
{
    if (g_ships[shipIndex].isStationaryUnk == 3 || IsShipDisabledUnk(shipIndex) == 1) {
        g_ships[shipIndex].isStationaryUnk = 3;
        return;
    }
    if (IsPlayerOutgunnedUnk(shipIndex) == 1 && g_ships[shipIndex].isStationaryUnk != 3) {
        g_ships[shipIndex].isStationaryUnk = 2;
        return;
    }
    g_ships[shipIndex].isStationaryUnk = 1;
}

/* FUNCTION: HST 0x0005152C */
void UpdateShipEngagement(int shipIndex)
{
    int col;
    int row;
    int playerRow;
    int playerCol;
    int dx;
    int dy;
    int dist;
    HwFloat bearing;
    float along;
    int deg;
    int sectorB;
    int sectorA;

    row = g_ships[shipIndex].worldRow >> 6;
    col = g_ships[shipIndex].worldCol >> 6;
    playerCol = g_playerX >> 6;
    playerRow = g_playerY >> 6;
    dx = labs(col - playerRow);
    dy = labs(row - playerCol);
    dist = dx * dx;
    dist += dy * dy;
    dist = sqrt(dist);
    if (dist > 25) {
        HW_SEA_CELL(row, col) = g_ships[shipIndex].savedSeaCellUnk;
        g_ships[shipIndex].shipType = 0xff;
        g_ships[shipIndex].useAltSpeedUnk = 0;
        g_activeShipCount--;
        return;
    }
    bearing = playerRow - col;
    along = playerCol - row;
    bearing = atan2(bearing, along);
    bearing *= 57.2884;
    HW_STORED(bearing);
    if (bearing < 0.0f)
        bearing = bearing + 360.0f;
    HW_STORED(bearing);
    deg = bearing;
    sectorA = deg;
    sectorB = deg;
    sectorA += 90;
    sectorB -= 90;
    if (sectorB < 0)
        sectorB += 360;
    if (sectorA > 359)
        sectorA -= 360;
    sectorA = sectorA / 30;
    sectorB = sectorB / 30;
    if (sectorA == 12)
        sectorA = 0;
    if (sectorB == 12)
        sectorB = 0;
    if (g_ships[shipIndex].heading == sectorA)
        g_ships[shipIndex].fireSideUnk = 1;
    else if (g_ships[shipIndex].heading == sectorB)
        g_ships[shipIndex].fireSideUnk = 2;
    else
        g_ships[shipIndex].fireSideUnk = 0;
    if (dist < 12 && g_ships[shipIndex].useAltSpeedUnk == 0 && GetNationRelation(g_ships[shipIndex].nation,
        g_player.nation) == 1) {
        g_ships[shipIndex].useAltSpeedUnk = 1;
        g_ships[shipIndex].isStationaryUnk = 1;
        g_ships[shipIndex].engageTicksUnk = 0x2ee;
    }
    switch (g_ships[shipIndex].isStationaryUnk) {
    case 1:
        if (GetShipRatingBonusUnk(shipIndex) >= dist && g_ships[shipIndex].fireSideUnk > 0) {
            if (g_ships[shipIndex].roundAmmo + g_ships[shipIndex].chainAmmo +
                g_ships[shipIndex].grapeAmmo > g_cannonTypes[g_ships[shipIndex].ratingRowUnk].ammoPerShot)
                g_ships[shipIndex].canFireUnk = 1;
        }
        break;
    case 2:
        g_ships[shipIndex].canFireUnk = 0;
        break;
    case 3:
        g_ships[shipIndex].canFireUnk = 0;
        break;
    }
}

/* FUNCTION: HST 0x000517B3 */
void TickHostileShip(int shipIndex)
{
    char j;

    if (g_ships[shipIndex].useAltSpeedUnk == 1 && g_inCombat == 0) {
        EnterCombatMode();
        if (g_inVoyageLeg != 0) {
            g_voyageStop = 1;
            return;
        }
    }
    if (g_ships[shipIndex].useAltSpeedUnk == 1) {
        UpdateShipCombatState(shipIndex);
        g_ships[shipIndex].canFireUnk = 0;
        UpdateShipEngagement(shipIndex);
        if (g_ships[shipIndex].canFireUnk == 0)
            UpdateEngagedShip(shipIndex);
        FireShipBroadside(shipIndex);
    } else {
        UpdatePassingShip(shipIndex);
    }
    if (g_ships[shipIndex].shipType > -1) {
        for (j = 0; j < 8; j++) {
            if (g_ships[shipIndex].batteries[j].reloadTicksLeft > 0)
                g_ships[shipIndex].batteries[j].reloadTicksLeft--;
        }
    }
    if (g_ships[shipIndex].shipType > -1) {
        if (g_ships[shipIndex].isStationaryUnk == 1 || g_ships[shipIndex].isStationaryUnk == 2)
            g_ships[shipIndex].engageTicksUnk--;
        if (g_ships[shipIndex].engageTicksUnk < 1) {
            g_ships[shipIndex].engageTicksUnk = 0;
            g_ships[shipIndex].isStationaryUnk = 3;
        }
    }
    AssignShipCrew(shipIndex);
    SettleShipGold(shipIndex);
    if (g_ships[shipIndex].gold > 0x960) {
        if (g_ships[shipIndex].progressUnk == -1) {
            g_ships[shipIndex].progressUnk = 0;
            PlaySoundEffect(0x13);
            PlayDigiClip("pv15.raw", g_player.nation);
        }
        if (g_ships[shipIndex].progressUnk < 0x40) {
            g_ships[shipIndex].progressUnk++;
        } else {
            AddDaringForShip(shipIndex);
            HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = g_ships[shipIndex].savedSeaCellUnk;
            g_ships[shipIndex].shipType = 0xff;
            g_ships[shipIndex].useAltSpeedUnk = 0;
            g_activeShipCount--;
            PlayDigiClip("pv16.raw", g_player.nation);
        }
    }
}

/* FUNCTION: HST 0x00051A1F */
char ResolveBoardingRound(int shipIndex, char shipBoards)
{
    int playerCrew;
    HwFloat bar;
    HwFloat chance;
    int shipCrew;
    float playerStrength;
    float shipStrength;
    int roll;
    char found;

    playerCrew = (g_player.soldierCount + g_player.boardingSoldierCount) * 2 + g_player.sailorCount +
        g_player.boardingSailorCount + g_player.apprenticeCount + g_player.boardingApprenticeCount;
    shipCrew = (g_ships[shipIndex].soldierCount + g_ships[shipIndex].armedSoldierCount) * 2 +
        g_ships[shipIndex].sailorCount + g_ships[shipIndex].armedSailorCount +
        g_ships[shipIndex].apprenticeCount + g_ships[shipIndex].armedApprenticeCount;
    playerStrength = (float)playerCrew;
    shipStrength = (float)shipCrew;
    playerStrength *= (g_player.morale + 550.0) / 600.0;
    shipStrength *= (g_ships[shipIndex].morale + 550.0) / 600.0;
    playerStrength *= (g_player.crewHealth + 550.0) / 600.0;
    shipStrength *= (g_ships[shipIndex].health + 550.0) / 600.0;
    if (playerStrength <= 0)
        return 1;
    if (shipStrength <= 0)
        return 0;
    if (shipBoards == 0) {
        chance = playerStrength / shipStrength * 20.0;
        shipStrength *= (float)RandomBelow((int)chance) / 1000.0;
        found = 0;
        while (found == 0) {
            roll = RandomBelow(3);
            if (roll == 0 && g_ships[shipIndex].soldierCount > 0)
                found = 1;
            if (roll == 1 && g_ships[shipIndex].sailorCount > 0)
                found = 1;
            if (roll == 2 && g_ships[shipIndex].apprenticeCount > 0)
                found = 1;
        }
        while (shipStrength > 0) {
            switch (roll) {
            case 0:
                if (g_ships[shipIndex].soldierCount == g_ships[shipIndex].armedSoldierCount) {
                    g_ships[shipIndex].soldierCount--;
                    g_ships[shipIndex].smallArms--;
                    g_ships[shipIndex].armedSoldierCount--;
                    shipStrength -= 4;
                } else {
                    g_ships[shipIndex].soldierCount--;
                    shipStrength -= 2;
                }
                break;
            case 1:
                if (g_ships[shipIndex].sailorCount == g_ships[shipIndex].armedSailorCount) {
                    g_ships[shipIndex].sailorCount--;
                    g_ships[shipIndex].smallArms--;
                    g_ships[shipIndex].armedSailorCount--;
                    shipStrength -= 2;
                } else {
                    g_ships[shipIndex].sailorCount--;
                    shipStrength -= 1;
                }
                break;
            case 2:
                if (g_ships[shipIndex].apprenticeCount == g_ships[shipIndex].armedApprenticeCount) {
                    g_ships[shipIndex].apprenticeCount--;
                    g_ships[shipIndex].smallArms--;
                    g_ships[shipIndex].armedApprenticeCount--;
                    shipStrength -= 2;
                } else {
                    g_ships[shipIndex].apprenticeCount--;
                    shipStrength -= 1;
                }
                break;
            }
        }
        if (g_ships[shipIndex].sailorCount < 0)
            g_ships[shipIndex].sailorCount = 0;
        if (g_ships[shipIndex].soldierCount < 0)
            g_ships[shipIndex].soldierCount = 0;
        if (g_ships[shipIndex].apprenticeCount < 0)
            g_ships[shipIndex].apprenticeCount = 0;
        if (g_ships[shipIndex].armedSailorCount < 0)
            g_ships[shipIndex].armedSailorCount = 0;
        if (g_ships[shipIndex].armedSoldierCount < 0)
            g_ships[shipIndex].armedSoldierCount = 0;
        if (g_ships[shipIndex].armedApprenticeCount < 0)
            g_ships[shipIndex].armedApprenticeCount = 0;
        if (g_ships[shipIndex].smallArms < 0)
            g_ships[shipIndex].smallArms = 0;
    } else {
        chance = shipStrength / playerStrength * 20.0;
        playerStrength *= (float)RandomBelow((int)chance) / 1000.0;
        found = 0;
        while (found == 0) {
            roll = RandomBelow(3);
            if (roll == 0 && g_player.soldierCount > 0)
                found = 1;
            if (roll == 1 && g_player.sailorCount > 0)
                found = 1;
            if (roll == 2 && g_player.apprenticeCount > 0)
                found = 1;
        }
        while (playerStrength > 0) {
            switch (roll) {
            case 0:
                if (g_player.soldierCount == g_player.boardingSoldierCount) {
                    g_player.soldierCount--;
                    g_player.smallArms--;
                    g_player.boardingSoldierCount--;
                    playerStrength -= 4;
                } else {
                    g_player.soldierCount--;
                    playerStrength -= 2;
                }
                break;
            case 1:
                if (g_player.sailorCount == g_player.boardingSailorCount) {
                    g_player.sailorCount--;
                    g_player.smallArms--;
                    g_player.boardingSailorCount--;
                    playerStrength -= 2;
                } else {
                    g_player.sailorCount--;
                    playerStrength -= 1;
                }
                break;
            case 2:
                if (g_player.apprenticeCount == g_player.boardingApprenticeCount) {
                    g_player.apprenticeCount--;
                    g_player.smallArms--;
                    g_player.boardingApprenticeCount--;
                    playerStrength -= 2;
                } else {
                    g_player.apprenticeCount--;
                    playerStrength -= 1;
                }
                break;
            }
        }
        if (g_player.sailorCount < 0)
            g_player.sailorCount = 0;
        if (g_player.soldierCount < 0)
            g_player.soldierCount = 0;
        if (g_player.apprenticeCount < 0)
            g_player.apprenticeCount = 0;
        if (g_player.boardingSailorCount < 0)
            g_player.boardingSailorCount = 0;
        if (g_player.boardingSoldierCount < 0)
            g_player.boardingSoldierCount = 0;
        if (g_player.boardingApprenticeCount < 0)
            g_player.boardingApprenticeCount = 0;
        if (g_player.smallArms < 0)
            g_player.smallArms = 0;
    }
    playerCrew = (g_player.soldierCount + g_player.boardingSoldierCount) * 2 + g_player.sailorCount +
        g_player.boardingSailorCount + g_player.apprenticeCount + g_player.boardingApprenticeCount;
    shipCrew = (g_ships[shipIndex].soldierCount + g_ships[shipIndex].armedSoldierCount) * 2 +
        g_ships[shipIndex].sailorCount + g_ships[shipIndex].armedSailorCount +
        g_ships[shipIndex].apprenticeCount + g_ships[shipIndex].armedApprenticeCount;
    bar = 306.0 / (float)(playerCrew + shipCrew) * (float)playerCrew;
    if (bar < 20)
        return 1;
    bar = 306.0 / (float)(playerCrew + shipCrew) * (float)shipCrew;
    if (bar < 20)
        return 0;
    return -1;
}
