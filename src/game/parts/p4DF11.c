/* Part p4DF11 of the area game: the crew of a ship (AssignShipCrew), the crew of the player (AssignPlayerCrew),
 * the set-up of a new ship near the player (InitShipNearPlayer) and the spawn of a group of ships
 * (SpawnShipGroup). The original is the code at 0x4DF11 to 0x4EC08.
 */
#include "hst.h"

/* FUNCTION: HST 0x0004DF11 */
void AssignShipCrew(char shipIndex)
{
    char crewWage;
    char i;
    int crew;
    int damage;
    int limit;
    int manned;
    int need;
    int cost;

    damage = 0;
    crew = g_ships[shipIndex].apprenticeCount;
    crew += g_ships[shipIndex].sailorCount * 2;
    crew += g_ships[shipIndex].soldierCount * 2;
    if (crew == 0) {
        g_ships[shipIndex].crewCount = 0;
        g_ships[shipIndex].sailCrew = 0;
        g_ships[shipIndex].gunCrewUnk = 0;
        return;
    }
    g_ships[shipIndex].sailCrew = 0;
    if (g_ships[shipIndex].isSailingUnk != 0 &&
        crew >= (need = g_shipClasses[g_ships[shipIndex].shipType].crewRequiredUnk)) {
        crew -= need;
        g_ships[shipIndex].sailCrew = need;
    } else {
        g_ships[shipIndex].isSailingUnk = 0;
    }
    for (i = 0; i < 8; i++) {
        if (g_ships[shipIndex].batteries[i].cannonTypeUnk >= 0)
            g_ships[shipIndex].batteries[i].manned = 1;
    }
    g_ships[shipIndex].gunCrewUnk = 0;
    if (g_ships[shipIndex].useAltSpeedUnk != 0) {
        for (i = 0; i < 4; i++) {
            if (g_ships[shipIndex].batteries[i].manned != 0) {
                cost = g_cannonTypes[g_ships[shipIndex].batteries[i].cannonTypeUnk].classByte18Unk *
                    g_ships[shipIndex].batteries[i].gunCount;
                if (crew >= cost) {
                    crew -= cost;
                    g_ships[shipIndex].gunCrewUnk += cost;
                } else {
                    g_ships[shipIndex].batteries[i].manned = 0;
                }
            }
            if (g_ships[shipIndex].batteries[i + 4].manned != 0) {
                cost = g_cannonTypes[g_ships[shipIndex].batteries[i + 4].cannonTypeUnk].classByte18Unk *
                    g_ships[shipIndex].batteries[i + 4].gunCount;
                if (crew >= cost) {
                    crew -= cost;
                    g_ships[shipIndex].gunCrewUnk += cost;
                } else {
                    g_ships[shipIndex].batteries[i + 4].manned = 0;
                }
            }
        }
    }
    for (i = 0; i < 12; i++)
        damage += g_ships[shipIndex].sectorWearUnk[i];
    for (i = 0; i < 12; i++)
        damage += g_ships[shipIndex].sectorHitUnk[i] >> 4;
    crewWage = g_shipClasses[g_ships[shipIndex].shipType].crewWage;
    limit = damage - crewWage * crew;
    for (;;) {
        manned = 0;
        for (i = 0; i < 8; i++) {
            if (g_ships[shipIndex].batteries[i].manned != 0)
                manned++;
        }
        if (limit < 1 || manned < 1)
            break;
        crew = ReleaseBatteryCrewUnk(shipIndex, crew);
        limit = damage;
        limit -= crew * crewWage;
    }
    g_ships[shipIndex].broadsideAUnk = 0;
    g_ships[shipIndex].broadsideBUnk = 0;
    for (i = 0; i < 4; i++) {
        if (g_ships[shipIndex].batteries[i].manned != 0)
            g_ships[shipIndex].broadsideAUnk += g_cannonTypes[g_ships[shipIndex].ratingRowUnk].classByte19Unk;
    }
    for (i = 4; i < 8; i++) {
        if (g_ships[shipIndex].batteries[i].manned != 0)
            g_ships[shipIndex].broadsideBUnk += g_cannonTypes[g_ships[shipIndex].ratingRowUnk].classByte19Unk;
    }
    g_ships[shipIndex].crewCount = crew;
}

