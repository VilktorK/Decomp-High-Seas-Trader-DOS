#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x000699F9 */
short ClipLineToRect(int *x1, int *y1, int *x2, int *y2, short left, short top, short right, short bottom)
{
    SideFlags flagsA, flagsB;
    short flagsTemp;
    short accept, reject;
    int temp;

    GetRectSideFlagsUnk(&flagsA, left, top, right, bottom, *x1, *y1);
    GetRectSideFlagsUnk(&flagsB, left, top, right, bottom, *x2, *y2);
    accept = (flagsA.word | flagsB.word) == 0;
    reject = (flagsA.word & flagsB.word) != 0;
    while (!reject && !accept) {
        if (flagsA.word == 0) {
            temp = *x1;
            *x1 = *x2;
            *x2 = temp;
            temp = *y1;
            *y1 = *y2;
            *y2 = temp;
            flagsTemp = flagsA.word;
            flagsA.word = flagsB.word;
            flagsB.word = flagsTemp;
        }
        if (flagsA.bits.left) {
            *y1 += (*y2 - *y1) * (left - *x1) / (*x2 - *x1);
            *x1 = left;
        } else if (flagsA.bits.top) {
            *x1 += (*x2 - *x1) * (top - *y1) / (*y2 - *y1);
            *y1 = top;
        } else if (flagsA.bits.right) {
            *y1 += (*y2 - *y1) * (right - *x1) / (*x2 - *x1);
            *x1 = right;
        } else if (flagsA.bits.bottom) {
            *x1 += (*x2 - *x1) * (bottom - *y1) / (*y2 - *y1);
            *y1 = bottom;
        }
        GetRectSideFlagsUnk(&flagsA, left, top, right, bottom, *x1, *y1);
        accept = (flagsA.word | flagsB.word) == 0;
        reject = (flagsA.word & flagsB.word) != 0;
    }
    return reject;
}

/* FUNCTION: HST 0x00069BE0 */
void DrawVgaLine(int x1, int y1, int x2, int y2, int color, Rect *clip)
{
    int incrStraight, incrDiag, step;
    int startX, startY, endX, endY;
    int major, minor, dx, dy, err, temp;
    short clipped;

    if (clip == NULL)
        clip = &g_defaultClipRect;
    startX = x1;
    startY = y1;
    endX = x2;
    endY = y2;
    clipped = ClipLineToRect(&startX, &startY, &endX, &endY, clip->left, clip->top, clip->right, clip->bottom);
    if (clipped == 1)
        return;
    x1 = startX;
    y1 = startY;
    x2 = endX;
    y2 = endY;
    if (labs(y2 - y1) > labs(x2 - x1)) {
        if (y1 > y2) {
            temp = x1;
            x1 = x2;
            x2 = temp;
            temp = y1;
            y1 = y2;
            y2 = temp;
        }
        if (x1 < x2)
            step = 1;
        else
            step = -1;
        dy = y2 - y1;
        dx = labs(x2 - x1);
        incrDiag = 2 * (dx - dy);
        incrStraight = 2 * dx;
        err = incrStraight - dy;
        minor = x1;
        PutScreenPixel(x1, y1, color);
        for (major = y1 + 1; major <= y2; major++) {
            if (err >= 0) {
                minor += step;
                err += incrDiag;
            } else {
                err += incrStraight;
            }
            PutScreenPixel(minor, major, color);
        }
    } else {
        if (x1 > x2) {
            temp = x1;
            x1 = x2;
            x2 = temp;
            temp = y1;
            y1 = y2;
            y2 = temp;
        }
        if (y2 > y1)
            step = 1;
        else
            step = -1;
        dx = x2 - x1;
        dy = labs(y2 - y1);
        incrDiag = 2 * (dy - dx);
        incrStraight = 2 * dy;
        err = incrStraight - dx;
        minor = y1;
        PutScreenPixel(x1, minor, color);
        for (major = x1 + 1; major <= x2; major++) {
            if (err >= 0) {
                minor += step;
                err += incrDiag;
            } else {
                err += incrStraight;
            }
            PutScreenPixel(major, minor, color);
        }
    }
}

