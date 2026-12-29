/* Part p38D53 of the area game: the sea line trace (TraceSeaLine), the visible-object list of the sea view
 * (AddVisibleObject), the course wind dial (DrawCourseWindIndicator), the damage level of a value
 * (GetDamageLevel) and the player's ship status panel (DrawPlayerShipStatus). The original is the code at
 * 0x38D53 to 0x3985D.
 */
#include <math.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x00038D53 */
int TraceSeaLine(int fromMapX, int fromMapY, int toMapX, int toMapY, char mode)
{
    int dy;
    int stepX;
    int stepY;
    int dx;
    int err;
    int k;
    int viewX;
    int viewY;
    char scrollCount;

    stepY = 1;
    stepX = 1;
    scrollCount = g_scrollSpeed;
    dx = labs(toMapX - fromMapX);
    dy = labs(toMapY - fromMapY);
    if (fromMapX > toMapX)
        stepX = -1;
    if (fromMapY > toMapY)
        stepY = -1;

    if (dx > dy) {
        err = dy * 2 - dx;
        for (k = 0; k < dx + 1; k++) {
            if (mode == 1) {
                PutSprite(2, g_shipSprites, g_drawSurface, fromMapX - 4, fromMapY - 4, NULL);
                ShowSurface(g_drawSurface);
            }
            if (mode == 2) {
                viewX = fromMapX - 0x62;
                viewY = fromMapY - 0x54;
                if (fromMapX + 0x62 > 0x3e4)
                    viewX = viewX - (viewX - 0x320);
                if (viewY + 0xc7 > 0x1c2)
                    viewY = viewY - (viewY - 0xfb);
                if (viewX < 0)
                    viewX = 0;
                if (viewY < 0)
                    viewY = 0;
                g_playerX = fromMapX << 6;
                g_playerY = fromMapY << 6;
                scrollCount++;
                if (scrollCount > 10 - g_scrollSpeed) {
                    CopySurface(g_sceneImage, g_drawSurface);
                    DrawSeaMapView(viewX, viewY);
                    scrollCount = 0;
                }
            }
            if (g_stopAtPortUnk != 0 && (HW_SEA_CELL(fromMapX, fromMapY) == 0x15 ||
                    HW_SEA_CELL(fromMapX, fromMapY) == 0x16))
                return HW_SEA_CELL(fromMapX, fromMapY);
            if (HW_SEA_CELL(fromMapX, fromMapY) != 0) {
                if (HW_SEA_CELL(fromMapX, fromMapY) > 0 &&
                        HW_SEA_CELL(fromMapX, fromMapY) < 0x14)
                    return HW_SEA_CELL(fromMapX, fromMapY);
                if (HW_SEA_CELL(fromMapX, fromMapY) > 0xfa)
                    return HW_SEA_CELL(fromMapX, fromMapY);
            }
            if (err < 0) {
                err = err + dy * 2;
            } else {
                err = err + (dy - dx) * 2;
                fromMapY = fromMapY + stepY;
            }
            fromMapX = fromMapX + stepX;
        }
    } else {
        err = dx * 2 - dy;
        for (k = 0; k < dy + 1; k++) {
            if (mode == 1) {
                PutSprite(2, g_shipSprites, g_drawSurface, fromMapX - 4, fromMapY - 4, NULL);
                ShowSurface(g_drawSurface);
            }
            if (mode == 2) {
                viewX = fromMapX - 0x62;
                viewY = fromMapY - 0x54;
                if (fromMapX + 0x62 > 0x3e4)
                    viewX = viewX - (viewX - 0x320);
                if (viewY + 0xc7 > 0x1c2)
                    viewY = viewY - (viewY - 0xfb);
                if (viewX < 0)
                    viewX = 0;
                if (viewY < 0)
                    viewY = 0;
                g_playerX = fromMapX << 6;
                g_playerY = fromMapY << 6;
                scrollCount++;
                if (scrollCount > 10 - g_scrollSpeed) {
                    CopySurface(g_sceneImage, g_drawSurface);
                    DrawSeaMapView(viewX, viewY);
                    scrollCount = 0;
                }
            }
            if (g_stopAtPortUnk != 0 && (HW_SEA_CELL(fromMapX, fromMapY) == 0x15 ||
                    HW_SEA_CELL(fromMapX, fromMapY) == 0x16))
                return HW_SEA_CELL(fromMapX, fromMapY);
            if (HW_SEA_CELL(fromMapX, fromMapY) != 0) {
                if (HW_SEA_CELL(fromMapX, fromMapY) > 0 &&
                        HW_SEA_CELL(fromMapX, fromMapY) < 0x14)
                    return HW_SEA_CELL(fromMapX, fromMapY);
                if (HW_SEA_CELL(fromMapX, fromMapY) > 0xfa)
                    return HW_SEA_CELL(fromMapX, fromMapY);
            }
            if (err < 0) {
                err = err + dx * 2;
            } else {
                err = err + (dx - dy) * 2;
                fromMapX = fromMapX + stepX;
            }
            fromMapY = fromMapY + stepY;
        }
    }
    return 0;
}

