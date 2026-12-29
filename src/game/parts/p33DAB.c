/* Part p33DAB of the area game: the port coordinates and region tables read at the start, the
 * pair, route and ship class tables, the tonnage figure, the rate totals of the rations, and the
 * voyage reset. The original is the code at 0x33DAB to 0x34A25 (the seven functions of the part,
 * in address order).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00033DAB */
void LoadPortCoordsAndRegionTables(void)
{
    int mapX;
    int mapY;
    int region;
    int eventKind;
    int panelGoodUnk;
    int panelGoodBUnk;
    int index;

    g_saveFile = fopen("pcoords.txt", "rt");
    for (index = 0; index < 62; index++) {
        fscanf(g_saveFile, "%d %d %d %d %d %d", &mapX, &mapY, &region, &eventKind, &panelGoodUnk,
               &panelGoodBUnk);
        g_portInfos[index].mapX = mapX;
        g_portInfos[index].mapY = mapY;
        g_portInfos[index].region = region;
        g_portInfos[index].panelGoodUnk = panelGoodUnk;
        g_portInfos[index].panelGoodBUnk = panelGoodBUnk;
        g_portInfos[index].portIndex = index;
        g_portInfos[index].eventKind = eventKind;
        strcpy(g_portInfos[index].portName, g_ports[index].name);
        switch (HW_SEA_CELL(mapX, mapY)) {
        case 1:
            HW_SEA_CELL(mapX, mapY) = 3;
            break;
        case 5:
            HW_SEA_CELL(mapX, mapY) = 7;
            break;
        case 9:
            HW_SEA_CELL(mapX, mapY) = 0xb;
            break;
        case 13:
            HW_SEA_CELL(mapX, mapY) = 0xf;
            break;
        case 17:
            HW_SEA_CELL(mapX, mapY) = 0x13;
            break;
        }
    }
    fclose(g_saveFile);

    g_regionRects[0].left = 0xc3;
    g_regionRects[0].top = 0x74;
    g_regionRects[0].right = 0xe9;
    g_regionRects[0].bottom = 0x88;
    g_regionRects[1].left = 0x109;
    g_regionRects[1].top = 0x67;
    g_regionRects[1].right = 0x12e;
    g_regionRects[1].bottom = 0x8a;
    g_regionRects[3].left = 0x82;
    g_regionRects[3].top = 0x6d;
    g_regionRects[3].right = 0xb6;
    g_regionRects[3].bottom = 0x8c;
    g_regionRects[4].left = 0x20;
    g_regionRects[4].top = 0x87;
    g_regionRects[4].right = 0x57;
    g_regionRects[4].bottom = 0x92;
    g_regionRects[5].left = 2;
    g_regionRects[5].top = 0x8a;
    g_regionRects[5].right = 0x1f;
    g_regionRects[5].bottom = 0x92;
    g_regionRects[2].left = 0x5e;
    g_regionRects[2].top = 0x78;
    g_regionRects[2].right = 0x81;
    g_regionRects[2].bottom = 0x93;
    g_regionRects[6].left = 0xd;
    g_regionRects[6].top = 0x49;
    g_regionRects[6].right = 0x6a;
    g_regionRects[6].bottom = 0x9a;
    g_regionRects[7].left = 0x49;
    g_regionRects[7].top = 0x9b;
    g_regionRects[7].right = 0xa7;
    g_regionRects[7].bottom = 0xc7;
    g_regionRects[9].left = 0x8a;
    g_regionRects[9].top = 0x60;
    g_regionRects[9].right = 0xcc;
    g_regionRects[9].bottom = 0x9a;
    g_regionRects[10].left = 0x101;
    g_regionRects[10].top = 0x62;
    g_regionRects[10].right = 0x13e;
    g_regionRects[10].bottom = 0xa1;
    g_regionRects[11].left = 0xa2;
    g_regionRects[11].top = 0x39;
    g_regionRects[11].right = 0x100;
    g_regionRects[11].bottom = 0x5f;
    g_regionRects[8].left = 0xcd;
    g_regionRects[8].top = 0x60;
    g_regionRects[8].right = 0x100;
    g_regionRects[8].bottom = 0x84;
    g_regionRects[12].left = 0xcc;
    g_regionRects[12].top = 0;
    g_regionRects[12].right = 0x11a;
    g_regionRects[12].bottom = 0x83;
    g_regionRects[13].left = 0x97;
    g_regionRects[13].top = 0x88;
    g_regionRects[13].right = 0x11a;
    g_regionRects[13].bottom = 0xc7;
    g_regionRects[15].left = 0x98;
    g_regionRects[15].top = 0x40;
    g_regionRects[15].right = 0xcb;
    g_regionRects[15].bottom = 0x6d;
    g_regionRects[16].left = 0x39;
    g_regionRects[16].top = 0x4a;
    g_regionRects[16].right = 0x67;
    g_regionRects[16].bottom = 0x66;
    g_regionRects[17].left = 0;
    g_regionRects[17].top = 0x69;
    g_regionRects[17].right = 0x7f;
    g_regionRects[17].bottom = 0x96;
    g_regionRects[14].left = 0x68;
    g_regionRects[14].top = 0x4a;
    g_regionRects[14].right = 0x8a;
    g_regionRects[14].bottom = 0x66;
    g_regionRects[18].left = 0;
    g_regionRects[18].top = 0x50;
    g_regionRects[18].right = 0x5e;
    g_regionRects[18].bottom = 0x9d;
    g_regionRects[19].left = 0xc2;
    g_regionRects[19].top = 0x9d;
    g_regionRects[19].right = 0x10c;
    g_regionRects[19].bottom = 0xc7;
    g_regionRects[21].left = 0x63;
    g_regionRects[21].top = 0x8d;
    g_regionRects[21].right = 0x97;
    g_regionRects[21].bottom = 0xc7;
    g_regionRects[22].left = 0x98;
    g_regionRects[22].top = 0x7a;
    g_regionRects[22].right = 0xd1;
    g_regionRects[22].bottom = 0x9c;
    g_regionRects[23].left = 0xb1;
    g_regionRects[23].top = 0x5b;
    g_regionRects[23].right = 0x13e;
    g_regionRects[23].bottom = 0x79;
    g_regionRects[20].left = 0x6e;
    g_regionRects[20].top = 0x6c;
    g_regionRects[20].right = 0x97;
    g_regionRects[20].bottom = 0x8c;
    g_regionRects[24].left = 0x1d;
    g_regionRects[24].top = 0x2a;
    g_regionRects[24].right = 0x62;
    g_regionRects[24].bottom = 0x4a;
    g_regionRects[25].left = 0x7a;
    g_regionRects[25].top = 0x60;
    g_regionRects[25].right = 0x13f;
    g_regionRects[25].bottom = 0xc7;
    g_regionRects[27].left = 0xe1;
    g_regionRects[27].top = 0x23;
    g_regionRects[27].right = 0x13f;
    g_regionRects[27].bottom = 0x43;
    g_regionRects[28].left = 0x39;
    g_regionRects[28].top = 0x4b;
    g_regionRects[28].right = 0xb0;
    g_regionRects[28].bottom = 0x5f;
    g_regionRects[29].left = 0x68;
    g_regionRects[29].top = 0x1c;
    g_regionRects[29].right = 0x92;
    g_regionRects[29].bottom = 0x4a;
    g_regionRects[26].left = 0x1e;
    g_regionRects[26].top = 0x60;
    g_regionRects[26].right = 0x79;
    g_regionRects[26].bottom = 0xad;
    g_regionRects[30].left = 0;
    g_regionRects[30].top = 8;
    g_regionRects[30].right = 0x4e;
    g_regionRects[30].bottom = 0x66;
    g_regionRects[31].left = 0;
    g_regionRects[31].top = 0x75;
    g_regionRects[31].right = 0x4d;
    g_regionRects[31].bottom = 0xc7;
    g_regionRects[33].left = 0x4f;
    g_regionRects[33].top = 0x45;
    g_regionRects[33].right = 0x74;
    g_regionRects[33].bottom = 0x8a;
    g_regionRects[34].left = 0xef;
    g_regionRects[34].top = 0x5d;
    g_regionRects[34].right = 0x13f;
    g_regionRects[34].bottom = 0xa5;
    g_regionRects[35].left = 0x78;
    g_regionRects[35].top = 0x50;
    g_regionRects[35].right = 0xd4;
    g_regionRects[35].bottom = 0x71;
    g_regionRects[32].left = 0xaa;
    g_regionRects[32].top = 0x7e;
    g_regionRects[32].right = 0xed;
    g_regionRects[32].bottom = 0xb7;
    g_regionRects[36].left = 0xd;
    g_regionRects[36].top = 0x3c;
    g_regionRects[36].right = 0x51;
    g_regionRects[36].bottom = 0x79;
    g_regionRects[37].left = 0xb8;
    g_regionRects[37].top = 0x33;
    g_regionRects[37].right = 0xfb;
    g_regionRects[37].bottom = 0x6a;
    g_regionRects[39].left = 0xd6;
    g_regionRects[39].top = 0x6b;
    g_regionRects[39].right = 0x117;
    g_regionRects[39].bottom = 0xa5;
    g_regionRects[40].left = 0x56;
    g_regionRects[40].top = 0x98;
    g_regionRects[40].right = 0xd3;
    g_regionRects[40].bottom = 0xc7;
    g_regionRects[41].left = 0;
    g_regionRects[41].top = 0x7a;
    g_regionRects[41].right = 0x40;
    g_regionRects[41].bottom = 0xc2;
    g_regionRects[38].left = 0xfc;
    g_regionRects[38].top = 0x44;
    g_regionRects[38].right = 0x13d;
    g_regionRects[38].bottom = 0x6a;
}

