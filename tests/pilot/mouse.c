#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <i86.h>
#include "hw.h"

/* GLOBAL: HST 0x000976BE */
extern char g_mouseData[];
/* GLOBAL: HST 0x000976D8 */
extern short g_mouseX;
/* GLOBAL: HST 0x000976DA */
extern short g_mouseY;
/* GLOBAL: HST 0x00097704 */
extern int g_mouseButtons;
/* GLOBAL: HST 0x000BC8AC */
extern short g_mouseScale;
/* GLOBAL: HST 0x000B9594 */
extern unsigned char g_palette[256][3];
/* GLOBAL: HST 0x000B9894 */
extern char g_fade[768];
/* GLOBAL: HST 0x000B9B94 */
extern char g_fadeShown[768];

/* GLOBAL: HST 0x00068B73 */
int LockRegion(void *start, unsigned int length);
/* GLOBAL: HST 0x0006803A */
void MouseCodeStart(void);
/* GLOBAL: HST 0x0006C144 */
void MouseCodeEnd(void);
/* GLOBAL: HST 0x0006849C */
void MouseHandler(void);
/* GLOBAL: HST 0x00068DB2 */
void SetPalette(void *palette);

/* FUNCTION: HST 0x000689CE */
int StartMouse(void)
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
    g_mouseButtons = 0;
    g_mouseX = 320;
    g_mouseY = 100;
    in.w.ax = 3;
    HW_INT(0x33, &in, &in);
    g_mouseScale = in.w.cx / 160;
    if (g_mouseScale == 0)
        g_mouseScale = 1;
    g_mouseX = 160;
    if (!LockRegion(g_mouseData, 0x52) || !LockRegion(MouseCodeStart, (char *)MouseCodeEnd - (char *)MouseCodeStart)) {
        printf("error -- mouse lock_region failed\n");
        exit(1);
    }
    in.w.ax = 0xC;
    in.w.cx = 0x1F;
    in.x.edx = HW_HANDLER_OFFSET(MouseHandler);
    sregs.es = HW_HANDLER_SEGMENT(MouseHandler);
    HW_INTX(0x33, &in, &out, &sregs);
    return 0;
}

/* FUNCTION: HST 0x00068C55 */
void FadeIn(char *palette, int wait)
{
    int i, step;

    for (i = 0; i < 768; i++)
        g_fade[i] = palette[i] - 63;
    for (step = 0; step < 63; step++) {
        for (i = 0; i < 768; i++) {
            g_fadeShown[i] = ++g_fade[i];
            if (g_fadeShown[i] < 0)
                g_fadeShown[i] = 0;
        }
        delay(wait);
        SetPalette(g_fadeShown);
    }
}

/* FUNCTION: HST 0x00068CC3 */
void FadeOut(int wait)
{
    union REGS regs;
    char *palette = (char *)g_palette;
    short step, color, part;

    while (!(inp(0x3DA) & 8))
        ;
    _disable();
    inp(0x3DA);
    outp(0x3C0, 0x14);
    outp(0x3C0, 0);
    outp(0x3C0, 0x20);
    _enable();
    regs.w.ax = 0x1017;
    regs.w.bx = 0;
    regs.w.cx = 256;
    regs.x.edx = (unsigned int)palette;
    int386(0x10, &regs, &regs);
    for (step = 0; step < 64; step++) {
        for (color = 0; color < 256; color++)
            for (part = 0; part < 3; part++)
                if (g_palette[color][part] > 0)
                    g_palette[color][part]--;
        SetPalette(palette);
        delay(wait);
    }
}
