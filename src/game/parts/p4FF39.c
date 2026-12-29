/* Part p4FF39 of the area game: the sailing of a ship on the sea map (MoveShip, 0x4FF39), the ship that is
 * engaged with the player (UpdateEngagedShip, 0x504A2), the ship that passes the player (UpdatePassingShip, 0x50BC2),
 * boarding (BoardShip, 0x50F7C), the start of a combat (EnterCombatMode, 0x50FB3) and the withdrawal of a ship
 * (CheckShipWithdraws, 0x511DD). The original is the code at 0x4FF39 to 0x512A7.
 */
#include <math.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x0004FF39 */
void MoveShip(int shipIndex)
{
    int tile;
    int headingCell;
    int targetCell;
    int diff;

    g_ships[shipIndex].baseSailSpeedUnk--;
    if (g_ships[shipIndex].baseSailSpeedUnk < 1) {
        if (g_ships[shipIndex].headingFine != g_ships[shipIndex].targetHeading) {
            targetCell = g_ships[shipIndex].targetHeading / 5.3333;
            headingCell = g_ships[shipIndex].headingFine / 5.3333;
            diff = targetCell - headingCell;
            if (diff < 0)
                diff += 360;
            if (diff < 180) {
                g_ships[shipIndex].headingFine += 10;
                if (g_ships[shipIndex].headingFine > 0x77f)
                    g_ships[shipIndex].headingFine -= 0x780;
            } else {
                g_ships[shipIndex].headingFine -= 10;
                if (g_ships[shipIndex].headingFine < 0)
                    g_ships[shipIndex].headingFine += 0x780;
            }
            if (labs(g_ships[shipIndex].headingFine - g_ships[shipIndex].targetHeading) < 11)
                g_ships[shipIndex].headingFine = g_ships[shipIndex].targetHeading;
            g_ships[shipIndex].heading = (g_ships[shipIndex].headingFine + 0x50) / 0xa0 + 1;
            if (g_ships[shipIndex].heading > 12)
                g_ships[shipIndex].heading -= 12;
        }
        HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = g_ships[shipIndex].savedSeaCellUnk;
        g_ships[shipIndex].worldRowFine += g_raySteps[g_ships[shipIndex].headingFine].rowStep * 2;
        g_ships[shipIndex].worldColFine += g_raySteps[g_ships[shipIndex].headingFine].colStep * 2;
        if (HW_SEA_CELL(g_ships[shipIndex].worldRowFine >> 14, g_ships[shipIndex].worldColFine >> 14) > 99 &&
            HW_SEA_CELL(g_ships[shipIndex].worldRowFine >> 14, g_ships[shipIndex].worldColFine >> 14) < 110) {
            /* The sea cell is taken: step back, keep the cell and mark it with the ship index + 100. */
            g_ships[shipIndex].worldRowFine -= g_raySteps[g_ships[shipIndex].headingFine].rowStep * 2;
            g_ships[shipIndex].worldColFine -= g_raySteps[g_ships[shipIndex].headingFine].colStep * 2;
            g_ships[shipIndex].savedSeaCellUnk = HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6);
            HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = shipIndex + 100;
            return;
        }
        if (g_ships[shipIndex].worldRowFine >> 14 == g_playerX >> 6 &&
            g_ships[shipIndex].worldColFine >> 14 == g_playerY >> 6) {
            /* The ship reaches the player's cell: step back, keep the cell, count the contact. */
            g_ships[shipIndex].worldRowFine -= g_raySteps[g_ships[shipIndex].headingFine].rowStep * 2;
            g_ships[shipIndex].worldColFine -= g_raySteps[g_ships[shipIndex].headingFine].colStep * 2;
            g_ships[shipIndex].savedSeaCellUnk = HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6);
            HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = shipIndex + 100;
            g_ships[shipIndex].playerContactCount++;
            return;
        }
        if (g_ships[shipIndex].worldRowFine >> 14 > 0x3e3 || g_ships[shipIndex].worldRowFine >> 14 < 0 ||
            g_ships[shipIndex].worldColFine >> 14 > 0x1c1 || g_ships[shipIndex].worldColFine >> 14 < 0) {
            HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = g_ships[shipIndex].savedSeaCellUnk;
            g_ships[shipIndex].shipType = -1;
            g_ships[shipIndex].useAltSpeedUnk = 0;
            g_activeShipCount--;
            return;
        }
        g_ships[shipIndex].worldRow = g_ships[shipIndex].worldRowFine >> 8;
        g_ships[shipIndex].worldCol = g_ships[shipIndex].worldColFine >> 8;
        tile = HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6);
        if (tile > 0xc7 && tile < 0xd4)
            g_ships[shipIndex].value339Unk = CalcShipMoveDelay(g_windSpeed + 10, tile - 0xc8,
                g_ships[shipIndex].heading, shipIndex);
        else
            g_ships[shipIndex].value339Unk = CalcShipMoveDelay(g_windSpeed, g_windDirection,
                g_ships[shipIndex].heading, shipIndex);
        g_ships[shipIndex].baseSailSpeedUnk = g_ships[shipIndex].value339Unk;
        g_ships[shipIndex].savedSeaCellUnk = HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6);
        HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = shipIndex + 100;
        if ((g_ships[shipIndex].worldRow & 0x3f) != g_ships[shipIndex].mapX ||
            (g_ships[shipIndex].worldCol & 0x3f) != g_ships[shipIndex].mapY) {
            g_redrawPanelUnk = 1;
            g_ships[shipIndex].mapX = g_ships[shipIndex].worldRow >> 6;
            g_ships[shipIndex].mapY = g_ships[shipIndex].worldCol >> 6;
        }
    }
}