/* FUNCTION: HST 0x0003454B */
void InitPairTableUnk(void)
{
    char i;
    char j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++)
            g_pairMatrixUnk[j][i] = 0;
    }
    g_pairMatrixUnk[0][3] = 1;
    g_pairMatrixUnk[0][4] = 1;
    g_pairMatrixUnk[0][5] = 1;
    g_pairMatrixUnk[1][4] = 1;
    g_pairMatrixUnk[1][5] = 1;
    g_pairMatrixUnk[2][5] = 1;
    g_pairMatrixUnk[3][5] = 1;
    g_pairMatrixUnk[1][0] = 2;
    g_pairMatrixUnk[2][0] = 2;
    g_pairMatrixUnk[2][1] = 2;
    g_pairMatrixUnk[2][2] = 2;
    g_pairMatrixUnk[3][0] = 2;
    g_pairMatrixUnk[3][1] = 2;
    g_pairMatrixUnk[3][2] = 2;
    g_pairMatrixUnk[4][0] = 2;
    g_pairMatrixUnk[4][1] = 2;
    g_pairMatrixUnk[4][2] = 2;
    g_pairMatrixUnk[4][3] = 2;
    g_pairMatrixUnk[4][4] = 2;
    g_pairMatrixUnk[5][0] = 2;
    g_pairMatrixUnk[5][1] = 2;
    g_pairMatrixUnk[5][2] = 2;
    g_pairMatrixUnk[5][3] = 2;
    g_pairMatrixUnk[5][4] = 2;
}

