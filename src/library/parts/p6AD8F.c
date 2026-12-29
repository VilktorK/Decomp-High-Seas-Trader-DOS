#include <conio.h>
#include <i86.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "hst.h"
#include "disk.h"

/* The next two bytes of an LBM file, the high one first, as a number. The original has both reads in one expression. C
 * does not say which of them comes first: Watcom reads the high byte first, and the other form does so everywhere. */
#ifdef __WATCOMC__
#define NEXT_WORD(src) ((*(src)++ << 8) + *(src)++)
#else
#define NEXT_WORD(src) ((src) += 2, ((src)[-2] << 8) + (src)[-1])
#endif

/* FUNCTION: HST 0x0006AD8F */
short PutSprite(int id, Sprite *sprites, char *surface, int x, int y, Rect *clip)
{
    Sprite *thisSprite;
    int width, height, leftSkip, topSkip, rowSkip, row, col;
    char *src, *dst;

    if (sprites == NULL || surface == NULL)
        ExitWithError("Error PutSprite(1), Sprite == NULL or buf == NULL");
    if (clip == NULL)
        clip = &g_defaultClipRect;
    thisSprite = &sprites[id];
    if (thisSprite->pixels == NULL)
        ExitWithError("Error PutSprite(2), this_sprite == NULL");
    if (thisSprite->countUnk <= id)
        ExitWithError("Error PutSprite(3), total sprite <= id");
    x -= thisSprite->originX;
    y -= thisSprite->originY;
    src = thisSprite->pixels;
    width = thisSprite->width;
    height = thisSprite->height;
    if (clip != (Rect *)-1) {
        if (x > clip->right)
            return 1;
        if (y > clip->bottom)
            return 1;
        leftSkip = 0;
        topSkip = 0;
        if (x < clip->left) {
            leftSkip = clip->left - x;
            width -= leftSkip;
            x = clip->left;
            if (width < 0)
                return 4;
        }
        if (y < clip->top) {
            topSkip = clip->top - y;
            height -= topSkip;
            y = clip->top;
            if (height < 0)
                return 4;
        }
        if (x + width - 1 > clip->right)
            width = clip->right - x + 1;
        if (y + height - 1 > clip->bottom)
            height = clip->bottom - y + 1;
        if (leftSkip != 0 || topSkip != 0)
            src += (topSkip << 8) + (topSkip << 6) + leftSkip;
    }
    dst = surface + x + ((y << 8) + (y << 6));
    if (thisSprite->transparent != 0) {
        rowSkip = 320 - width;
        for (row = 0; row < height; row++) {
            for (col = 0; col < width; col++) {
                if (*src != 0)
                    *dst = *src;
                src++;
                dst++;
            }
            src += rowSkip;
            dst += rowSkip;
        }
    } else {
        for (row = 0; row < height; row++) {
            for (col = 0; col < width; col++)
                memcpy(dst, src, width);
            src += 320;
            dst += 320;
        }
    }
    return 0;
}

/* FUNCTION: HST 0x0006AF45 */
short PutSpriteColor(int id, Sprite *sprites, int color, char *surface, int x, int y, Rect *clip)
{
    Sprite *thisSprite;
    int width, height, leftSkip, topSkip, rowSkip, row, col;
    char *src, *dst;

    if (sprites == NULL || surface == NULL)
        ExitWithError("Error PutSprite(1), Sprite == NULL or buf == NULL");
    if (clip == NULL)
        clip = &g_defaultClipRect;
    thisSprite = &sprites[id];
    if (thisSprite->pixels == NULL)
        ExitWithError("Error PutSprite(2), this_sprite == NULL");
    if (id >= thisSprite->countUnk)
        ExitWithError("Error PutSprite(3), total sprite <= id");
    x -= thisSprite->originX;
    y -= thisSprite->originY;
    src = thisSprite->pixels;
    width = thisSprite->width;
    height = thisSprite->height;
    if (clip != (Rect *)-1) {
        if (x > clip->right)
            return 1;
        if (y > clip->bottom)
            return 1;
        leftSkip = 0;
        topSkip = 0;
        if (x < clip->left) {
            leftSkip = clip->left - x;
            width -= leftSkip;
            x = clip->left;
            if (width < 0)
                return 4;
        }
        if (y < clip->top) {
            topSkip = clip->top - y;
            height -= topSkip;
            y = clip->top;
            if (height < 0)
                return 4;
        }
        if (x + width - 1 > clip->right)
            width = clip->right - x + 1;
        if (y + height - 1 > clip->bottom)
            height = clip->bottom - y + 1;
        if (leftSkip != 0 || topSkip != 0)
            src += (topSkip << 8) + (topSkip << 6) + leftSkip;
    }
    dst = surface + x + ((y << 8) + (y << 6));
    if (thisSprite->transparent != 0) {
        rowSkip = 320 - width;
        for (row = 0; row < height; row++) {
            for (col = 0; col < width; col++) {
                if (*src != 0)
                    *dst = color;
                src++;
                dst++;
            }
            src += rowSkip;
            dst += rowSkip;
        }
    } else {
        for (row = 0; row < height; row++) {
            for (col = 0; col < width; col++)
                memcpy(dst, src, width);
            src += 320;
            dst += 320;
        }
    }
    return 0;
}

