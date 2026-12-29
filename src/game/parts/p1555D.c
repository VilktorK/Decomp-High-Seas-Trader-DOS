/* Part p1555D of the area game: the forward sea view. It draws the visible ships and shots (DrawVisibleObjects),
 * and casts the view rays over the sea map: one ray over the sea (CastSeaRay) and the vertical and horizontal
 * wall rays (CastVerticalWallRay, CastHorizontalWallRay), with the wall factor of the hull quality (GetLevelFactorUnk).
 * The original is the code at 0x1555D to 0x1633A.
 */
#include <stdlib.h>
#include <math.h>

/* CastSeaRay returns nothing: the original never sets EAX, and its callers (p2559B, p2E212) read g_target.code
 * (build/evidence/p2559B/code.asm 0x255CE, p2E212 0x2E22B). The header declares it void. */
#include "hst.h"

/* FUNCTION: HST 0x0001555D */
void DrawVisibleObjects(void)
{
    char i;
    HwFloat angle;
    int col;
    float dx;
    char sector;
    char relHeading;
    int offset;
    int height;
    int destY;
    char *picture;

    for (i = 0; i < 7; i++) {
        if (g_visibleObjects[i].index == -1)
            continue;
        if (g_visibleObjects[i].kind == 0) {
            angle = (float)(g_ships[g_visibleObjects[i].index].worldCol - g_playerY);
            dx = (float)(g_ships[g_visibleObjects[i].index].worldRow - g_playerX);
            angle = atan2(angle, dx) * 57.2884;
            HW_STORED(angle);
            if (angle < 0.0)
                angle = angle + 360.0f;
            HW_STORED(angle);
            angle = angle * 5.3333;
            col = ceil(angle);
            col = col - g_viewHeading;
            if (col < 0)
                col = col + 0x780;
            col = col - g_distanceScales[g_ships[g_visibleObjects[i].index].distance].spriteScaleUnk;
            g_ships[g_visibleObjects[i].index].listedUnk = 0;
            sector = (g_viewHeading + 0x50) / 0xa0 + 1;
            if (sector > 12)
                sector = sector - 12;
            relHeading = g_ships[g_visibleObjects[i].index].heading;
            relHeading = relHeading + (10 - sector);
            if (relHeading > 12)
                relHeading = relHeading - 12;
            if (relHeading < 1)
                relHeading = relHeading + 12;
            if (relHeading < 1 || relHeading > 12)
                QuitToDos();
            /* Only ship records 0 to 2 set the picture. Record 3 keeps the picture of the earlier object (ESI is not
               set in the original), and the first object of the loop keeps the caller's ESI. The bytes read the
               unset value on purpose: `picture` is not initialised. */
            switch (g_visibleObjects[i].index) {
            case 0:
                picture = g_shipPicture0;
                break;
            case 1:
                picture = g_shipPicture1;
                break;
            case 2:
                picture = g_shipPicture2;
                break;
            }
            if (g_ships[g_visibleObjects[i].index].progressUnk == -1)
                offset = 0;
            else
                offset = g_ships[g_visibleObjects[i].index].progressUnk;
            destY = offset + 0x40;
            height = 0x40 - offset;
            if (relHeading == 1)
                CopySurfaceRect(picture, 0, 0, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 2)
                CopySurfaceRect(picture, 0x40, 0, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 3)
                CopySurfaceRect(picture, 0x80, 0, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 4)
                CopySurfaceRect(picture, 0xc0, 0, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 5)
                CopyMirroredRect(picture, 0x80, 0, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 6)
                CopyMirroredRect(picture, 0x40, 0, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 7)
                CopyMirroredRect(picture, 0, 0, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 8)
                CopySurfaceRect(picture, 0x100, 0, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 9)
                CopySurfaceRect(picture, 0, 0x40, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 10)
                CopySurfaceRect(picture, 0x40, 0x40, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 11)
                CopyMirroredRect(picture, 0, 0x40, 0x40, height, picture, 0x80, destY);
            else if (relHeading == 12)
                CopyMirroredRect(picture, 0x100, 0, 0x40, height, picture, 0x80, destY);
            if (g_ships[g_visibleObjects[i].index].stateUnk == 2 &&
                g_ships[g_visibleObjects[i].index].stateDelayUnk == 0) {
                if (g_ships[g_visibleObjects[i].index].altSpriteUnk == 0)
                    PutSprite(g_ships[g_visibleObjects[i].index].stateTimer, g_state2SpritesUnk, picture, 0x8c,
                        0x60, NULL);
                else
                    PutSprite(g_ships[g_visibleObjects[i].index].stateTimer, g_state2SpritesUnk, picture, 0x8e,
                        0x4b, NULL);
            }
            if (g_ships[g_visibleObjects[i].index].stateUnk == 1 &&
                g_ships[g_visibleObjects[i].index].stateDelayUnk == 0) {
                if (g_ships[g_visibleObjects[i].index].altSpriteUnk == 0)
                    PutSprite(g_ships[g_visibleObjects[i].index].stateTimer, g_state1SpritesUnk, picture, 0x99,
                        0x68, NULL);
                else
                    PutSprite(g_ships[g_visibleObjects[i].index].stateTimer, g_state1SpritesUnk, picture, 0x99,
                        0x57, NULL);
            }
            if (g_ships[g_visibleObjects[i].index].stateUnk == 3 && g_viewFrameCount != 0)
                CopySurfaceRectTransparent(g_sceneImage, 0x101, 0x75, 0xa, 0xb, picture, RandomBelow(0x14) + 0x8d,
                    0x68);
            if (offset != 0) {
                g_blinkPhase = 1 - g_blinkPhase;
                if (g_blinkPhase != 0)
                    CopySurfaceRectTransparent(g_sceneImage, 0xa1, 0x66, 0x40, 6, picture, 0x80, 0x7c);
                else
                    CopySurfaceRectTransparent(g_sceneImage, 0xa1, 0x6c, 0x40, 6, picture, 0x80, 0x7c);
            }
            if ((g_ships[g_visibleObjects[i].index].distance += 0x14) > 0x47e)
                g_ships[g_visibleObjects[i].index].distance = 0x47e;
            DrawShipSprite(picture, 8, 0, g_drawSurface, col,
                g_distanceScales[g_ships[g_visibleObjects[i].index].distance].spriteY,
                    g_distanceSteps[g_ships[g_visibleObjects[i].index].distance].textureStep);
            g_visibleObjects[i].index = -1;
            g_visibleObjects[i].kind = -1;
            g_visibleObjects[i].distance = -1;
        } else {
            /* The original compares the dword at the delay: the two bytes and the next record's first two bytes
               (cmp dword ptr [eax + 0xb06a7], 1 at 0x15B44). The header keeps the delay as two bytes. */
            if (g_shots[g_visibleObjects[i].index].delayUnk >= 1)
                continue;
            angle = (float)(g_shots[g_visibleObjects[i].index].worldCol - g_playerY);
            dx = (float)(g_shots[g_visibleObjects[i].index].worldRow - g_playerX);
            angle = atan2(angle, dx) * 57.2884;
            HW_STORED(angle);
            if (angle < 0.0)
                angle = angle + 360.0f;
            HW_STORED(angle);
            angle = angle * 5.3333;
            col = ceil(angle);
            col = col - g_viewHeading;
            if (col < 0)
                col = col + 0x780;
            col = col - g_shotDistanceScales[g_shots[g_visibleObjects[i].index].distance].spriteScaleUnk;
            g_shots[g_visibleObjects[i].index].listedUnk = 0;
            DrawShotSpriteUnk(g_shotSprites, g_shots[g_visibleObjects[i].index].spriteIndex, 0, g_drawSurface, col,
                g_shotDistanceScales[g_shots[g_visibleObjects[i].index].distance].spriteY,
                    g_distanceSteps[g_shots[g_visibleObjects[i].index].distance].textureStep);
            g_visibleObjects[i].index = -1;
            g_visibleObjects[i].kind = -1;
            g_visibleObjects[i].distance = -1;
        }
    }
}

