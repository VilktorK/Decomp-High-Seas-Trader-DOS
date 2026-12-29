#ifndef HST_U6803A_H
#define HST_U6803A_H

#include "types.h"
#include "hw.h"

/* Far functions (retf return) exist only under Watcom; the portable build has plain functions. */
#ifdef __WATCOMC__
#define HST_FAR __far
#else
#define HST_FAR
#endif

/* GLOBAL: HST 0x000971DC */
extern int g_nationHostileMonthsUnk[6];
/* GLOBAL: HST 0x00097313 */
extern char g_eventCount;
/* GLOBAL: HST 0x000973AC */
extern unsigned char g_month;
/* GLOBAL: HST 0x0009751C */
extern Rect g_defaultClipRect;
/* GLOBAL: HST 0x0009752C */
extern short g_vesaBank;
/* GLOBAL: HST 0x000976BE */
extern volatile unsigned short g_mouseEventMask;
/* GLOBAL: HST 0x000976C0 */
extern short g_mouseDirty;
/* GLOBAL: HST 0x000976C2 */
extern unsigned short g_mouseLeftUpUnk;
/* GLOBAL: HST 0x000976C4 */
extern unsigned short g_mouseLeftDownUnk;
/* GLOBAL: HST 0x000976C6 */
extern unsigned short g_mouseRightUpUnk;
/* GLOBAL: HST 0x000976C8 */
extern unsigned short g_mouseRightDownUnk;
/* GLOBAL: HST 0x000976CA */
extern short g_mouseLeftUpLatchUnk;
/* GLOBAL: HST 0x000976CC */
extern short g_mouseRightDownLatchUnk;
/* GLOBAL: HST 0x000976D2 */
extern short g_mouseRightDownHeldUnk;
/* GLOBAL: HST 0x000976DC */
extern Sprite * volatile g_mouseSprites;
/* GLOBAL: HST 0x000976E0 */
extern int g_mouseId;
/* GLOBAL: HST 0x000976E4 */
extern int g_mouseWidth;
/* GLOBAL: HST 0x000976E8 */
extern int g_mouseHeight;
/* GLOBAL: HST 0x000976EC */
extern int g_mouseShown;
/* GLOBAL: HST 0x000976F0 */
extern int g_cursorBackX;
/* GLOBAL: HST 0x000976F4 */
extern int g_cursorBackY;
/* GLOBAL: HST 0x000976F8 */
extern int g_cursorBackWidth;
/* GLOBAL: HST 0x000976FC */
extern int g_cursorBackHeight;
/* GLOBAL: HST 0x00097700 */
extern int g_copyToScreenFlag;
/* GLOBAL: HST 0x00097704 */
extern int g_mouseHandlerBusy;
/* GLOBAL: HST 0x00097710 */
extern unsigned char g_defaultPalette[768];
/* GLOBAL: HST 0x00097A10 */
extern int g_paletteHoldUnk;
/* GLOBAL: HST 0x00097A14 */
extern int g_paletteDirty;
/* GLOBAL: HST 0x00097A18 */
extern int g_lastCursorX;
/* GLOBAL: HST 0x00097A1C */
extern int g_lastCursorY;
/* GLOBAL: HST 0x00097A20 */
extern int g_lastCursorWidth;
/* GLOBAL: HST 0x00097A24 */
extern int g_lastCursorHeight;
/* GLOBAL: HST 0x000B9594 */
extern unsigned char g_currentPalette[256][3];
/* GLOBAL: HST 0x000B9894 */
extern char g_fadeInRawPalette[768];
/* GLOBAL: HST 0x000B9B94 */
extern char g_fadeInPalette[768];
/* GLOBAL: HST 0x000B9E94 */
extern PaletteFade g_paletteFades[10];
/* GLOBAL: HST 0x000B9FFC */
extern PaletteCycle g_paletteCycles[10];
/* GLOBAL: HST 0x000BA164 */
extern char g_cursorBackground[10000];
/* GLOBAL: HST 0x000BC874 */
extern volatile int g_paletteRecordIndex;
/* GLOBAL: HST 0x000BC878 */
extern char *g_colorDstPtrUnk;
/* GLOBAL: HST 0x000BC87C */
extern int g_cycleFirstIndex;
/* GLOBAL: HST 0x000BC880 */
extern char *g_colorUploadPtrUnk;
/* GLOBAL: HST 0x000BC884 */
extern int g_cycleShiftCount;
/* GLOBAL: HST 0x000BC888 */
extern char *g_colorSrcPtrUnk;
/* GLOBAL: HST 0x000BC88C */
extern int g_cycleLastIndex;
/* GLOBAL: HST 0x000BC890 */
extern volatile int g_colorLoopIndexUnk;
/* GLOBAL: HST 0x000BC894 */
extern int g_timerTickCount;
/* GLOBAL: HST 0x000BC898 */
extern char *g_frontSurface;
/* GLOBAL: HST 0x000BC89C */
extern char *g_backSurface;
/* GLOBAL: HST 0x000BC8A0 */
extern HwVector g_oldKeyboardVector;
/* GLOBAL: HST 0x000BC8A6 */
extern HwVector volatile g_oldTimerVector;
/* GLOBAL: HST 0x000BC8AC */
extern short g_mouseScale;
/* GLOBAL: HST 0x000BC8B0 */
extern char g_savedColorByte1Unk;
/* GLOBAL: HST 0x000BC8B1 */
extern char g_savedColorByte2Unk;
/* GLOBAL: HST 0x000BC8B2 */
extern char g_savedColorByte0Unk;