/* FUNCTION: HST 0x0003461F */
void InitRouteTableUnk(void)
{
    char j;
    char i;
    char roll;

    for (i = 1; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            roll = RandomBelow(10);
            if (roll < 2)
                g_nationRelation[j][i] = 1;
            else if (roll < 4)
                g_nationRelation[j][i] = 3;
            else
                g_nationRelation[j][i] = 2;
        }
    }
    g_nationRelation[1][1] = 0;
    g_nationRelation[2][1] = 0;
    g_nationRelation[2][2] = 0;
    g_nationRelation[3][1] = 0;
    g_nationRelation[3][2] = 0;
    g_nationRelation[3][3] = 0;
    g_nationRelation[0][0] = 0;
    g_nationRelation[1][0] = 0;
    g_nationRelation[2][0] = 0;
    g_nationRelation[3][0] = 0;
    for (i = 1; i < 5; i++) {
        for (j = 0; j < 4; j++)
            g_lastNationRelation[j][i] = g_nationRelation[j][i];
    }
    g_lastNewsMonth = g_month;
    g_lastNewsYear = g_gameYear;
}

/* FUNCTION: HST 0x0003471F */
void InitShipClassTable(void)
{
    g_cannonTypes[0].reloadTicks = 0x32;
    g_cannonTypes[0].classHullMaxUnk = 0x140;
    g_cannonTypes[0].rangeCells = 5;
    g_cannonTypes[0].ammoPerShot = 1;
    g_cannonTypes[0].hitsMin = 1;
    g_cannonTypes[0].hitsMax = 5;
    g_cannonTypes[0].classByte18Unk = 2;
    g_cannonTypes[0].classByte19Unk = 3;
    g_cannonTypes[0].classFactorUnk = 0.3f;
    g_cannonTypes[1].reloadTicks = 0x4b;
    g_cannonTypes[1].classHullMaxUnk = 0x140;
    g_cannonTypes[1].rangeCells = 5;
    g_cannonTypes[1].ammoPerShot = 2;
    g_cannonTypes[1].hitsMin = 3;
    g_cannonTypes[1].hitsMax = 8;
    g_cannonTypes[1].classByte18Unk = 4;
    g_cannonTypes[1].classByte19Unk = 5;
    g_cannonTypes[1].classFactorUnk = 1.0f;
    g_cannonTypes[2].reloadTicks = 0x64;
    g_cannonTypes[2].classHullMaxUnk = 0x180;
    g_cannonTypes[2].rangeCells = 6;
    g_cannonTypes[2].ammoPerShot = 3;
    g_cannonTypes[2].hitsMin = 5;
    g_cannonTypes[2].hitsMax = 10;
    g_cannonTypes[2].classByte18Unk = 6;
    g_cannonTypes[2].classByte19Unk = 8;
    g_cannonTypes[2].classFactorUnk = 1.2f;
    g_cannonTypes[3].reloadTicks = 0x96;
    g_cannonTypes[3].classHullMaxUnk = 0x1c0;
    g_cannonTypes[3].rangeCells = 7;
    g_cannonTypes[3].ammoPerShot = 4;
    g_cannonTypes[3].hitsMin = 7;
    g_cannonTypes[3].hitsMax = 12;
    g_cannonTypes[3].classByte18Unk = 6;
    g_cannonTypes[3].classByte19Unk = 10;
    g_cannonTypes[3].classFactorUnk = 2.0f;
    g_cannonTypes[4].reloadTicks = 0x96;
    g_cannonTypes[4].classHullMaxUnk = 0x240;
    g_cannonTypes[4].rangeCells = 9;
    g_cannonTypes[4].ammoPerShot = 5;
    g_cannonTypes[4].hitsMin = 10;
    g_cannonTypes[4].hitsMax = 15;
    g_cannonTypes[4].classByte18Unk = 10;
    g_cannonTypes[4].classByte19Unk = 12;
    g_cannonTypes[4].classFactorUnk = 2.5f;
    g_cannonTypes[5].reloadTicks = 0xc8;
    g_cannonTypes[5].classHullMaxUnk = 0x280;
    g_cannonTypes[5].rangeCells = 10;
    g_cannonTypes[5].ammoPerShot = 6;
    g_cannonTypes[5].hitsMin = 15;
    g_cannonTypes[5].hitsMax = 20;
    g_cannonTypes[5].classByte18Unk = 10;
    g_cannonTypes[5].classByte19Unk = 20;
    g_cannonTypes[5].classFactorUnk = 3.0f;
}

