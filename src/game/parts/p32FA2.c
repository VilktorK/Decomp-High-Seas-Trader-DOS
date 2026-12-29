/* Part p32FA2 of the area game: the title menu (DrawTitleMenu, RunTitleMenu), the new game setup (StartNewGame:
 * captain name, nationality, ship name, wind) and the port table loader (LoadPortTable, base1.txt). The original is
 * the code at 0x32FA2 to 0x33DA6. LoadPortTable returns through the epilogue that StartNewGame ends with: Watcom
 * merges the equal endings of this file, so both functions must stay in the same file.
 */
#include <conio.h>
#include <dos.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00032FA2 */
void StartNewGame(void)
{
    char key = 0;

    HideMouseCursor();
    CopySurface(g_sceneImage, g_drawSurface);
    DrawPanel(0x49, 5, 0xb, 3, 2);
    DrawText("What is your name?", g_textFont, g_drawSurface, 0x6a, 10, 0, 0);
    ShowSurface(g_drawSurface);
    CopySurface(g_drawSurface, g_sceneImage);
    memset(g_player.captainName, 0, 20);
    ReadTextInput(g_player.captainName, 0x58, 0x1e, 20, 0, 0);
    PlaySoundEffect(1);
    DrawPanel(0x38, 0x38, 0xd, 5, 2);
    DrawText("Choose your nationality", g_textFont, g_drawSurface, 0x5d, 0x3e, 0, 0);
    DrawText("Dutch", g_textFont, g_drawSurface, 0x49, 0x51, 0, 0);
    DrawText("French", g_textFont, g_drawSurface, 0x49, 0x62, 0, 0);
    DrawText("Spanish", g_textFont, g_drawSurface, 0x49, 0x73, 0, 0);
    DrawText("English", g_textFont, g_drawSurface, 0x9f, 0x51, 0, 0);
    DrawText("Portuguese", g_textFont, g_drawSurface, 0x9f, 0x62, 0, 0);
    DrawSmallPanel(0x81, 0x4d, 2, 2, 1);
    DrawSmallPanel(0x81, 0x5e, 2, 2, 1);
    DrawSmallPanel(0x81, 0x6f, 2, 2, 1);
    DrawSmallPanel(0xe6, 0x4d, 2, 2, 1);
    DrawSmallPanel(0xe6, 0x5e, 2, 2, 1);
    ShowSurface(g_drawSurface);
    ShowMouseCursor();
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (kbhit()) {
                key = getch();
                if (key != 'd' && key != 'D' && key != 'f' && key != 'F' && key != 's' && key != 'S' &&
                    key != 'e' && key != 'E' && key != 'p' && key != 'P')
                    key = 0;
            }
        } while (g_mouseLeftHeld == 0 && key == 0);

        if ((g_mouseXInt > 0x81 && g_mouseYInt > 0x4d && g_mouseXInt < 0x91 && g_mouseYInt < 0x5d) ||
            key == 'D' || key == 'd') {
            DrawSmallPanel(0x81, 0x4d, 2, 2, 2);
            ShowSurface(g_drawSurface);
            delay(50);
            g_player.nation = 0;
            g_player.homePort = 0x3c;
            g_playerX = 0x8880;
            g_playerY = 0x2200;
            break;
        }
        if ((g_mouseXInt > 0x81 && g_mouseYInt > 0x5e && g_mouseXInt < 0x91 && g_mouseYInt < 0x6e) ||
            key == 'F' || key == 'f') {
            DrawSmallPanel(0x81, 0x5e, 2, 2, 2);
            ShowSurface(g_drawSurface);
            delay(50);
            g_player.nation = 3;
            g_player.homePort = 0x19;
            g_playerX = 0x8240;
            g_playerY = 0x2980;
            break;
        }
        if ((g_mouseXInt > 0x81 && g_mouseYInt > 0x6f && g_mouseXInt < 0x91 && g_mouseYInt < 0x7f) ||
            key == 'S' || key == 's') {
            DrawSmallPanel(0x81, 0x6f, 2, 2, 2);
            ShowSurface(g_drawSurface);
            delay(50);
            g_player.nation = 2;
            g_player.homePort = 0x3d;
            g_playerX = 0x8140;
            g_playerY = 0x2a00;
            break;
        }
        if ((g_mouseXInt > 0xe6 && g_mouseYInt > 0x4d && g_mouseXInt < 0xf6 && g_mouseYInt < 0x5d) ||
            key == 'E' || key == 'e') {
            DrawSmallPanel(0xe6, 0x4d, 2, 2, 2);
            ShowSurface(g_drawSurface);
            delay(50);
            g_player.nation = 1;
            g_player.homePort = 0x17;
            g_playerX = 0x8040;
            g_playerY = 0x2200;
            break;
        }
        if ((g_mouseXInt > 0xe6 && g_mouseYInt > 0x5e && g_mouseXInt < 0xf6 && g_mouseYInt < 0x6e) ||
            key == 'P' || key == 'p') {
            DrawSmallPanel(0xe6, 0x5e, 2, 2, 2);
            ShowSurface(g_drawSurface);
            delay(50);
            g_player.nation = 4;
            g_player.homePort = 0x1b;
            g_playerX = 0x7c00;
            g_playerY = 0x2dc0;
            break;
        }
    }

    PlaySoundEffect(1);
    g_playerFineX = g_playerX << 8;
    g_playerFineY = g_playerY << 8;
    g_inPortUnk = g_player.homePort;
    g_portInfos[g_player.homePort].region = 5;
    HideMouseCursor();
    DrawPanel(0x38, 0x8b, 0xd, 3, 2);
    DrawText("What is the name of your ship?", g_textFont, g_drawSurface, 0x48, 0x90, 0, 0);
    ShowSurface(g_drawSurface);
    CopySurface(g_drawSurface, g_sceneImage);
    memset(g_player.shipName, 0, 20);
    ReadTextInput(g_player.shipName, 0x44, 0xa8, 0xf, 0, 0);
    PlaySoundEffect(1);
    g_windSpeed = RandomBelow(15) + 11;
    g_windDirection = RandomBelow(12);
    PlaceTavernPeople();
}

