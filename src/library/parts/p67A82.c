/* Part p67A82, the first of unit u67A82: the terrain and sprite columns of the forward view, at 0x67A82 to 0x67F2A. */
#include "hst.h"

/* FUNCTION: HST 0x00067A82 */
void DrawTallTerrainColumn(char *terrain, short textureKind, short textureColumn, char *surface, short screenColumn, short screenTop, short textureStep)
{
    int offset;
    unsigned short acc;
    unsigned short row;

    if (textureKind < 16 && textureKind > 0) {
        terrain += textureColumn + g_tallTextureOffsets[textureKind];
        surface += screenColumn;
        for (acc = 0, row = 0; (acc >> 8) < 64; acc += textureStep) {
            if (screenTop >= 0) {
                row = acc >> 8;
                offset = (row << 8) + (row << 6);
                if (HW_NEAR(terrain)[offset] != 0)
                    HW_NEAR(surface)[(screenTop << 8) + (screenTop << 6)] = HW_NEAR(terrain)[offset];
            }
            screenTop++;
            if (screenTop > 124)
                return;
        }
    }
}

/* FUNCTION: HST 0x00067B14 */
void DrawTerrainColumn(char *terrain, short textureKind, short textureColumn, char *surface, short screenColumn, short screenTop, short textureStep)
{
    int offset;
    unsigned short acc;
    unsigned short row;

    if (textureKind < 31 && textureKind > 0) {
        terrain += textureColumn + g_textureOffsets[textureKind];
        surface += screenColumn;
        for (acc = 0, row = 0; (acc >> 8) < 32; acc += textureStep) {
            if (screenTop >= 0) {
                row = acc >> 8;
                offset = (row << 8) + (row << 6);
                if (HW_NEAR(terrain)[offset] != 0)
                    HW_NEAR(surface)[(screenTop << 8) + (screenTop << 6)] = HW_NEAR(terrain)[offset];
            }
            screenTop++;
            if (screenTop > 124)
                return;
        }
    }
}

/* FUNCTION: HST 0x00067B9F */
void DrawTerrainColumns(ViewColumn *columns, char *terrain, char *surface)
{
    int i;

    if (columns == NULL || terrain == NULL || surface == NULL)
        return;
    for (i = 0; i < 320; i++) {
        if (columns[i].textureKind > 0)
            DrawTerrainColumn(terrain, columns[i].textureKind, columns[i].textureColumn, surface, i,
                              columns[i].screenTop, columns[i].textureStep);
    }
}

/* FUNCTION: HST 0x00067C02 */
void DrawTallTerrainColumns(ViewColumn *columns, char *terrain, char *surface)
{
    int i;

    if (columns == NULL || terrain == NULL || surface == NULL)
        return;
    for (i = 0; i < 320; i++) {
        if (columns[i].textureKind > 0)
            DrawTallTerrainColumn(terrain, columns[i].textureKind, columns[i].textureColumn, surface, i,
                                  columns[i].screenTop, columns[i].textureStep);
    }
}

/* FUNCTION: HST 0x00067C5F */
void DrawSpriteColumn(Sprite *sprites, int frame, int spriteColumn, char *surface, int screenColumn, int screenRow, short rowStep)
{
    unsigned short acc;
    unsigned short row;
    int width;
    char *column;
    int offset;

    width = sprites[frame].height;
    column = sprites[frame].pixels + spriteColumn;
    surface += screenColumn;
    for (acc = 0, row = 0; (acc >> 8) < width; acc += rowStep) {
        if (screenRow >= 0) {
            row = acc >> 8;
            offset = (row << 8) + (row << 6);
            if (column[offset] != 0)
                surface[(screenRow << 8) + (screenRow << 6)] = column[offset];
        }
        screenRow++;
        if (screenRow > 124)
            return;
    }
}

/* FUNCTION: HST 0x00067CE3 */
void DrawShotSpriteUnk(Sprite *shotSprites, int spriteIndex, int startRow, char *surface, int screenColumn, int spriteY, int rowStep)
{
    unsigned short acc;
    unsigned short limit;
    unsigned short row;

    if (shotSprites == NULL || spriteIndex >= shotSprites[0].countUnk)
        return;
    limit = shotSprites[spriteIndex].width;
    row = startRow;
    for (acc = 0; row < limit; row = startRow + (acc >> 8)) {
        if (screenColumn >= 0)
            DrawSpriteColumn(shotSprites, spriteIndex, row, surface, screenColumn, spriteY, rowStep);
        screenColumn++;
        if (screenColumn >= 320)
            return;
        acc += rowStep;
    }
}

/* FUNCTION: HST 0x00067D85 */
void DrawShotSpriteMirroredUnk(Sprite *shotSprites, int spriteIndex, int startRow, char *surface, int screenColumn, int spriteY, int rowStep)
{
    int column;
    unsigned short acc;
    unsigned short last;
    unsigned short limit;
    unsigned short row;

    column = screenColumn;
    if (shotSprites == NULL)
        return;
    limit = shotSprites[spriteIndex].width;
    last = limit - 1;
    row = startRow;
    for (acc = 0; row < limit; row = startRow + (acc >> 8)) {
        if (column >= 0)
            DrawSpriteColumn(shotSprites, spriteIndex, last - row, surface, column, spriteY, rowStep);
        column++;
        if (column >= 320)
            return;
        acc += rowStep;
    }
}

/* FUNCTION: HST 0x00067E2E */
void DrawShipSprite(char *atlas, int textureKindUnk, int textureColumn, char *surface, int screenColumn, int screenTop, int textureStep)
{
    unsigned short acc;

    for (acc = 0; (acc >> 8) + textureColumn < 64; acc += textureStep) {
        if (screenColumn >= 0)
            DrawTallTerrainColumn(atlas, textureKindUnk, (acc >> 8) + textureColumn, surface, screenColumn, screenTop,
                                  textureStep);
        screenColumn++;
        if (screenColumn >= 320)
            return;
    }
}

/* FUNCTION: HST 0x00067EAD */
void DrawShipSpriteMirroredUnk(char *atlas, int textureKindUnk, int textureColumn, char *surface, int screenColumn, int screenTop, short textureStep)
{
    unsigned int acc;

    for (acc = 0; (acc >> 8) + textureColumn < 64; acc += textureStep) {
        if (screenColumn >= 0)
            DrawTallTerrainColumn(atlas, textureKindUnk, 63 - ((acc >> 8) + textureColumn), surface, screenColumn,
                                  screenTop, textureStep);
        screenColumn++;
        if (screenColumn >= 320)
            return;
    }
}