/* FUNCTION: HST 0x0006B10E */
int SetSpriteDataPointers(int count, Sprite *sprites, char *surface)
{
    int i;
    int x;
    int y;

    if (sprites == NULL || surface == NULL)
        return 2;
    for (i = 0; i < count; i++) {
        x = sprites[i].sheetX;
        y = sprites[i].sheetY;
        sprites[i].pixels = surface + x + ((y << 8) + (y << 6));
        sprites[i].countUnk = count;
    }
    return 0;
}

/* FUNCTION: HST 0x0006B170 */
int CopyClippedRectToVga(char *surface, int x1, int y1, int x2, int y2)
{
    if (surface == NULL)
        return 1;
    /* Two swaps without a temporary: the larger corner gets lost. The original has this bug, but no caller. */
    if (x1 > x2) {
        x1 = x2;
        x2 = x1;
    }
    if (y1 > y2) {
        y1 = y2;
        y2 = y1;
    }
    CopySurfaceRectToScreen(surface, x1, y1, x2 - x1 + 1, y2 - y1 + 1, x1, y1);
    return 0;
}

/* FUNCTION: HST 0x0006B1B0 */
int GetFileSize(FILE *file)
{
    int position, size;

    position = ftell(file);
    fseek(file, 0, SEEK_END);
    size = ftell(file);
    fseek(file, position, SEEK_SET);
    return size;
}

/* FUNCTION: HST 0x0006B1F1 */
int LoadLbm(char *fileName, char *pixels, char *palette)
{
    char path[128];
    struct stat info;
    FILE *file;
    unsigned char *src, *buffer;
    unsigned char count, value, maskByteUnk;
    int width, height;
    unsigned remaining, size, i, n;

    sprintf(path, "pics\\%s", fileName);
    file = fopen(path, "rb");
    if (file == NULL) {
        ShutdownGraphics();
        printf("error -- Load LBM, <%s> file not found\n", path);
        fflush(NULL);
        getch();
        exit(1);
    }
    fstat(fileno(file), &info);
    buffer = src = malloc(info.st_size);
    DISK_READ8(buffer, info.st_size, 1, file);
    size = 100;
    while (size > 0) {
        size--;
        if (*src++ != 'B')
            continue;
        size--;
        if (*src++ != 'M')
            continue;
        size--;
        if (*src++ != 'H')
            continue;
        size--;
        if (*src++ != 'D')
            continue;
        break;
    }
    if (size <= 0) {
        SetTextMode();
        printf("ERROR-->File %s is not a LBM file\n", path);
        exit(1);
    }
    src += 4;
    width = NEXT_WORD(src);
    height = NEXT_WORD(src);
    src += 4;
    maskByteUnk = *src++;
    if (maskByteUnk == 1) {
        SetTextMode();
        printf("Please turn off your stencil switch first !\n");
        exit(0);
    }
    if (width != 320) {
        SetTextMode();
        printf("LBM must be %dx%d.  It is %dx%d\n", 320, 200, width, height);
        exit(0);
    }
    if (height != 200) {
        SetTextMode();
        printf("LBM must be %dx%d.  It is %dx%d\n", 320, 200, width, height);
        exit(0);
    }
    if (palette != NULL) {
        for (;;) {
            if (*src++ != 'C')
                continue;
            if (*src++ != 'M')
                continue;
            if (*src++ != 'A')
                continue;
            if (*src++ != 'P')
                continue;
            break;
        }
        src += 4;
        for (i = 0; i < 768; i++) {
            count = *src++;
            count = count >> 2;
            *palette = count;
            palette++;
        }
    }
    if (pixels != NULL) {
        for (;;) {
            if (*src++ != 'B')
                continue;
            if (*src++ != 'O')
                continue;
            if (*src++ != 'D')
                continue;
            if (*src++ != 'Y')
                continue;
            break;
        }
        src++;
        n = *src++;
        i = *src++;
        size = *src++;
        size += (i << 8) + ((n << 8) << 8);
        for (i = 0; i < size; i++) {
            count = *src++;
            if (count > 0x80) {
                value = *src++;
                for (n = 0; n < 256 - count + 1; n++)
                    *pixels++ = value;
                i++;
            } else {
                for (n = 0; n < count + 1; n++)
                    *pixels++ = *src++;
                i += count + 1;
            }
        }
    }
    free(buffer);
    fclose(file);
    return 0;
}

