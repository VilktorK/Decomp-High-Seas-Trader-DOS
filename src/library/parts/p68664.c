#include <conio.h>
#include <i86.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"
#include "disk.h"

/* FUNCTION: HST 0x00068664 */
void WritePcxScanLine(char *line, FILE *file, int length)
{
    int start, run;

    start = 0;
    do {
        run = 0;
        while (line[start + run] == line[start + run + 1] && start + run < length && run < 63)
            run++;
        if (run > 0) {
            fputc(0xC0 | run, file);
            fputc(line[start], file);
            start += run;
        } else {
            if ((line[start] & 0xC0) == 0xC0)
                fputc(0xC1, file);
            fputc(line[start], file);
            start++;
        }
    } while (start < length);
}

/* FUNCTION: HST 0x000686EF */
int SaveScreenToPcx(char *fileName, char *palette)
{
    PcxHeader header;
    FILE *file;
    char *line;
    char *colors;
    int x, y, i;

    file = fopen(fileName, "wb");
    if (file == NULL) {
        ShutdownGraphics();
        printf("error -- PCX file <%s> could not be created. \n", fileName);
        exit(1);
    }
    line = malloc(320);
    if (line == NULL)
        return 1;
    colors = malloc(768);
    if (colors == NULL)
        return 2;
    memset(&header, 0, sizeof(header));
    header.manufacturer = 10;
    header.version = 5;
    header.encoding = 1;
    header.bitsPerPixel = 8;
    header.xMin = 0;
    header.yMin = 0;
    header.xMax = 319;
    header.yMax = 199;
    header.hRes = 320;
    header.vRes = 200;
    header.planes = 1;
    header.bytesPerLine = 320;
    DISK_WRITE_RECORD(&header, 1, sizeof(header), file, PcxHeader);
    for (y = 0; y < 200; y++) {
        for (x = 0; x < 320; x++)
            line[x] = GetScreenPixel(x, y);
        WritePcxScanLine(line, file, 320);
    }
    fputc(12, file);
    if (palette != NULL) {
        for (i = 0; i < 768; i++)
            colors[i] = (palette[i] * 255) / 63;
    } else {
        for (i = 0; i < 768; i++)
            colors[i] = (g_defaultPalette[i] * 255) / 63;
    }
    DISK_WRITE8(colors, 768, 1, file);
    fclose(file);
    free(colors);
    free(line);
    return 0;
}

/* FUNCTION: HST 0x000688A5 */
int InstallInterruptHandlers(void)
{
    int i;

    g_frontSurface = AllocSurface();
    g_backSurface = AllocSurface();
    g_oldTimerVector = HW_GET_VECTOR(0x1C);
    HW_SET_VECTOR(0x1C, HandleTimerInterrupt);
    g_paletteHoldUnk = 0;
    g_paletteDirty = 0;
    for (i = 0; i < 10; i++) {
        g_paletteCycles[i].stateUnk = 0;
        g_paletteFades[i].dirtyUnk = 0;
    }
    g_oldKeyboardVector = HW_GET_VECTOR(9);
    HW_SET_VECTOR(9, HandleKeyboardInterrupt);
    return 0;
}

/* FUNCTION: HST 0x00068945 */
void ShutdownGraphics(void)
{
    union REGS in, out;

    free(g_frontSurface);
    free(g_backSurface);
    HW_SET_VECTOR(0x1C, g_oldTimerVector);
    HW_SET_VECTOR(9, g_oldKeyboardVector);
    in.w.ax = 0;
    HW_INT(0x33, &in, &out);
    in.w.ax = 3;
    HW_INT(0x10, &in, &in);
}