/* FUNCTION: HST 0x0004E3A3 */
void AssignPlayerCrew(void)
{
    char i;
    int crew;
    int cost;
    int need;

    crew = g_player.apprenticeCount;
    crew += g_player.sailorCount * 2;
    crew += g_player.soldierCount * 2;
    if (g_isSailingUnk != 0 && crew >= (need = g_shipClasses[g_player.shipType].crewRequiredUnk)) {
        crew -= need;
        g_player.crew = need;
    } else {
        g_player.crew = 0;
    }
    g_player.gunCrew = 0;
    if (g_inCombat != 0) {
        for (i = 0; i < 4; i++) {
            if (g_playerBatteries[i].manned != 0) {
                cost = g_cannonTypes[g_playerBatteries[i].cannonTypeUnk].classByte18Unk * g_playerBatteries[i].gunCount;
                if (crew >= cost) {
                    crew -= cost;
                    g_player.gunCrew += cost;
                } else {
                    g_playerBatteries[i].manned = 0;
                }
            }
            if (g_playerBatteries[i + 4].manned != 0) {
                cost = g_cannonTypes[g_playerBatteries[i + 4].cannonTypeUnk].classByte18Unk * g_playerBatteries[i +
                    4].gunCount;
                if (crew >= cost) {
                    crew -= cost;
                    g_player.gunCrew += cost;
                } else {
                    g_playerBatteries[i + 4].manned = 0;
                }
            }
        }
    }
    g_player.spareCrewUnk = crew;
}

/* FUNCTION: HST 0x0004E4E4 */
void InitShipNearPlayer(char shipIndex)
{
    char i;
    int dist;
    int row;
    int col;
    int py;
    int px;

    g_ships[shipIndex].engagedUnk = 0;
    g_ships[shipIndex].hullUnk = 0;
    g_ships[shipIndex].listedUnk = 0;
    g_ships[shipIndex].heading = 0;
    g_ships[shipIndex].targetHeading = 0;
    g_ships[shipIndex].headingFine = 20;
    g_ships[shipIndex].value340Unk = 0;
    g_ships[shipIndex].stateUnk = 0;
    g_ships[shipIndex].stateTimer = 0;
    g_ships[shipIndex].stateDelayUnk = 0;
    g_ships[shipIndex].value345Unk = 1;
    g_ships[shipIndex].value334Unk = 6;
    g_ships[shipIndex].value335Unk = 20;
    g_ships[shipIndex].isStationaryUnk = 0;
    g_ships[shipIndex].targetShipUnk = -1;
    g_ships[shipIndex].nation = RandomBelow(6);
    g_ships[shipIndex].useAltSpeedUnk = 0;
    g_ships[shipIndex].hullMaxUnk = g_shipClasses[g_ships[shipIndex].shipType].capacityUnk;
    g_ships[shipIndex].ratingUnk = 0;
    g_ships[shipIndex].ratingRowUnk = RandomBelow(6);
    g_ships[shipIndex].ammoType = 0;
    g_ships[shipIndex].roundAmmo = 50000;
    g_ships[shipIndex].chainAmmo = 50000;
    g_ships[shipIndex].grapeAmmo = 50000;
    g_ships[shipIndex].health = 100;
    g_ships[shipIndex].morale = RandomBelow(76) + 25;
    g_ships[shipIndex].smallArms = RandomBelow(150) + 50;
    g_ships[shipIndex].value401Unk = 0;
    g_ships[shipIndex].value402Unk = 0;
    g_ships[shipIndex].gold = 0;
    g_ships[shipIndex].crewCount = 0;
    g_ships[shipIndex].skillUnk = RandomBelow(100) + 1;
    for (i = 0; i < 12; i++) {
        g_ships[shipIndex].sectorHitUnk[i] = 0;
        g_ships[shipIndex].sectorWearUnk[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        g_ships[shipIndex].conditionUnk[i] = 0;
        g_ships[shipIndex].mastDamage[i] = 0;
    }
    i = RandomBelow(5);
    g_ships[shipIndex].levelUnk = i;
    g_ships[shipIndex].sailorCount = RandomBelow(50);
    g_ships[shipIndex].soldierCount = RandomBelow(50);
    g_ships[shipIndex].apprenticeCount = RandomBelow(50);
    for (i = 0; i < 8; i++) {
        g_ships[shipIndex].batteries[i].cannonTypeUnk = g_ships[shipIndex].ratingRowUnk;
        g_ships[shipIndex].batteries[i].reloadTicksLeft = 0;
        g_ships[shipIndex].hullUnk += 3.0;
        g_ships[shipIndex].batteries[i].gunCount = 3;
    }
    g_ships[shipIndex].broadsideAUnk = 0;
    g_ships[shipIndex].broadsideBUnk = 0;
    for (i = 0; i < 4; i++)
        g_ships[shipIndex].broadsideAUnk += g_cannonTypes[g_ships[shipIndex].ratingRowUnk].classByte19Unk;
    for (i = 4; i < 8; i++)
        g_ships[shipIndex].broadsideBUnk += g_cannonTypes[g_ships[shipIndex].ratingRowUnk].classByte19Unk;
    g_ships[shipIndex].sailSpeedUnk = g_shipClasses[g_ships[shipIndex].shipType].sailSpeedUnk;
    g_ships[shipIndex].altSailSpeedUnk = g_shipClasses[g_ships[shipIndex].shipType].altSailSpeedUnk;
    g_ships[shipIndex].value339Unk = 5;
    g_ships[shipIndex].baseSailSpeedUnk = g_ships[shipIndex].sailSpeedUnk;
    px = g_playerX >> 6;
    py = g_playerY >> 6;
    for (;;) {
        dist = RandomBelow(3) + 2;
        if (RandomBelow(2) != 0)
            row = px + dist;
        else
            row = px - dist;
        dist = RandomBelow(3) + 2;
        if (RandomBelow(2) != 0)
            col = py + dist;
        else
            col = py - dist;
        if (row == g_playerX >> 6 && col == g_playerY >> 6)
            continue;
        if (HW_SEA_CELL(row, col) > 0xc7 && HW_SEA_CELL(row, col) < 0xd4)
            break;
        if (HW_SEA_CELL(row, col) == 0)
            break;
    }
    g_ships[shipIndex].worldRow = row << 6;
    g_ships[shipIndex].worldCol = col << 6;
    g_ships[shipIndex].worldRowFine = g_ships[shipIndex].worldRow << 8;
    g_ships[shipIndex].worldColFine = g_ships[shipIndex].worldCol << 8;
    g_ships[shipIndex].targetMapX = -1;
    g_ships[shipIndex].targetMapY = -1;
    g_ships[shipIndex].savedSeaCellUnk =
        HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6);
    HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = shipIndex + 100;
    g_ships[shipIndex].mapX = g_ships[shipIndex].worldRow >> 6;
    g_ships[shipIndex].mapY = g_ships[shipIndex].worldCol >> 6;
}