/* FUNCTION: HST 0x00069DCB */
void FillVgaSpan(int y, int x1, int x2, int color)
{
    int offset;
    int count;
    int temp;

    if (x1 > x2) {
        temp = x1;
        x1 = x2;
        x2 = temp;
    }
    count = x2 - x1 + 1;
    offset = (y << 8) + (y << 6);
    memset(VGA_MEMORY + offset, color, count);
}

/* FUNCTION: HST 0x00069DFB */
void DrawVgaRectOutline(int x1, int y1, int x2, int y2, int color)
{
    DrawVgaLine(x1, y1, x2, y1, color, NULL);
    DrawVgaLine(x2, y1, x2, y2, color, NULL);
    DrawVgaLine(x1, y2, x2, y2, color, NULL);
    DrawVgaLine(x1, y1, x1, y2, color, NULL);
}

/* FUNCTION: HST 0x00069E6B */
void FillVgaRect(int x1, int y1, int x2, int y2, int color)
{
    int y;

    for (y = y1; y <= y2; y++)
        FillVgaSpan(y, x1, x2, color);
}

/* FUNCTION: HST 0x00069EA0 */
void PlotPixel(char *surface, int x, int y, int color, Rect *clip)
{
    int offset;
    char *pixels;

    if (surface == NULL)
        return;
    if (clip == NULL)
        clip = &g_defaultClipRect;
    if (x < clip->left || y < clip->top || x > clip->right || y > clip->bottom)
        return;
    offset = (y << 8) + (y << 6);
    pixels = surface + x;
    pixels[offset] = color;
}

/* FUNCTION: HST 0x00069EE4 */
void PlotOpaquePixel(char *surface, int x, int y, int color, Rect *clip)
{
    int offset;
    char *pixels;

    if (surface == NULL || color == 0)
        return;
    if (clip == NULL)
        clip = &g_defaultClipRect;
    if (x < clip->left || y < clip->top || x > clip->right || y > clip->bottom)
        return;
    offset = (y << 8) + (y << 6);
    pixels = surface + x;
    pixels[offset] = color;
}

/* FUNCTION: HST 0x00069F2C */
int GetPixel(char *surface, int x, int y)
{
    int offset;
    char *pixels;

    if (surface == NULL)
        return 0;
    offset = (y << 8) + (y << 6);
    pixels = surface + x;
    return pixels[offset];
}

/* FUNCTION: HST 0x00069F4D */
int CopyPixel(char *src, int srcX, int srcY, char *dst, int dstX, int dstY)
{
    if (src == NULL || dst == NULL)
        return 0;
    src = src + srcX + ((srcY << 8) + (srcY << 6));
    dst = dst + dstX + ((dstY << 8) + (dstY << 6));
    *dst = *src;
    return *src;
}

/* FUNCTION: HST 0x00069F95 */
int CopyOpaquePixel(char *src, int srcX, int srcY, char *dst, int dstX, int dstY)
{
    if (src == NULL || dst == NULL)
        return 0;
    src = src + srcX + ((srcY << 8) + (srcY << 6));
    if (*src == 0)
        return 0;
    dst = dst + dstX + ((dstY << 8) + (dstY << 6));
    *dst = *src;
    return *src;
}

/* FUNCTION: HST 0x00069FE2 */
void FillSurfaceSpan(char *surface, int y, int x1, int x2, int color, Rect *clip)
{
    int offset;
    int count;

    if (surface == NULL)
        return;
    if (clip == NULL)
        clip = &g_defaultClipRect;
    /* The original swaps through EDX, which holds y at entry, so y is overwritten when x1 > x2 (y gets the old x1).
       The swap goes through y here to keep that. FillSurfaceRect, the caller in this part, swaps x1 and x2 first. */
    if (x1 > x2) {
        y = x1;
        x1 = x2;
        x2 = y;
    }
    if (x1 < clip->left)
        x1 = clip->left;
    if (y < clip->top)
        return;
    if (x2 > clip->right)
        x2 = clip->right;
    if (y > clip->bottom)
        return;
    if (x1 > x2)
        return;
    count = x2 - x1 + 1;
    offset = (y << 8) + (y << 6);
    surface += x1;
    memset(surface + offset, color, count);
}

