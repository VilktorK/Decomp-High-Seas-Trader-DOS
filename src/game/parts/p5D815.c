#include <conio.h>
#include <dos.h>
#include "hst.h"

/* FUNCTION: HST 0x0005D815 */
void RunRecordsScreen(void)
{
    char page;

    page = 0;
    DrawRecordsScreen(0);
    FadeInPalette(g_palette, 0);
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 0x88 && g_mouseYInt > 0xb8 && g_mouseXInt < 0xb8 && g_mouseYInt < 0xc7)
            break;
        if (g_mouseXInt > 0x58 && g_mouseYInt > 0xb8 && g_mouseXInt < 0x88 && g_mouseYInt < 0xc7 && page > 0) {
            DrawSmallPanel(0x58, 0xb8, 6, 2, 2);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x5e, 0xbe, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x58, 0xb8, 6, 2, 1);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x5e, 0xbe, NULL, 0);
            ShowSurface(g_drawSurface);
            page--;
            PlaySoundEffect(0x15);
            DrawRecordsScreen(page);
        }
        if (g_mouseXInt > 0xb8 && g_mouseYInt > 0xb8 && g_mouseXInt < 0xe8 && g_mouseYInt < 0xc7 && page < 3) {
            DrawSmallPanel(0xb8, 0xb8, 6, 2, 2);
            DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xbe, 0xbe, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xb8, 0xb8, 6, 2, 2);
            DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xbe, 0xbe, NULL, 0);
            ShowSurface(g_drawSurface);
            page++;
            PlaySoundEffect(0x15);
            DrawRecordsScreen(page);
        }
    }
    DrawSmallPanel(0x88, 0xb8, 6, 2, 2);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xbe, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x88, 0xb8, 6, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xbe, NULL, 0);
    ShowSurface(g_drawSurface);
}