/* FUNCTION: HST 0x0006B48F */
char *LoadPartialLbm(char *fileName, int rows, char *palette)
{
    char path[128];
    struct stat info;
    FILE *file;
    unsigned char *src, *buffer;
    unsigned char value, count, maskByteUnk;
    char *out, *dst;
    unsigned short width, height;
    unsigned size, i, n, k, limit, total;
    unsigned high, middle;

    sprintf(path, "pics\\%s", fileName);
    file = fopen(path, "rb");
    if (file == NULL) {
        ShutdownGraphics();
        printf("error -- Load LBM, <%s> file not found\n", path);
        exit(1);
    }
    fstat(fileno(file), &info);
    src = malloc(info.st_size);
    buffer = src;
    DISK_READ8(buffer, info.st_size, 1, file);
    limit = rows * 320;
    out = dst = malloc(limit);
    if (out == NULL) {
        ShutdownGraphics();
        printf("error -- Load partial LBM, memory not enough for loading\n");
        exit(1);
    }
    size = 100;
    while (size > 0) {
        size--;
        if (*src++ != 'B')
            continue;
        size--;
        if (*src++ != 'M')
            continue;
        size--;
        if (*src++ != 'H')
            continue;
        size--;
        if (*src++ != 'D')
            continue;
        break;
    }
    if (size <= 0) {
        SetTextMode();
        printf("ERROR-->File %s is not a LBM file\n", path);
        exit(1);
    }
    src += 4;
    width = NEXT_WORD(src);
    height = NEXT_WORD(src);
    src += 4;
    maskByteUnk = *src++;
    if (maskByteUnk == 1) {
        SetTextMode();
        printf("Please turn off your stencil switch first !\n");
        exit(0);
    }
    if (width != 320) {
        SetTextMode();
        printf("LBM must be %dx%d.  It is %dx%d\n", 320, 200, width, height);
        exit(0);
    }
    if (height != 200) {
        SetTextMode();
        printf("LBM must be %dx%d.  It is %dx%d\n", 320, 200, width, height);
        exit(0);
    }
    if (palette != NULL) {
        for (;;) {
            if (*src++ != 'C')
                continue;
            if (*src++ != 'M')
                continue;
            if (*src++ != 'A')
                continue;
            if (*src++ != 'P')
                continue;
            break;
        }
        src += 4;
        for (i = 0; i < 768; i++) {
            value = *src++;
            value = value >> 2;
            *palette++ = value;
        }
    }
    if (dst != NULL) {
        for (;;) {
            if (*src++ != 'B')
                continue;
            if (*src++ != 'O')
                continue;
            if (*src++ != 'D')
                continue;
            if (*src++ != 'Y')
                continue;
            break;
        }
        src++;
        high = *src++;
        middle = *src++;
        size = *src++;
        size += (middle << 8) + ((high << 8) << 8);
        total = 0;
        for (i = 0; i < size; i++) {
            count = *src++;
            if (count > 0x80) {
                value = *src++;
                n = 256 - count + 1;
                total += n;
                if (total >= limit) {
                    n -= total - limit;
                    for (k = 0; k < n; k++)
                        *dst++ = value;
                    break;
                }
                for (k = 0; k < n; k++)
                    *dst++ = value;
                i++;
            } else {
                n = count;
                n++;
                total += n;
                if (total >= limit) {
                    n -= total - limit;
                    for (k = 0; k < n; k++)
                        *dst++ = *src++;
                    break;
                }
                for (k = 0; k < n; k++)
                    *dst++ = *src++;
                i += count + 1;
            }
        }
    }
    free(buffer);
    fclose(file);
    return out;
}