/* FUNCTION: HST 0x00015C9B */
void CastSeaRay(int angle, int maxSteps)
{
    int step;
    unsigned int row;
    unsigned int col;
    int cell;

    row = g_playerX << 8;
    col = g_playerY << 8;
    for (step = 0; step < maxSteps; step++) {
        row = row + g_raySteps[angle].rowStep;
        col = col + g_raySteps[angle].colStep;
        cell = HW_SEA_CELL(row >> 14, col >> 14);
        if (cell > 20 && cell < 25)
            continue;
        if (!((cell > 0 && cell < 200) || cell == 255))
            continue;
        if (cell > 20 && cell < 25)
            return;
        g_target.distance = step;
        g_target.code = cell;
        g_target.row = row >> 14;
        g_target.col = col >> 14;
        return;
    }
    g_target.code = -1;
}

/* FUNCTION: HST 0x00015D4F */
int CastVerticalWallRay(int angle)
{
    char dir;
    int step;
    int dist;
    char shipIndex;

    dir = 0x40;
    step = 0;
    if (angle > 0x3bf && angle < 0x780)
        dir = -0x40;
    g_rayCol = g_playerY >> 6 << 6;
    if (dir == 0x40)
        g_rayCol = g_rayCol + 0x40;
    else
        g_rayCol = g_rayCol - 1;
    while (step < 13) {
        g_rayRow = (g_rayCol - g_playerY << 10) / g_raySteps[angle].colPerRow + g_playerX;
        if ((unsigned int)g_rayRow > 0xf900 || g_rayRow < 0)
            return -1;
        if ((unsigned int)g_rayCol > 0x7080 || g_rayCol < 0)
            return -1;
        g_vertWallCell = HW_SEA_CELL(g_rayRow >> 6, g_rayCol >> 6);
        if (g_vertWallCell > 0x63 && g_vertWallCell < 0x6e && step < 8 && g_ships[g_vertWallCell - 0x64].listedUnk == 0) {
            shipIndex = g_vertWallCell - 0x64;
            g_ships[shipIndex].listedUnk = 1;
            AddVisibleObject(shipIndex, 0);
        }
        if (g_vertWallCell > 0x95 && g_vertWallCell < 0x9a && step < 8 && g_shots[g_vertWallCell -
            0x96].listedUnk == 0) {
            shipIndex = g_vertWallCell - 0x96;
            g_shots[shipIndex].listedUnk = 1;
            AddVisibleObject(shipIndex, 1);
        }
        if (g_vertWallCell > 0 && g_vertWallCell < 200 && g_vertWallCell != 20 && g_vertWallCell != 21
            && g_vertWallCell != 22 && !(g_vertWallCell > 0x95 && g_vertWallCell < 0x9a))
            break;
        g_rayCol = g_rayCol + dir;
        step++;
    }
    if (g_vertWallCell != 0) {
        if (angle > 0xf0 && angle < 0x2d0 || angle > 0x4b0 && angle < 0x690)
            dist = (g_rayCol - g_playerY << 8) / g_raySteps[angle].colStep;
        else
            dist = (g_rayRow - g_playerX << 8) / g_raySteps[angle].rowStep;
        if ((unsigned int)dist <= 0x340) {
            if (dir == -0x40)
                g_vertWallOffset = g_rayRow & 0x3f;
            else
                g_vertWallOffset = 0x40 - (g_rayRow & 0x3f);
            return dist;
        }
    }
    return -1;
}

