/* Part p18B64 of the area game: the storm attack roll, the ship gold settlement, the gold and crew
 * panel, the sea screen and the wind indicator. The original is the code at 0x18B64 to 0x19E41.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x00018B64 */
char RollStormAttack(void)
{
    int dist;
    int cellX;
    int cellY;
    double dx;
    double dy;

    cellX = g_playerX >> 6;
    cellY = g_playerY >> 6;
    dy = labs(g_encounter.y - cellY);
    dx = labs(g_encounter.x - cellX);
    dy = dy * dy;
    dx = dx * dx;
    dist = sqrt(dy += dx);
    if (g_stormActive != 0 && g_stormRollCountUnk > 350) {
        g_stormRollCountUnk = 0;
        g_player.morale -= RandomBelow(4);
        g_player.crewHealth -= RandomBelow(3);
        if (g_player.morale < 0)
            g_player.morale = 0;
        if (g_player.crewHealth < 0)
            g_player.crewHealth = 0;
        if (RandomBelow(100) > (g_player.helmsmanSkill >> 1) + 25 && g_isSailingUnk != 0) {
            switch (RandomBelow(3)) {
            case 0:
                g_player.stormDamage[0] += RandomBelow(16);
            case 1:
                g_player.stormDamage[0] += RandomBelow(16);
                g_player.stormDamage[1] += RandomBelow(16);
            case 2:
                g_player.stormDamage[0] += RandomBelow(16);
                g_player.stormDamage[1] += RandomBelow(16);
                g_player.stormDamage[2] += RandomBelow(16);
            }
            if (g_player.stormDamage[0] > 100)
                g_player.stormDamage[0] = 100;
            if (g_player.stormDamage[1] > 100)
                g_player.stormDamage[1] = 100;
            if (g_player.stormDamage[2] > 100)
                g_player.stormDamage[2] = 100;
        }
        if (RandomBelow(100) > dist * 10 + ((g_player.helmsmanSkill >> 1) + 45))
            return 1;
    }
    g_stormRollCountUnk++;
    return 0;
}

/* FUNCTION: HST 0x00018D64 */
void SettleShipGold(int shipIndex)
{
    char i;
    int sum;
    char crewWage;

    sum = 0;
    for (i = 0; i < 12; i++)
        sum += g_ships[shipIndex].sectorWearUnk[i];
    for (i = 0; i < 12; i++)
        sum += g_ships[shipIndex].sectorHitUnk[i] >> 4;
    g_ships[shipIndex].gold += sum;
    crewWage = g_shipClasses[g_ships[shipIndex].shipType].crewWage;
    g_ships[shipIndex].gold -= crewWage * g_ships[shipIndex].crewCount;
}