/* FUNCTION: HST 0x0006B7B3 */
char *SaveRect(char *surface, int x, int y, int width, int height)
{
  char *block;
  char *dst;
  int row;
  dst = malloc(height * width);
  if (dst == NULL)
    return NULL;
  block = dst;
  for (row = y; row < (y + height); row++)
  {
    memcpy(dst, (surface + x) + ((row << 8) + (row << 6)), width);
    dst += width;
  }

  return block;
}

/* FUNCTION: HST 0x0006B81C */
void ExitWithError(char *message)
{
    ShutdownGraphics();
    printf(message);
    exit(1);
}

/* FUNCTION: HST 0x0006B834 */
void ShowTextBox(int x, int y, char *text, FontTable *font, char *surface)
{
    char *backup, *p;
    int width, right, rows, bottom, color;

    color = 20;
    p = text;
    width = 0;
    while (*p != 0) {
        width += font->advance[*p];
        p++;
    }
    width += 32;
    rows = font->cellHeight + 2;
    backup = malloc(rows * 320);
    right = x + width - 1;
    bottom = y + rows - 1;
    if (right > 319)
        right = 319;
    if (bottom > 199)
        bottom = 199;
    width = right - x + 1;
    CopySurfaceRect(surface, x, y, width, rows, backup, 0, 0);
    FillSurfaceRect(surface, x, y, right, bottom, color, NULL);
    DrawText(text, font, surface, x + 16, y + 1, NULL, 0);
    ShowSurface(surface);
    CopySurfaceRect(backup, 0, 0, width, rows, surface, x, y);
    getch();
    ShowSurface(surface);
    free(backup);
}

/* FUNCTION: HST 0x0006B965 */
void SetupMouseShape(int id, Sprite *sprites)
{
    if (sprites == NULL) {
        ShutdownGraphics();
        printf("error -- SetupMouseShape(1), empty sprite pointer\n");
        exit(1);
    }
    if (id >= sprites->countUnk) {
        ShutdownGraphics();
        printf("error -- SetupMouseShape(1), empty sprite pointer\n");
        exit(1);
    }
    g_mouseSprites = sprites;
    g_mouseId = id;
    g_mouseDirty = 1;
    g_mouseShown = 0;
    g_mouseWidth = g_mouseSprites[id].width;
    g_mouseHeight = g_mouseSprites[id].height;
}

/* FUNCTION: HST 0x0006B9E0 */
void ShowMouseCursor(void)
{
    g_mouseShown = 1;
    g_mouseDirty = 1;
}

/* FUNCTION: HST 0x0006B9FE */
void HideMouseCursor(void)
{
    if (g_mouseShown != 0) {
        g_mouseShown = 0;
        g_mouseDirty = 0;
        CopyPackedRectToScreen(g_cursorBackground, g_cursorBackWidth, g_cursorBackHeight, g_cursorBackX, g_cursorBackY);
    }
}

/* FUNCTION: HST 0x0006BA4C */
void ShapeCursor(int id)
{
    if (id >= g_mouseSprites->countUnk) {
        ShutdownGraphics();
        printf("error -- ShapeCursor(1), mouse id > total\n");
        exit(1);
    }
    g_mouseId = id;
    g_mouseWidth = g_mouseSprites[id].width;
    g_mouseHeight = g_mouseSprites[id].height;
    g_mouseDirty = 1;
}

/* FUNCTION: HST 0x0006BAA9 */
void SetMousePosition(int x, int y)
{
    union REGS regs;
    int scaledX;

    g_mouseX = x;
    g_mouseY = y;
    scaledX = x * g_mouseScale;
    regs.w.ax = 4;
    regs.w.cx = scaledX;
    regs.w.dx = y;
    HW_INT(0x33, &regs, &regs);
}