/* FUNCTION: HST 0x0003909A */
void AddVisibleObject(int objectIndex, char kind)
{
    double dyD;
    double dxD;
    char slot;
    char pos;

    if (kind == 0) {
        dyD = labs(g_ships[objectIndex].worldCol - g_playerY);
        dxD = labs(g_ships[objectIndex].worldRow - g_playerX);
        dyD = dyD * dyD;
        dxD = dxD * dxD;
        dyD = dyD + dxD;
        g_ships[objectIndex].distance = sqrt(dyD);
        if (g_ships[objectIndex].distance > 0x47f)
            g_ships[objectIndex].distance = 0x47f;
        for (slot = 0; slot < 7; slot++) {
            if (g_ships[objectIndex].distance > g_visibleObjects[slot].distance)
                break;
        }
        for (pos = 7; pos > slot; pos--) {
            g_visibleObjects[pos].index = g_visibleObjects[pos - 1].index;
            g_visibleObjects[pos].kind = g_visibleObjects[pos - 1].kind;
            g_visibleObjects[pos].distance = g_visibleObjects[pos - 1].distance;
        }
        g_visibleObjects[slot].index = objectIndex;
        g_visibleObjects[slot].kind = 0;
        g_visibleObjects[slot].distance = g_ships[objectIndex].distance;
    } else if (kind == 1) {
        dyD = labs(g_shots[objectIndex].worldCol - g_playerY);
        dxD = labs(g_shots[objectIndex].worldRow - g_playerX);
        dyD = dyD * dyD;
        dxD = dxD * dxD;
        dyD = dyD + dxD;
        g_shots[objectIndex].distance = sqrt(dyD);
        if (g_shots[objectIndex].distance > 0x47f)
            g_shots[objectIndex].distance = 0x47f;
        for (slot = 0; slot < 7; slot++) {
            if (g_shots[objectIndex].distance > g_visibleObjects[slot].distance)
                break;
        }
        for (pos = 7; pos > slot; pos--) {
            g_visibleObjects[pos].index = g_visibleObjects[pos - 1].index;
            g_visibleObjects[pos].kind = g_visibleObjects[pos - 1].kind;
            g_visibleObjects[pos].distance = g_visibleObjects[pos - 1].distance;
        }
        g_visibleObjects[slot].index = objectIndex;
        g_visibleObjects[slot].kind = 1;
        g_visibleObjects[slot].distance = g_shots[objectIndex].distance;
    }
}

/* FUNCTION: HST 0x00039390 */
void DrawCourseWindIndicator(void)
{
    int heading;
    double angle;
    double yAxis;

    yAxis = g_player.routePoints[g_routeIndexUnk + 1].mapY - (g_playerY >> 6);
    angle = atan2(yAxis, g_player.routePoints[g_routeIndexUnk + 1].mapX - (g_playerX >> 6)) * 57.2884;
    if (angle < 0.0)
        angle = angle + 360.0;
    heading = g_playerHeading / 5.3333 - angle;
    if (heading < 0)
        heading = heading + 0x168;
    CopySurfaceRect(g_panelImageUnk, 0xe5, 0x56, 0x28, 8, g_drawSurface, 0, 0x7e);
    if (heading < 2 || heading > 0x165)
        CopySurfaceRectTransparent(g_panelImageUnk, 0xe5, 0x65, 9, 3, g_drawSurface, 0xe, 0x7e);
    else if (heading < 0xb4)
        CopySurfaceRectTransparent(g_panelImageUnk, 0xe5, 0x5f, 9, 5, g_drawSurface, 2, 0x7e);
    else
        CopySurfaceRectTransparent(g_panelImageUnk, 0xef, 0x5f, 9, 5, g_drawSurface, 0x1a, 0x7e);
}