/* FUNCTION: HST 0x000689CE */
int InitMouse(void)
{
    union REGS out, in;
    struct SREGS sregs;
    int found;

    HW_SEGREAD(&sregs);
    in.w.ax = 0;
    HW_INT(0x33, &in, &out);
    if (!(found = (out.w.ax == 0xFFFF))) {
        printf("error -- Mouse NOT installed...\n");
        exit(1);
    }
    in.w.ax = 7;
    in.w.cx = 0;
    in.w.dx = 639;
    HW_INT(0x33, &in, &in);
    in.w.ax = 8;
    in.w.cx = 0;
    in.w.dx = 199;
    HW_INT(0x33, &in, &in);
    in.w.ax = 4;
    in.w.cx = 320;
    in.w.dx = 100;
    HW_INT(0x33, &in, &in);
    g_mouseHandlerBusy = 0;
    g_mouseX = 320;
    g_mouseY = 100;
    in.w.ax = 3;
    HW_INT(0x33, &in, &in);
    g_mouseScale = in.w.cx / 160;
    if (g_mouseScale == 0)
        g_mouseScale = 1;
    g_mouseX = 160;
    if (!LockMemoryRegion(&g_mouseEventMask, 0x52)
        || !LockMemoryRegion(MarkLockedCodeStartUnk, (char *)MarkLockedCodeEndUnk - (char *)MarkLockedCodeStartUnk)) {
        printf("error -- mouse lock_region failed\n");
        exit(1);
    }
    in.w.ax = 0xC;
    in.w.cx = 0x1F;
    in.x.edx = HW_HANDLER_OFFSET(HandleMouseEvent);
    sregs.es = HW_HANDLER_SEGMENT(HandleMouseEvent);
    HW_INTX(0x33, &in, &out, &sregs);
    return 0;
}

/* FUNCTION: HST 0x00068B73 */
int LockMemoryRegion(void *address, unsigned int size)
{
    union REGS regs;
    unsigned int linear;

    linear = HW_LINEAR(address);
    regs.w.ax = 0x600;
    regs.w.bx = (unsigned short)(linear >> 16);
    regs.w.cx = (unsigned short)linear;
    regs.w.si = (unsigned short)(size >> 16);
    regs.w.di = (unsigned short)size;
    HW_INT(0x31, &regs, &regs);
    return regs.x.cflag == 0;
}

/* FUNCTION: HST 0x00068BC5 */
void SetVesa640x480Mode(void)
{
    union REGS regs;

    regs.w.ax = 0x4F02;
    regs.w.bx = 0x101;
    HW_INT(0x10, &regs, &regs);
}

/* FUNCTION: HST 0x00068BF5 */
void SetTextMode(void)
{
    union REGS regs;

    regs.w.ax = 3;
    HW_INT(0x10, &regs, &regs);
}

/* FUNCTION: HST 0x00068C0C */
void SetVesaBank(short bank)
{
    union REGS regs;

    if (bank != g_vesaBank) {
        bank &= 0x7FFF;
        g_vesaBank = bank;
        regs.w.ax = 0x4F05;
        regs.w.bx = 0;
        regs.w.dx = bank;
        HW_INT(0x10, &regs, &regs);
    }
}

/* FUNCTION: HST 0x00068C55 */
void FadeInPalette(char *palette, int waitTicks)
{
    int i, step;

    for (i = 0; i < 768; i++)
        g_fadeInRawPalette[i] = palette[i] - 63;
    for (step = 0; step < 63; step++) {
        HW_PACE(1550, 0);
        for (i = 0; i < 768; i++) {
            g_fadeInPalette[i] = ++g_fadeInRawPalette[i];
            if (g_fadeInPalette[i] < 0)
                g_fadeInPalette[i] = 0;
        }
        delay(waitTicks);
        SetVgaPalette(g_fadeInPalette);
    }
}

