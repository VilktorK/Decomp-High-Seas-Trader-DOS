/* Part p1D685 of the area game (unit u10B8B): the trade screen's transaction reset (ResetTransaction) and the
 * three confirmation prompts: Quit to Dos, Are you sure? and Leave without finishing this transaction?. The
 * original is the code at 0x1D685 to 0x1E1B9.
 */
#include <conio.h>
#include <i86.h>

#include "hst.h"

/* FUNCTION: HST 0x0001D685 */
void ResetTransaction(int portIndex)
{
    g_portStock0 = g_ports[portIndex].goodStock[0];
    g_portStock1 = g_ports[portIndex].goodStock[1];
    g_portStock2 = g_ports[portIndex].goodStock[2];
    g_portStock3 = g_ports[portIndex].goodStock[3];
    g_portStock4 = g_ports[portIndex].goodStock[4];
    g_portStock5 = g_ports[portIndex].goodStock[5];
    g_portStock6 = g_ports[portIndex].goodStock[6];
    g_portStock7 = g_ports[portIndex].goodStock[7];
    g_portStock8 = g_ports[portIndex].goodStock[8];
    g_portStock9 = g_ports[portIndex].goodStock[9];
    g_portStock10 = g_ports[portIndex].goodStock[10];
    g_portStock11 = g_ports[portIndex].goodStock[11];
    g_portStock12 = g_ports[portIndex].goodStock[12];
    g_portStock13 = g_ports[portIndex].goodStock[13];
    g_portStock14 = g_ports[portIndex].goodStock[14];
    g_pendingStock0Unk = 0;
    g_pendingStock1Unk = 0;
    g_pendingStock2Unk = 0;
    g_pendingStock3Unk = 0;
    g_pendingStock4Unk = 0;
    g_pendingStock5Unk = 0;
    g_pendingStock6Unk = 0;
    g_pendingStock7Unk = 0;
    g_pendingStock8Unk = 0;
    g_pendingStock9Unk = 0;
    g_pendingStock10Unk = 0;
    g_pendingStock11Unk = 0;
    g_pendingStock12Unk = 0;
    g_pendingStock13Unk = 0;
    g_pendingStock14Unk = 0;
    g_tradeGold = g_player.gold;
    g_savedCargo0 = g_player.cargo[0];
    g_savedCargo1 = g_player.cargo[1];
    g_savedCargo2 = g_player.cargo[2];
    g_savedCargo3 = g_player.cargo[3];
    g_savedCargo4 = g_player.cargo[4];
    g_savedCargo5 = g_player.cargo[5];
    g_savedCargo6 = g_player.cargo[6];
    g_savedCargo7 = g_player.cargo[7];
    g_savedCargo8 = g_player.cargo[8];
    g_savedCargo9 = g_player.cargo[9];
    g_savedCargo10 = g_player.cargo[10];
    g_savedCargo11 = g_player.cargo[11];
    g_savedCargo12 = g_player.cargo[12];
    g_savedCargo13 = g_player.cargo[13];
    g_savedCargo14 = g_player.cargo[14];
    g_newCargo0 = 0;
    g_newCargo1 = 0;
    g_newCargo2 = 0;
    g_newCargo3 = 0;
    g_newCargo4 = 0;
    g_newCargo5 = 0;
    g_newCargo6 = 0;
    g_newCargo7 = 0;
    g_newCargo8 = 0;
    g_newCargo9 = 0;
    g_newCargo10 = 0;
    g_newCargo11 = 0;
    g_newCargo12 = 0;
    g_newCargo13 = 0;
    g_newCargo14 = 0;
    g_goodPendingUnits0 = 0;
    g_boughtUnits1 = 0;
    g_boughtUnits2 = 0;
    g_boughtUnits3 = 0;
    g_boughtUnits4 = 0;
    g_boughtUnits5 = 0;
    g_boughtUnits6 = 0;
    g_boughtUnits7 = 0;
    g_boughtUnits8 = 0;
    g_boughtUnits9 = 0;
    g_boughtUnits10 = 0;
    g_boughtUnits11 = 0;
    g_boughtUnits12 = 0;
    g_boughtUnits13 = 0;
    g_boughtUnits14 = 0;
}