/* FUNCTION: HST 0x000394DE */
int GetDamageLevel(int damage)
{
    if (damage < 0x29)
        return 0;
    if (damage < 0x47)
        return 1;
    if (damage < 100)
        return 2;
    return 3;
}

/* FUNCTION: HST 0x0003950C */
void DrawPlayerShipStatus(void)
{
    float barLen;
    int i;
    int level;
    int upperSlots[12][3] = {
        { 0, 282, 131 }, { 1, 267, 134 }, { 0, 267, 150 }, { 0, 267, 163 },
        { 0, 267, 176 }, { 1, 267, 188 }, { 2, 277, 197 }, { 2, 309, 188 },
        { 0, 317, 176 }, { 0, 317, 163 }, { 0, 317, 150 }, { 3, 300, 134 }
    };
    int lowerSlots[12][3] = {
        { 8, 290, 144 }, { 9, 285, 146 }, { 10, 285, 151 }, { 10, 285, 163 },
        { 10, 285, 175 }, { 11, 285, 187 }, { 12, 291, 194 }, { 13, 296, 187 },
        { 10, 299, 175 }, { 10, 299, 163 }, { 10, 299, 151 }, { 14, 293, 146 }
    };
    int cannonSlots[8][3] = {
        { 3, 307, 150 }, { 3, 307, 162 }, { 3, 307, 174 }, { 3, 307, 186 },
        { 4, 270, 150 }, { 4, 270, 162 }, { 4, 270, 174 }, { 4, 270, 186 }
    };
    int stormSlots[3][3] = {
        { 6, 288, 151 }, { 6, 288, 163 }, { 6, 288, 175 }
    };
    int mastSlots[3][3] = {
        { 7, 292, 158 }, { 7, 292, 170 }, { 7, 292, 182 }
    };

    for (i = 0; i < 12; i++) {
        if (g_player.upperHullDamage[i] > 0) {
            level = GetDamageLevel(g_player.upperHullDamage[i]);
            if (i == 0 || i == 1 || i == 6 || i == 11)
                PutSprite(upperSlots[i][0] + level * 4, g_damageSpritesUnk, g_drawSurface, upperSlots[i][1],
                    upperSlots[i][2], NULL);
            else
                PutSprite(upperSlots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface, upperSlots[i][1],
                    upperSlots[i][2], NULL);
        }
    }
    for (i = 0; i < 12; i++) {
        if (g_player.lowerHullDamage[i] > 0) {
            level = GetDamageLevel(g_player.lowerHullDamage[i]);
            PutSprite(lowerSlots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface, lowerSlots[i][1],
                lowerSlots[i][2], NULL);
        }
    }
    for (i = 0; i < 8; i++) {
        if (g_player.cannonOrdersUnk[i] > 0) {
            level = GetDamageLevel(g_player.cannonOrdersUnk[i]);
            PutSprite(cannonSlots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface, cannonSlots[i][1],
                cannonSlots[i][2], NULL);
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_player.stormDamage[i] > 0) {
            level = GetDamageLevel(g_player.stormDamage[i]);
            PutSprite(stormSlots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface, stormSlots[i][1],
                stormSlots[i][2], NULL);
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_player.mastDamage[i] > 0) {
            level = GetDamageLevel(g_player.mastDamage[i]);
            PutSprite(mastSlots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface, mastSlots[i][1],
                mastSlots[i][2], NULL);
        }
    }
    CopySurfaceRect(g_panelImageUnk, 0x12e, 0x36, 4, 0x48, g_drawSurface, 0x106, 0x80);
    if (g_player.holdWater > 0) {
        barLen = 70 / g_player.holdWater;
        barLen = g_player.holdWater * barLen;
        FillSurfaceRect(g_drawSurface, 0x107, (int)(198.0f - barLen), 0x108, 0xc6, 0xe1, NULL);
    }
    UpdateGoldAndCrewStatus(1);
}