/* FUNCTION: HST 0x00068CC3 */
void FadeOutPalette(int waitTicks)
{
    union REGS regs;
    char *palette = (char *)g_currentPalette;
    short step, color, part;

    while (!(HW_IN(0x3DA) & 8))
        ;
    _disable();
    HW_IN(0x3DA);
    HW_OUT(0x3C0, 0x14);
    HW_OUT(0x3C0, 0);
    HW_OUT(0x3C0, 0x20);
    _enable();
    regs.w.ax = 0x1017;
    regs.w.bx = 0;
    regs.w.cx = 256;
    regs.x.edx = HW_LINEAR(palette);
    HW_INT(0x10, &regs, &regs);
    for (step = 0; step < 64; step++) {
        HW_PACE(1750, 0);
        for (color = 0; color < 256; color++)
            for (part = 0; part < 3; part++)
                if (g_currentPalette[color][part] > 0)
                    g_currentPalette[color][part]--;
        SetVgaPalette(palette);
        delay(waitTicks);
    }
}

/* FUNCTION: HST 0x00068DB2 */
void SetVgaPalette(char *palette)
{
    int i;

    HW_OUT(0x3C6, 0xFF);
    for (i = 0; i < 256; i++) {
        HW_OUT(0x3C8, i);
        HW_OUT(0x3C9, *palette++);
        HW_OUT(0x3C9, *palette++);
        HW_OUT(0x3C9, *palette++);
    }
}

/* FUNCTION: HST 0x00068E15 */
char *AllocSurface(void)
{
    char *surface;

    surface = malloc(64000);
    if (surface == NULL) {
        puts("Unable to allocate memory 320x200");
        exit(-1);
    }
    return surface;
}

/* FUNCTION: HST 0x00068E40 */
char *AllocBufr1Surface(void)
{
    char *surface;

    surface = malloc(64000);
    if (surface == NULL) {
        puts("Unable to allocate bufr1");
        exit(-1);
    }
    return surface;
}

/* FUNCTION: HST 0x00068E62 */
int LoadRawSurface(char *surface, char *fileName)
{
    FILE *file;

    if (surface == NULL)
        return 1;
    file = fopen(fileName, "rb");
    if (file == NULL) {
        printf("Error opening file -- %s", fileName);
        exit(-1);
    }
    DISK_READ8(surface, 64000, 1, file);
    fclose(file);
    return 0;
}

/* FUNCTION: HST 0x00068ECA */
void CopySurface(char *source, char *dest)
{
    if (source != NULL && dest != NULL)
        memcpy(dest, source, 64000);
}

/* FUNCTION: HST 0x00068EEF */
void ShowSurface(char *surface)
{
    if (g_mouseShown != 0) {
        g_mouseDirty = 1;
        g_copyToScreenFlag = 1;
        DrawMouseCursor(surface);
        g_copyToScreenFlag = 0;
        return;
    }
    CopySurfaceToScreen(surface);
}

/* FUNCTION: HST 0x00068F2C */
void CopySurfaceToScreen(char *surface)
{
    memcpy(VGA_MEMORY, surface, 64000);
}

/* FUNCTION: HST 0x00068F4C */
int LoadPaletteFile(char *palette, char *fileName)
{
    char path[128];
    FILE *file;

    sprintf(path, "pals\\%s", fileName);
    if (palette == NULL) {
        free(path);
        return 1;
    }
    file = fopen(path, "rb");
    if (file == NULL) {
        printf("Error opening file -- %s", path);
        exit(-1);
    }
    DISK_READ8(palette, 768, 1, file);
    fclose(file);
    return 0;
}

/* FUNCTION: HST 0x00068FC6 */
int CopySurfaceRectToScreen(char *surface, int surfaceX, int surfaceY, int width, int height, int screenX, int screenY)
{
    char *src;
    char *dst;
    int row;

    if (surface == NULL)
        return 1;
    if (surfaceX + width > 320)
        width = 320 - surfaceX;
    if (screenX + width > 320)
        width = 320 - screenX;
    if (surfaceY + height > 200)
        height = 200 - surfaceY;
    if (screenY + height > 200)
        height = 200 - screenY;
    src = surface + surfaceX + ((surfaceY << 8) + (surfaceY << 6));
    dst = VGA_MEMORY + screenX + ((screenY << 8) + (screenY << 6));
    for (row = 0; row < height; row++) {
        memcpy(dst, src, width);
        src += 320;
        dst += 320;
    }
    return 0;
}