/* FUNCTION: HST 0x00018E28 */
void UpdateGoldAndCrewStatus(char mode)
{
    char i;
    char flagA;
    char flagB;
    char crewWage;
    HwFloat gauge1;
    HwFloat gauge2;
    int total;
    unsigned int sum;

    sum = 0;
    flagA = 0;
    flagB = 0;
    for (i = 0; i < 12; i++)
        sum += g_player.lowerHullDamage[i];
    for (i = 0; i < 12; i++)
        sum += g_player.upperHullDamage[i] >> 4;
    if (mode == 0 || mode == 2)
        g_player.holdWater += sum;
    crewWage = g_shipClasses[g_player.shipType].crewWage;
    if (mode == 0 || mode == 2)
        g_player.holdWater -= crewWage * g_player.spareCrewUnk;
    gauge1 = (float)sum / crewWage;
    HW_STORED(gauge1);
    if (g_player.holdWater < 0)
        g_player.holdWater = 0;
    if (g_player.holdWater > 0) {
        if (g_player.holdWater > 0x961)
            g_player.holdWater = 0x961;
        g_goldBarHeight = g_player.holdWater * 0.0291666;
    }
    CopySurfaceRect(g_panelImageUnk, 0x11b, 0x88, 5, 5, g_drawSurface, 0x11b, 0x88);
    CopySurfaceRect(g_panelImageUnk, 0x11b, 0x8c, 5, 5, g_drawSurface, 0x11b, 0x8c);
    CopySurfaceRect(g_panelImageUnk, 0x127, 0x88, 5, 5, g_drawSurface, 0x127, 0x88);
    CopySurfaceRect(g_panelImageUnk, 0x127, 0x8c, 5, 5, g_drawSurface, 0x127, 0x8c);
    if (g_player.crew + g_player.gunCrew + g_player.spareCrewUnk == 0) {
        PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x88, 0);
        PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x8c, 0);
        PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x127, 0x88, 0);
        PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x127, 0x8c, 0);
    } else {
        gauge1 = gauge1 / (g_player.crew + g_player.gunCrew + g_player.spareCrewUnk);
        if (gauge1 >= 0.01) {
            PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x8c, 0);
            flagA++;
        }
        HW_STORED(gauge1);
        if (gauge1 >= 0.26) {
            PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x127, 0x8c, 0);
            flagA++;
        }
        if (gauge1 >= 0.51) {
            PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x88, 0);
            flagA++;
        }
        if (gauge1 >= 0.76) {
            PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x127, 0x88, 0);
            flagA++;
        }
    }
    total = g_player.crew + g_player.gunCrew + g_player.spareCrewUnk;
    if (total > 0) {
        gauge2 = (float)g_player.spareCrewUnk / (g_player.crew + g_player.gunCrew + g_player.spareCrewUnk);
        if (gauge2 >= 0.01) {
            PutSprite(0x3d, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x8c, 0);
            flagB++;
        }
        HW_STORED(gauge2);
        if (gauge2 >= 0.26) {
            PutSprite(0x3d, g_meterSpritesUnk, g_drawSurface, 0x127, 0x8c, 0);
            flagB++;
        }
        if (gauge2 >= 0.51) {
            PutSprite(0x3d, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x88, 0);
            flagB++;
        }
        if (gauge2 >= 0.76) {
            PutSprite(0x3d, g_meterSpritesUnk, g_drawSurface, 0x127, 0x88, 0);
            flagB++;
        }
    }
    if (flagA == flagB) {
        if (gauge1 > gauge2) {
            if (flagA == 1)
                PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x8c, 0);
            if (flagA == 2)
                PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x127, 0x8c, 0);
            if (flagA == 3)
                PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x88, 0);
            if (flagA == 4)
                PutSprite(0x3c, g_meterSpritesUnk, g_drawSurface, 0x127, 0x88, 0);
        } else if (gauge2 > gauge1) {
            if (flagB == 1)
                PutSprite(0x3d, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x8c, 0);
            if (flagB == 2)
                PutSprite(0x3d, g_meterSpritesUnk, g_drawSurface, 0x127, 0x8c, 0);
            if (flagB == 3)
                PutSprite(0x3d, g_meterSpritesUnk, g_drawSurface, 0x11b, 0x88, 0);
            if (flagB == 4)
                PutSprite(0x3d, g_meterSpritesUnk, g_drawSurface, 0x127, 0x88, 0);
        }
    }
    if (crewWage * g_player.spareCrewUnk >= sum)
        PutSprite(0x32, g_meterSpritesUnk, g_drawSurface, 0x122, 0x86, 0);
    else
        PutSprite(0x23, g_meterSpritesUnk, g_drawSurface, 0x122, 0x86, 0);
}