/* FUNCTION: HST 0x0006A04B */
void DrawSurfaceLine(char *surface, int x1, int y1, int x2, int y2, int color, Rect *clip)
{
    int incrStraight, incrDiag, step;
    int startX, startY, endX, endY;
    int major, minor, dx, dy, err, temp;
    short clipped;

    if (surface == NULL)
        return;
    if (clip == NULL)
        clip = &g_defaultClipRect;
    startX = x1;
    startY = y1;
    endX = x2;
    endY = y2;
    clipped = ClipLineToRect(&startX, &startY, &endX, &endY, clip->left, clip->top, clip->right, clip->bottom);
    if (clipped == 1)
        return;
    x1 = startX;
    y1 = startY;
    x2 = endX;
    y2 = endY;
    if (labs(y2 - y1) > labs(x2 - x1)) {
        if (y1 > y2) {
            temp = x1;
            x1 = x2;
            x2 = temp;
            temp = y1;
            y1 = y2;
            y2 = temp;
        }
        if (x1 < x2)
            step = 1;
        else
            step = -1;
        dy = y2 - y1;
        dx = labs(x2 - x1);
        incrDiag = 2 * (dx - dy);
        incrStraight = 2 * dx;
        err = incrStraight - dy;
        minor = x1;
        PlotPixel(surface, x1, y1, color, NULL);
        for (major = y1 + 1; major <= y2; major++) {
            if (err >= 0) {
                minor += step;
                err += incrDiag;
            } else {
                err += incrStraight;
            }
            PlotPixel(surface, minor, major, color, NULL);
        }
    } else {
        if (x1 > x2) {
            temp = x1;
            x1 = x2;
            x2 = temp;
            temp = y1;
            y1 = y2;
            y2 = temp;
        }
        if (y2 > y1)
            step = 1;
        else
            step = -1;
        dx = x2 - x1;
        dy = labs(y2 - y1);
        incrDiag = 2 * (dy - dx);
        incrStraight = 2 * dy;
        err = incrStraight - dx;
        minor = y1;
        PlotPixel(surface, x1, minor, color, NULL);
        for (major = x1 + 1; major <= x2; major++) {
            if (err >= 0) {
                minor += step;
                err += incrDiag;
            } else {
                err += incrStraight;
            }
            PlotPixel(surface, major, minor, color, NULL);
        }
    }
}

/* FUNCTION: HST 0x0006A251 */
void DrawSurfaceRectOutline(char *surface, int x1, int y1, int x2, int y2, int color, Rect *clip)
{
    int temp;

    if (surface == NULL)
        return;
    if (clip == NULL)
        clip = &g_defaultClipRect;
    if (x1 > x2) {
        temp = x1;
        x1 = x2;
        x2 = temp;
    }
    if (y1 > y2) {
        temp = y1;
        y1 = y2;
        y2 = temp;
    }
    if (x1 < clip->left)
        x1 = clip->left;
    if (y1 < clip->top)
        y1 = clip->top;
    if (x2 > clip->right)
        x2 = clip->right;
    if (y2 > clip->bottom)
        y2 = clip->bottom;
    if (x1 > x2 || y1 > y2)
        return;
    DrawSurfaceLine(surface, x1, y1, x2, y1, color, NULL);
    DrawSurfaceLine(surface, x2, y1, x2, y2, color, NULL);
    DrawSurfaceLine(surface, x2, y2, x1, y2, color, NULL);
    DrawSurfaceLine(surface, x1, y1, x1, y2, color, NULL);
}

