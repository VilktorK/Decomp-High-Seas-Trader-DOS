/* Part p22820 of the area game: the captain's cabin screen (RunCabinScreen). It draws cabin.lbm with the
 * plaque, plays cabin.xmi, then polls the mouse and the keyboard. The hotspot under the mouse shows its
 * caption; a click runs that hotspot's screen: the charts or world map, game options, repair, rations, the
 * logs, the titles or the guild ratings. A click on the exit area leaves the cabin. The original is the code
 * at 0x22820 to 0x2300B (2028 bytes).
 */
#include <conio.h>

#include "hst.h"

/* FUNCTION: HST 0x00022820 */
char RunCabinScreen(char inPortUnk)
{
    int frame;

    frame = 0;
    FadeOutPalette(0);
    LoadLbm("plaque.lbm", g_panelImageUnk, 0);
    LoadLbm("cabin.lbm", g_sceneImage, 0);
    LoadPaletteFile(g_palette, "cabin.pal");
    CloseAnimStream();
    CopySurfaceRectTransparent(g_panelImageUnk, g_player.rank << 5, 0, 0x20, 0x1d, g_sceneImage, 0x84, 0x34);
    CopySurface(g_sceneImage, g_drawSurface);
    ShowSurface(g_drawSurface);
    PlayMusic("cabin.xmi");
    FadeInPalette(g_palette, 0);
    for (;;) {
        HW_PACE(1600, 1);
        frame++;
        if (frame == 15 + g_delayTable[DELAY_ANIM_CYCLE_EXTRA])
            frame ^= 15 + g_delayTable[DELAY_ANIM_CYCLE_EXTRA];
        CopySurfaceRectTransparent(g_panelImageUnk, g_player.rank << 5, 0, 0x20, 0x1d, g_sceneImage, 0x84, 0x34);
        CopySurface(g_sceneImage, g_drawSurface);
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseXInt > 0 && g_mouseYInt > 0x15 && g_mouseXInt < 0x2e && g_mouseYInt < 0x87) {
            DrawTileStripUnk(0x82, 0, 6);
            DrawText("Exit Cabin", g_messageArea, g_drawSurface, 0x8c, 3, 0, 0);
        } else if (g_mouseXInt > 0 && g_mouseYInt > 0xa0 && g_mouseXInt < 0x54 && g_mouseYInt < 0xc7) {
            DrawTileStripUnk(0x82, 0, 7);
            DrawText("Browse charts", g_messageArea, g_drawSurface, 0x8c, 3, 0, 0);
        } else if (g_mouseXInt > 0xa9 && g_mouseYInt > 0x36 && g_mouseXInt < 0xca && g_mouseYInt < 0x5e) {
            DrawTileStripUnk(0x82, 0, 6);
            DrawText("Game options", g_messageArea, g_drawSurface, 0x8c, 3, 0, 0);
        } else if (g_mouseXInt > 0xeb && g_mouseYInt > 0x65 && g_mouseXInt < 0x109 && g_mouseYInt < 0x71) {
            DrawTileStripUnk(0x82, 0, 6);
            DrawText("Repair ship", g_messageArea, g_drawSurface, 0x8c, 3, 0, 0);
        } else if (g_mouseXInt > 0xe5 && g_mouseYInt > 0x74 && g_mouseXInt < 0x111 && g_mouseYInt < 0x85) {
            DrawTileStripUnk(0x82, 0, 4);
            DrawText("Rations", g_messageArea, g_drawSurface, 0x8c, 3, 0, 0);
        } else if (g_mouseXInt > 0x5f && g_mouseYInt > 0x4c && g_mouseXInt < 0xa3 && g_mouseYInt < 0x5d) {
            DrawTileStripUnk(0x82, 0, 6);
            DrawText("View Logs", g_messageArea, g_drawSurface, 0x8c, 3, 0, 0);
        } else if (g_mouseXInt > 0x82 && g_mouseYInt > 0x34 && g_mouseXInt < 0x9b && g_mouseYInt < 0x49) {
            DrawTileStripUnk(0x82, 0, 6);
            DrawText("View Titles", g_messageArea, g_drawSurface, 0x8c, 3, 0, 0);
        } else if (g_mouseXInt > 0x4c && g_mouseYInt > 0x25 && g_mouseXInt < 0x79 && g_mouseYInt < 0x4a) {
            DrawTileStripUnk(0x82, 0, 6);
            DrawText("Guild Ratings", g_messageArea, g_drawSurface, 0x88, 3, 0, 0);
        }
        ShowSurface(g_drawSurface);
        if (g_mouseLeftHeld == 0)
            continue;
        if (g_mouseXInt > 0 && g_mouseYInt > 0x15 && g_mouseXInt < 0x2e && g_mouseYInt < 0x87 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            FadeOutPalette(0);
            CloseAnimStream();
            LoadShipClassImageUnk();
            return 0;
        }
        if (g_mouseXInt > 0 && g_mouseYInt > 0xa0 && g_mouseXInt < 0x54 && g_mouseYInt < 0xc7 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawShipPanel();
            LoadShipClassImageUnk();
            if (inPortUnk == 0) {
                BrowseCharts();
            } else {
                ShowWorldMap(1);
                FadeOutPalette(0);
                CopySurface(g_sceneImage, g_drawSurface);
                ShowSurface(g_drawSurface);
                FadeInPalette(g_palette, 0);
            }
            CloseAnimStream();
            if (g_routeRequested != 0)
                return 0;
            LoadLbm("cabin.lbm", g_sceneImage, 0);
            LoadLbm("plaque.lbm", g_panelImageUnk, 0);
            CopySurfaceRectTransparent(g_panelImageUnk, g_player.rank << 5, 0, 0x20, 0x1d, g_sceneImage, 0x84, 0x34);
            CopySurface(g_sceneImage, g_drawSurface);
            ShowSurface(g_drawSurface);
            continue;
        }
        if (g_mouseXInt > 0xa9 && g_mouseYInt > 0x36 && g_mouseXInt < 0xca && g_mouseYInt < 0x5e && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            if (RunGameOptions() == 1) {
                g_leaveVoyageUnk = 1;
                FadeOutPalette(0);
                CloseAnimStream();
                return 1;
            }
            CloseAnimStream();
            LoadLbm("cabin.lbm", g_sceneImage, 0);
            LoadLbm("plaque.lbm", g_panelImageUnk, 0);
            CopySurfaceRectTransparent(g_panelImageUnk, g_player.rank << 5, 0, 0x20, 0x1d, g_sceneImage, 0x84, 0x34);
            CopySurface(g_sceneImage, g_drawSurface);
            ShowSurface(g_drawSurface);
            continue;
        }
        if (g_mouseXInt > 0xeb && g_mouseYInt > 0x65 && g_mouseXInt < 0x109 && g_mouseYInt < 0x71 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            RepairShipIfSupplies();
            CloseAnimStream();
            LoadLbm("cabin.lbm", g_sceneImage, 0);
            LoadLbm("plaque.lbm", g_panelImageUnk, 0);
            CopySurfaceRectTransparent(g_panelImageUnk, g_player.rank << 5, 0, 0x20, 0x1d, g_sceneImage, 0x84, 0x34);
            CopySurface(g_sceneImage, g_drawSurface);
            ShowSurface(g_drawSurface);
            continue;
        }
        if (g_mouseXInt > 0xe5 && g_mouseYInt > 0x74 && g_mouseXInt < 0x111 && g_mouseYInt < 0x85 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            RunRationsScreen();
            UpdateRateTotalsUnk();
            continue;
        }
        if (g_mouseXInt > 0x5f && g_mouseYInt > 0x4c && g_mouseXInt < 0xa3 && g_mouseYInt < 0x5d && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            RunCabinLogMenu();
            CloseAnimStream();
            LoadLbm("cabin.lbm", g_sceneImage, 0);
            continue;
        }
        if (g_mouseXInt > 0x82 && g_mouseYInt > 0x34 && g_mouseXInt < 0x9b && g_mouseYInt < 0x49 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            ShowTitles();
            CloseAnimStream();
            LoadLbm("cabin.lbm", g_sceneImage, 0);
            CopySurface(g_sceneImage, g_drawSurface);
            ShowSurface(g_drawSurface);
            FadeInPalette(g_palette, 0);
            continue;
        }
        if (g_mouseXInt > 0x4c && g_mouseYInt > 0x25 && g_mouseXInt < 0x79 && g_mouseYInt < 0x4a && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            ShowGuildRatings();
            CloseAnimStream();
            LoadLbm("cabin.lbm", g_sceneImage, 0);
            CopySurface(g_sceneImage, g_drawSurface);
            ShowSurface(g_drawSurface);
            FadeInPalette(g_palette, 0);
            continue;
        }
        g_buttonHeld = 1;
    }
}
