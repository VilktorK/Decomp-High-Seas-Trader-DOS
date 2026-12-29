/* FadeOut ends in the ending of StartMouse, which this file does not hold: its result is "tail". */
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <i86.h>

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