/* FUNCTION: HST 0x0006A340 */
void FillSurfaceRect(char *surface, int x1, int y1, int x2, int y2, int color, Rect *clip)
{
  int temp;
  if (x1 > x2)
  {
    temp = x1;
    x1 = x2;
    x2 = temp;
  }
  if (y1 > y2)
  {
    temp = y1;
    y1 = y2;
    y2 = temp;
  }
  for (temp = y1; temp <= y2; temp++)
    FillSurfaceSpan(surface, temp, x1, x2, color, clip);

}

/* FUNCTION: HST 0x0006A393 */
int MeasureGlyphAdvance(int charCode, char *glyph, int cellWidth, int cellHeight)
{
    int advance, row, col, rightmost, stride;

    if (charCode == 0x20)
        return cellWidth / 4 + 1;
    stride = 320 - cellWidth;
    advance = 0;
    for (row = 0; row < cellHeight; row++) {
        rightmost = 0;
        for (col = 0; col < cellWidth; col++) {
            if (*glyph != 0)
                rightmost = col;
            glyph++;
        }
        if (rightmost > advance)
            advance = rightmost;
        glyph += stride;
    }
    advance += 2;
    if (advance > cellWidth)
        advance = cellWidth;
    return advance;
}

/* FUNCTION: HST 0x0006A403 */
FontTable *CreateFont(char *surface, int y, int cellWidth, int cellHeight)
{
    FontTable *font;
    char *glyph;
    int code, remaining, rowStep;

    font = malloc(sizeof(FontTable));
    if (font == NULL)
        return NULL;
    font->cellWidth = cellWidth;
    font->cellHeight = cellHeight;
    surface = surface + ((y << 8) + (y << 6));
    for (code = 0; code < 32; code++)
        font->glyph[code] = NULL;
    rowStep = (cellHeight << 8) + (cellHeight << 6);
    remaining = 320;
    glyph = surface;
    for (code = 0x20; code <= 0x7E; code++) {
        font->advance[code] = MeasureGlyphAdvance(code, glyph, cellWidth, cellHeight);
        font->glyph[code] = glyph;
        remaining -= cellWidth;
        if (cellWidth > remaining) {
            surface += rowStep;
            glyph = surface;
            remaining = 320;
        } else {
            glyph += cellWidth;
        }
    }
    return font;
}

/* FUNCTION: HST 0x0006A4DC */
int MeasureTrimmedGlyphAdvance(int charCode, char *glyph, int cellWidth, int cellHeight, int trimTop, int trimBottom)
{
    int advance, row, col, rightmost, stride;

    if (charCode == 0x20)
        return cellWidth / 4 + 1;
    stride = 320 - cellWidth;
    advance = 0;
    cellHeight -= trimBottom;
    for (row = trimTop; row < cellHeight; row++) {
        rightmost = 0;
        for (col = 0; col < cellWidth; col++) {
            if (*glyph != 0)
                rightmost = col;
            glyph++;
        }
        if (rightmost > advance)
            advance = rightmost;
        glyph += stride;
    }
    advance++;
    if (advance > cellWidth)
        advance = cellWidth;
    return advance;
}

/* FUNCTION: HST 0x0006A551 */
FontTable *CreateTrimmedFont(char *surface, int y, int cellWidth, int cellHeight, int trimTop, int trimBottom)
{
    FontTable *font;
    char *glyph;
    int code, remaining, rowStep;

    font = malloc(sizeof(FontTable));
    if (font == NULL)
        return NULL;
    font->cellWidth = cellWidth;
    font->cellHeight = cellHeight;
    surface = surface + ((y << 8) + (y << 6));
    for (code = 0; code < 32; code++)
        font->glyph[code] = NULL;
    rowStep = (cellHeight << 8) + (cellHeight << 6);
    remaining = 320;
    glyph = surface;
    for (code = 0x20; code <= 0x7E; code++) {
        if (code == 0x54)
            font->advance[code] = MeasureGlyphAdvance(code, glyph, cellWidth, cellHeight);
        else
            font->advance[code] = MeasureTrimmedGlyphAdvance(code, glyph, cellWidth, cellHeight, trimTop, trimBottom);
        if (code == 0x69 || code == 0x6A)
            font->advance[code]--;
        font->glyph[code] = glyph;
        remaining -= cellWidth;
        if (cellWidth > remaining) {
            surface += rowStep;
            glyph = surface;
            remaining = 320;
        } else {
            glyph += cellWidth;
        }
    }
    return font;
}