/* FUNCTION: HST 0x00069089 */
int CopyScreenRectToSurface(int screenX, int screenY, int width, int height, char *surface, int surfaceX, int surfaceY)
{
    char *dst;
    char *src;
    int row;

    if (surface == NULL)
        return 1;
    if (surfaceX + width > 320)
        width = 320 - surfaceX;
    if (screenX + width > 320)
        width = 320 - screenX;
    if (surfaceY + height > 200)
        height = 200 - surfaceY;
    if (screenY + height > 200)
        height = 200 - screenY;
    dst = surface + surfaceX + ((surfaceY << 8) + (surfaceY << 6));
    src = VGA_MEMORY + screenX + ((screenY << 8) + (screenY << 6));
    for (row = 0; row < height; row++) {
        memcpy(dst, src, width);
        dst += 320;
        src += 320;
    }
    return 0;
}

/* FUNCTION: HST 0x00069159 */
int CopySurfaceRectToScreenTransparent(char *surface, int surfaceX, int surfaceY, int width, int height, int screenX, int screenY)
{
    char *src;
    char *dst;
    int col;
    int row;

    if (surface == NULL)
        return 1;
    if (surfaceX + width > 320)
        width = 320 - surfaceX;
    if (screenX + width > 320)
        width = 320 - screenX;
    if (surfaceY + height > 200)
        height = 200 - surfaceY;
    if (screenY + height > 200)
        height = 200 - screenY;
    src = surface + surfaceX + ((surfaceY << 8) + (surfaceY << 6));
    dst = VGA_MEMORY + screenX + ((screenY << 8) + (screenY << 6));
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            if (*src != 0)
                *dst = *src;
            dst++;
            src++;
        }
        src += 320;
        dst += 320;
    }
    return 0;
}

/* FUNCTION: HST 0x00069222 */
int CopyScreenRectToSurfaceTransparent(int screenX, int screenY, int width, int height, char *surface, int surfaceX, int surfaceY)
{
    char *dst;
    char *src;
    int col;
    int row;

    if (surface == NULL)
        return 1;
    if (surfaceX + width > 320)
        width = 320 - surfaceX;
    if (screenX + width > 320)
        width = 320 - screenX;
    if (surfaceY + height > 200)
        height = 200 - surfaceY;
    if (screenY + height > 200)
        height = 200 - screenY;
    dst = surface + surfaceX + ((surfaceY << 8) + (surfaceY << 6));
    src = VGA_MEMORY + screenX + ((screenY << 8) + (screenY << 6));
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            if (*src != 0)
                *dst = *src;
            src++;
            dst++;
        }
        dst += 320;
        src += 320;
    }
    return 0;
}

/* FUNCTION: HST 0x000692ED */
int CopySurfaceRectTransparent(char *source, int sourceX, int sourceY, int width, int height, char *dest, int destX, int destY)
{
    char *srcPixel;
    char *src;
    char *dst;
    char *dstPixel;
    char pixel;
    int row;
    int col;

    if (source == NULL || dest == NULL)
        return 1;
    if (sourceX + width > 320)
        width = 320 - sourceX;
    if (destX + width > 320)
        width = 320 - destX;
    if (sourceY + height > 200)
        height = 200 - sourceY;
    if (destY + height > 200)
        height = 200 - destY;
    src = source + sourceX + ((sourceY << 8) + (sourceY << 6));
    dst = dest + destX + ((destY << 8) + (destY << 6));
    for (row = 0; row < height; row++) {
        srcPixel = src;
        dstPixel = dst;
        for (col = 0; col < width; col++) {
            pixel = *srcPixel;
            if (pixel != 0)
                *dstPixel = pixel;
            dstPixel++;
            srcPixel++;
        }
        src += 320;
        dst += 320;
    }
    return 0;
}

