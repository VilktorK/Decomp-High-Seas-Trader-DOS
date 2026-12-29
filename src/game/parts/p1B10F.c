/* Part p1B10F of the area game: the forward view of the sea screen (DrawForwardView, 0x1B10F), one tick of
 * the voyage (AdvanceVoyageTick, 0x1B38F) and the sailing of a route (SailRoute, 0x1B58B). The original is
 * the code at 0x1B10F to 0x1BC85.
 */
#include <dos.h>
#include <math.h>

#include "hst.h"

/* FUNCTION: HST 0x0001B10F */
void DrawForwardView(void)
{
    int heading;
    int horizDist;
    int vertDist;
    int column;

    heading = g_viewHeading;
    g_viewRightColumns = 320 - g_seaScrollUnk;
    CopySurfaceRect(g_seaViewImage, g_seaScrollUnk, g_seaBandRowUnk, g_viewRightColumns, 75, g_drawSurface, 0, 0);
    if (g_viewRightColumns > 0) {
        CopySurfaceRect(g_seaViewImage, 0, g_seaBandRow2Unk, 320 - g_viewRightColumns, 75, g_drawSurface,
                        g_viewRightColumns, 0);
    }
    if (g_waveVariantTimerUnk < 22) {
        CopySurfaceRect(g_seaViewImage, 0, 150, 320, 50, g_drawSurface, 0, 75);
    } else if (g_waveVariantTimerUnk < 44) {
        if (g_stormActive != 0)
            CopySurfaceRect(g_sceneImage, 0, 50, 320, 50, g_drawSurface, 0, 75);
        else
            CopySurfaceRect(g_sceneImage, 0, 0, 320, 50, g_drawSurface, 0, 75);
    } else {
        g_waveVariantTimerUnk = 0;
    }
    for (column = 0; column < 320; column++) {
        g_seaColumnIndexUnk = column;
        g_vertWallCell = 0;
        g_horizWallCell = 0;
        horizDist = CastHorizontalWallRay(heading);
        vertDist = CastVerticalWallRay(heading);
        if (horizDist > 0 && vertDist == -1) {
            g_viewColumns[column].textureKind = g_horizWallCell;
            g_viewColumns[column].textureColumn = g_horizWallOffset;
            g_viewColumns[column].screenTop = g_distanceSteps[horizDist].screenTop;
            g_viewColumns[column].textureStep = g_distanceSteps[horizDist].textureStep;
        } else if (vertDist > 0 && horizDist == -1) {
            g_viewColumns[column].textureKind = g_vertWallCell + 1;
            g_viewColumns[column].textureColumn = g_vertWallOffset;
            g_viewColumns[column].screenTop = g_distanceSteps[vertDist].screenTop;
            g_viewColumns[column].textureStep = g_distanceSteps[vertDist].textureStep;
        } else if (horizDist > 0 && vertDist > 0) {
            if (horizDist < vertDist) {
                g_viewColumns[column].textureKind = g_horizWallCell;
                g_viewColumns[column].textureColumn = g_horizWallOffset;
                g_viewColumns[column].screenTop = g_distanceSteps[horizDist].screenTop;
                g_viewColumns[column].textureStep = g_distanceSteps[horizDist].textureStep;
            } else {
                g_viewColumns[column].textureKind = g_vertWallCell + 1;
                g_viewColumns[column].textureColumn = g_vertWallOffset;
                g_viewColumns[column].screenTop = g_distanceSteps[vertDist].screenTop;
                g_viewColumns[column].textureStep = g_distanceSteps[vertDist].textureStep;
            }
        } else {
            g_viewColumns[column].textureKind = 0;
        }
        heading++;
        if (heading > 1919)
            heading = 0;
    }
    DrawTerrainColumns(g_viewColumns, g_terrainImage, g_drawSurface);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0001B38F */
char AdvanceVoyageTick(int playerHeadingUnk)
{
    int roll;
    int cell;
    char moved;
    int sector;

    moved = 0;
    g_player.moveCountdown--;
    if (g_player.moveCountdown < 1) {
        g_moveDue = 1;
        if (g_windOptionUnk != 0)
            g_player.moveCountdown = g_player.moveDelay;
        else
            g_player.moveCountdown = 0;
    }
    sector = g_playerHeading / 160;
    if (g_moveDue != 0) {
        g_moveDue = 0;
        cell = HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6);
        if (cell > 199 && cell < 212)
            g_player.moveDelay = CalcPlayerMoveDelay(g_windSpeed + 10, cell - 200, sector);
        else
            g_player.moveDelay = CalcPlayerMoveDelay(g_windSpeed, g_windDirection, sector);
        if (g_crewShortUnk != 0)
            g_player.moveDelay = 8;
        g_playerFineX = g_playerFineX + g_raySteps[g_playerHeading].rowStep * 2;
        g_playerFineY = g_playerFineY + g_raySteps[g_playerHeading].colStep * 2;
        g_playerX = g_playerFineX >> 8;
        g_playerY = g_playerFineY >> 8;
        moved = 1;
    }
    UpdateHostileShips();
    if (++g_turnTicks == 0x9c4)
        RollMutiny();
    if (g_turnTicks == 5000) {
        UpdateTurn();
        g_turnTicks = 0;
        roll = RandomBelow(11) - 5;
        g_windSpeed = g_windSpeed + roll;
        if (g_windSpeed < 5)
            g_windSpeed = 5;
        if (g_windSpeed > 25)
            g_windSpeed = 25;
        roll = RandomBelow(10);
        if (roll == 6 || roll == 7) {
            g_windDirection = g_windDirection - 1;
            if (g_windDirection < 0)
                g_windDirection = 11;
        }
        if (roll == 8 || roll == 9) {
            g_windDirection = g_windDirection + 1;
            if (g_windDirection > 11)
                g_windDirection = 0;
        }
        RollMutiny();
    }
    return moved;
}