/* FUNCTION: HST 0x00019437 */
void UpdateSeaScreen(void)
{
    char cannonFired;
    char shipCannon;
    int lightning;
    char text[52];
    int heading;
    int column;
    int horiz;
    int vert;
    int i;
    int ammo;

    heading = g_viewHeading;
    lightning = 0;
    cannonFired = 0;
    g_waveTimerUnk--;
    if (g_waveTimerUnk < 1) {
        g_waveTimerUnk = g_sailSettingUnk;
        if (g_waveVariantTimerUnk == 0) {
            g_waveVariantUnk = RandomBelow(4);
            g_waveVariantTimerUnk = 10 - g_sailSettingUnk;
        }
        switch (g_waveVariantUnk) {
        case 0:
            CopySurfaceRect(g_seaViewImage, 0, 0x96, 0x140, 0x32, g_drawSurface, 0, 0x4b);
            break;
        case 1:
            CopyMirroredRect(g_seaViewImage, 0, 0x96, 0x140, 0x32, g_drawSurface, 0, 0x4b);
            break;
        case 2:
            if (g_stormActive != 0)
                CopySurfaceRect(g_sceneImage, 0, 0x32, 0x140, 0x32, g_drawSurface, 0, 0x4b);
            else
                CopySurfaceRect(g_sceneImage, 0, 0, 0x140, 0x32, g_drawSurface, 0, 0x4b);
            break;
        case 3:
            if (g_stormActive != 0)
                CopyMirroredRect(g_sceneImage, 0, 0x32, 0x140, 0x32, g_drawSurface, 0, 0x4b);
            else
                CopyMirroredRect(g_sceneImage, 0, 0, 0x140, 0x32, g_drawSurface, 0, 0x4b);
            break;
        }
        g_waveVariantTimerUnk--;
        g_viewRightColumns = 0x140 - g_seaScrollUnk;
        CopySurfaceRect(g_seaViewImage, g_seaScrollUnk, g_seaBandRowUnk, g_viewRightColumns, 0x4b, g_drawSurface, 0, 0);
        if (g_viewRightColumns > 0)
            CopySurfaceRect(g_seaViewImage, 0, g_seaBandRow2Unk, 0x140 - g_viewRightColumns, 0x4b, g_drawSurface,
                            g_viewRightColumns, 0);
        for (column = 0; column < 320; column++) {
            g_seaColumnIndexUnk = column;
            g_vertWallCell = 0;
            g_horizWallCell = 0;
            horiz = CastHorizontalWallRay(heading);
            vert = CastVerticalWallRay(heading);
            if (horiz > 0 && vert == -1) {
                g_viewColumns[column].textureKind = g_horizWallCell;
                g_viewColumns[column].textureColumn = g_horizWallOffset;
                g_viewColumns[column].screenTop = g_distanceSteps[horiz].screenTop;
                g_viewColumns[column].textureStep = g_distanceSteps[horiz].textureStep;
            } else if (vert > 0 && horiz == -1) {
                g_viewColumns[column].textureKind = g_vertWallCell + 1;
                g_viewColumns[column].textureColumn = g_vertWallOffset;
                g_viewColumns[column].screenTop = g_distanceSteps[vert].screenTop;
                g_viewColumns[column].textureStep = g_distanceSteps[vert].textureStep;
            } else if (horiz > 0 && vert > 0) {
                if (horiz < vert) {
                    g_viewColumns[column].textureKind = g_horizWallCell;
                    g_viewColumns[column].textureColumn = g_horizWallOffset;
                    g_viewColumns[column].screenTop = g_distanceSteps[horiz].screenTop;
                    g_viewColumns[column].textureStep = g_distanceSteps[horiz].textureStep;
                } else {
                    g_viewColumns[column].textureKind = g_vertWallCell + 1;
                    g_viewColumns[column].textureColumn = g_vertWallOffset;
                    g_viewColumns[column].screenTop = g_distanceSteps[vert].screenTop;
                    g_viewColumns[column].textureStep = g_distanceSteps[vert].textureStep;
                }
            } else {
                g_viewColumns[column].textureKind = 0;
            }
            heading++;
            if (heading > 0x77f)
                heading = 0;
        }
        DrawTerrainColumns(g_viewColumns, g_terrainImage, g_drawSurface);
        DrawVisibleObjects();
        UpdateShots();
    }
    UpdateHostileShips();
    DrawSeaMinimap();
    CopySurfaceRect(g_panelImageUnk, 0xe5, 0x33, 0x23, 0x14, g_drawSurface, 2, 0xa8);
    DrawWindIndicator();
    if (g_windLevelUnk < g_windSpeed && g_isSailingUnk != 0) {
        g_windLevelUnk++;
        if (g_windLevelUnk > 10)
            g_windLevelUnk = 10;
        DrawWindLevelSprite();
    } else if (g_windLevelUnk > g_windSpeed && g_isSailingUnk != 0) {
        g_windLevelUnk--;
        if (g_windLevelUnk < 0)
            g_windLevelUnk = 0;
        DrawWindLevelSprite();
    } else if (g_isSailingUnk == 0 && g_windLevelUnk > 0) {
        g_windLevelUnk--;
        DrawWindLevelSprite();
    }
    if (lightning != 0)
        SetVgaPalette(g_lightningPalUnk);
    CopySurfaceRect(g_panelImageUnk, 0x10, 0xbe, 0x41, 9, g_drawSurface, 0x10, 0xbe);
    itoa(g_player.soldierCount, text, 10);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x11, 0xc0, NULL, 0);
    itoa(g_player.sailorCount, text, 10);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x2b, 0xc0, NULL, 0);
    itoa(g_player.apprenticeCount, text, 10);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x45, 0xc0, NULL, 0);
    CopySurfaceRect(g_panelImageUnk, 0x27, 0x80, 0x34, 9, g_drawSurface, 0x27, 0x80);
    if (g_player.ammoType == 0)
        ammo = g_player.roundAmmo;
    else if (g_player.ammoType == 1)
        ammo = g_player.chainAmmo;
    else if (g_player.ammoType == 2)
        ammo = g_player.grapeAmmo;
    else
        ammo = 0;
    if (ammo > 0x3e7) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x4f, 0x82, NULL, 0);
    } else {
        sprintf(text, "%d", ammo);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x4f, 0x82, NULL, 0);
    }
    if (g_player.smallArms > 0x3e7) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x34, 0x82, NULL, 0);
    } else {
        sprintf(text, "%d", g_player.smallArms);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x34, 0x82, NULL, 0);
    }
    shipCannon = 0;
    for (i = 0; i < 3; i++) {
        if (g_ships[i].shipType > -1)
            shipCannon = 1;
    }
    if (shipCannon == 1)
        DrawTextInColor(1, "CANNON", g_smallFont, g_drawSurface, 0xe9, 0xc0, NULL, 0);
    else
        DrawTextInColor(0x24, "CANNON", g_smallFont, g_drawSurface, 0xe9, 0xc0, NULL, 0);
    if (g_seaScreenDirty != 0) {
        DrawPlayerShipStatus();
        g_seaScreenDirty = 0;
    }
    g_viewFrameCount++;
    for (i = 0; i < 8; i++) {
        if (g_playerBatteries[i].reloadTicksLeft > 0) {
            g_playerBatteries[i].reloadTicksLeft--;
            if (g_playerBatteries[i].reloadTicksLeft == 0)
                cannonFired++;
        }
    }
    if (cannonFired != 0)
        DrawCannonBatteries();
    g_turnTick++;
    if (g_turnTick == 100) {
        g_turnTick = 0;
        UpdateGoldAndCrewStatus(0);
        if (g_player.holdWater >= 0x960)
            ReplaceLostShip(0);
    }
    CopySurfaceRect(g_panelImageUnk, 0x12e, 0x36, 4, 0x48, g_drawSurface, 0x106, 0x80);
    FillSurfaceRect(g_drawSurface, 0x107, 0xc6 - g_goldBarHeight, 0x108, 0xc6, 0x30, NULL);
    if (g_seaSpriteFrameUnk < 3) {
        g_seaSpriteDelayUnk--;
        if (g_seaSpriteDelayUnk == 0) {
            g_seaSpriteDelayUnk = 5;
            g_seaSpriteFrameUnk++;
        }
        CopySurfaceRectTransparent(g_sceneImage, 96 * g_seaSpriteFrameUnk, 0x96, 0x60, 0x2c, g_drawSurface, 0x6d, 0x51);
    }
    if (lightning != 0)
        SetVgaPalette(g_palette);
    if (g_eventType > -1) {
        DrawEventMessage();
        g_eventTimerUnk--;
        if (g_eventTimerUnk < 1) {
            g_eventType = -1;
            g_eventLocked = 0;
        }
    }
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00019C73 */
void DrawWindIndicator(void)
{
    char text[8];
    int speed;
    int cell;
    int dir;

    cell = HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6);
    if (cell > 0xc7 && cell < 0xd4) {
        speed = g_windSpeed + 10;
        dir = cell - 0xc8;
    } else {
        speed = g_windSpeed;
        dir = g_windDirection;
    }
    DrawText("Wind", g_textFont, g_drawSurface, 3, 0xa9, NULL, 0);
    switch (dir) {
    case 0:
        DrawText("E", g_textFont, g_drawSurface, 3, 0xb2, NULL, 0);
        break;
    case 1:
    case 2:
        CopySurfaceRectTransparent(g_buf3ImageUnk, 0xd0, 0x9b, 0x15, 9, g_drawSurface, 3, 0xb2);
        break;
    case 3:
        DrawText("S", g_textFont, g_drawSurface, 3, 0xb2, NULL, 0);
        break;
    case 4:
    case 5:
        CopySurfaceRectTransparent(g_buf3ImageUnk, 0xe6, 0x9b, 0x15, 9, g_drawSurface, 3, 0xb2);
        break;
    case 6:
        DrawText("W", g_textFont, g_drawSurface, 3, 0xb2, NULL, 0);
        break;
    case 7:
    case 8:
        CopySurfaceRectTransparent(g_buf3ImageUnk, 0xfc, 0x9b, 0x15, 9, g_drawSurface, 3, 0xb2);
        break;
    case 9:
        DrawText("N", g_textFont, g_drawSurface, 3, 0xb2, NULL, 0);
        break;
    case 10:
    case 11:
        CopySurfaceRectTransparent(g_buf3ImageUnk, 0xba, 0x9b, 0x15, 9, g_drawSurface, 3, 0xb2);
        break;
    }
    sprintf(text, "%d", speed);
    DrawText(text, g_textFont, g_drawSurface, 24, 0xb2, NULL, 0);
}