/* FUNCTION: HST 0x000504A2 */
void UpdateEngagedShip(int shipIndex)
{
    int colCell;
    int dist;
    int j;
    float fx;
    int bonus;
    int dy;
    HwFloat angle;
    int dx;
    int rowCell;
    int playerCol;
    int playerRow;
    float fy;

    if (g_ships[shipIndex].sailorCount + g_ships[shipIndex].soldierCount + g_ships[shipIndex].apprenticeCount < 1)
        return;
    if (g_ships[shipIndex].conditionUnk[0] + g_ships[shipIndex].conditionUnk[1] +
        g_ships[shipIndex].conditionUnk[2] > 0x128)
        return;
    rowCell = g_ships[shipIndex].worldRow >> 6;
    colCell = g_ships[shipIndex].worldCol >> 6;
    playerCol = g_playerY >> 6;
    dy = labs(colCell - playerCol);
    playerRow = g_playerX >> 6;
    dx = labs(rowCell - playerRow);
    dist = dy * dy;
    dist += dx * dx;
    dist = sqrt(dist);
    if (g_inCombat != 0) {
        if (playerRow + 12 < rowCell || colCell > playerCol + 11 ||
            playerRow - 13 > rowCell || colCell < playerCol - 12) {
            HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = g_ships[shipIndex].savedSeaCellUnk;
            g_ships[shipIndex].shipType = -1;
            g_ships[shipIndex].useAltSpeedUnk = 0;
            g_activeShipCount--;
            return;
        }
    }
    g_ships[shipIndex].nearEngagedShipUnk = 0;
    for (j = 0; j < 3; j++) {
        if (j != shipIndex && labs(g_ships[j].worldRow - g_ships[shipIndex].worldRow) < 0x80 &&
            labs(g_ships[j].worldCol - g_ships[shipIndex].worldCol) < 0x80 && g_ships[j].shipType != -1 &&
            g_ships[j].useAltSpeedUnk == 1) {
            g_ships[shipIndex].nearEngagedShipUnk = g_ships[j].useAltSpeedUnk;
            if (g_ships[j].worldRow > g_ships[shipIndex].worldRow)
                dx = g_ships[shipIndex].worldRow - 0x96;
            else
                dx = g_ships[shipIndex].worldRow + 0x96;
            if (g_ships[j].worldRow > g_ships[shipIndex].worldCol)
                dy = g_ships[shipIndex].worldCol - 0x96;
            else
                dy = g_ships[shipIndex].worldCol + 0x96;
            fx = dy - g_ships[shipIndex].worldCol;
            fy = dx - g_ships[shipIndex].worldRow;
            angle = atan2(fx, fy) * 57.2884;
            HW_STORED(angle);
            if (angle < 0)
                angle += 360.0f;
            HW_STORED(angle);
            angle *= 5.3333;
            g_ships[shipIndex].targetHeading = angle;
        }
    }
    if (dist < 3 && g_ships[shipIndex].isStationaryUnk != 2) {
        if (g_playerX > g_ships[shipIndex].worldRow)
            dx = g_ships[shipIndex].worldRow - 0x96;
        else
            dx = g_ships[shipIndex].worldRow + 0x96;
        if (g_playerY > g_ships[shipIndex].worldCol)
            dy = g_ships[shipIndex].worldCol - 0x96;
        else
            dy = g_ships[shipIndex].worldCol + 0x96;
        fx = dy - g_ships[shipIndex].worldCol;
        fy = dx - g_ships[shipIndex].worldRow;
        angle = atan2(fx, fy) * 57.2884;
        HW_STORED(angle);
        if (angle < 0)
            angle += 360.0f;
        HW_STORED(angle);
        angle *= 5.3333;
        g_ships[shipIndex].targetHeading = angle;
    }
    if (g_ships[shipIndex].isStationaryUnk == 2 || g_ships[shipIndex].playerContactCount > 9) {
        if (dist < 3) {
            BoardShip(shipIndex);
            g_ships[shipIndex].playerContactCount = 0;
            if (g_ships[shipIndex].shipType == -1)
                return;
        }
    }
    switch (g_ships[shipIndex].isStationaryUnk) {
    case 1:
        bonus = GetShipRatingBonusUnk(shipIndex);
        if (bonus < 3)
            bonus = 3;
        if (g_ships[shipIndex].nearEngagedShipUnk == 0) {
            if (bonus < dist) {
                fx = g_playerY - g_ships[shipIndex].worldCol;
                fy = g_playerX - g_ships[shipIndex].worldRow;
                angle = atan2(fx, fy) * 57.2884;
                HW_STORED(angle);
                if (angle < 0)
                    angle += 360.0f;
                HW_STORED(angle);
                angle *= 5.3333;
                g_ships[shipIndex].targetHeading = angle;
            } else if (dist > 2) {
                if (g_ships[shipIndex].broadsideBUnk > g_ships[shipIndex].broadsideAUnk) {
                    g_ships[shipIndex].targetHeading -= 0x1e0;
                    if (g_ships[shipIndex].targetHeading < 0)
                        g_ships[shipIndex].targetHeading += 0x780;
                } else if (g_ships[shipIndex].broadsideBUnk < g_ships[shipIndex].broadsideAUnk) {
                    g_ships[shipIndex].targetHeading += 0x1e0;
                    if (g_ships[shipIndex].targetHeading > 0x77f)
                        g_ships[shipIndex].targetHeading -= 0x780;
                } else {
                    switch (RandomBelow(2)) {
                    case 0:
                        g_ships[shipIndex].targetHeading -= 0x1e0;
                        if (g_ships[shipIndex].targetHeading < 0)
                            g_ships[shipIndex].targetHeading += 0x780;
                        break;
                    case 1:
                        g_ships[shipIndex].targetHeading += 0x1e0;
                        if (g_ships[shipIndex].targetHeading > 0x77f)
                            g_ships[shipIndex].targetHeading -= 0x780;
                        break;
                    }
                }
            }
        }
        break;
    case 2:
        fx = g_playerY - g_ships[shipIndex].worldCol;
        fy = g_playerX - g_ships[shipIndex].worldRow;
        angle = atan2(fx, fy) * 57.2884;
        HW_STORED(angle);
        if (angle < 0)
            angle += 360.0f;
        HW_STORED(angle);
        angle *= 5.3333;
        g_ships[shipIndex].targetHeading = angle;
        break;
    case 3:
        fx = g_ships[shipIndex].worldCol - g_playerY;
        fy = g_ships[shipIndex].worldRow - g_playerX;
        angle = atan2(fx, fy) * 57.2884;
        HW_STORED(angle);
        if (angle < 0)
            angle += 360.0f;
        HW_STORED(angle);
        angle *= 5.3333;
        g_ships[shipIndex].targetHeading = angle;
        break;
    }
    MoveShip(shipIndex);
}