/* FUNCTION: HST 0x000693D2 */
int CopySurfaceRect(char *source, int sourceX, int sourceY, int width, int height, char *dest, int destX, int destY)
{
    char *dst;
    char *src;
    int offset;
    int row;

    if (source == NULL || dest == NULL)
        return 1;
    if (sourceX + width > 320) {
        width = 320;
        width -= sourceX;
    }
    if (destX + width > 320) {
        width = 320;
        width -= destX;
    }
    if (sourceY + height > 200) {
        height = 200;
        height -= sourceY;
    }
    if (destY + height > 200) {
        height = 200;
        height -= destY;
    }
    src = source + sourceX + ((sourceY << 8) + (sourceY << 6));
    offset = (destY << 8) + (destY << 6);
    dst = dest + destX + offset;
    for (row = 0; row < height; row++) {
        memcpy(dst, src, width);
        src += 320;
        dst += 320;
    }
    return 0;
}

/* FUNCTION: HST 0x0006949C */
void PutScreenPixel(int x, int y, int color)
{
    int offset;
    char *pixels;

    offset = (y << 8) + (y << 6);
    pixels = VGA_MEMORY + x;
    pixels[offset] = color;
}

/* FUNCTION: HST 0x000694BB */
void PutScreenPixelTransparent(int x, int y, int color)
{
    int offset;
    char *pixels;

    if (color != 0) {
        offset = (y << 8) + (y << 6);
        pixels = VGA_MEMORY + x;
        pixels[offset] = color;
    }
}

/* FUNCTION: HST 0x000694DE */
int GetScreenPixel(int x, int y)
{
    int offset;
    char *pixels;

    offset = (y << 8) + (y << 6);
    pixels = VGA_MEMORY + x;
    return pixels[offset];
}

/* FUNCTION: HST 0x000694FE */
int CopyPackedRectToScreenTransparent(char *packed, int width, int height, int x, int y)
{
    int top;
    char *dst;
    int row;
    int col;
    char *src;

    top = y;
    if (packed == NULL)
        return 1;
    src = packed;
    if (x + width > 320)
        width = 320 - x;
    if (top + height > 200)
        height = 200 - top;
    dst = VGA_MEMORY + x + ((top << 8) + (top << 6));
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            if (*src != 0)
                *dst = *src;
            src++;
            dst++;
        }
        dst += 320;
    }
    return 0;
}

/* FUNCTION: HST 0x00069580 */
int CopyPackedRectToScreen(char *packed, int width, int height, int x, int y)
{
    char *dst;
    int row;

    if (packed == NULL)
        return 1;
    if (x + width > 320)
        width = 320 - x;
    if (y + height > 200)
        height = 200 - y;
    y = (y << 8) + (y << 6);
    dst = VGA_MEMORY + x + y;
    for (row = 0; row < height; row++) {
        memcpy(dst, packed, width);
        packed += width;
        dst += 320;
    }
    return 0;
}