/* FUNCTION: HST 0x000348FE */
float GetTotalTonsFloat(void)
{
    return CalcTotalTons();
}

/* Returns the crew total, which the original leaves in EAX. The quotients are float expressions that the x87
 * does not round; float arithmetic gives the same results for stocks below 2^24. */
/* FUNCTION: HST 0x0003491C */
int UpdateRateTotalsUnk(void)
{
    int total;

    total = g_player.soldierCount + g_player.sailorCount + g_player.apprenticeCount;
    if (g_player.meatRation * total == 0)
        g_player.hudNumberUnk = 0;
    else
        g_player.hudNumberUnk = (float)g_player.meat / (g_player.meatRation * total) * 2.0f;
    if (g_player.fruitRation * total == 0)
        g_player.hudNumber1Unk = 0;
    else
        g_player.hudNumber1Unk = (float)g_player.fruitStock / (g_player.fruitRation * total) * 2.0f;
    if (g_player.waterRation * total == 0)
        g_player.hudNumber2Unk = 0;
    else
        g_player.hudNumber2Unk = (float)g_player.water / (g_player.waterRation * total) * 2.0f;
    if (g_player.rumRation * total == 0)
        g_player.hudNumber3Unk = 0;
    else
        g_player.hudNumber3Unk = (float)g_player.rum / (g_player.rumRation * total) * 2.0f;
    return total;
}