/* FUNCTION: HST 0x000335DB */
void DrawTitleMenu(void)
{
    LoadPaletteFile(g_palette, "europal.pal");
    LoadLbm("euro0005.lbm", g_drawSurface, 0);
    CopySurface(g_drawSurface, g_sceneImage);
    DrawPanel(0x29, 0x32, 0xf, 6, 2);
    DrawText("What are your orders, captain?", g_textFont, g_drawSurface, 0x48, 0x38, 0, 0);
    DrawText("Start a New Game", g_textFont, g_drawSurface, 0x3d, 0x50, 0, 0);
    DrawText("Load a Saved Game", g_textFont, g_drawSurface, 0x3d, 0x64, 0, 0);
    DrawText("Exit the Game", g_textFont, g_drawSurface, 0x3d, 0x78, 0, 0);
    DrawSmallPanel(0xd7, 0x4c, 2, 2, 1);
    DrawSmallPanel(0xd7, 0x60, 2, 2, 1);
    DrawSmallPanel(0xd7, 0x74, 2, 2, 1);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0003370E */
void RunTitleMenu(void)
{
    char loaded;

    DrawTitleMenu();
    FadeInPalette(g_palette, 10);
    ShowMouseCursor();
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
        } while (g_mouseLeftHeld == 0);

        if (g_mouseXInt > 0xd7 && g_mouseYInt > 0x4c && g_mouseXInt < 0xe7 && g_mouseYInt < 0x5c)
            break;

        if (g_mouseXInt > 0xd7 && g_mouseYInt > 0x60 && g_mouseXInt < 0xe7 && g_mouseYInt < 0x70) {
            DrawSmallPanel(0xd7, 0x60, 2, 2, 2);
            ShowSurface(g_drawSurface);
            delay(50);
            loaded = RunLoadScreen();
            if (loaded == 1) {
                FadeOutPalette(0);
                if (-1 < g_departurePortUnk) {
                    g_sellSumIndex = g_departurePortUnk;
                    g_portScreenActiveUnk = 1;
                    while (g_portScreenActiveUnk == 1) {
                        RunPortScreen(g_sellSumIndex);
                        if (g_portScreenActiveUnk != 0)
                            RunCabinScreen(1);
                        if (-1 < g_departurePortUnk)
                            g_sellSumIndex = g_departurePortUnk;
                    }
                }
                LoadLbm("buf4.lbm", g_sceneImage, 0);
                LoadShipClassImageUnk();
                DrawShipPanel();
                CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
                if (g_stormActive)
                    LoadPaletteFile(g_palette, "storm.pal");
                else
                    LoadPaletteFile(g_palette, "calm.pal");
                SetVgaPalette(g_palette);
                PlayMusic("navigate.xmi");
                return;
            }
            FadeOutPalette(0);
            DrawTitleMenu();
            FadeInPalette(g_palette, 0);
        }
        if (g_mouseXInt > 0xd7 && g_mouseYInt > 0x74 && g_mouseXInt < 0xe7 && g_mouseYInt < 0x84) {
            DrawSmallPanel(0xd7, 0x74, 2, 2, 2);
            ShowSurface(g_drawSurface);
            delay(50);
            QuitToDos();
        }
    }
    DrawSmallPanel(0xd7, 0x4c, 2, 2, 2);
    ShowSurface(g_drawSurface);
    delay(50);
    StartNewGame();
}