/* FUNCTION: HST 0x0001D901 */
char ConfirmQuitToDos(void)
{
    PlayDigiClip("pv38.raw", g_player.nation);
    CopySurfaceRect(g_drawSurface, 0, 0, 0x140, 0x10, g_quitStripBackup, 0, 0);
    DrawTileStripUnk(0, 0, 0x14);
    DrawText("Quit to Dos, captain?", g_messageArea, g_drawSurface, 10, 4, 0, 0);
    DrawSmallPanel(0xe0, 0, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0xe6, 6, 0, 0);
    DrawSmallPanel(0x110, 0, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0x116, 6, 0, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseXInt > 0xe0 && g_mouseYInt > 0 && g_mouseXInt < 0x110 && g_mouseYInt < 0x10) {
            DrawSmallPanel(0xe0, 0, 6, 2, 4);
            DrawText("YES", g_smallFont, g_drawSurface, 0xe6, 6, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xe0, 0, 6, 2, 3);
            DrawText("YES", g_smallFont, g_drawSurface, 0xe6, 6, 0, 0);
            ShowSurface(g_drawSurface);
            return 1;
        }
        if (g_mouseXInt > 0x110 && g_mouseYInt > 0 && g_mouseXInt < 0x13f && g_mouseYInt < 0x10) {
            DrawSmallPanel(0x110, 0, 6, 2, 4);
            DrawText("NO", g_smallFont, g_drawSurface, 0x116, 6, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x110, 0, 6, 2, 3);
            DrawText("NO", g_smallFont, g_drawSurface, 0x116, 6, 0, 0);
            ShowSurface(g_drawSurface);
            CopySurfaceRect(g_quitStripBackup, 0, 0, 0x140, 0x10, g_drawSurface, 0, 0);
            ShowSurface(g_drawSurface);
            return 0;
        }
    }
}

/* FUNCTION: HST 0x0001DC06 */
char ConfirmAreYouSure(void)
{
    DrawPanel(0, 0, 0x14, 4, 1);
    DrawText("Are you sure?", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawSmallPanel(0x70, 0x1e, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x80, 0x24, 0, 0);
    DrawSmallPanel(0xa0, 0x1e, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xb0, 0x24, 0, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseXInt > 0x70 && g_mouseYInt > 0x1e && g_mouseXInt < 0xa0 && g_mouseYInt < 0x2e) {
            DrawSmallPanel(0x70, 0x1e, 6, 2, 4);
            DrawText("YES", g_smallFont, g_drawSurface, 0x80, 0x24, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x70, 0x1e, 6, 2, 3);
            DrawText("YES", g_smallFont, g_drawSurface, 0x80, 0x24, 0, 0);
            ShowSurface(g_drawSurface);
            return 1;
        }
        if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x1e && g_mouseXInt < 0xd0 && g_mouseYInt < 0x2e) {
            DrawSmallPanel(0xa0, 0x1e, 6, 2, 4);
            DrawText("NO", g_smallFont, g_drawSurface, 0xb0, 0x24, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xa0, 0x1e, 6, 2, 3);
            DrawText("NO", g_smallFont, g_drawSurface, 0xb0, 0x24, 0, 0);
            ShowSurface(g_drawSurface);
            return 0;
        }
    }
}

/* FUNCTION: HST 0x0001DED7 */
char ConfirmLeaveTransaction(void)
{
    DrawPanel(0, 0, 0x14, 4, 2);
    DrawText("Leave without finishing this transaction?", g_textFont, g_drawSurface, 10, 10, 0, 0);
    DrawSmallPanel(0x70, 0x1e, 6, 2, 1);
    DrawTextInColor(0x20, "YES", g_smallFont, g_drawSurface, 0x80, 0x24, 0, 0);
    DrawSmallPanel(0xa0, 0x1e, 6, 2, 1);
    DrawTextInColor(0x20, "NO", g_smallFont, g_drawSurface, 0xb0, 0x24, 0, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseXInt > 0x70 && g_mouseYInt > 0x1e && g_mouseXInt < 0xa0 && g_mouseYInt < 0x2e) {
            DrawSmallPanel(0x70, 0x1e, 6, 2, 2);
            DrawTextInColor(0x20, "YES", g_smallFont, g_drawSurface, 0x80, 0x24, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x70, 0x1e, 6, 2, 1);
            DrawTextInColor(0x20, "YES", g_smallFont, g_drawSurface, 0x80, 0x24, 0, 0);
            ShowSurface(g_drawSurface);
            return 1;
        }
        if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x1e && g_mouseXInt < 0xd0 && g_mouseYInt < 0x2e) {
            DrawSmallPanel(0xa0, 0x1e, 6, 2, 2);
            DrawTextInColor(0x20, "NO", g_smallFont, g_drawSurface, 0xb0, 0x24, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xa0, 0x1e, 6, 2, 1);
            DrawTextInColor(0x20, "NO", g_smallFont, g_drawSurface, 0xb0, 0x24, 0, 0);
            ShowSurface(g_drawSurface);
            return 0;
        }
    }
}