/* FUNCTION: HST 0x0006A671 */
int MeasureTextWidth(char *text, FontTable *font)
{
    char c;
    int width;

    if (text == NULL || font == NULL)
        return 0;
    width = 0;
    for (;;) {
        c = *text;
        text++;
        if (c == 0)
            break;
        if (c == 'f')
            width--;
        if (c == 'j')
            width--;
        if (c == 'y')
            width--;
        width += font->advance[c];
        if (c == 'f')
            width--;
    }
    return width;
}

/* FUNCTION: HST 0x0006A6BE */
int DrawText(char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap)
{
    char c;
    char *pixels;

    if (text == NULL || font == NULL || surface == NULL)
        return 1;
    if (clip != (Rect *)-1) {
        if (clip == NULL)
            clip = &g_defaultClipRect;
        if (x + font->cellWidth - 1 > clip->right) {
            x = clip->left;
            y += font->cellHeight;
        }
        if (y < clip->top)
            return 2;
        if (y + font->cellHeight - 1 > clip->bottom)
            return 3;
        if (clip->bottom < y)
            return 4;
        if (x < clip->left) {
            while (*text != 0) {
                x += font->cellWidth;
                text++;
                if (x > clip->left)
                    break;
            }
            if (*text == 0)
                return 5;
        }
    }
    pixels = surface + x + ((y << 8) + (y << 6));
    c = *text;
    text++;
    while (c != 0) {
        if (c == 'f' && x > 2) {
            x--;
            pixels--;
        }
        if (c == 'j' && x > 2) {
            x--;
            pixels--;
        }
        if (c == 'y' && x > 2) {
            x--;
            pixels--;
        }
        BlitGlyph(font->glyph[c], font->cellWidth, font->cellHeight, pixels);
        x += font->advance[c];
        pixels += font->advance[c];
        if (c == 'f' && x > 2) {
            x--;
            pixels--;
        }
        c = *text;
        text++;
        if (x + font->advance[c] - 1 > clip->right) {
            if (wrap == 0)
                return 6;
            x = clip->left;
            y += font->cellHeight;
            pixels = surface + x + ((y << 8) + (y << 6));
            if (y + font->cellHeight - 1 > clip->bottom)
                return 7;
        }
    }
    return 0;
}

/* FUNCTION: HST 0x0006A89D */
int BlitGlyph(char *glyph, int width, int height, char *dst)
{
    int row, col, rows, stride;

    rows = height;
    if (glyph == NULL)
        return 0;
    stride = 320 - width;
    for (row = 0; row < rows; row++) {
        for (col = 0; col < width; col++) {
            if (*glyph != 0)
                *dst = *glyph;
            dst++;
            glyph++;
        }
        dst += stride;
        glyph += stride;
    }
    return width;
}

/* FUNCTION: HST 0x0006A8E9 */
int DrawTextHighlightUnk(int highlightIndex, int highlightColor, int textColor, char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap)
{
    char c;
    char *pixels;

    if (text == NULL || font == NULL || surface == NULL)
        return 1;
    if (clip == NULL)
        clip = &g_defaultClipRect;
    if (x + font->cellWidth - 1 > clip->right) {
        x = clip->left;
        y += font->cellHeight;
    }
    if (y < clip->top)
        return 2;
    if (y + font->cellHeight - 1 > clip->bottom)
        return 3;
    if (clip->bottom < y)
        return 4;
    if (x < clip->left) {
        while (*text != 0) {
            x += font->cellWidth;
            text++;
            if (x > clip->left)
                break;
        }
        if (*text == 0)
            return 5;
    }
    pixels = surface + x + ((y << 8) + (y << 6));
    c = *text;
    text++;
    while (c != 0) {
        if (highlightIndex == 0)
            DrawGlyphInColor(highlightColor, font->glyph[c], font->advance[c], font->cellHeight, pixels);
        else
            DrawGlyphInColor(textColor, font->glyph[c], font->advance[c], font->cellHeight, pixels);
        highlightIndex--;
        x += font->advance[c];
        pixels += font->advance[c];
        c = *text;
        text++;
        if (x + font->advance[c] - 1 > clip->right) {
            if (wrap == 0)
                return 6;
            x = clip->left;
            y += font->cellHeight;
            pixels = surface + x + ((y << 8) + (y << 6));
            if (y + font->cellHeight - 1 > clip->bottom)
                return 7;
        }
    }
    return 0;
}