/* FUNCTION: HST 0x0003399E */
void LoadPortTable(void)
{
    int i = 0;
    int j;

    g_saveFile = fopen("base1.txt", "rt");
    while (i < 62) {
        fscanf(g_saveFile, "%s", g_ports[i].name);
        fscanf(g_saveFile, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
               &g_ports[i].goodStockBase[0], &g_ports[i].goodStockBase[1], &g_ports[i].goodStockBase[2],
               &g_ports[i].goodStockBase[3], &g_ports[i].goodStockBase[4], &g_ports[i].goodStockBase[5],
               &g_ports[i].goodStockBase[6], &g_ports[i].goodStockBase[7], &g_ports[i].goodStockBase[8],
               &g_ports[i].goodStockBase[9], &g_ports[i].goodStockBase[10], &g_ports[i].goodStockBase[11],
               &g_ports[i].goodStockBase[12], &g_ports[i].goodStockBase[13], &g_ports[i].goodStockBase[14]);
        fscanf(g_saveFile, "%d %d", &g_ports[i].sizeLevelUnk, &g_ports[i].sizeUnk);
        g_ports[i].goodStock[0] = g_ports[i].goodStockBase[0];
        g_ports[i].goodStock[1] = g_ports[i].goodStockBase[1];
        g_ports[i].goodStock[2] = g_ports[i].goodStockBase[2];
        g_ports[i].goodStock[3] = g_ports[i].goodStockBase[3];
        g_ports[i].goodStock[4] = g_ports[i].goodStockBase[4];
        g_ports[i].goodStock[5] = g_ports[i].goodStockBase[5];
        g_ports[i].goodStock[6] = g_ports[i].goodStockBase[6];
        g_ports[i].goodStock[7] = g_ports[i].goodStockBase[7];
        g_ports[i].goodStock[8] = g_ports[i].goodStockBase[8];
        g_ports[i].goodStock[9] = g_ports[i].goodStockBase[9];
        g_ports[i].goodStock[10] = g_ports[i].goodStockBase[10];
        g_ports[i].goodStock[11] = g_ports[i].goodStockBase[11];
        g_ports[i].goodStock[12] = g_ports[i].goodStockBase[12];
        g_ports[i].goodStock[13] = g_ports[i].goodStockBase[13];
        g_ports[i].goodStock[14] = g_ports[i].goodStockBase[14];
        g_ports[i].valueUnk = 0;
        fscanf(g_saveFile, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
               &g_ports[i].goodPriceBase[0], &g_ports[i].goodPriceBase[1], &g_ports[i].goodPriceBase[2],
               &g_ports[i].goodPriceBase[3], &g_ports[i].goodPriceBase[4], &g_ports[i].goodPriceBase[5],
               &g_ports[i].goodPriceBase[6], &g_ports[i].goodPriceBase[7], &g_ports[i].goodPriceBase[8],
               &g_ports[i].goodPriceBase[9], &g_ports[i].goodPriceBase[10], &g_ports[i].goodPriceBase[11],
               &g_ports[i].goodPriceBase[12], &g_ports[i].goodPriceBase[13], &g_ports[i].goodPriceBase[14]);
        fscanf(g_saveFile, "%d %d %d", &g_ports[i].neighbourCandidateUnk[0], &g_ports[i].neighbourCandidateUnk[1],
               &g_ports[i].neighbourCandidateUnk[2]);
        fscanf(g_saveFile, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
               &g_ports[i].goodSupplyUnk[0], &g_ports[i].goodSupplyUnk[1], &g_ports[i].goodSupplyUnk[2],
               &g_ports[i].goodSupplyUnk[3], &g_ports[i].goodSupplyUnk[4], &g_ports[i].goodSupplyUnk[5],
               &g_ports[i].goodSupplyUnk[6], &g_ports[i].goodSupplyUnk[7], &g_ports[i].goodSupplyUnk[8],
               &g_ports[i].goodSupplyUnk[9], &g_ports[i].goodSupplyUnk[10], &g_ports[i].goodSupplyUnk[11],
               &g_ports[i].goodSupplyUnk[12], &g_ports[i].goodSupplyUnk[13], &g_ports[i].goodSupplyUnk[14]);
        fscanf(g_saveFile, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
               &g_ports[i].goodDemandUnk[0], &g_ports[i].goodDemandUnk[1], &g_ports[i].goodDemandUnk[2],
               &g_ports[i].goodDemandUnk[3], &g_ports[i].goodDemandUnk[4], &g_ports[i].goodDemandUnk[5],
               &g_ports[i].goodDemandUnk[6], &g_ports[i].goodDemandUnk[7], &g_ports[i].goodDemandUnk[8],
               &g_ports[i].goodDemandUnk[9], &g_ports[i].goodDemandUnk[10], &g_ports[i].goodDemandUnk[11],
               &g_ports[i].goodDemandUnk[12], &g_ports[i].goodDemandUnk[13], &g_ports[i].goodDemandUnk[14]);
        g_ports[i].revealLevelUnk = 0x672;
        g_ports[i].repairQuality = RandomBelow(5);
        i++;
    }
    fclose(g_saveFile);

    for (i = 0; i < 62; i++) {
        for (j = 0; j < strlen(g_ports[i].name); j++) {
            if (g_ports[i].name[j] == '_')
                g_ports[i].name[j] = ' ';
        }
    }

    for (j = 0; j < 5; j++) {
        for (i = 0; i < 4; i++)
            g_lastNationRelation[i][j] = g_nationRelation[i][j];
    }

    for (i = 0; i < 12; i++) {
        g_eventSlots[i].eventKind = 0;
        g_eventSlots[i].countdown = RandomBelow(3) + 1;
    }

    for (i = 0; i < 62; i++) {
        g_ports[i].savedSizeUnk = g_ports[i].sizeUnk;
        g_ports[i].savedSizeLevelUnk = g_ports[i].sizeLevelUnk;
    }
}
