/* Part p35C67 of the area game (unit u10B8B): the game options screen (RunGameOptions), Quit to DOS
 * (QuitToDos), the key wait (WaitForKey) and the key handler of the game screens (HandleKeyPress). The original
 * is the code at 0x35C67 to 0x3684F.
 */
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include "hw.h"

#include "hst.h"

/* FUNCTION: HST 0x00035C67 */
char RunGameOptions(void)
{
    DrawGameOptions();
    g_buttonHeld = 1;
    while (1) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0);
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;

        if (0x61 < g_mouseXInt && 0xa7 < g_mouseYInt && g_mouseXInt < 0xa1 && g_mouseYInt < 0xb7
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x61, 0xa7, 8, 2, 4);
            DrawText("CONTINUE GAME", g_smallFont, g_drawSurface, 0x67, 0xad, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x61, 0xa7, 8, 2, 3);
            DrawText("CONTINUE GAME", g_smallFont, g_drawSurface, 0x67, 0xad, NULL, 0);
            ShowSurface(g_drawSurface);
            return 0;
        }
        if (0xa1 < g_mouseXInt && 0xa7 < g_mouseYInt && g_mouseXInt < 0xe1 && g_mouseYInt < 0xb7
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xa1, 0xa7, 8, 2, 4);
            DrawText("END GAME", g_smallFont, g_drawSurface, 0xa7, 0xad, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xa1, 0xa7, 8, 2, 3);
            DrawText("END GAME", g_smallFont, g_drawSurface, 0xa7, 0xad, NULL, 0);
            ShowSurface(g_drawSurface);
            if (ConfirmAreYouSure() == 1)
                QuitToDos();
            return 0;
        }
        if (0xb8 < g_mouseXInt && 0x89 < g_mouseYInt && g_mouseXInt < 0xc8 && g_mouseYInt < 0x99
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xb8, 0x89, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            g_animationsOn = 1 - g_animationsOn;
            DrawGameOptions();
        }
        if (0x2c < g_mouseXInt && 0x39 < g_mouseYInt && g_mouseXInt < 0x3c && g_mouseYInt < 0x49
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x2c, 0x39, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            g_soundReady = 1 - g_soundReady;
            if (g_soundReady != 0)
                PlaySoundEffect(1);
            DrawGameOptions();
        }
        if (0x2c < g_mouseXInt && 0x4d < g_mouseYInt && g_mouseXInt < 0x3c && g_mouseYInt < 0x5d
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x2c, 0x4d, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            g_windOptionUnk = 1 - g_windOptionUnk;
            DrawGameOptions();
        }
        if (0xb8 < g_mouseXInt && 0x39 < g_mouseYInt && g_mouseXInt < 0xc8 && g_mouseYInt < 0x49
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xb8, 0x39, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            g_musicOn = 1 - g_musicOn;
            if (g_musicOn != 0) {
                PlayMusic("cabin.xmi");
            } else {
                if (g_musicOff == 0 && AIL_active_sequence_count(g_musicDriver) != 0)
                    AIL_stop_sequence(g_musicSequence);
            }
            DrawGameOptions();
        }
        if (0xb8 < g_mouseXInt && 0x4d < g_mouseYInt && g_mouseXInt < 0xc8 && g_mouseYInt < 0x5d
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xb8, 0x4d, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xb8, 0x4d, 2, 2, 3);
            ShowSurface(g_drawSurface);
            if (ConfirmAreYouSure() == 1) {
                ResetGameState();
                return 1;
            }
            DrawGameOptions();
        }
        if (0xb8 < g_mouseXInt && 0x61 < g_mouseYInt && g_mouseXInt < 0xc8 && g_mouseYInt < 0x71
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xb8, 0x61, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xb8, 0x61, 2, 2, 3);
            ShowSurface(g_drawSurface);
            RunLoadScreen();
            DrawGameOptions();
        }
        if (0xb8 < g_mouseXInt && 0x75 < g_mouseYInt && g_mouseXInt < 0xc8 && g_mouseYInt < 0x85
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xb8, 0x75, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xb8, 0x75, 2, 2, 3);
            ShowSurface(g_drawSurface);
            RunSaveScreen();
            DrawGameOptions();
        }
        if (0x3c < g_mouseXInt && 0x61 < g_mouseYInt && g_mouseXInt < 0x4c && g_mouseYInt < 0x71
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x3c, 0x61, 2, 2, 4);
            DrawText(">", g_smallFont, g_drawSurface, 0x42, 0x67, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x3c, 0x61, 2, 2, 3);
            DrawText(">", g_smallFont, g_drawSurface, 0x42, 0x67, NULL, 0);
            ShowSurface(g_drawSurface);
            if (g_sailSettingUnk < 4)
                g_sailSettingUnk = g_sailSettingUnk + 1;
            DrawGameOptions();
        }
        if (0x2c < g_mouseXInt && 0x61 < g_mouseYInt && g_mouseXInt < 0x3c && g_mouseYInt < 0x71
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x2c, 0x61, 2, 2, 4);
            DrawText("<", g_smallFont, g_drawSurface, 0x32, 0x67, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x2c, 0x61, 2, 2, 3);
            DrawText("<", g_smallFont, g_drawSurface, 0x32, 0x67, NULL, 0);
            ShowSurface(g_drawSurface);
            if (0 < g_sailSettingUnk)
                g_sailSettingUnk = g_sailSettingUnk - 1;
            DrawGameOptions();
        }
        if (0x2c < g_mouseXInt && 0x75 < g_mouseYInt && g_mouseXInt < 0x3c && g_mouseYInt < 0x85
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x2c, 0x75, 2, 2, 4);
            DrawText("<", g_smallFont, g_drawSurface, 0x32, 0x7b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x2c, 0x75, 2, 2, 3);
            DrawText("<", g_smallFont, g_drawSurface, 0x32, 0x7b, NULL, 0);
            ShowSurface(g_drawSurface);
            if (0 < g_scrollSpeed)
                g_scrollSpeed = g_scrollSpeed - 1;
            g_scrollDelay = 100 / (g_scrollSpeed + 1);
            DrawGameOptions();
        }
        if (0x3c < g_mouseXInt && 0x75 < g_mouseYInt && g_mouseXInt < 0x4c && g_mouseYInt < 0x85
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x3c, 0x75, 2, 2, 4);
            DrawText(">", g_smallFont, g_drawSurface, 0x42, 0x7b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x3c, 0x75, 2, 2, 3);
            DrawText(">", g_smallFont, g_drawSurface, 0x42, 0x7b, NULL, 0);
            ShowSurface(g_drawSurface);
            if (g_scrollSpeed < 4)
                g_scrollSpeed = g_scrollSpeed + 1;
            g_scrollDelay = 100 / (g_scrollSpeed + 1);
            DrawGameOptions();
        }
    }
}

