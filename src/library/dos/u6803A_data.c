/* The variables of the original file u6803A. The DOS build compiles this file; the standalone game takes the start values
 * from it (tools/gendata.py). A variable marked here and not in a header is one that no code reads. */
#include <stdio.h>

#include "hst.h"

Rect g_defaultClipRect = { 0, 0, 319, 199 };
short g_vesaBank = -1;
/* GLOBAL: HST 0x0009752E */
char g_unused9752EUnk[400] = "message empty";
volatile unsigned short g_mouseEventMask = 0;
short g_mouseDirty = 0;
unsigned short g_mouseLeftUpUnk = 0;
unsigned short g_mouseLeftDownUnk = 0;
unsigned short g_mouseRightUpUnk = 0;
unsigned short g_mouseRightDownUnk = 0;
short g_mouseLeftUpLatchUnk = 0;
short g_mouseRightDownLatchUnk = 0;
short g_mouseLeftHeld = 0;
short g_mouseRightHeld = 0;
short g_mouseRightDownHeldUnk = 0;
/* GLOBAL: HST 0x000976D4 */
int g_unused976D4Unk = 0;
unsigned short g_mouseX = 0;
unsigned short g_mouseY = 0;
Sprite * volatile g_mouseSprites = NULL;
int g_mouseId = 0;
int g_mouseWidth = 0;
int g_mouseHeight = 0;
int g_mouseShown = 0;
int g_cursorBackX = 0;
int g_cursorBackY = 0;
int g_cursorBackWidth = 0;
int g_cursorBackHeight = 0;
int g_copyToScreenFlag = 0;
int g_mouseHandlerBusy = 0;
/* GLOBAL: HST 0x00097708 */
char g_unused97708Unk[8] = { 0 };
unsigned char g_defaultPalette[768] = {
     0,  0,  0,  0,  0, 42,  0, 42,  0,  0, 42, 42, 42,  0,  0, 42,
     0, 42, 42, 21,  0, 42, 42, 42, 21, 21, 21, 21, 21, 63, 21, 63,
    21, 21, 63, 63, 63, 21, 21, 63, 21, 63, 63, 63, 21, 63, 63, 63,
    59, 59, 59, 55, 55, 55, 52, 52, 52, 48, 48, 48, 45, 45, 45, 42,
    42, 42, 38, 38, 38, 35, 35, 35, 31, 31, 31, 28, 28, 28, 25, 25,
    25, 21, 21, 21, 18, 18, 18, 14, 14, 14, 11, 11, 11,  8,  8,  8,
    63,  0,  0, 59,  0,  0, 56,  0,  0, 53,  0,  0, 50,  0,  0, 47,
     0,  0, 44,  0,  0, 41,  0,  0, 38,  0,  0, 34,  0,  0, 31,  0,
     0, 28,  0,  0, 25,  0,  0, 22,  0,  0, 19,  0,  0, 16,  0,  0,
    63, 54, 54, 63, 46, 46, 63, 39, 39, 63, 31, 31, 63, 23, 23, 63,
    16, 16, 63,  8,  8, 63,  0,  0, 63, 42, 23, 63, 38, 16, 63, 34,
     8, 63, 30,  0, 57, 27,  0, 51, 24,  0, 45, 21,  0, 39, 19,  0,
    63, 63, 54, 63, 63, 46, 63, 63, 39, 63, 63, 31, 63, 62, 23, 63,
    61, 16, 63, 61,  8, 63, 61,  0, 57, 54,  0, 51, 49,  0, 45, 43,
     0, 39, 39,  0, 33, 33,  0, 28, 27,  0, 22, 21,  0, 16, 16,  0,
    52, 63, 23, 49, 63, 16, 45, 63,  8, 40, 63,  0, 36, 57,  0, 32,
    51,  0, 29, 45,  0, 24, 39,  0, 54, 63, 54, 47, 63, 46, 39, 63,
    39, 32, 63, 31, 24, 63, 23, 16, 63, 16,  8, 63,  8,  0, 63,  0,
     0, 63,  0,  0, 59,  0,  0, 56,  0,  0, 53,  0,  1, 50,  0,  1,
    47,  0,  1, 44,  0,  1, 41,  0,  1, 38,  0,  1, 34,  0,  1, 31,
     0,  1, 28,  0,  1, 25,  0,  1, 22,  0,  1, 19,  0,  1, 16,  0,
    54, 63, 63, 46, 63, 63, 39, 63, 63, 31, 63, 62, 23, 63, 63, 16,
    63, 63,  8, 63, 63,  0, 63, 63,  0, 57, 57,  0, 51, 51,  0, 45,
    45,  0, 39, 39,  0, 33, 33,  0, 28, 28,  0, 22, 22,  0, 16, 16,
    23, 47, 63, 16, 44, 63,  8, 42, 63,  0, 39, 63,  0, 35, 57,  0,
    31, 51,  0, 27, 45,  0, 23, 39, 54, 54, 63, 46, 47, 63, 39, 39,
    63, 31, 32, 63, 23, 24, 63, 16, 16, 63,  8,  9, 63,  0,  1, 63,
     0,  0, 63,  0,  0, 59,  0,  0, 56,  0,  0, 53,  0,  0, 50,  0,
     0, 47,  0,  0, 44,  0,  0, 41,  0,  0, 38,  0,  0, 34,  0,  0,
    31,  0,  0, 28,  0,  0, 25,  0,  0, 22,  0,  0, 19,  0,  0, 16,
    60, 54, 63, 57, 46, 63, 54, 39, 63, 52, 31, 63, 50, 23, 63, 47,
    16, 63, 45,  8, 63, 42,  0, 63, 38,  0, 57, 32,  0, 51, 29,  0,
    45, 24,  0, 39, 20,  0, 33, 17,  0, 28, 13,  0, 22, 10,  0, 16,
    63, 54, 63, 63, 46, 63, 63, 39, 63, 63, 31, 63, 63, 23, 63, 63,
    16, 63, 63,  8, 63, 63,  0, 63, 56,  0, 57, 50,  0, 51, 45,  0,
    45, 39,  0, 39, 33,  0, 33, 27,  0, 28, 22,  0, 22, 16,  0, 16,
    63, 58, 55, 63, 56, 52, 63, 54, 49, 63, 53, 47, 63, 51, 44, 63,
    49, 41, 63, 47, 39, 63, 46, 36, 63, 44, 32, 63, 41, 28, 63, 39,
    24, 60, 37, 23, 58, 35, 22, 55, 34, 21, 52, 32, 20, 50, 31, 19,
    47, 30, 18, 45, 28, 17, 42, 26, 16, 40, 25, 15, 39, 24, 14, 36,
    23, 13, 34, 22, 12, 32, 20, 11, 29, 19, 10, 27, 18,  9, 23, 16,
     8, 21, 15,  7, 18, 14,  6, 16, 12,  6, 14, 11,  5, 10,  8,  3,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     0,  0,  0,  0,  0,  0,  0,  0, 49, 10, 10, 49, 19, 10, 49, 29,
    10, 49, 39, 10, 49, 49, 10, 39, 49, 10, 29, 49, 10, 19, 49, 10,
    10, 49, 12, 10, 49, 23, 10, 49, 34, 10, 49, 45, 10, 42, 49, 10,
    31, 49, 10, 20, 49, 11, 10, 49, 22, 10, 49, 33, 10, 49, 44, 10,
    49, 49, 10, 43, 49, 10, 32, 49, 10, 21, 49, 10, 10, 63, 63, 63
};
int g_paletteHoldUnk = 0;
int g_paletteDirty = 0;
int g_lastCursorX = 0;
int g_lastCursorY = 0;
int g_lastCursorWidth = 0;
int g_lastCursorHeight = 0;

/* Without a value. build.py puts them into the original's order (docs/relink.md). */
unsigned char g_currentPalette[256][3];
char g_fadeInRawPalette[768];
char g_fadeInPalette[768];
PaletteFade g_paletteFades[10];
PaletteCycle g_paletteCycles[10];
char g_cursorBackground[10000];
volatile int g_paletteRecordIndex;
char *g_colorDstPtrUnk;
int g_cycleFirstIndex;
char *g_colorUploadPtrUnk;
int g_cycleShiftCount;
char *g_colorSrcPtrUnk;
int g_cycleLastIndex;
volatile int g_colorLoopIndexUnk;
int g_timerTickCount;
char *g_frontSurface;
char *g_backSurface;
HwVector g_oldKeyboardVector;
HwVector volatile g_oldTimerVector;
short g_mouseScale;
/* GLOBAL: HST 0x000BC8AE */
char g_unusedBC8AEUnk[2];
char g_savedColorByte1Unk;
char g_savedColorByte2Unk;
char g_savedColorByte0Unk;