/* The interrupt handlers, installed by InstallInterruptHandlers (timer and keyboard) and InitMouse (mouse). */
/* GLOBAL: HST 0x00068365 */
void HW_INTERRUPT HandleTimerInterrupt(void);
/* GLOBAL: HST 0x0006847F */
void HW_INTERRUPT HandleKeyboardInterrupt(void);
/* GLOBAL: HST 0x0006849C */
void HW_MOUSE_CALLBACK HandleMouseEvent(unsigned short mask, unsigned short y, unsigned short buttons, unsigned short x);
#ifdef __WATCOMC__
#pragma aux HandleMouseEvent modify [esi edi];
#endif

/* The four side flags of a rectangle. GetRectSideFlagsUnk clears the word, then sets one bit per side. */
typedef union SideFlags {
    short word;
    struct {
        unsigned int left : 1;
        unsigned int top : 1;
        unsigned int right : 1;
        unsigned int bottom : 1;
    } bits;
} SideFlags;

/* A font as CreateFont builds it (1032 bytes): cell width and height, the advance of codes 0 to 127 (only 0x20 to
   0x7E are set), and a pointer to each glyph, stored in the 128 slots after the advances. The text functions take it
   as FontTable *. */
typedef struct FontTable {
    int cellWidth;
    int cellHeight;
    int advance[128];
    char *glyph[128];
} FontTable;

/* The PCX file header: 128 bytes, the fields as the PCX format lays them out. */
typedef struct PcxHeader {
    char manufacturer;
    char version;
    char encoding;
    char bitsPerPixel;
    short xMin;
    short yMin;
    short xMax;
    short yMax;
    short hRes;
    short vRes;
    unsigned char palette16[48];
    char reserved;
    char planes;
    short bytesPerLine;
    short paletteInfo;
    short hScreen;
    short vScreen;
    unsigned char filler[54];
} PcxHeader;