/* FUNCTION: HST 0x00015FEC */
int CastHorizontalWallRay(int angle)
{
    char dir;
    int step;
    int dist;
    char shipIndex;

    dir = 0x40;
    step = 0;
    if (angle > 0x1da && angle < 0x59f)
        dir = -0x40;
    g_rayRow = (g_playerX >> 6) << 6;
    if (dir == 0x40)
        g_rayRow = g_rayRow + 0x40;
    else
        g_rayRow = g_rayRow - 1;
    while (step < 13) {
        g_rayCol = (g_rayRow - g_playerX) * g_raySteps[angle].colPerRow;
        g_rayCol = g_rayCol >> 10;
        g_rayCol = g_playerY + g_rayCol;
        if ((unsigned int)g_rayRow > 0xf900 || g_rayRow < 0 || (unsigned int)g_rayCol > 0x7080 || g_rayCol < 0)
            return -1;
        g_horizWallCell = HW_SEA_CELL(g_rayRow >> 6, g_rayCol >> 6);
        if (g_horizWallCell > 0x63 && g_horizWallCell < 0x6e && step < 8 && g_ships[g_horizWallCell - 0x64].listedUnk == 0) {
            shipIndex = g_horizWallCell - 0x64;
            g_ships[shipIndex].listedUnk = 1;
            AddVisibleObject(shipIndex, 0);
        }
        if (g_horizWallCell > 0x95 && g_horizWallCell < 0x9a && step < 8 && g_shots[g_horizWallCell - 0x96].listedUnk == 0) {
            shipIndex = g_horizWallCell - 0x96;
            g_shots[shipIndex].listedUnk = 1;
            AddVisibleObject(shipIndex, 1);
        }
        if (g_horizWallCell > 0 && g_horizWallCell < 200 && g_horizWallCell != 20 && g_horizWallCell != 21
            && g_horizWallCell != 22 && !(g_horizWallCell > 0x95 && g_horizWallCell < 0x9a))
            break;
        g_rayRow = g_rayRow + dir;
        step++;
    }
    if (g_horizWallCell != 0) {
        if ((angle > 0xf0 && angle < 0x2d0) || (angle > 0x4b0 && angle < 0x690))
            dist = ((g_rayCol - g_playerY) << 8) / g_raySteps[angle].colStep;
        else
            dist = ((g_rayRow - g_playerX) << 8) / g_raySteps[angle].rowStep;
        if ((unsigned int)dist <= 0x340) {
            if (dir == 0x40)
                g_horizWallOffset = g_rayCol & 0x3f;
            else
                g_horizWallOffset = 0x40 - (g_rayCol & 0x3f);
            return dist;
        }
    }
    return -1;
}

/* FUNCTION: HST 0x000162BB */
float GetLevelFactorUnk(char index, char useSecondTable)
{
    if (useSecondTable == 0) {
        switch ((unsigned char)g_player.lowerHullQualityUnk[index]) {
        case 0:
            return 1.25;
        case 1:
            return 1.0;
        case 2:
            return 0.9;
        case 3:
            return 0.8;
        case 4:
            return 0.75;
        }
    } else {
        switch ((unsigned char)g_player.upperHullQualityUnk[index]) {
        case 0:
            return 1.25;
        case 1:
            return 1.0;
        case 2:
            return 0.9;
        case 3:
            return 0.8;
        case 4:
            return 0.75;
        }
    }
    return 0.0;
}