/* FUNCTION: HST 0x0006AAC1 */
int DrawTextInColor(int color, char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap)
{
    char c;
    char *pixels;

    if (text == NULL || font == NULL || surface == NULL)
        return 1;
    if (clip == NULL)
        clip = &g_defaultClipRect;
    if (x + font->cellWidth - 1 > clip->right) {
        x = clip->left;
        y += font->cellHeight;
    }
    if (y < clip->top)
        return 2;
    if (y + font->cellHeight - 1 > clip->bottom)
        return 3;
    if (clip->bottom < y)
        return 4;
    if (x < clip->left) {
        while (*text != 0) {
            x += font->cellWidth;
            text++;
            if (x > clip->left)
                break;
        }
        if (*text == 0)
            return 5;
    }
    pixels = surface + x + ((y << 8) + (y << 6));
    c = *text;
    text++;
    while (c != 0) {
        DrawGlyphInColor(color, font->glyph[c], font->advance[c], font->cellHeight, pixels);
        x += font->advance[c];
        pixels += font->advance[c];
        c = *text;
        text++;
        if (x + font->advance[c] - 1 > clip->right) {
            if (wrap == 0)
                return 6;
            x = clip->left;
            y += font->cellHeight;
            pixels = surface + x + ((y << 8) + (y << 6));
            if (y + font->cellHeight - 1 > clip->bottom)
                return 7;
        }
    }
    return 0;
}

/* FUNCTION: HST 0x0006AC5B */
int DrawGlyphInColor(int color, char *glyph, int width, int height, char *dst)
{
    int row, col, stride;

    if (glyph == NULL)
        return 0;
    stride = 320 - width;
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            if (*glyph != 0)
                *dst = color;
            dst++;
            glyph++;
        }
        dst += stride;
        glyph += stride;
    }
    return width;
}

/* FUNCTION: HST 0x0006ACB3 */
Sprite *CreateSpriteList(int count, char *surface, int y, int cellWidth, int cellHeight, int transparent, int originX, int originY)
{
    Sprite *sprites;
    char *pixels;
    int i;
    int remaining;
    int sheetX;
    int sheetY;
    int rowStep;

    sprites = malloc(count * sizeof(Sprite));
    if (sprites == NULL)
        return NULL;
    sheetX = 0;
    sheetY = y;
    surface += (y << 8) + (y << 6);
    rowStep = (cellHeight << 8) + (cellHeight << 6);
    remaining = 320;
    pixels = surface;
    for (i = 0; i < count; i++) {
        sprites[i].sheetX = sheetX;
        sprites[i].sheetY = sheetY;
        sprites[i].width = cellWidth;
        sprites[i].height = cellHeight;
        sprites[i].transparent = transparent;
        sprites[i].originX = originX;
        sprites[i].originY = originY;
        sprites[i].countUnk = count;
        sprites[i].pixels = pixels;
        remaining -= cellWidth;
        if (remaining < cellWidth) {
            surface += rowStep;
            pixels = surface;
            remaining = 320;
            sheetX = 0;
            sheetY += cellHeight;
        } else {
            pixels += cellWidth;
            sheetX += cellWidth;
        }
    }
    return sprites;
}