/* 0x6803A */
void MarkLockedCodeStartUnk ARGS((void));
/* GLOBAL: HST 0x0006C144 */
void MarkLockedCodeEndUnk ARGS((void));
/* 0x68635 */
void MakeFileName ARGS((char *dest, char *baseName, char *extension));
/* 0x68664 */
void WritePcxScanLine ARGS((char *line, FILE *file, int length));
/* 0x686EF */
int SaveScreenToPcx ARGS((char *fileName, char *palette));
/* 0x688A5 */
int InstallInterruptHandlers ARGS((void));
/* 0x68945 */
void ShutdownGraphics ARGS((void));
/* 0x689CE */
int InitMouse ARGS((void));
/* 0x68B73 */
int LockMemoryRegion ARGS((void *address, unsigned int size));
/* 0x68BC5 */
void SetVesa640x480Mode ARGS((void));
/* 0x68BF5 */
void SetTextMode ARGS((void));
/* 0x68C0C */
void SetVesaBank ARGS((short bank));
/* 0x68C55 */
void FadeInPalette ARGS((char *palette, int delay));
/* 0x68CC3 */
void FadeOutPalette ARGS((int delay));
/* 0x68DB2 */
void SetVgaPalette ARGS((char *palette));
/* 0x68E15 */
char *AllocSurface ARGS((void));
/* 0x68E40 */
char *AllocBufr1Surface ARGS((void));
/* 0x68E62 */
int LoadRawSurface ARGS((char *surface, char *fileName));
/* 0x68ECA */
void CopySurface ARGS((char *source, char *dest));
/* 0x68EEF */
void ShowSurface ARGS((char *surface));
/* 0x68F2C */
void CopySurfaceToScreen ARGS((char *surface));
/* 0x68F4C */
int LoadPaletteFile ARGS((char *palette, char *fileName));
/* 0x68FC6 */
int CopySurfaceRectToScreen ARGS((char *surface, int surfaceX, int surfaceY, int width, int height, int screenX, int screenY));
/* 0x69089 */
int CopyScreenRectToSurface ARGS((int screenX, int screenY, int width, int height, char *surface, int surfaceX, int surfaceY));
/* 0x69159 */
int CopySurfaceRectToScreenTransparent ARGS((char *surface, int surfaceX, int surfaceY, int width, int height, int screenX, int screenY));
/* 0x69222 */
int CopyScreenRectToSurfaceTransparent ARGS((int screenX, int screenY, int width, int height, char *surface, int surfaceX, int surfaceY));
/* 0x692ED */
int CopySurfaceRectTransparent ARGS((char *source, int sourceX, int sourceY, int width, int height, char *dest, int destX, int destY));
/* 0x693D2 */
int CopySurfaceRect ARGS((char *source, int sourceX, int sourceY, int width, int height, char *dest, int destX, int destY));
/* 0x6949C */
void PutScreenPixel ARGS((int x, int y, int color));
/* 0x694BB */
void PutScreenPixelTransparent ARGS((int x, int y, int color));
/* 0x694DE */
int GetScreenPixel ARGS((int x, int y));
/* 0x694FE */
int CopyPackedRectToScreenTransparent ARGS((char *packed, int width, int height, int x, int y));
/* 0x69580 */
int CopyPackedRectToScreen ARGS((char *packed, int width, int height, int x, int y));
/* 0x69609 */
int CopyPackedRectToSurface ARGS((char *packed, int width, int height, char *surface, int x, int y, Rect *clip));
/* 0x697A1 */
int CopyPackedRectToSurfaceTransparent ARGS((char *packed, int width, int height, char *surface, int x, int y, Rect *clip));
/* 0x69977 */
void GetRectSideFlagsUnk ARGS((SideFlags *flags, short x1, short y1, short x2, short y2, int edgeX, int edgeY));
/* 0x699F9 */
short ClipLineToRect ARGS((int *x1, int *y1, int *x2, int *y2, short left, short top, short right, short bottom));
/* 0x69BE0 */
void DrawVgaLine ARGS((int x1, int y1, int x2, int y2, int color, Rect *clip));
/* 0x69DCB */
void FillVgaSpan ARGS((int y, int x1, int x2, int color));
/* 0x69DFB */
void DrawVgaRectOutline ARGS((int x1, int y1, int x2, int y2, int color));
/* 0x69E6B */
void FillVgaRect ARGS((int x1, int y1, int x2, int y2, int color));
/* 0x69EA0 */
void PlotPixel ARGS((char *surface, int x, int y, int color, Rect *clip));
/* 0x69EE4 */
void PlotOpaquePixel ARGS((char *surface, int x, int y, int color, Rect *clip));
/* 0x69F2C */
int GetPixel ARGS((char *surface, int x, int y));
/* 0x69F4D */
int CopyPixel ARGS((char *src, int srcX, int srcY, char *dst, int dstX, int dstY));
/* 0x69F95 */
int CopyOpaquePixel ARGS((char *src, int srcX, int srcY, char *dst, int dstX, int dstY));
/* 0x69FE2 */
void FillSurfaceSpan ARGS((char *surface, int y, int x1, int x2, int color, Rect *clip));
/* 0x6A04B */
void DrawSurfaceLine ARGS((char *surface, int x1, int y1, int x2, int y2, int color, Rect *clip));
/* 0x6A251 */
void DrawSurfaceRectOutline ARGS((char *surface, int x1, int y1, int x2, int y2, int color, Rect *clip));
/* 0x6A340 */
void FillSurfaceRect ARGS((char *surface, int x1, int y1, int x2, int y2, int color, Rect *clip));
/* 0x6A393 */
int MeasureGlyphAdvance ARGS((int charCode, char *glyph, int cellWidth, int cellHeight));
/* 0x6A403 */
FontTable *CreateFont ARGS((char *surface, int y, int cellWidth, int cellHeight));
/* 0x6A4DC */
int MeasureTrimmedGlyphAdvance ARGS((int charCode, char *glyph, int cellWidth, int cellHeight, int trimTop, int trimBottom));
/* 0x6A551 */
FontTable *CreateTrimmedFont ARGS((char *surface, int y, int cellWidth, int cellHeight, int trimTop, int trimBottom));
/* 0x6A671 */
int MeasureTextWidth ARGS((char *text, FontTable *font));
/* 0x6A6BE */
int DrawText ARGS((char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap));
/* 0x6A89D */
int BlitGlyph ARGS((char *glyph, int width, int height, char *dst));
/* 0x6A8E9 */
int DrawTextHighlightUnk ARGS((int highlightIndex, int highlightColor, int textColor, char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap));
/* 0x6AAC1 */
int DrawTextInColor ARGS((int color, char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap));
/* 0x6AC5B */
int DrawGlyphInColor ARGS((int color, char *glyph, int width, int height, char *dst));
/* 0x6ACB3 */
Sprite *CreateSpriteList ARGS((int count, char *surface, int y, int cellWidth, int cellHeight, int transparent, int originX, int originY));
/* 0x6AD8F */
short PutSprite ARGS((int id, Sprite *sprites, char *surface, int x, int y, Rect *clip));
/* 0x6AF45 */
short PutSpriteColor ARGS((int id, Sprite *sprites, int color, char *surface, int x, int y, Rect *clip));
/* 0x6B10E */
int SetSpriteDataPointers ARGS((int count, Sprite *sprites, char *surface));
/* 0x6B170 */
int CopyClippedRectToVga ARGS((char *surface, int x1, int y1, int x2, int y2));
/* 0x6B1B0 */
int GetFileSize ARGS((FILE *file));
/* 0x6B1F1 */
int LoadLbm ARGS((char *fileName, char *pixels, char *palette));
/* 0x6B48F */
char *LoadPartialLbm ARGS((char *fileName, int rows, char *palette));
/* 0x6B7B3 */
char *SaveRect ARGS((char *surface, int x, int y, int width, int height));
/* 0x6B81C */
void ExitWithError ARGS((char *message));
/* 0x6B834 */
void ShowTextBox ARGS((int x, int y, char *text, FontTable *font, char *surface));
/* 0x6B965 */
void SetupMouseShape ARGS((int id, Sprite *sprites));
/* 0x6B9E0 */
void ShowMouseCursor ARGS((void));
/* 0x6B9FE */
void HideMouseCursor ARGS((void));
/* 0x6BA4C */
void ShapeCursor ARGS((int id));
/* 0x6BAA9 */
void SetMousePosition ARGS((int x, int y));
/* 0x6BAF3 */
void SetMouseBounds ARGS((int left, int top, int right, int bottom));
/* 0x6BB6D */
void DrawMouseCursor ARGS((char *surface));
/* 0x6BD37 */
void CopyRectToBuffer ARGS((char *surface, char *buffer, int x, int y, int width, int height));
/* 0x6BD99 */
void SetVideoMode13h ARGS((void));
/* 0x6BDC5 */
void FlipVideoPages ARGS((void));
/* 0x6BDED */
void HoldPaletteUnk ARGS((void));
/* 0x6BE02 */
void ReleasePaletteUnk ARGS((void));
/* 0x6BE17 */
int ClearPaletteRangeFlagUnk ARGS((int slot));
/* 0x6BE42 */
int SetPaletteRangeFlagUnk ARGS((int slot));
/* 0x6BE6F */
int DefinePaletteRange ARGS((int slot, char *rgb, int flagsUnk, int firstColor, int lastColor));
/* 0x6BF49 */
void RequestPaletteUpdate ARGS((void));
/* 0x6BF5E */
void ApplyDirtyPalette ARGS((void));
/* 0x6BFDF */
int ApplyPaletteEntry ARGS((int slot));
/* 0x6C05C */
int MarkPaletteEntryDirty ARGS((int slot));
/* 0x6C089 */
int DefinePaletteEntry ARGS((int slot, char *rgb, int flagsUnk, int firstColor, int lastColor));

#endif
