/* Part p2559B of the area game: the click on the sea view (HandleSeaViewClick, 0x2559B). It traces the ray from
 * the clicked column (CastSeaRay), shows the telescope picture of the port or ship that the ray hits with its name,
 * nation and size or type, and runs that object's prompt: the enemy message, Enter port, Board ship, the hail, or the
 * look-only loop. The original is the code at 0x2559B to 0x26534.
 */
#include <conio.h>
#include <dos.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x0002559B */
char HandleSeaViewClick(int viewX)
{
    char nationName[20];
    char levelName[20];
    char text[80];
    char mirrored;

    mirrored = 0;
    g_buttonHeld = 1;
    viewX += g_viewHeading;
    if (viewX > 0x77f)
        viewX -= 0x780;
    CastSeaRay(viewX, 0x480);
    if (g_target.code == 3 || g_target.code == 7 || g_target.code == 11 || g_target.code == 15 || g_target.code == 19) {
        int i;
        int port;
        for (i = 0; i < 62; i++)
            if (g_target.row == g_portInfos[i].mapX && g_target.col == g_portInfos[i].mapY)
                break;
        switch (g_portInfos[i].region) {
        case 0:
            LoadLbm("tele1.lbm", g_telescopeImage, 0);
            if (g_ports[i].sizeLevelUnk > 4)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            break;
        case 1:
            LoadLbm("tele1.lbm", g_telescopeImage, 0);
            if (g_ports[i].sizeLevelUnk > 4)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0x64, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0x64, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            break;
        case 2:
            LoadLbm("tele3.lbm", g_telescopeImage, 0);
            if (g_ports[i].sizeLevelUnk > 4)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            break;
        case 3:
            LoadLbm("tele2.lbm", g_telescopeImage, 0);
            if (g_ports[i].sizeLevelUnk > 4)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0x64, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0x64, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            break;
        case 4:
            LoadLbm("tele2.lbm", g_telescopeImage, 0);
            if (g_ports[i].sizeLevelUnk > 4)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            break;
        case 5:
            LoadLbm("tele3.lbm", g_telescopeImage, 0);
            if (g_ports[i].sizeLevelUnk > 4)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0x64, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0x64, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            break;
        case 6:
            LoadLbm("tele4.lbm", g_telescopeImage, 0);
            if (g_ports[i].sizeLevelUnk > 4)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            break;
        }
        LoadLbm("telering.lbm", g_telescopeImage, 0);
        CopySurfaceRectTransparent(g_telescopeImage, 0, 0, 0x83, 0x6d, g_drawSurface, 0x5b, 2);
        CopySurfaceRectTransparent(g_telescopeImage, 0, 0x6e, 0x140, 0x10, g_drawSurface, 0, 0x6e);
        switch (g_ports[i].sizeUnk) {
        case 0:
            strcpy(nationName, "Holland");
            break;
        case 1:
            strcpy(nationName, "England");
            break;
        case 2:
            strcpy(nationName, "Spain");
            break;
        case 3:
            strcpy(nationName, "France");
            break;
        case 4:
            strcpy(nationName, "Portugal");
            break;
        case 5:
            strcpy(nationName, "Neutral");
            break;
        }
        switch (g_ports[i].sizeLevelUnk) {
        case 0:
        case 1:
            strcpy(levelName, "Outpost");
            break;
        case 2:
        case 3:
            strcpy(levelName, "Settlement");
            break;
        case 4:
        case 5:
            strcpy(levelName, "Village");
            break;
        case 6:
        case 7:
            strcpy(levelName, "Town");
            break;
        case 8:
        case 9:
            strcpy(levelName, "City");
            break;
        }
        sprintf(text, "%s - %s - %s", g_portInfos[i].portName, nationName, levelName);
        DrawText(text, g_textFont, g_drawSurface, 0x50, 0x70, 0, 0);
        ShowSurface(g_drawSurface);
        if (g_target.distance < 0x140 && GetNationRelation(g_player.nation, g_ports[i].sizeUnk) == 1) {
            DrawPanel(0, 0, 20, 3, 1);
            DrawText("This is an enemy port - approach is impossible.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            ShapeCursor(0);
            PlayDigiClip("pv05.raw", g_player.nation);
            WaitForDoneButton(0x88, 0x14);
            CloseSoundStream();
            LoadShipClassImageUnk();
            return 0;
        }
        if (g_target.distance < 0x140) {
            DrawPanel(0, 0, 20, 2, 1);
            DrawText("Enter port?", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("Yes", g_messageArea, g_drawSurface, 0x76, 10, 0, 0);
            DrawText("No", g_messageArea, g_drawSurface, 0x9e, 10, 0, 0);
            DrawSmallPanel(0x5c, 4, 3, 3, 3);
            DrawSmallPanel(0xb3, 4, 3, 3, 3);
            ShowSurface(g_drawSurface);
            ShapeCursor(0);
            PlayDigiClip("pv29.raw", g_player.nation);
            for (;;) {
                DrawMouseCursor(g_drawSurface);
                UpdateSoundStream();
                if (kbhit())
                    HandleKeyPress();
                g_mouseXInt = g_mouseX;
                g_mouseYInt = g_mouseY;
                if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                    g_buttonHeld = 0;
                if (g_mouseLeftHeld != 0) {
                    if (g_mouseXInt > 0x5c && g_mouseYInt > 4 && g_mouseXInt < 0x74 && g_mouseYInt < 0x1c &&
                        g_buttonHeld == 0) {
                        g_buttonHeld = 1;
                        DrawSmallPanel(0x5c, 4, 3, 3, 4);
                        ShowSurface(g_drawSurface);
                        delay(50);
                        port = i;
                        g_portScreenActiveUnk = 1;
                        while (g_portScreenActiveUnk == 1) {
                            RunPortScreen(port);
                            if (g_portScreenActiveUnk != 0)
                                g_leaveVoyageUnk = RunCabinScreen(1);
                            if (g_leaveVoyageUnk == 1) {
                                FadeOutPalette(0);
                                return 1;
                            }
                            if (g_departurePortUnk > -1) {
                                port = g_departurePortUnk;
                            } else {
                                g_portScreenActiveUnk = 0;
                                LoadLbm("buf4.lbm", g_sceneImage, 0);
                                DrawShipPanel();
                                LoadShipClassImageUnk();
                                CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
                                if (g_stormActive != 0)
                                    LoadPaletteFile(g_palette, "storm.pal");
                                else
                                    LoadPaletteFile(g_palette, "calm.pal");
                            }
                        }
                        if (g_inCombat == 0)
                            UpdateSeaFrame();
                        else
                            UpdateSeaScreen();
                        LoadShipClassImageUnk();
                        DrawHeadingIndicatorUnk(2);
                        StepViewSprite(2);
                        DrawWindLevelSprite();
                        DrawSeaMinimap();
                        DrawPlayerShipStatus();
                        ShowSurface(g_drawSurface);
                        if (g_leaveVoyageRequestUnk == 0)
                            FadeInPalette(g_palette, 0);
                        return 0;
                    }
                    if (g_mouseXInt > 0xb3 && g_mouseYInt > 4 && g_mouseXInt < 0xcb && g_mouseYInt < 0x1c &&
                        g_buttonHeld == 0) {
                        g_buttonHeld = 1;
                        DrawSmallPanel(0xb3, 4, 3, 3, 4);
                        ShowSurface(g_drawSurface);
                        delay(50);
                        LoadShipClassImageUnk();
                        return 0;
                    }
                }
                HW_IDLE();
            }
        } else {
            for (;;) {
                DrawMouseCursor(g_drawSurface);
                UpdateSoundStream();
                if (kbhit())
                    HandleKeyPress();
                if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                    g_buttonHeld = 0;
                if (g_mouseLeftHeld != 0 && g_buttonHeld == 0)
                    break;
                HW_IDLE();
            }
        }
    } else if (g_target.code > 0x63 && g_target.code < 0x6e) {
        char sector;
        char headingSector;
        sector = g_viewHeading / 160 + 1;
        headingSector = g_ships[g_target.code - 100].heading;
        headingSector += 10 - sector;
        if (headingSector > 12)
            headingSector -= 12;
        if (headingSector < 1)
            headingSector += 12;
        if (headingSector < 1 || headingSector > 12)
            QuitToDos();
        if (headingSector < 9 && headingSector > 2)
            mirrored = 1;
        if (g_ships[g_target.code - 100].shipType < 4)
            LoadLbm("btele1.lbm", g_telescopeImage, 0);
        else
            LoadLbm("btele2.lbm", g_telescopeImage, 0);
        switch (g_ships[g_target.code - 100].shipType) {
        case 0:
            if (mirrored == 0)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                DrawMirroredSprite(g_telescopeImage, 0, 0, 0x6e, 0x63, g_drawSurface, 0x65, 0xc);
            break;
        case 1:
            if (mirrored == 0)
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                DrawMirroredSprite(g_telescopeImage, 0x6e, 0, 0x6e, 0x63, g_drawSurface, 0x65, 0xc);
            break;
        case 2:
            if (mirrored == 0)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0x64, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                DrawMirroredSprite(g_telescopeImage, 0, 0x64, 0x6e, 0x63, g_drawSurface, 0x65, 0xc);
            break;
        case 3:
            if (mirrored == 0)
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0x64, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                DrawMirroredSprite(g_telescopeImage, 0x6e, 0x64, 0x6e, 0x63, g_drawSurface, 0x65, 0xc);
            break;
        case 4:
            if (mirrored == 0)
                CopySurfaceRectTransparent(g_telescopeImage, 0, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                DrawMirroredSprite(g_telescopeImage, 0, 0, 0x6e, 0x63, g_drawSurface, 0x65, 0xc);
            break;
        case 5:
            if (mirrored == 0)
                CopySurfaceRectTransparent(g_telescopeImage, 0x6e, 0, 0x6e, 0x63, g_drawSurface, 0x66, 0xc);
            else
                DrawMirroredSprite(g_telescopeImage, 0x6e, 0, 0x6e, 0x63, g_drawSurface, 0x65, 0xc);
            break;
        }
        LoadLbm("telering.lbm", g_telescopeImage, 0);
        CopySurfaceRectTransparent(g_telescopeImage, 0, 0, 0x83, 0x6d, g_drawSurface, 0x5b, 2);
        CopySurfaceRectTransparent(g_telescopeImage, 0, 0x6e, 0x140, 0x10, g_drawSurface, 0, 0x6e);
        switch (g_ships[g_target.code - 100].nation) {
        case 0:
            strcpy(text, "Holland");
            break;
        case 1:
            strcpy(text, "England");
            break;
        case 2:
            strcpy(text, "Spain");
            break;
        case 3:
            strcpy(text, "France");
            break;
        case 4:
            strcpy(text, "Portugal");
            break;
        case 5:
            strcpy(text, "Neutral");
            break;
        }
        if (g_ships[g_target.code - 100].isPirate == 1)
            strcpy(text, "Pirates!");
        strcat(text, "     ");
        switch (g_ships[g_target.code - 100].shipType) {
        case 0:
            strcat(text, "Fluyt");
            break;
        case 1:
            strcat(text, "Corvette");
            break;
        case 2:
            strcat(text, "Merchant");
            break;
        case 3:
            strcat(text, "Frigate");
            break;
        case 4:
            strcat(text, "East Indiaman");
            break;
        case 5:
            strcat(text, "Fourth-Rate");
            break;
        }
        DrawText(text, g_textFont, g_drawSurface, 0x50, 0x70, 0, 0);
        if (g_inCombat != 0) {
            LoadShipClassImageUnk();
            CopySurfaceRect(g_panelImageUnk, 0x10a, 0x82, 0x35, 0x46, g_drawSurface, 0x10a, 0x82);
            DrawShipDamageChar(g_target.code - 100);
        }
        ShowSurface(g_drawSurface);
        if (g_target.distance < 0xc0 && GetNationRelation(g_player.nation, g_ships[g_target.code -
            100].nation) != 1 && g_inCombat == 0) {
            ShapeCursor(0);
            HailShip(g_target.code - 100);
            if (g_stormActive != 0) {
                LoadPaletteFile(g_palette, "storm.pal");
                LoadLbm("storm.lbm", g_seaViewImage, 0);
            } else {
                LoadPaletteFile(g_palette, "calm.pal");
                LoadLbm("calm.lbm", g_seaViewImage, 0);
            }
        } else if (g_inCombat != 0 && g_target.distance < 0x80 && g_ships[g_target.code - 100].progressUnk == -1) {
            DrawPanel(0, 0, 20, 2, 1);
            DrawText("Board ship?", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("Yes", g_messageArea, g_drawSurface, 0x76, 10, 0, 0);
            DrawText("No", g_messageArea, g_drawSurface, 0x9e, 10, 0, 0);
            DrawSmallPanel(0x5c, 4, 3, 3, 3);
            DrawSmallPanel(0xb3, 4, 3, 3, 3);
            ShowSurface(g_drawSurface);
            ShapeCursor(0);
            for (;;) {
                DrawMouseCursor(g_drawSurface);
                UpdateSoundStream();
                if (kbhit())
                    HandleKeyPress();
                g_mouseXInt = g_mouseX;
                g_mouseYInt = g_mouseY;
                if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                    g_buttonHeld = 0;
                if (g_mouseLeftHeld != 0) {
                    if (g_mouseXInt > 0x5c && g_mouseYInt > 4 && g_mouseXInt < 0x74 && g_mouseYInt < 0x1c &&
                        g_buttonHeld == 0) {
                        g_buttonHeld = 1;
                        DrawSmallPanel(0x5c, 4, 3, 3, 4);
                        ShowSurface(g_drawSurface);
                        delay(50);
                        RunBoarding(g_target.code - 100, 0);
                        DrawCannonStatus();
                        return 0;
                    }
                    if (g_mouseXInt > 0xb3 && g_mouseYInt > 4 && g_mouseXInt < 0xcb && g_mouseYInt < 0x1c &&
                        g_buttonHeld == 0) {
                        g_buttonHeld = 1;
                        DrawSmallPanel(0xb3, 4, 3, 3, 4);
                        ShowSurface(g_drawSurface);
                        delay(50);
                        break;
                    }
                }
                HW_IDLE();
            }
        } else {
            ShowSurface(g_drawSurface);
            do {
                DrawMouseCursor(g_drawSurface);
                UpdateSoundStream();
                if (kbhit())
                    HandleKeyPress();
                if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                    g_buttonHeld = 0;
                HW_IDLE();
            } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        }
        if (g_inCombat != 0) {
            CopySurfaceRect(g_panelImageUnk, 0x10a, 0x82, 0x13e, 0xc7, g_drawSurface, 0x10a, 0x82);
            g_seaScreenDirty = 1;
        }
    }
    LoadShipClassImageUnk();
    return 0;
}