/* FUNCTION: HST 0x00050BC2 */
void UpdatePassingShip(int shipIndex)
{
    int dist;
    int colCell;
    int rowCell;
    int dx;
    int dy;
    int i;
    int colCand;
    int rowCand;

    rowCell = g_ships[shipIndex].worldRow >> 6;
    colCell = g_ships[shipIndex].worldCol >> 6;
    dy = labs(colCell - (g_playerY >> 6));
    dx = labs(rowCell - (g_playerX >> 6));
    dist = dy * dy;
    dist += dx * dx;
    dist = sqrt(dist);
    if (dist > 25) {
        HW_SEA_CELL(rowCell, colCell) = g_ships[shipIndex].savedSeaCellUnk;
        g_ships[shipIndex].shipType = -1;
        g_ships[shipIndex].useAltSpeedUnk = 0;
        g_activeShipCount--;
        return;
    }
    if (dist < 3 && g_ships[shipIndex].combatSlotUnk == -1 ||
        dist < 3 && g_ships[shipIndex].combatSlotUnk > -1 && g_inCombat != 0) {
        dx = g_playerX >> 6;
        dy = g_playerY >> 6;
        if (dx > rowCell)
            dx = rowCell - 3;
        else
            dx = rowCell + 3;
        if (dy > colCell)
            dy = colCell - 3;
        else
            dy = colCell + 3;
        if (TraceSeaLine(rowCell, colCell, dx, dy, 0) == 0) {
            g_ships[shipIndex].targetMapX = dx;
            g_ships[shipIndex].targetMapY = dy;
            CalcShipTargetHeading(shipIndex);
        } else {
            g_ships[shipIndex].targetMapX = -1;
            g_ships[shipIndex].targetMapY = -1;
        }
    }
    if (g_inVoyageLeg == 1 && dist < 12 && g_ships[shipIndex].sightingPendingUnk == 1 &&
        g_ships[shipIndex].useAltSpeedUnk == 0) {
        g_ships[shipIndex].sightingPendingUnk = 0;
        if (AskInvestigateShip()) {
            g_voyageStop = 1;
            return;
        }
        CopySurface(g_sceneImage, g_drawSurface);
    } else if (g_inVoyageLeg != 0 && dist < 12 && g_ships[shipIndex].useAltSpeedUnk != 0) {
        g_voyageStop = 1;
        return;
    }
    if (g_ships[shipIndex].combatSlotUnk > -1 && g_inCombat == 0) {
        if (dist < 4) {
            if (g_inVoyageLeg == 0)
                RunShipHail(shipIndex);
            else
                g_voyageStop = 1;
        } else {
            g_ships[shipIndex].targetMapX = g_playerX >> 6;
            g_ships[shipIndex].targetMapY = g_playerY >> 6;
            CalcShipTargetHeading(shipIndex);
        }
    }
    if (g_ships[shipIndex].targetMapX == -1 && g_ships[shipIndex].targetMapY == -1) {
        dx = g_ships[shipIndex].worldRow >> 6;
        dy = g_ships[shipIndex].worldCol >> 6;
        i = 0;
        for (;;) {
            rowCand = RandomBelow(40) + dx - 20;
            colCand = RandomBelow(40) + dy - 20;
            if (TraceSeaLine(dx, dy, rowCand, colCand, 0) == 0)
                break;
            i++;
            if (i <= 50)
                continue;
            return;
        }
        g_ships[shipIndex].targetMapX = rowCand;
        g_ships[shipIndex].targetMapY = colCand;
        CalcShipTargetHeading(shipIndex);
    } else {
        MoveShip(shipIndex);
        if (g_ships[shipIndex].worldRow >> 6 == g_ships[shipIndex].targetMapX &&
            g_ships[shipIndex].worldCol >> 6 == g_ships[shipIndex].targetMapY) {
            g_ships[shipIndex].targetMapX = -1;
            g_ships[shipIndex].targetMapY = -1;
        }
    }
}

