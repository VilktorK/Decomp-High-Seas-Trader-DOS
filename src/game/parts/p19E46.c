/* Part p19E46 of the area game: the uncharted-water warnings and the sea frame of the voyage screen
 * (the waves and storm drawing, the encounters, the wind, the HUD numbers and the turn counters). The
 * original is the code at 0x19E46 to 0x1B10F. Unit u10B8B.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00019E46 */
void CheckUnchartedWaters(void)
{
    char uncharted;
    int i;
    int x;
    int y;

    uncharted = 1;
    g_inZoneUnk = 0;
    x = g_playerX >> 6;
    y = g_playerY >> 6;
    for (i = 0; i < 20; i++) {
        if (g_player.chartLevel[i] > 0 && x >= g_charts[i].minX && y >= g_charts[i].minY
            && x <= g_charts[i].maxX && y <= g_charts[i].maxY) {
            uncharted = 0;
        }
    }
    for (i = 0; i < 20; i++) {
        if (x >= g_unchartedZones[i].zoneX && y >= g_unchartedZones[i].zoneY
            && x <= g_unchartedZones[i].zoneX + 10 && y <= g_unchartedZones[i].zoneY + 10) {
            g_inZoneUnk = 1;
        }
    }
    if (uncharted != 0) {
        if (g_unchartedWarned == 0) {
            DrawPanel(0, 0, 20, 5, 1);
            DrawText("Captain, do you know where you're going?", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("The crew thinks it unwise to traverse uncharted", g_messageArea, g_drawSurface, 10, 20, 0, 0);
            DrawText("waters.", g_messageArea, g_drawSurface, 10, 30, 0, 0);
            PlayDigiClip("pv49.raw", g_player.nation);
            WaitForDoneButton(0x88, 0x28);
            CloseSoundStream();
            g_unchartedWarned = 1;
        }
        g_player.morale = g_player.morale - 5;
        if (g_player.morale < 0) {
            g_player.morale = 0;
        }
    } else {
        g_unchartedWarned = 0;
    }
}

/* FUNCTION: HST 0x00019FE3 */
void CheckUnchartedEventUnk(void)
{
    char uncharted;
    int i;
    int x;
    int y;

    uncharted = 1;
    g_inZoneUnk = 0;
    x = g_playerX >> 6;
    y = g_playerY >> 6;
    for (i = 0; i < 20; i++) {
        if (g_player.chartLevel[i] > 0 && x >= g_charts[i].minX && y >= g_charts[i].minY
            && x <= g_charts[i].maxX && y <= g_charts[i].maxY) {
            uncharted = 0;
        }
    }
    for (i = 0; i < 20; i++) {
        if (x >= g_unchartedZones[i].zoneX && y >= g_unchartedZones[i].zoneY
            && x <= g_unchartedZones[i].zoneX + 10 && y <= g_unchartedZones[i].zoneY + 10) {
            g_inZoneUnk = 1;
        }
    }
    if (uncharted != 0) {
        if (g_unchartedEventUnk == 0) {
            g_unchartedEventUnk = 1;
            g_voyageStop = 1;
            g_voyageEvent = 0x6A;
        }
        g_player.morale -= 5;
        if (g_player.morale < 0) {
            g_player.morale = 0;
        }
    } else {
        g_unchartedEventUnk = 0;
    }
}

/* FUNCTION: HST 0x0001A0F7 */
void UpdateSeaFrame(void)
{
    HwFloat angle;
    int screenX;
    int flash;
    char text[52];
    int heading;
    int horiz;
    int vert;
    int tileX;
    int tileY;
    int newX;
    int newY;
    int i;
    char gun;

    heading = g_viewHeading;
    flash = 0;
    g_waveTimerUnk = g_waveTimerUnk - 1;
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
        g_waveVariantTimerUnk = g_waveVariantTimerUnk - 1;
        g_viewRightColumns = 0x140 - g_seaScrollUnk;
        CopySurfaceRect(g_seaViewImage, g_seaScrollUnk, g_seaBandRowUnk, g_viewRightColumns, 0x4b, g_drawSurface, 0, 0);
        if (g_viewRightColumns > 0)
            CopySurfaceRect(g_seaViewImage, 0, g_seaBandRow2Unk, 0x140 - g_viewRightColumns, 0x4b, g_drawSurface,
                g_viewRightColumns, 0);
        if (g_stormActive != 0 && RandomBelow(0x32) == 1) {
            angle = g_encounter.y - (g_playerY >> 6);
            angle = atan2(angle, g_encounter.x - (g_playerX >> 6)) * 57.2884;
            HW_STORED(angle);
            if (angle < 0.0)
                angle = angle + 360.0;
            HW_STORED(angle);
            angle = angle * 5.3333;
            screenX = angle;
            screenX -= g_viewHeading - 5;
            if (screenX > -1 && screenX < 0x140) {
                if (RandomBelow(2) != 0)
                    CopySurfaceRectTransparent(g_sceneImage, 0x113, 0x65, 0x19, 0x21, g_drawSurface, screenX, 0x2a);
                else
                    CopySurfaceRectTransparent(g_sceneImage, 0x12c, 0x65, 0x19, 0x21, g_drawSurface, screenX, 0x2a);
                if (RandomBelow(2) != 0)
                    PlaySoundEffect(0x22);
                else
                    PlaySoundEffect(0x23);
            }
        }
        for (i = 0; i < 0x140; i++) {
            g_seaColumnIndexUnk = i;
            g_vertWallCell = 0;
            g_horizWallCell = 0;
            horiz = CastHorizontalWallRay(heading);
            vert = CastVerticalWallRay(heading);
            if (horiz > 0 && vert == -1) {
                g_viewColumns[i].textureKind = g_horizWallCell;
                g_viewColumns[i].textureColumn = g_horizWallOffset;
                g_viewColumns[i].screenTop = g_distanceSteps[horiz].screenTop;
                g_viewColumns[i].textureStep = g_distanceSteps[horiz].textureStep;
            } else if (vert > 0 && horiz == -1) {
                g_viewColumns[i].textureKind = g_vertWallCell + 1;
                g_viewColumns[i].textureColumn = g_vertWallOffset;
                g_viewColumns[i].screenTop = g_distanceSteps[vert].screenTop;
                g_viewColumns[i].textureStep = g_distanceSteps[vert].textureStep;
            } else if (horiz > 0 && vert > 0) {
                if (horiz < vert) {
                    g_viewColumns[i].textureKind = g_horizWallCell;
                    g_viewColumns[i].textureColumn = g_horizWallOffset;
                    g_viewColumns[i].screenTop = g_distanceSteps[horiz].screenTop;
                    g_viewColumns[i].textureStep = g_distanceSteps[horiz].textureStep;
                } else {
                    g_viewColumns[i].textureKind = g_vertWallCell + 1;
                    g_viewColumns[i].textureColumn = g_vertWallOffset;
                    g_viewColumns[i].screenTop = g_distanceSteps[vert].screenTop;
                    g_viewColumns[i].textureStep = g_distanceSteps[vert].textureStep;
                }
            } else {
                g_viewColumns[i].textureKind = 0;
            }
            heading++;
            if (heading > 0x77f)
                heading = 0;
        }
        DrawTerrainColumns(g_viewColumns, g_terrainImage, g_drawSurface);
        DrawVisibleObjects();
    }
    if (g_encounter.active != 0 && g_closeEncounterUnk == 0) {
        if (RandomBelow(3000) == 1) {
            g_encounter.active = 0;
            flash = 1;
            LoadLbm("calm.lbm", g_seaViewImage, 0);
            LoadPaletteFile(g_palette, "calm.pal");
            SetVgaPalette(g_palette);
            g_stormActive = 0;
        } else {
            if (RandomBelow(750) == 1) {
                newX = RandomBelow(3) + g_encounter.x - 1;
                newY = RandomBelow(3) + g_encounter.y - 1;
                g_encounter.x = newX;
                g_encounter.y = newY;
            }
        }
    } else if (RandomBelow(8000) == 1 && g_closeEncounterUnk == 0 || g_closeEncounterUnk == 1) {
        g_encounter.active = 1;
        tileX = g_playerX >> 6;
        tileY = g_playerY >> 6;
        if (g_closeEncounterUnk == 0) {
            for (;;) {
                newX = RandomBelow(10) + tileX - 5;
                newY = RandomBelow(10) + tileY - 5;
                if (labs(newX - tileX) > 3 && labs(newY - tileY) > 3)
                    break;
            }
        } else {
            do {
                newX = RandomBelow(7) + tileX - 3;
                newY = RandomBelow(7) + tileY - 3;
            } while (labs(newX - tileX) <= 2 || labs(newY - tileY) <= 2);
        }
        g_encounter.x = newX;
        g_encounter.y = newY;
        if (g_closeEncounterUnk == 0) {
            if (newX == tileX && newY < tileY)
                SetActiveEvent(0x0b);
            else if (tileX < g_encounter.x && tileY == g_encounter.y)
                SetActiveEvent(0x0c);
            else if (tileX == g_encounter.x && tileY < g_encounter.y)
                SetActiveEvent(0x0d);
            else if (tileX > g_encounter.x && tileY == g_encounter.y)
                SetActiveEvent(0x0e);
            else if (tileX < g_encounter.x && tileY > g_encounter.y)
                SetActiveEvent(0x0f);
            else if (tileX < g_encounter.x && tileY < g_encounter.y)
                SetActiveEvent(0x10);
            else if (tileX > g_encounter.x && tileY < g_encounter.y)
                SetActiveEvent(0x11);
            else if (tileX > g_encounter.x && tileY > g_encounter.y)
                SetActiveEvent(0x12);
        } else if (newX == tileX && newY < tileY)
            SetActiveEvent(0x1f);
        else if (tileX < g_encounter.x && tileY == g_encounter.y)
            SetActiveEvent(0x20);
        else if (tileX == g_encounter.x && tileY < g_encounter.y)
            SetActiveEvent(0x21);
        else if (tileX > g_encounter.x && tileY == g_encounter.y)
            SetActiveEvent(0x22);
        else if (tileX < g_encounter.x && tileY > g_encounter.y)
            SetActiveEvent(0x23);
        else if (tileX < g_encounter.x && tileY < g_encounter.y)
            SetActiveEvent(0x24);
        else if (tileX > g_encounter.x && tileY < g_encounter.y)
            SetActiveEvent(0x25);
        else if (tileX > g_encounter.x && tileY > g_encounter.y)
            SetActiveEvent(0x26);
        g_closeEncounterUnk = 0;
    }
    if (g_encounter.active != 0)
        UpdateStorm();
    UpdateHostileShips();
    if (g_inCombat != 0)
        return;
    if (g_redrawPanelUnk != 0) {
        DrawSeaMinimap();
        g_redrawPanelUnk = 0;
    }
    CopySurfaceRect(g_panelImageUnk, 0xe5, 0x33, 0x23, 0x14, g_drawSurface, 2, 0xa8);
    DrawWindIndicator();
    if (g_windLevelUnk < g_windSpeed && g_isSailingUnk != 0) {
        g_windLevelUnk = g_windLevelUnk + 1;
        if (g_windLevelUnk > 10)
            g_windLevelUnk = 10;
        DrawWindLevelSprite();
    } else if (g_windSpeed < g_windLevelUnk && g_isSailingUnk != 0) {
        g_windLevelUnk = g_windLevelUnk - 1;
        if (g_windLevelUnk < 0)
            g_windLevelUnk = 0;
        DrawWindLevelSprite();
    } else if (g_isSailingUnk == 0 && g_windLevelUnk > 0) {
        g_windLevelUnk = g_windLevelUnk - 1;
        DrawWindLevelSprite();
    }
    if (flash != 0)
        SetVgaPalette(g_lightningPalUnk);
    CopySurfaceRect(g_panelImageUnk, 0x10, 0xbe, 0x41, 9, g_drawSurface, 0x10, 0xbe);
    sprintf(text, "%d", g_player.soldierCount);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x11, 0xc0, 0, 0);
    sprintf(text, "%d", g_player.sailorCount);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x2b, 0xc0, 0, 0);
    sprintf(text, "%d", g_player.apprenticeCount);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x45, 0xc0, 0, 0);
    CopySurfaceRect(g_panelImageUnk, 0x34, 0x8d, 0x29, 0x2c, g_drawSurface, 0x34, 0x8d);
    itoa(g_player.hudNumberUnk, text, 10);
    if (g_player.hudNumberUnk > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x35, 0x8f, 0, 0);
    } else {
        sprintf(text, "%d", g_player.hudNumberUnk);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x35, 0x8f, 0, 0);
    }
    if (g_player.hudNumber1Unk > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x35, 0x99, 0, 0);
    } else {
        sprintf(text, "%d", g_player.hudNumber1Unk);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x35, 0x99, 0, 0);
    }
    if (g_player.planks > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x35, 0x8f, 0, 0);
    } else {
        sprintf(text, "%d", g_player.planks);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x35, 0xa6, 0, 0);
    }
    if (g_player.smallArms > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x35, 0xb2, 0, 0);
    } else {
        sprintf(text, "%d", g_player.smallArms);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x35, 0xb2, 0, 0);
    }
    if (g_player.hudNumber2Unk > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x51, 0x8f, 0, 0);
    } else {
        sprintf(text, "%d", g_player.hudNumber2Unk);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x51, 0x8f, 0, 0);
    }
    if (g_player.hudNumber3Unk > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x51, 0x99, 0, 0);
    } else {
        sprintf(text, "%d", g_player.hudNumber3Unk);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x51, 0x99, 0, 0);
    }
    if (g_player.sailcloth > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x51, 0xa6, 0, 0);
    } else {
        sprintf(text, "%d", g_player.sailcloth);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x51, 0xa6, 0, 0);
    }
    if (g_player.ammoType == 0) {
        if (g_player.roundAmmo > 999)
            strcpy(text, "+++");
        else
            sprintf(text, "%d", g_player.roundAmmo);
    } else if (g_player.ammoType == 1) {
        if (g_player.chainAmmo > 999)
            strcpy(text, "+++");
        else
            sprintf(text, "%d", g_player.chainAmmo);
    } else if (g_player.grapeAmmo > 999)
        strcpy(text, "+++");
    else
        sprintf(text, "%d", g_player.grapeAmmo);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x51, 0xb2, 0, 0);
    CopySurfaceRect(g_panelImageUnk, 0xd5, 0x80, 0x2b, 0xa, g_drawSurface, 0xd5, 0x80);
    if (g_hasRoute != 0) {
        DrawCourseWindIndicator();
        DrawTextInColor(0x24, "FIRST MATE", g_smallFont, g_drawSurface, 0xd9, 0x83, 0, 0);
    }
    if (g_seaScreenDirty != 0) {
        DrawPlayerShipStatus();
        g_seaScreenDirty = 0;
    }
    for (i = 0; i < 8; i++) {
        for (gun = 0; gun < g_playerBatteries[i].gunCount; gun++) {
            if (g_playerBatteries[i].reloadTicksLeft > 0)
                g_playerBatteries[i].reloadTicksLeft--;
        }
    }
    g_turnTick = g_turnTick + 1;
    if (g_turnTick == 0x32) {
        g_turnTick = 0;
        UpdateGoldAndCrewStatus(0);
        if (g_player.holdWater >= 0x960)
            ReplaceLostShip(0);
    }
    CopySurfaceRect(g_panelImageUnk, 0x12e, 0x36, 4, 0x48, g_drawSurface, 0x106, 0x80);
    FillSurfaceRect(g_drawSurface, 0x107, 0xc6 - g_goldBarHeight, 0x108, 0xc6, 0x30, 0);
    HW_LEAVE(g_leftDateText, 0x30);  /* the colour that FillSurfaceRect pushed */
    DrawSeaDate();
    if (flash != 0)
        SetVgaPalette(g_palette);
    g_turnTicks = g_turnTicks + 1;
    g_chartCheckCounter = g_chartCheckCounter + 1;
    if (g_chartCheckCounter == g_chartCheckInterval) {
        g_chartCheckCounter = 0;
        g_chartCheckInterval = RandomBelow(0x32) + 0x19;
        CheckUnchartedWaters();
    }
    if (g_turnTicks == 0x9c4) {
        RollMutiny();
        g_windSpeed += RandomBelow(0xb) - 5;
        if (g_windSpeed < 5)
            g_windSpeed = 5;
        if (g_windSpeed > 0x19)
            g_windSpeed = 0x19;
        i = RandomBelow(10);
        if (i == 6 || i == 7) {
            g_windDirection--;
            if (g_windDirection < 0)
                g_windDirection = 0xb;
        }
        if (i == 8 || i == 9) {
            g_windDirection++;
            if (g_windDirection > 0xb)
                g_windDirection = 0;
        }
    }
    if (g_turnTicks == 5000) {
        UpdateTurn();
        UpdateRateTotalsUnk();
        g_turnTicks = 0;
        g_windSpeed += RandomBelow(0xb) - 5;
        if (g_windSpeed < 0)
            g_windSpeed = 0;
        if (g_windSpeed > 0x19)
            g_windSpeed = 0x19;
        i = RandomBelow(10);
        if (i == 6 || i == 7) {
            g_windDirection--;
            if (g_windDirection < 0)
                g_windDirection = 0xb;
        }
        if (i == 8 || i == 9) {
            g_windDirection++;
            if (g_windDirection > 0xb)
                g_windDirection = 0;
        }
        RollMutiny();
    }
    if (g_eventType > -1) {
        DrawEventMessage();
        g_eventTimerUnk--;
        if (g_eventTimerUnk < 1) {
            g_eventType = 0xff;
            g_eventLocked = 0;
        }
    }
    ShowSurface(g_drawSurface);
}
