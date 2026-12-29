#ifndef HST_U67A82_H
#define HST_U67A82_H

#include "types.h"

/* GLOBAL: HST 0x00097460 */
extern int g_tallTextureOffsets[16];
/* Indices 1 to 30 are read (DrawTerrainColumn, 0x67B14, accepts 1 to 30 only). Thirty-one entries end at 0x9751B,
   just before the clip rectangle at 0x9751C, so the table does not overlap it. */
/* GLOBAL: HST 0x000974A0 */
extern int g_textureOffsets[31];

/* 0x67A82 */
void DrawTallTerrainColumn ARGS((char *terrain, short textureKind, short textureColumn, char *surface, short screenColumn, short screenTop, short textureStep));
/* 0x67B14 */
void DrawTerrainColumn ARGS((char *terrain, short textureKind, short textureColumn, char *surface, short screenColumn, short screenTop, short textureStep));
/* 0x67B9F */
void DrawTerrainColumns ARGS((ViewColumn *columns, char *terrain, char *surface));
/* 0x67C02 */
void DrawTallTerrainColumns ARGS((ViewColumn *columns, char *terrain, char *surface));
/* 0x67C5F */
void DrawSpriteColumn ARGS((Sprite *sprites, int frame, int spriteColumn, char *surface, int screenColumn, int screenRow, short rowStep));
/* 0x67CE3 */
void DrawShotSpriteUnk ARGS((Sprite *shotSprites, int spriteIndex, int startRow, char *surface, int screenColumn, int spriteY, int rowStep));
/* 0x67D85 */
void DrawShotSpriteMirroredUnk ARGS((Sprite *shotSprites, int spriteIndex, int startRow, char *surface, int screenColumn, int spriteY, int rowStep));
/* 0x67E2E */
void DrawShipSprite ARGS((char *atlas, int textureKindUnk, int textureColumn, char *surface, int screenColumn, int screenTop, int textureStep));
/* 0x67EAD */
void DrawShipSpriteMirroredUnk ARGS((char *atlas, int textureKindUnk, int textureColumn, char *surface, int screenColumn, int screenTop, short textureStep));
/* 0x67F2B */
int CopyMirroredRect ARGS((char *src, int srcX, int srcY, int width, int rows, char *dst, int dstX, int dstY));
/* 0x67FB2 */
int DrawMirroredSprite ARGS((char *src, int srcX, int srcY, int width, int rows, char *dst, int dstX, int dstY));

#endif