/* FUNCTION: HST 0x00069609 */
int CopyPackedRectToSurface(char *packed, int width, int height, char *surface, int x, int y, Rect *clip)
{
    char *dst;
    int rows, clipped, visible, leftSkip, topSkip, rowSkip, row;

    if (packed == NULL || surface == NULL)
        return 1;
    if (clip == (Rect *)-1) {
        clipped = 0;
    } else {
        if (clip == NULL)
            clip = &g_defaultClipRect;
        dst = surface + x + ((y << 8) + (y << 6));
        clipped = 0;
        if (x > clip->right || y > clip->bottom)
            return 1;
        leftSkip = 0;
        topSkip = 0;
        visible = width;
        rows = height;
        if (x + width - 1 > clip->right) {
            clipped = 1;
            visible = clip->right - x + 1;
        }
        if (y + height - 1 > clip->bottom) {
            clipped = 1;
            rows = clip->bottom - y + 1;
        }
        if (x < clip->left) {
            clipped = 1;
            leftSkip = clip->left - x;
            visible -= leftSkip;
            if (visible < 0) {
outside:    /* shared exit: also for a rectangle above the clip rectangle */
                return 2;
            }
        }
        if (y < clip->top) {
            clipped = 2;
            topSkip = clip->top - y;
            rows -= topSkip;
            if (rows < 0)
                goto outside;
        }
    }
    if (clipped == 0) {
        for (row = 0; row < height; row++) {
            memcpy(dst, packed, width);
            packed += width;
            dst += 320;
        }
        return 0;
    }
    if (clipped == 1) {
        rowSkip = width - visible;
        packed += leftSkip;
        for (row = 0; row < rows; row++) {
            memcpy(dst, packed, visible);
            dst += 320;
            packed += rowSkip;
        }
        return 0;
    }
    rowSkip = width - visible;
    packed += topSkip * width + leftSkip;
    for (row = 0; row < rows; row++) {
        memcpy(dst, packed, visible);
        dst += 320;
        packed += rowSkip;
    }
    return 0;
}

/* FUNCTION: HST 0x000697A1 */
int CopyPackedRectToSurfaceTransparent(char *packed, int width, int height, char *surface, int x, int y, Rect *clip)
{
    char *dst;
    int clipped, visible, rows, leftSkip, topSkip, rowSkip, row, col;

    if (packed == NULL || surface == NULL)
        return 1;
    if (clip == (Rect *)-1) {
        clipped = 0;
    } else {
        if (clip == NULL)
            clip = &g_defaultClipRect;
        clipped = 0;
        if (x > clip->right || y > clip->bottom)
            return 1;
        leftSkip = 0;
        topSkip = 0;
        visible = width;
        rows = height;
        if (x + width - 1 > clip->right) {
            clipped = 1;
            visible = clip->right - x + 1;
        }
        if (y + height - 1 > clip->bottom) {
            clipped = 1;
            rows = clip->bottom - y + 1;
        }
        if (x < clip->left) {
            clipped = 1;
            leftSkip = clip->left - x;
            visible -= leftSkip;
            x = clip->left;
            if (visible < 0) {
outside:    /* shared exit: also for a rectangle above the clip rectangle */
                return 2;
            }
        }
        if (y < clip->top) {
            clipped = 2;
            topSkip = clip->top - y;
            rows -= topSkip;
            y = clip->top;
            if (rows < 0)
                goto outside;
        }
    }
    dst = surface + x + ((y << 8) + (y << 6));
    if (clipped == 0) {
        for (row = 0; row < height; row++) {
            surface = dst;
            for (col = 0; col < width; col++) {
                if (*packed != 0)
                    *surface = *packed;
                surface++;
                packed++;
            }
            dst += 320;
        }
        return 0;
    }
    if (clipped == 1) {
        rowSkip = width - visible;
        packed += leftSkip;
        for (row = 0; row < rows; row++) {
            surface = dst;
            for (col = 0; col < visible; col++) {
                if (*packed != 0)
                    *surface = *packed;
                surface++;
                packed++;
            }
            dst += 320;
            packed += rowSkip;
        }
        return 0;
    }
    rowSkip = width - visible;
    packed += topSkip * width + leftSkip;
    for (row = 0; row < rows; row++) {
        surface = dst;
        for (col = 0; col < visible; col++) {
            if (*packed != 0)
                *surface = *packed;
            surface++;
            packed++;
        }
        dst += 320;
        packed += rowSkip;
    }
    return 0;
}

/* FUNCTION: HST 0x00069977 */
void GetRectSideFlagsUnk(SideFlags *flags, short x1, short y1, short x2, short y2, int edgeX, int edgeY)
{
    flags->word = 0;
    flags->bits.left = x1 > edgeX;
    flags->bits.top = y1 > edgeY;
    flags->bits.right = x2 < edgeX;
    flags->bits.bottom = y2 < edgeY;
}