/* FUNCTION: HST 0x00050F7C */
void BoardShip(int shipIndex)
{
    RunBoarding(shipIndex, 1);
    g_ships[shipIndex].isStationaryUnk = 3;
}

/* FUNCTION: HST 0x00050FB3 */
void EnterCombatMode(void)
{
    int row;
    int col;

    if (g_inCombat != 0)
        return;
    if (g_inVoyageLeg != 0) {
        if (HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) > 0xfe) {
            while (HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) > 0xfe) {
                g_playerFineX -= g_raySteps[g_playerHeading].rowStep * 2;
                g_playerFineY -= g_raySteps[g_playerHeading].colStep * 2;
                g_playerX = g_playerFineX >> 8;
                g_playerY = g_playerFineY >> 8;
            }
        }
    }
    g_inCombat = 1;
    for (row = 0; row < 7; row++) {
        g_combatXUnk[row] = -1;
        g_combatYUnk[row] = -1;
    }
    for (row = 0; row < 3; row++) {
        if (g_ships[row].shipType > -1) {
            g_combatXUnk[row] = g_ships[row].worldRow;
            g_combatYUnk[row] = g_ships[row].worldCol;
            g_ships[row].savedSeaCellUnk = g_windDirection + 200;
        }
    }
    g_combatXUnk[6] = g_playerX;
    g_combatYUnk[6] = g_playerY;
    if (HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) > 0xc7 &&
        HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) < 0xd4)
        g_seaFillCellUnk = g_windDirection + 200;
    else
        g_seaFillCellUnk = 0;
    for (col = 0; col < 450; col++) {
        for (row = 0; row < 996; row++) {
            if (HW_SEA_CELL(row, col) <= 99 || HW_SEA_CELL(row, col) >= 110)
                HW_SEA_CELL(row, col) = g_windDirection + 200;
        }
    }
    DrawShipPanel();
    CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
    DrawHeadingIndicatorUnk(2);
    StepViewSprite(2);
    DrawWindLevelSprite();
    AssignPlayerCrew();
    UpdateGoldAndCrewStatus(0);
    DrawCannonStatus();
    ShowSurface(g_drawSurface);
    g_enemyGunportsOpened = (g_seaScreenDirty = 1);
}

/* FUNCTION: HST 0x000511DD */
void CheckShipWithdraws(int shipIndex)
{
    if (g_ships[shipIndex].shipType == -1)
        return;
    if ((g_ships[shipIndex].conditionUnk[0] + g_ships[shipIndex].conditionUnk[1] +
        g_ships[shipIndex].conditionUnk[2]) / 3 > 0x32)
        g_ships[shipIndex].isStationaryUnk = 3;
    if (g_ships[shipIndex].roundAmmo < 1 && g_ships[shipIndex].chainAmmo < 1 && g_ships[shipIndex].grapeAmmo < 1)
        g_ships[shipIndex].isStationaryUnk = 3;
    if (g_shipOffers[shipIndex].ratingUnk > 0x32)
        g_ships[shipIndex].isStationaryUnk = 3;
}
