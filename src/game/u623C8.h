#ifndef HST_U623C8_H
#define HST_U623C8_H

#include "types.h"

/* GLOBAL: HST 0x000973A8 */
extern int g_gameYear;
/* GLOBAL: HST 0x000A39FC */
extern char g_blockA39FCUnk[248];
/* GLOBAL: HST 0x000AFC74 */
extern char g_pairMatrixUnk[6][6];
/* GLOBAL: HST 0x000B04C0 */
extern FILE *g_saveFile;
/* GLOBAL: HST 0x000B0554 */
extern char g_relationTableUnk[6][6];
/* GLOBAL: HST 0x000B05EC */
extern Sprite *g_iconSprites;
/* GLOBAL: HST 0x000B0802 */
extern Person g_tavernPeople[6];
/* GLOBAL: HST 0x000B8EC9 */
extern char g_savedTextUnk[5];

/* 0x623C8 */
void SaveGame ARGS((char *saveName, char slot));
/* 0x62A00 */
void LoadGame ARGS((char slot));
/* 0x630BF */
void DrawSaveSlots ARGS((int selectedSlot, char *slotUsed, char *slotNames));
/* 0x633A5 */
void DrawLoadSlots ARGS((int selectedSlot, char *slotUsed, char *slotNames));
/* 0x639C9 */
void RunSaveScreen ARGS((void));
/* 0x64320 */
void SingularizeWord ARGS((char *word, int count));
/* 0x6433E */
void DrawTelescopeBackdropUnk ARGS((void));
/* 0x643E0 */
void RunShipHail ARGS((char shipIndex));
/* 0x65EC8 */
void DrawRequestPanel ARGS((int good, int tons, int price));
/* 0x66324 */
void RunRequestSuppliesScreen ARGS((int shipIndex));
/* 0x66C74 */
Sprite *CreateSpriteSheetList ARGS((int count, char *picture, int x, int y, int tileWidth, int tileHeight, int modeUnk, int unusedUnk1, int unusedUnk2));
/* 0x66D52 */
int CopyPictureRect ARGS((char *source, int sourceX, int sourceY, int width, int rows, char *dest, int destX, int destY));
/* 0x66DDC */
char *PlayDigiClip ARGS((char *fileName, char nation));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U623C8)
/* 0x636B6 */
char AskOverwriteSave ARGS((void));
/* 0x63F62 */
char RunLoadScreen ARGS((void));
#endif

#endif