/* FUNCTION: HST 0x0006BAF3 */
void SetMouseBounds(int left, int top, int right, int bottom)
{
    union REGS regs;
    int scale;

    if (right >= 320)
        right = 319;
    if (bottom >= 200)
        bottom = 199;
    scale = g_mouseScale;
    left *= scale;
    right *= scale;
    regs.w.ax = 7;
    regs.w.cx = left;
    regs.w.dx = right;
    HW_INT(0x33, &regs, &regs);
    regs.w.ax = 8;
    regs.w.cx = top;
    regs.w.dx = bottom;
    HW_INT(0x33, &regs, &regs);
}

/* FUNCTION: HST 0x0006BB6D */
void DrawMouseCursor(char *surface)
{
    Rect *clip;
    int spriteY, spriteX;
    int x, y, drawWidth, drawHeight, width, height, left, top, maxX, maxY, temp;

    if (g_mouseShown == 0)
        return;
    if (g_mouseDirty == 0)
        return;
    g_mouseDirty = 0;
    x = g_mouseX;
    y = g_mouseY;
    /* PutSprite gets the position before the clip, because it clips the sprite itself. */
    spriteX = x;
    spriteY = y;
    width = g_mouseWidth;
    height = g_mouseHeight;
    clip = &g_defaultClipRect;
    if (x > clip->right)
        return;
    if (y > clip->bottom)
        return;
    drawWidth = width;
    drawHeight = height;
    if (x + width - 1 > clip->right)
        drawWidth = clip->right - x + 1;
    if (y + height - 1 > clip->bottom)
        drawHeight = clip->bottom - y + 1;
    if (x < clip->left) {
        drawWidth -= clip->left - x;
        x = clip->left;
        if (drawWidth < 0)
            return;
    }
    if (y < clip->top) {
        drawHeight -= clip->top - y;
        y = clip->top;
        if (drawHeight < 0)
            return;
    }
    g_cursorBackX = x;
    g_cursorBackY = y;
    g_cursorBackWidth = drawWidth;
    g_cursorBackHeight = drawHeight;
    CopyRectToBuffer(surface, g_cursorBackground, x, y, drawWidth, drawHeight);
    PutSprite(g_mouseId, g_mouseSprites, surface, spriteX, spriteY, NULL);
    left = g_lastCursorX;
    maxX = x;
    top = g_lastCursorY;
    maxY = y;
    if (g_copyToScreenFlag != 0) {
        CopySurfaceToScreen(surface);
    } else {
        if (maxX < left) {
            temp = left;
            left = maxX;
            maxX = temp;
        }
        if (maxY < top) {
            temp = top;
            top = maxY;
            maxY = temp;
        }
        CopySurfaceRectToScreen(surface, left, top, maxX - left + drawWidth, maxY - top + drawHeight, left, top);
    }
    CopyPackedRectToSurface(g_cursorBackground, drawWidth, drawHeight, surface, x, y, NULL);
    g_lastCursorX = x;
    g_lastCursorY = y;
    g_lastCursorWidth = drawWidth;
    g_lastCursorHeight = drawHeight;
}

/* FUNCTION: HST 0x0006BD37 */
void CopyRectToBuffer(char *surface, char *buffer, int x, int y, int width, int height)
{
    char *src;
    int row, col, stride;

    src = surface + x + ((y << 8) + (y << 6));
    stride = 320 - width;
    for (row = y; row < y + height; row++) {
        for (col = x; col < x + width; col++) {
            *buffer = *src;
            src++;
            buffer++;
        }
        src += stride;
    }
}

/* FUNCTION: HST 0x0006BD99 */
void SetVideoMode13h(void)
{
    union REGS in, out;

    in.w.ax = 0x13;
    HW_INT(0x10, &in, &out);
}

/* FUNCTION: HST 0x0006BDC5 */
void FlipVideoPages(void)
{
    char *front, *back;

    front = g_frontSurface;
    back = g_backSurface;
    g_frontSurface = back;
    g_backSurface = front;
    ShowSurface(back);
}

/* FUNCTION: HST 0x0006BDED */
void HoldPaletteUnk(void)
{
    g_paletteHoldUnk = 1;
}

/* FUNCTION: HST 0x0006BE02 */
void ReleasePaletteUnk(void)
{
    g_paletteHoldUnk = 0;
}

/* FUNCTION: HST 0x0006BE17 */
int ClearPaletteRangeFlagUnk(int slot)
{
    if (slot > 9)
        return 1;
    g_paletteCycles[slot].stateUnk = 0;
    return 0;
}

