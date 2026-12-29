/* Part p217DE of the area game: the helmsman hire list (HireHelmsman), the charthouse (RunCharthouse), the charts
 * and helmsmen a port offers (GeneratePortCharts), the YES or NO prompt of a port (ConfirmPortPrompt), the music of
 * a port's region (PlayPortMusic), the scene of a port (LoadPortScene) and the world map (ShowWorldMap). The
 * original is the code at 0x217DE to 0x22820, with the switch tables of PlayPortMusic and LoadPortScene.
 */
#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x000217DE */
void HireHelmsman(int port, int chartSlot)
{
    int slot;
    int row;
    int i;
    char *fileName;

    DrawHireScreen();
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 0x88) {
            int top;
            top = g_helmsmanCount;
            top *= 0x10;
            if (top + 0x1a < g_mouseYInt && g_mouseXInt < 0xb8 && g_mouseYInt < top + 0x2a) {
                DrawSmallPanel(0x88, top + 0x1e, 6, 2, 4);
                DrawText("CANCEL", g_smallFont, g_drawSurface, 0x8e, g_helmsmanCount * 0x10 + 0x24, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                break;
            }
        }
        if (g_mouseXInt <= 0xa || g_mouseXInt >= 0x1a || g_mouseYInt <= 0x1a)
            continue;
        if (g_helmsmanCount * 0x10 + 0x1a <= g_mouseYInt)
            continue;
        row = (g_mouseYInt - 0x1a) / 0x10;
        DrawSmallPanel(10, slot = row * 0x10 + 0x1a, 2, 2, 4);
        ShowSurface(g_drawSurface);
        delay(50);
        DrawSmallPanel(10, slot, 2, 2, 3);
        ShowSurface(g_drawSurface);
        i = 0;
        do {
            if (g_hireSlots[i].ownerUnk == -1)
                break;
            i++;
        } while (i < 4);
        if (i >= 3)
            continue;
        if (ConfirmHireHelmsman(row)) {
            if (g_player.hasHelmsman != 0) {
                DrawCharthouseScreen(port, chartSlot);
                DrawPanel(0, 0, 0x14, 4, 1);
                DrawText("You dismiss your current helmsman before", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                DrawText("replacing him with this one.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
                WaitForDoneButton(0x88, 0x1e);
            }
            g_player.helmsmanSkill = g_helmsmen[row].skill;
            g_player.helmsmanWage = g_helmsmen[row].wage;
            g_player.hasHelmsman = 1;
            if (g_player.helmsmanSkill < 0x22)
                fileName = "f03.raw";
            else if (g_player.helmsmanSkill < 0x44)
                fileName = "f02.raw";
            else
                fileName = "f01.raw";
            PlayDigiClip(fileName, -1);
            for (i = row; i < 3; i++) {
                g_helmsmen[i].skill = g_helmsmen[i + 1].skill;
                g_helmsmen[i].wage = g_helmsmen[i + 1].wage;
            }
            g_helmsmanCount--;
        }
        break;
    }
    CopySurface(g_panelImageUnk, g_drawSurface);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00021AF0 */
void RunCharthouse(int port)
{
    char palette[768];
    int chart;

    chart = 0;
    FadeOutPalette(0);
    LoadLbm("worldmap.lbm", g_panelImageUnk, 0);
    LoadPaletteFile(palette, "worldmap.pal");
    DrawCharthouseScreen(port, chart);
    PlayMusic("chart2.xmi");
    FadeInPalette(palette, 0);
    do {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 0xc0 && g_mouseYInt > 0xb0 && g_mouseXInt < 0xe0 && g_mouseYInt < 0xc0) {
            DrawSmallPanel(0xc0, 0xb0, 4, 2, 2);
            DrawTextInColor(0x19, "PREV", g_smallFont, g_drawSurface, 0xc6, 0xb6, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            chart--;
            if (chart < 0)
                chart = g_chartCount - 1;
            DrawCharthouseScreen(port, chart);
        }
        if (g_mouseXInt > 0xe0 && g_mouseYInt > 0xb0 && g_mouseXInt < 0x100 && g_mouseYInt < 0xc0) {
            DrawSmallPanel(0xe0, 0xb0, 4, 2, 2);
            DrawTextInColor(0x19, "NEXT", g_smallFont, g_drawSurface, 0xe6, 0xb6, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            chart++;
            if (chart > g_chartCount - 1)
                chart = 0;
            DrawCharthouseScreen(port, chart);
        }
        if (g_mouseXInt > 0x100 && g_mouseYInt > 0xb0 && g_mouseXInt < 0x120 && g_mouseYInt < 0xc0) {
            DrawSmallPanel(0x100, 0xb0, 4, 2, 2);
            DrawTextInColor(0x19, "BUY", g_smallFont, g_drawSurface, 0x106, 0xb6, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawCharthouseScreen(port, chart);
            if (g_chartCount > 0) {
                if (ConfirmBuyChart(port, chart) != 0) {
                    chart--;
                    if (chart < 0)
                        chart = g_chartCount - 1;
                }
            }
            DrawCharthouseScreen(port, chart);
        }
        if (g_mouseXInt > 0x17 && g_mouseYInt > 0xb0 && g_mouseXInt < 0x37 && g_mouseYInt < 0xd0) {
            DrawSmallPanel(0x17, 0xb0, 4, 2, 2);
            DrawTextInColor(0x19, "HIRE", g_smallFont, g_drawSurface, 0x1d, 0xb6, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawCharthouseScreen(port, chart);
            if (g_helmsmanCount > 0) {
                HireHelmsman(port, chart);
                DrawCharthouseScreen(port, chart);
            }
        }
    } while (g_mouseXInt <= 0x120 || g_mouseYInt <= 0xb0 || g_mouseXInt >= 0x140 || g_mouseYInt >= 0xc0);
    DrawSmallPanel(0x120, 0xb0, 4, 2, 2);
    DrawTextInColor(0x19, "DONE", g_smallFont, g_drawSurface, 0x126, 0xb6, 0, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawCharthouseScreen(port, chart);
    CloseSoundStream();
}

/* FUNCTION: HST 0x00021F25 */
void GeneratePortCharts(int port)
{
    int chartCount;
    int minCount;
    char chosen[20];
    int half;
    int high;
    int i;
    int r;

    chartCount = -1;
    half = g_ports[port].sizeLevelUnk / 2;
    minCount = half + 1;
    high = half + 3;
    for (i = 0; i < 20; i++)
        chosen[i] = 0;
    for (i = 0; i < 20; i++) {
        if (g_charts[i].minX - 1 < g_portInfos[port].mapX && g_charts[i].minY - 1 < g_portInfos[port].mapY
            && g_charts[i].maxX + 1 > g_portInfos[port].mapX && g_charts[i].maxY + 1 > g_portInfos[port].mapY) {
            chosen[0] = 1;
            g_ports[port].chartList[0] = i;
            break;
        }
    }
    while (chartCount < minCount || chartCount > high)
        chartCount = RandomBelow(high);
    for (i = 1; i < chartCount; i++) {
        do {
            r = RandomBelow(20);
        } while (chosen[r] != 0);
        chosen[r] = 1;
        g_ports[port].chartList[i] = r;
    }
    g_chartCount = chartCount + 1;
    g_helmsmanCount = RandomBelow(g_ports[port].sizeLevelUnk / 3) + 1;
}

/* FUNCTION: HST 0x0002207E */
char ConfirmPortPrompt(void)
{
    for (;;) {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0)
            continue;
        if (g_mouseXInt > 0x64 && g_mouseYInt > 0x28 && g_mouseXInt < 0x94 && g_mouseYInt < 0x38) {
            DrawSmallPanel(0x64, 0x28, 6, 2, 4);
            DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x6a, 0x2e, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x64, 0x28, 6, 2, 3);
            DrawText("YES", g_smallFont, g_drawSurface, 0x6a, 0x2e, 0, 0);
            ShowSurface(g_drawSurface);
            return 1;
        }
        if (g_mouseXInt > 0x94 && g_mouseYInt > 0x28 && g_mouseXInt < 0xc4 && g_mouseYInt < 0x38) {
            DrawSmallPanel(0x94, 0x28, 6, 2, 4);
            DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0x9a, 0x2e, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x94, 0x28, 6, 2, 3);
            DrawText("NO", g_smallFont, g_drawSurface, 0x9a, 0x2e, 0, 0);
            ShowSurface(g_drawSurface);
            return 0;
        }
    }
}

/* FUNCTION: HST 0x0002227B */
void PlayPortMusic(int port)
{
    char *fileName;

    switch (g_portInfos[port].region) {
    case 0:
        fileName = "africa2.xmi";
        break;
    case 1:
        fileName = "japan.xmi";
        break;
    case 2:
        fileName = "arabic.xmi";
        break;
    case 3:
        fileName = "med.xmi";
        break;
    case 4:
        fileName = "carib2.xmi";
        break;
    case 5:
        fileName = "euro3.xmi";
        break;
    default:
        return;
    }
    PlayMusic(fileName);
}

/* FUNCTION: HST 0x000222F7 */
void LoadPortScene(int port)
{
    char name[16];
    unsigned int level;

    if (port == g_player.homePort) {
        strcpy(name, "euro000");
        LoadPaletteFile(g_palette, "europal.pal");
        OpenAnimStream("euro.fuz", g_telescopeImage, g_sceneImage);
    } else {
        switch (g_portInfos[port].region) {
        case 0:
            strcpy(name, "afri000");
            LoadPaletteFile(g_palette, "afripal.pal");
            OpenAnimStream("afri.fuz", g_telescopeImage, g_sceneImage);
            break;
        case 1:
            strcpy(name, "chin000");
            LoadPaletteFile(g_palette, "chinpal.pal");
            OpenAnimStream("asia.fuz", g_telescopeImage, g_sceneImage);
            break;
        case 2:
            strcpy(name, "indi000");
            LoadPaletteFile(g_palette, "indipal.pal");
            OpenAnimStream("mest.fuz", g_telescopeImage, g_sceneImage);
            break;
        case 3:
            strcpy(name, "medi000");
            LoadPaletteFile(g_palette, "medipal.pal");
            OpenAnimStream("medi.fuz", g_telescopeImage, g_sceneImage);
            break;
        case 4:
            strcpy(name, "cari000");
            LoadPaletteFile(g_palette, "caripal.pal");
            OpenAnimStream("cari.fuz", g_telescopeImage, g_sceneImage);
            break;
        case 5:
            strcpy(name, "euro000");
            LoadPaletteFile(g_palette, "europal.pal");
            OpenAnimStream("euro.fuz", g_telescopeImage, g_sceneImage);
            break;
        case 6:
            strcpy(name, "noth000");
            LoadPaletteFile(g_palette, "nothpal.pal");
            OpenAnimStream("noth.fuz", g_telescopeImage, g_sceneImage);
            break;
        }
    }
    PlayPortMusic(port);
    level = g_ports[port].sizeLevelUnk;
    switch (level) {
    case 0:
    case 1:
        strcat(name, "1.lbm");
        break;
    case 2:
    case 3:
        strcat(name, "2.lbm");
        break;
    case 4:
    case 5:
        strcat(name, "3.lbm");
        break;
    case 6:
    case 7:
        strcat(name, "4.lbm");
        break;
    case 8:
    case 9:
        strcat(name, "5.lbm");
        break;
    }
    LoadLbm(name, g_drawSurface, 0);
    CopySurfaceRectTransparent(g_sceneImage, 0, 0, 0x140, 0xc8, g_drawSurface, 0, 0);
    CopySurface(g_drawSurface, g_panelImageUnk);
    CopySurface(g_drawSurface, g_sceneImage);
}

/* FUNCTION: HST 0x00022543 */
char ShowWorldMap(char viewOnly)
{
    int x1;
    int y1;
    int x2;
    int y2;
    char text[40];
    char palette[768];
    int i;

    FadeOutPalette(0);
    LoadLbm("worldmap.lbm", g_drawSurface, 0);
    LoadPaletteFile(palette, "worldmap.pal");
    for (i = 0; i < 20; i++) {
        if (g_player.chartLevel[i] > 0) {
            x1 = g_charts[i].minX / 3.1125;
            y1 = g_charts[i].minY / 2.34375;
            x2 = g_charts[i].maxX / 3.1125;
            y2 = g_charts[i].maxY / 2.34375;
            DrawSurfaceRectOutline(g_drawSurface, x1, y1, x2, y2, 0x18, 0);
        }
    }
    for (i = 0; i < 20; i++) {
        if (g_player.chartLevel[i] > 0) {
            x1 = g_charts[i].minX / 3.1125;
            y1 = g_charts[i].minY / 2.34375;
            itoa(g_player.chartAge[i] / 12, text, 10);
            DrawText(text, g_smallFont, g_drawSurface, x1 + 2, y1 + 2, 0, 0);
        }
    }
    DrawText("Right click to cancel.", g_textFont, g_drawSurface, 0x9b, 0xae, 0, 0);
    ShowSurface(g_drawSurface);
    FadeInPalette(palette, 0);
    for (;;) {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        if (g_mouseRightHeld != 0)
            return 0;
        if (g_mouseLeftHeld == 0)
            continue;
        if (viewOnly != 0)
            continue;
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        g_seaViewX = g_mouseXInt * 3.1125;
        g_seaViewY = g_mouseYInt * 2.34375;
        g_seaViewX = g_seaViewX - 0x62;
        g_seaViewY -= 0x53;
        if (g_seaViewX < 0)
            g_seaViewX = 0;
        if (g_seaViewY < 0)
            g_seaViewY = 0;
        if (g_seaViewX + 0xc4 > 0x3e4)
            g_seaViewX -= g_seaViewX - 0x320;
        if (g_seaViewY + 0xc8 > 0x1c2)
            g_seaViewY -= g_seaViewY - 0xfa;
        return 1;
    }
}