/* FUNCTION: HST 0x000366BF */
void QuitToDos(void)
{
    if (g_musicOn != 0) {
        if (AIL_active_sequence_count(HW_NEAR(g_musicDriver)) != 0)
            AIL_stop_sequence(g_musicSequence);
    }
    if (g_musicOn != 0 || g_soundReady != 0)
        AIL_shutdown();
    HideMouseCursor();
    ShutdownGraphics();
    exit(0);
}

/* FUNCTION: HST 0x0003671F */
int WaitForKey(void)
{
    return getch();
}

/* FUNCTION: HST 0x0003672E */
int HandleKeyPress(void)
{
    char key;
    char ext;

    key = getch();
    if (key == 0) {
        ext = getch();
        if (ext == '-') {
            if (ConfirmQuitToDos() == 1) {
                QuitToDos();
                return 0;
            }
        } else if (ext == 'g') {
            g_player.gold += 100000;
            g_ledgers[0].passengerIncomeUnk += 100000;
        }
    } else {
        if (key == 'p' || key == 'P') {
            WaitForKey();
            return 0;
        }
        if (key == 'z' || key == 'Z')
            return 1;
        if (key == 'c' || key == 'C')
            return 2;
        if (key == 's' || key == 'S')
            return 3;
        if (key == 'a' || key == 'A')
            return 4;
        if (key == 'd' || key == 'D')
            return 5;
        if (key == '=' || key == '+')
            return 6;
        if (key == '-' || key == '_')
            return 7;
        if (key == 'r' || key == 'R') {
            if (stricmp(g_player.captainName, "Boost") == 0) {
                g_player.scoreUnk = g_player.honor = g_player.nobility = g_player.daring = 100.0f;
                g_player.estateLevelUnk = 3;
                g_player.ownedArtCount = 6;
                PlaySoundEffect(0x20);
            }
        }
    }
    return 0;
}