/* FUNCTION: HST 0x0006BE42 */
int SetPaletteRangeFlagUnk(int slot)
{
    if (slot > 9)
        return 1;
    g_paletteCycles[slot].stateUnk = 1;
    return 0;
}

/* FUNCTION: HST 0x0006BE6F */
int DefinePaletteRange(int slot, char *rgb, int flagsUnk, int firstColor, int lastColor)
{
    int temp;
    char *colors;

    if (slot < 0 || slot > 9)
        return 1;
    if (rgb == NULL)
        return 2;
    if (firstColor < 0 || firstColor > 256)
        return 3;
    if (lastColor < 0 || lastColor > 256)
        return 4;
    if (firstColor > lastColor) {
        temp = firstColor;
        firstColor = lastColor;
        lastColor = temp;
    }
    _disable();
    g_paletteCycles[slot].stepDelay = flagsUnk;
    g_paletteCycles[slot].firstIndex = firstColor;
    g_paletteCycles[slot].lastIndex = lastColor;
    g_paletteCycles[slot].rgbBase = rgb;
    g_paletteCycles[slot].stateUnk = -1;
    g_paletteCycles[slot].delayCounter = flagsUnk;
    colors = rgb + firstColor * 3;
    g_paletteCycles[slot].firstColorPtr = colors;
    colors = rgb + lastColor * 3;
    g_paletteCycles[slot].lastColorPtr = colors;
    g_paletteCycles[slot].shiftCount = lastColor - firstColor;
    _enable();
    return 0;
}

/* FUNCTION: HST 0x0006BF49 */
void RequestPaletteUpdate(void)
{
    g_paletteDirty = 1;
}

/* FUNCTION: HST 0x0006BF5E */
void ApplyDirtyPalette(void)
{
    int slot;
    char *colors;

    g_paletteDirty = 0;
    for (slot = 0; slot < 9; slot++) {
        if (g_paletteFades[slot].dirtyUnk != 0) {
            colors = g_paletteFades[slot].colorPtrUnk;
            HW_OUT(0x3C8, g_paletteFades[slot].dacIndex);
            while ((HW_IN(0x3DA) & 9) == 0)
                ;
            HW_OUT(0x3C9, *colors++);
            HW_OUT(0x3C9, *colors++);
            HW_OUT(0x3C9, *colors);
        }
    }
}

/* FUNCTION: HST 0x0006BFDF */
int ApplyPaletteEntry(int slot)
{
    char *colors;

    if (slot > 9)
        return 1;
    g_paletteFades[slot].dirtyUnk = 0;
    colors = g_paletteFades[slot].colorPtrUnk;
    HW_OUT(0x3C8, g_paletteFades[slot].dacIndex);
    while ((HW_IN(0x3DA) & 9) == 0)
        ;
    HW_OUT(0x3C9, *colors++);
    HW_OUT(0x3C9, *colors++);
    HW_OUT(0x3C9, *colors);
    return 0;
}

/* FUNCTION: HST 0x0006C05C */
int MarkPaletteEntryDirty(int slot)
{
    if (slot > 9)
        return 1;
    g_paletteFades[slot].dirtyUnk = 1;
    return 0;
}

/* FUNCTION: HST 0x0006C089 */
int DefinePaletteEntry(int slot, char *rgb, int flagsUnk, int firstColor, int lastColor)
{
    char *color;

    if (slot < 0 || slot > 9)
        return 1;
    if (rgb == NULL)
        return 2;
    if (firstColor < 0 || firstColor > 256)
        return 3;
    _disable();
    g_paletteFades[slot].stepDelay = flagsUnk;
    g_paletteFades[slot].dacIndex = firstColor;
    g_paletteFades[slot].rgbBase = rgb;
    g_paletteFades[slot].dirtyUnk = -1;
    g_paletteFades[slot].delayCounter = flagsUnk;
    color = rgb + firstColor * 3;
    g_paletteFades[slot].colorPtrUnk = color;
    g_paletteFades[slot].toggleUnk = 1;
    color = rgb + lastColor * 3;
    g_paletteFades[slot].altColorPtrUnk = color;
    g_paletteFades[slot].toggleUnk = 1;
    _enable();
    return 0;
}

/* FUNCTION: HST 0x0006C144 */
void MarkLockedCodeEndUnk(void)
{
}