/* FUNCTION: HST 0x00034A25 */
void ResetVoyageState(void)
{
    char i;
    char k;

    for (i = 0; i < 4; i++) {
        g_passengers[i].destinationPort = -1;
        g_passengers[i].goldReward = -1;
        g_passengers[i].tag2Unk = -1;
        g_passengers[i].refUnk = -1;
        g_passengers[i].turnsAboard = -1;
        g_passengers[i].tagUnk = -1;
        g_passengers[i].kind = -1;
        g_passengers[i].tag3Unk = -1;
    }
    for (i = 0; i < 8; i++) {
        g_visibleObjects[i].index = -1;
        g_visibleObjects[i].kind = -1;
        g_visibleObjects[i].distance = -1;
    }
    for (i = 0; i < 3; i++)
        g_player.estateTierBlockedUnk[i] = 0;
    RaiseEstatePricesUnk();
    g_inZoneUnk = 0;
    g_player.ammoType = 0;
    g_player.shipType = 0;
    g_player.ownedArtCount = 0;
    g_player.estateLevelUnk = 0;
    g_player.honor = 0;
    g_player.scoreUnk = 0;
    g_player.nobility = 0;
    g_player.daring = 0;
    for (i = 0; i < 6; i++) {
        g_bankAccounts[i].bankBalance = 0;
        g_bankAccounts[i].bankRate = RandomBelow(4) + 5;
    }
    for (i = 0; i < 2; i++) {
        g_ledgers[i].expense0Unk = 0;
        g_ledgers[i].expense1Unk = 0;
        g_ledgers[i].expense2Unk = 0;
        g_ledgers[i].expense3Unk = 0;
        g_ledgers[i].expense4Unk = 0;
        g_ledgers[i].expense5Unk = 0;
        g_ledgers[i].expense6Unk = 0;
        g_ledgers[i].expense7Unk = 0;
        g_ledgers[i].expense8Unk = 0;
        g_ledgers[i].income9Unk = 0;
        g_ledgers[i].income10Unk = 0;
        g_ledgers[i].income11Unk = 0;
        g_ledgers[i].income12Unk = 0;
        g_ledgers[i].passengerIncomeUnk = 0;
    }
    for (i = 0; i < 6; i++)
        g_player.slotFlagsUnk[i] = 0;
    for (i = 0; i < 3; i++)
        g_slotInfos[i].slotIdUnk = -1;
    for (i = 0; i < 3; i++)
        g_hireSlots[i].ownerUnk = -1;
    for (i = 0; i < 62; i++)
        g_player.visitedPorts[i] = -1;
    g_player.visitedPortCount = 0;
    for (i = 0; i < 12; i++)
        g_player.upperHullDamage[i] = 0;
    for (i = 0; i < 12; i++)
        g_player.lowerHullDamage[i] = 0;
    for (i = 0; i < 8; i++)
        g_player.cannonOrdersUnk[i] = 0;
    for (i = 0; i < 3; i++)
        g_player.stormDamage[i] = 0;
    for (i = 0; i < 3; i++)
        g_player.mastDamage[i] = 0;
    g_player.unk_15F[0] = -1;
    g_player.valueB8B35Unk = -1;
    g_player.valueB8B36Unk = -1;
    g_player.passengerCount = 0;
    g_player.cargoLoad = 0.0f;
    g_player.cargoCapacity = 300;
    g_player.moveDelay = 0;
    g_player.sailSpeed = g_shipClasses[g_player.shipType].sailSpeedUnk;
    g_player.sailSpeedUnk = g_shipClasses[g_player.shipType].altSailSpeedUnk;
    g_player.moveCountdown = g_player.sailSpeed;
    g_player.monthsSinceResetUnk = 0.0f;
    g_player.cargo[0] = 0;
    g_player.cargo[1] = 0;
    g_player.cargo[2] = 0;
    g_player.cargo[3] = 0;
    g_player.cargo[4] = 0;
    g_player.cargo[5] = 0;
    g_player.cargo[6] = 0;
    g_player.cargo[7] = 0;
    g_player.cargo[8] = 0;
    g_player.cargo[9] = 0;
    g_player.cargo[10] = 0;
    g_player.cargo[11] = 0;
    g_player.cargo[12] = 0;
    g_player.cargo[13] = 0;
    g_player.cargo[14] = 0;
    g_player.gold = 5000;
    g_player.sailorCount = 50;
    g_player.soldierCount = 0;
    g_player.apprenticeCount = 0;
    g_player.water = 200;
    g_player.meat = 200;
    g_player.fruitStock = 200;
    g_player.waterRation = 2;
    g_player.meatRation = 2;
    g_player.rumRation = 2;
    g_player.fruitRation = 2;
    g_player.waterRationSetting = 2;
    g_player.meatRationSetting = 2;
    g_player.rumRationSetting = 2;
    g_player.fruitRationSetting = 2;
    g_player.wagesOwed = 0;
    g_player.taxRate = 0.05f;
    g_player.taxOwed = 0;
    g_player.rum = 200;
    g_player.roundAmmo = 100;
    g_player.chainAmmo = 100;
    g_player.grapeAmmo = 100;
    g_player.sailcloth = 20;
    g_player.planks = 20;
    g_player.ammoType = 0;
    g_player.holdWater = 0;
    g_player.crewHealth = 50;
    g_player.morale = 50;
    g_player.smallArms = 50;
    g_player.helmsmanSkill = 9;
    g_player.hasHelmsman = 0;
    g_player.apprenticeWageRate = 3;
    g_player.soldierWageRate = 7;
    g_player.sailorWageRate = 5;
    g_player.helmsmanWage = 0;
    g_player.rank = 0;
    UpdateRateTotalsUnk();
    g_playerMaxCannonsPerBattery = g_shipClasses[g_player.shipType].maxCannonsPerBattery;
    for (i = 0; i < 8; i++) {
        g_playerBatteries[i].cannonTypeUnk = 1;
        g_playerBatteries[i].reloadTicksLeft = 0;
        g_playerBatteries[i].manned = 1;
        g_playerBatteries[i].gunCount = 1;
    }
    g_player.valueB8CF7Unk = g_player.sailorCount * 2 + g_player.apprenticeCount + (g_player.soldierCount + 2);
    for (i = 0; i < 11; i++) {
        g_player.routePoints[i + 1].mapX = -1;
        g_player.routePoints[i + 1].mapY = -1;
    }
    for (i = 0; i < 12; i++) {
        g_player.upperHullQualityUnk[i] = 0;
        g_player.lowerHullQualityUnk[i] = 0;
    }
    for (i = 0; i < 3; i++)
        g_player.componentQualityUnk[i] = 0;
    g_player.ratingUnk = 0;
    g_encounter.active = 0;
    strcpy(g_savedTextUnk, "0");
    for (i = 0; i < 6; i++) {
        for (k = 0; k < 6; k++)
            g_relationTableUnk[k][i] = 2;
    }
    g_ledgers[0].openingGold = g_player.gold;
    g_ledgers[1].openingGold = 0;
    g_goodAvgPrice[0] = 0;
    g_goodAvgPrice[1] = 0;
    g_goodAvgPrice[2] = 0;
    g_goodAvgPrice[3] = 0;
    g_goodAvgPrice[4] = 0;
    g_goodAvgPrice[5] = 0;
    g_goodAvgPrice[6] = 0;
    g_goodAvgPrice[7] = 0;
    g_goodAvgPrice[8] = 0;
    g_goodAvgPrice[9] = 0;
    g_goodAvgPrice[10] = 0;
    g_goodAvgPrice[11] = 0;
    g_goodAvgPrice[12] = 0;
    g_goodAvgPrice[13] = 0;
    g_goodAvgPrice[14] = 0;
    g_player.lastCellX = g_playerX >> 6;
    g_player.lastCellY = g_playerY >> 6;
    g_commission.shipType = 0xff;
    g_shipOnOrder = 0;
    g_player.cargoLoad = CalcTotalTons();
    DrawShipPanel();
    LoadShipClassImageUnk();
}