/* FUNCTION: HST 0x0004EA10 */
void SpawnShipGroup(char largeGroup, char nation)
{
    int i;
    int count;
    unsigned int roll;

    g_tavernOutcomeUnk = -1;
    for (i = 0; i < 3; i++) {
        if (g_ships[i].shipType > -1) {
            g_ships[i].shipType = -1;
            g_ships[i].useAltSpeedUnk = 0;
            HW_SEA_CELL(g_ships[i].worldRow >> 6, g_ships[i].worldCol >> 6) = g_ships[i].savedSeaCellUnk;
        }
    }
    g_activeShipCount = 0;
    if (largeGroup == 0) {
        count = RandomBelow(2) + 1;
        for (i = 0; i < count; i++) {
            roll = RandomBelow(10);
            switch (roll) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                g_ships[i].shipType = 0;
                break;
            case 6:
            case 7:
            case 8:
                g_ships[i].shipType = 3;
                break;
            case 9:
                g_ships[i].shipType = 2;
                break;
            }
            InitShipNearPlayer(i);
            g_ships[i].nation = nation;
            g_ships[i].useAltSpeedUnk = 1;
            g_ships[i].isStationaryUnk = 1;
            g_ships[i].engageTicksUnk = 750;
            g_activeShipCount++;
            ReloadShipPicture(i);
        }
    } else {
        count = RandomBelow(3) + 1;
        for (i = 0; i < count; i++) {
            roll = RandomBelow(10);
            switch (roll) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                g_ships[i].shipType = 0;
                break;
            case 6:
            case 7:
            case 8:
                g_ships[i].shipType = 3;
                break;
            case 9:
                g_ships[i].shipType = 2;
                break;
            }
            InitShipNearPlayer(i);
            g_ships[i].nation = nation;
            g_ships[i].useAltSpeedUnk = 1;
            g_ships[i].isStationaryUnk = 1;
            g_ships[i].engageTicksUnk = 750;
            g_activeShipCount++;
            ReloadShipPicture(i);
        }
    }
}
