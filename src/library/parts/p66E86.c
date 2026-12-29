/* Part p66E86. */
#include <conio.h>
#include "hst.h"

/* FUNCTION: HST 0x00066E86 */
void UpdateArtPrice(void)
{
    switch (g_player.ownedArtCount) {
    case 0:
        g_artPrice = RandomBelow(10000) + 10000;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        g_artPrice = g_artPrice + 5000;
        break;
    }
}

/* FUNCTION: HST 0x00066EC6 */
void InitShotState(void)
{
    char i;

    g_shotSprites = CreateSpriteList(10, g_panelImageUnk, 111, 16, 15, 1, 0, 0);
    for (i = 0; i < 4; i++) {
        g_shots[i].listedUnk = 0;
        g_shots[i].inUse = 0;
        g_shots[i].spriteIndex = 0;
    }
    for (i = 0; i < 7; i++) {
        g_visibleObjects[i].index = -1;
        g_visibleObjects[i].kind = -1;
        g_visibleObjects[i].distance = -1;
    }
}

/* FUNCTION: HST 0x00066F5B */
void UpdateShots(void)
{
    char i;

    for (i = 0; i < 4; i++) {
        if (g_shots[i].inUse != 0) {
            if (g_shots[i].delayUnk < 1) {
                if (g_shots[i].spriteIndex == 0)
                    PlaySoundEffect(9);
                if (++g_shots[i].spriteIndex > 9) {
                    g_shots[i].inUse = 0;
                    g_shots[i].listedUnk = 0;
                    HW_SEA_CELL(g_shots[i].worldRow >> 6, g_shots[i].worldCol >> 6) = g_shots[i].cellValue;
                }
            } else {
                g_shots[i].delayUnk -= 1;
            }
        }
    }
}

/* FUNCTION: HST 0x00067015 */
void DrawPortMenu(void)
{
    DrawPanel(0x52, 0x2b, 10, 5, 1);
    DrawSmallPanel(0x66, 0x38, 2, 2, 3);
    DrawText("Leave Port", g_messageArea, g_drawSurface, 0x7a, 0x3b, 0, 0);
    DrawSmallPanel(0x66, 0x4b, 2, 2, 3);
    DrawText("Go to Cabin", g_messageArea, g_drawSurface, 0x7a, 0x4e, 0, 0);
    DrawSmallPanel(0x66, 0x5e, 2, 2, 3);
    DrawText("Return to Port", g_messageArea, g_drawSurface, 0x7a, 0x61, 0, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x000670F6 */
unsigned char RunPortMenu(void)
{
    DrawPortMenu();
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 0x66 && g_mouseYInt > 0x38 && g_mouseXInt < 0x76 && g_mouseYInt < 0x48
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x66, 0x38, 2, 2, 4);
            delay(50);
            ShowSurface(g_drawSurface);
            DrawPortMenu();
            return 0;
        }
        if (g_mouseXInt > 0x66 && g_mouseYInt > 0x4a && g_mouseXInt < 0x76 && g_mouseYInt < 0x5a
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x66, 0x4b, 2, 2, 4);
            delay(50);
            ShowSurface(g_drawSurface);
            DrawPortMenu();
            return 1;
        }
        if (g_mouseXInt > 0x66 && g_mouseYInt > 0x5c && g_mouseXInt < 0x76 && g_mouseYInt < 0x6c
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x66, 0x5e, 2, 2, 4);
            delay(50);
            ShowSurface(g_drawSurface);
            DrawPortMenu();
            return 2;
        }
    }
}