/* FUNCTION: HST 0x0001B58B */
void SailRoute(int unusedUnk)
{
    HwFloat angle;
    float dx;
    char routeResetUnk;
    char eventHit;
    int ticks;
    int i;
    int viewX;
    int viewY;
    int crew;
    int cellUnk;
    int encX;
    int encY;

    /* The original never sets ticks (ESI): it starts with the mouse column that RunVoyage left there. */
    HW_LEFT(ticks, g_leftSailTicks);
    routeResetUnk = 0;
    g_isSailingUnk = 1;
    AssignPlayerCrew();
    if (g_isSailingUnk != 0) {
        if (g_hasRoute == 0) {
            g_voyageEvent = 6;
        } else {
            g_eventType = 0xff;
            g_eventLocked = 0;
            if (g_skipPaletteUnk == 0)
                FadeOutPalette(0);
            g_voyageViewIndex = 0;
            g_player.routePoints[g_routeIndexUnk].mapX = g_playerX >> 6;
            g_player.routePoints[g_routeIndexUnk].mapY = g_playerY >> 6;
            if (TraceSeaLine(g_player.routePoints[g_routeIndexUnk].mapX, g_player.routePoints[g_routeIndexUnk].mapY,
                             g_player.routePoints[g_routeIndexUnk + 1].mapX,
                             g_player.routePoints[g_routeIndexUnk + 1].mapY, 0) != 0) {
                FadeInPalette(g_palette, 0);
                g_voyageEvent = 7;
            } else {
                g_inVoyageLeg = 1;
                LoadLbm("chart2.lbm", g_sceneImage, 0);
                LoadLbm("chart3.lbm", g_seaViewImage, 0);
                CopySurface(g_sceneImage, g_drawSurface);
                viewX = (g_playerX >> 6) - 98;
                viewY = (g_playerY >> 6) - 83;
                if (viewX < 0)
                    viewX = 0;
                if (viewY < 0)
                    viewY = 0;
                if (viewX + 196 > 996)
                    viewX -= viewX + 196 - 996;
                if (viewY + 200 > 450)
                    viewY -= viewY + 200 - 450;
                HW_LEAVE(g_leftChartText, 0);
                DrawSeaMapView(viewX, viewY);
                if (g_skipPaletteUnk == 0)
                    FadeInPalette(g_palette, 0);
                for (i = g_routeIndexUnk; i < 11; i++) {
                    if (g_player.routePoints[i + 1].mapX == -1 || i == 11) {
                        ResetRoute();
                        routeResetUnk = 1;
                        break;
                    }
                    g_routeIndexUnk = i;
                    do {
                        int playerCellX;
                        int playerCellY;

                        playerCellX = g_playerX >> 6;
                        playerCellY = g_playerY >> 6;
                        angle = (float)(g_player.routePoints[i + 1].mapY - playerCellY);
                        dx = (float)(g_player.routePoints[i + 1].mapX - playerCellX);
                        if (angle != 0.0 || dx != 0.0) {
                            angle = atan2(angle, dx) * 57.2884;
                            HW_STORED(angle);
                            if (angle < 0.0)
                                angle = angle + 360.0f;
                            HW_STORED(angle);
                            angle = angle * 5.333333;
                            g_playerHeading = angle;
                        }
                        g_viewHeading = g_playerHeading - 160;
                        if (g_viewHeading < 0)
                            g_viewHeading = g_viewHeading + 1920;
                        if (g_playerX >> 6 == g_player.routePoints[i + 1].mapX && g_playerY >> 6 == g_player.routePoints[i + 1].mapY)
                            break;
                        if (g_encounter.active != 0) {
                            if (RandomBelow(3000) == 1) {
                                g_encounter.active = 0;
                                g_stormActive = 0;
                            } else if (RandomBelow(750) == 1) {
                                encX = RandomBelow(3) + g_encounter.x - 1;
                                encY = RandomBelow(3) + g_encounter.y - 1;
                                g_encounter.x = encX;
                                g_encounter.y = encY;
                            }
                        } else if (RandomBelow(8000) == 1) {
                            g_closeEncounterUnk = 1;
                            g_voyageStop = 1;
                        }
                        if (g_encounter.active != 0)
                            g_lostControlFlagUnk = RollStormAttack();
                        if (g_lostControlFlagUnk == 1) {
                            g_voyageEvent = 5;
                            g_voyageStop = 1;
                        }
                        ticks += AdvanceVoyageTick(g_playerHeading);
                        cellUnk = HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6);
                        if (cellUnk > 20 && cellUnk < 31) {
                            eventHit = HandleSeaCellEventUnk(cellUnk);
                            if (eventHit) {
                                if (cellUnk == 21)
                                    g_voyageEvent = 2;
                                if (cellUnk == 22)
                                    g_voyageEvent = 3;
                                g_voyageStop = 1;
                            }
                        }
                        if (ticks > (g_scrollSpeed + 2) << 6) {
                            ticks = 0;
                            viewX = (g_playerX >> 6) - 98;
                            viewY = (g_playerY >> 6) - 83;
                            if (viewX < 0)
                                viewX = 0;
                            if (viewY < 0)
                                viewY = 0;
                            if (viewX + 196 > 996)
                                viewX -= viewX + 196 - 996;
                            if (viewY + 200 > 450)
                                viewY -= viewY + 200 - 450;
                            DrawSeaMapView(viewX, viewY);
                        }
                        g_stepsSinceEventUnk++;
                        if (g_stepsSinceEventUnk == g_chartCheckInterval) {
                            g_stepsSinceEventUnk = 0;
                            g_chartCheckInterval = RandomBelow(50) + 25;
                            CheckUnchartedEventUnk();
                        }
                        crew = g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount) * 2;
                        if (crew < g_shipClasses[g_player.shipType].crewRequiredUnk) {
                            if (g_crewShortUnk == 0) {
                                g_voyageEvent = 0x6b;
                                g_voyageStop = 1;
                            }
                            g_crewShortUnk = 1;
                        } else {
                            g_crewShortUnk = 0;
                        }
                        if (crew < 1)
                            g_voyageStop = 1;
                        if (g_player.stormDamage[0] + g_player.stormDamage[1] + g_player.stormDamage[2] > 0x128 &&
                            (g_player.sailcloth < 1 || g_player.mastDamage[0] + g_player.mastDamage[1] + g_player.mastDamage[2] > 0x62))
                            g_voyageStop = 1;
                    } while (g_voyageStop != 1);
                    delay(g_delayTable[DELAY_VOYAGE_STEP]);
                    if (g_voyageStop != 0)
                        break;
                }
                if (HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) == 254) {
                    while (HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) == 254) {
                        g_playerFineX -= g_raySteps[g_playerHeading].rowStep * 2;
                        g_playerFineY -= g_raySteps[g_playerHeading].colStep * 2;
                        g_playerX = g_playerFineX >> 8;
                        g_playerY = g_playerFineY >> 8;
                    }
                }
                if (!routeResetUnk) {
                    for (i = 0; i < g_routeIndexUnk - 1; i++) {
                        g_player.routePoints[i + 1].mapX = g_player.routePoints[g_routeIndexUnk].mapX;
                        g_player.routePoints[i + 1].mapY = g_player.routePoints[g_routeIndexUnk].mapY;
                    }
                }
                g_playerFineX = g_playerX << 8;
                g_playerFineY = g_playerY << 8;
                LoadLbm("buf4.lbm", g_sceneImage, 0);
                if (g_stormActive != 0) {
                    LoadLbm("storm.lbm", g_seaViewImage, 0);
                    LoadPaletteFile(g_palette, "storm.pal");
                } else {
                    LoadLbm("calm.lbm", g_seaViewImage, 0);
                    LoadPaletteFile(g_palette, "calm.pal");
                }
                SetVgaPalette(g_palette);
                CopySurfaceRect(g_panelImageUnk, 0, 125, 320, 75, g_drawSurface, 0, 125);
                ShowSurface(g_drawSurface);
                FadeOutPalette(0);
                if (g_inCombat == 0)
                    UpdateSeaFrame();
                else
                    UpdateSeaScreen();
                DrawHeadingIndicatorUnk(2);
                StepViewSprite(2);
                DrawWindLevelSprite();
                ShowSurface(g_drawSurface);
                FadeInPalette(g_palette, 0);
                if (g_seaEventIndexUnk > -1) {
                    PlayMusic("navigate.xmi");
                    RunShipHail(g_seaEventIndexUnk);
                    g_seaEventIndexUnk = -1;
                }
                g_voyageStop = 0;
                g_inVoyageLeg = 0;
            }
        }
    }
}
