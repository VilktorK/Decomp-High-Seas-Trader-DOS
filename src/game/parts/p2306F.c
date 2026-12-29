/* Part p2306F of the area game: one visit to a port (RunPortScreen, 0x2306F to 0x249BC, unit u10B8B). It rolls the
 * visit data of a new port (morale, tavern people, offers, helmsmen, passengers), draws the port screen, and loops
 * on the mouse over the six hot rectangles (tavern, market, charthouse, bank, dock, leave port), the estate, the
 * wage and helmsman prompts, and the departure.
 */
#include <conio.h>
#include <math.h>
#include <stdio.h>

#include "hst.h"

/* The six hot rectangles of a port's region, copied as one block (96 bytes, 0x18 dwords). */
typedef struct RectSet {
    Rect rect[6];
} RectSet;

/* The hot rectangles of region r start at g_regionRects[6 * r]: 6 rectangles of 16 bytes each. */
#define REGION_HOT(first) (*(RectSet *)&g_regionRects[first])

/* Inside a hot rectangle: x > left, y > top, x < right, y < bottom (the original's strict tests). */
#define INSIDE(r) (g_mouseXInt > (r).left && g_mouseYInt > (r).top && g_mouseXInt < (r).right && g_mouseYInt < (r).bottom)

/* The fixed rectangle of Visit Estate, at 130 to 170 by 146 to 175. */
#define ESTATE_HOT (g_mouseXInt > 0x82 && g_mouseYInt > 0x92 && g_mouseXInt < 0xaa && g_mouseYInt < 0xaf)

/* FUNCTION: HST 0x0002306F */
void RunPortScreen(int portIndex)
{
    unsigned char menuResult;
    char leave;
    int frame = 0;
    char personIndex = -1;
    HwFloat angle;
    float share;
    double before;
    /* The change of morale by wage rate, for sailors, soldiers and apprentices. */
    char wageMorale[16][3] = {
        { -10, -20, -25 }, { -5, -15, -20 }, { -3, -10, -15 }, { 0, -5, -10 },
        { 1, -3, -7 }, { 2, 0, -4 }, { 3, 1, -2 }, { 4, 2, 0 },
        { 5, 3, 1 }, { 6, 4, 2 }, { 8, 5, 3 }, { 10, 6, 4 },
        { 12, 8, 5 }, { 14, 10, 6 }, { 17, 12, 8 }, { 20, 15, 10 }
    };
    RectSet hot;
    char msg[100];
    int stripY;
    float dx;
    int k;
    char i;
    char found;

    FadeOutPalette(0);
    FreeSeaMap();
    g_stormActive = 0;
    g_encounter.active = 0;
    for (k = 0; k < 3; k++) {
        g_ships[k].shipType = 0xff;
        g_ships[k].useAltSpeedUnk = 0;
        g_activeShipCount = 0;
    }
    if (g_portInfos[portIndex].region == 0 || g_portInfos[portIndex].region == 4 || g_portInfos[portIndex].region == 5)
        stripY = 0xb1;
    else
        stripY = 4;
    if (g_player.sailorCount > 0) {
        share = (float)g_player.sailorCount / (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount);
        g_player.morale += wageMorale[g_player.sailorWageRate][1] * share;
    }
    if (g_player.soldierCount > 0) {
        share = (float)g_player.soldierCount / (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount);
        g_player.morale += wageMorale[g_player.soldierWageRate][2] * share;
    }
    if (g_player.apprenticeCount > 0) {
        share = (float)g_player.apprenticeCount / (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount);
        g_player.morale += wageMorale[g_player.apprenticeWageRate][0] * share;
    }
    if (g_player.morale > 100)
        g_player.morale = 100;
    if (g_player.homePort == portIndex && TryGrantNextTitle() == 1) {
        FadeOutPalette(0x1e);
        return;
    }
    g_tavernOutcomeUnk = -1;
    LoadPortScene(portIndex);
    if (g_player.homePort == portIndex) {
        hot = REGION_HOT(30);
    } else {
        switch (g_portInfos[portIndex].region) {
        case 0:
            hot = REGION_HOT(0);
            break;
        case 1:
            hot = REGION_HOT(6);
            break;
        case 2:
            hot = REGION_HOT(12);
            break;
        case 3:
            hot = REGION_HOT(18);
            break;
        case 4:
            hot = REGION_HOT(24);
            break;
        case 5:
            hot = REGION_HOT(30);
            break;
        case 6:
            hot = REGION_HOT(36);
            break;
        default:
            break;
        }
    }
    /* The heading to the port: the direction of the offset in degrees, then in 1920ths of a turn. */
    {
        int px = g_playerX >> 6;
        int py = g_playerY >> 6;

        angle = g_portInfos[portIndex].mapY - py;
        dx = g_portInfos[portIndex].mapX - px;
        angle = atan2(angle, dx);
        angle *= 57.2884;
        HW_STORED(angle);
    }
    if (angle < 0)
        angle += 360;
    HW_STORED(angle);
    angle += 180;
    if (angle > 359) {
        HW_STORED(angle);
        angle -= 360;
    }
    HW_STORED(angle);
    angle *= 5.3333;
    g_playerHeading = angle;
    g_viewHeading = g_playerHeading - 0xa0;
    if (g_viewHeading < 0)
        g_viewHeading += 0x780;
    g_voyageViewIndex = 0;
    found = 0;
    for (i = 0; i < g_player.visitedPortCount; i++) {
        if (g_player.visitedPorts[i] == portIndex)
            found = 1;
    }
    if (!found) {
        g_player.visitedPorts[g_player.visitedPortCount] = portIndex;
        g_portInfos[portIndex].revealed = 1;
        before = g_player.nobility;
        g_player.visitedPortCount++;
        g_player.nobility = before + 1.6;
        if (g_eventKindSeenUnk[g_portInfos[portIndex].eventKind] == 0) {
            g_eventKindSeenUnk[g_portInfos[portIndex].eventKind] = 1;
            /* The jump table of the original has one target for all seven kinds: the compiler removed what they did, a
             * store that nothing reads. Which variable it was is not known. */
            switch (g_portInfos[portIndex].eventKind) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                k = 0;
                break;
            }
        }
    }
    g_waveTimerUnk = 0;
    g_player.monthsSinceResetUnk = 0;
    g_tavernStepUnk = 0;
    if (g_player.homePort == portIndex && g_player.estateLevelUnk > 0)
        CopySurfaceRect(g_buf3ImageUnk, 0x114, 0x8c, 0x28, 0x1e, g_drawSurface, 0x82, 0x92);
    ShowSurface(g_drawSurface);
    FadeInPalette(g_palette, 0);
    AnnounceShipReady(portIndex);
    if (g_visitPortIndex != portIndex) {
        SettlePassengersAtPort(portIndex);
        g_tavernSoldierMorale = RandomBelow(0x4c) + 0x19;
        g_tavernSailorMorale = RandomBelow(0x4c) + 0x19;
        g_tavernApprenticeMorale = RandomBelow(0x4c) + 0x19;
        switch (g_ports[portIndex].sizeLevelUnk) {
        case 0:
            g_tavernOption2Unk = RandomBelow(0x15) - 10;
            g_tavernOption0Unk = RandomBelow(0xb) - 5;
            g_tavernOption1Unk = RandomBelow(0x10) - 10;
            break;
        case 1:
            g_tavernOption2Unk = RandomBelow(0x14) - 7;
            g_tavernOption0Unk = RandomBelow(0xb) - 3;
            g_tavernOption1Unk = RandomBelow(0x10) - 8;
            break;
        case 2:
            g_tavernOption2Unk = RandomBelow(0x13) - 4;
            g_tavernOption0Unk = RandomBelow(0xb) - 1;
            g_tavernOption1Unk = RandomBelow(0x10) - 6;
            break;
        case 3:
            g_tavernOption2Unk = RandomBelow(0x11) - 2;
            g_tavernOption0Unk = RandomBelow(0xb);
            g_tavernOption1Unk = RandomBelow(0xd) - 3;
            break;
        case 4:
            g_tavernOption2Unk = RandomBelow(0x11) + 1;
            g_tavernOption0Unk = RandomBelow(0xb) + 2;
            g_tavernOption1Unk = RandomBelow(0xd) - 1;
            break;
        case 5:
            g_tavernOption2Unk = RandomBelow(0x10) + 4;
            g_tavernOption0Unk = RandomBelow(0xb) + 3;
            g_tavernOption1Unk = RandomBelow(0xd) + 1;
            break;
        case 6:
            g_tavernOption2Unk = RandomBelow(0xe) + 7;
            g_tavernOption0Unk = RandomBelow(0xb) + 5;
            g_tavernOption1Unk = RandomBelow(0xd) + 3;
            break;
        case 7:
            g_tavernOption2Unk = RandomBelow(0xe) + 9;
            g_tavernOption0Unk = RandomBelow(0xb) + 7;
            g_tavernOption1Unk = RandomBelow(0xc) + 6;
            break;
        case 8:
            g_tavernOption2Unk = RandomBelow(0xc) + 12;
            g_tavernOption0Unk = RandomBelow(0xb) + 8;
            g_tavernOption1Unk = RandomBelow(0xb) + 8;
            break;
        case 9:
            g_tavernOption2Unk = RandomBelow(0xb) + 15;
            g_tavernOption0Unk = RandomBelow(0xb) + 10;
            g_tavernOption1Unk = RandomBelow(0xb) + 10;
            break;
        }
        if (g_tavernOption2Unk < 0)
            g_tavernOption2Unk = 0;
        if (g_tavernOption0Unk < 0)
            g_tavernOption0Unk = 0;
        if (g_tavernOption1Unk < 0)
            g_tavernOption1Unk = 0;
        GenerateShipOffers(portIndex);
        GeneratePortCharts(portIndex);
        g_helmsmanCount = RandomBelow(g_ports[portIndex].sizeLevelUnk / 3) + 1;
        GenerateHelmsmen(g_helmsmanCount, portIndex);
        if (g_player.nation == g_ports[portIndex].sizeUnk)
            RunTaxCollector();
        for (i = 0; i < 6; i++) {
            if (g_tavernPeople[i].portIndex == portIndex) {
                personIndex = i;
                break;
            }
        }
        g_visitClassUnk = RandomBelow(0x14) + g_ports[portIndex].sizeLevelUnk;
        if (g_visitClassUnk < 9)
            g_visitClassUnk = 0;
        else if (g_visitClassUnk < 0x17)
            g_visitClassUnk = 1;
        else
            g_visitClassUnk = 2;
        if (g_visitClassUnk == 2 && g_homeGoldTierUnk > -1)
            g_visitClassUnk = 1;
        if (g_visitClassUnk == 2 && personIndex > -1)
            g_visitClassUnk = 1;
        if (g_visitClassUnk > 0) {
            GeneratePassengers(g_visitClassUnk, portIndex);
        } else {
            g_passengerOffers[0].kind = -1;
            g_passengerOffers[1].kind = -1;
            g_passengerOffers[0].available = 0;
            g_passengerOffers[1].available = 0;
        }
        g_visitPortIndex = portIndex;
    }
    g_homeGoldTierUnk = -1;
    if (g_player.homePort == portIndex) {
        personIndex = -1;
        if (g_player.gold >= g_estatePriceUnk2 && !g_player.estateTierBlockedUnk[2])
            g_homeGoldTierUnk = 2;
        else if (g_player.gold >= g_estatePriceUnk1 && !g_player.estateTierBlockedUnk[1])
            g_homeGoldTierUnk = 1;
        else if (g_player.gold >= g_estatePriceUnk0 && !g_player.estateTierBlockedUnk[0])
            g_homeGoldTierUnk = 0;
    }
    g_currentPort = portIndex;
    g_player.cargoLoad = CalcTotalTons();
    if (!g_inPortUnk)
        RunDockmasterNews();
    g_player.holdWater = 0;
    for (;;) {
        HW_PACE(4800, 1);
        CopySurface(g_panelImageUnk, g_drawSurface);
        frame++;
        if (frame == 0xf + g_delayTable[DELAY_ANIM_CYCLE_EXTRA]) {
            frame = 0;
            if (g_animationsOn) {
                AdvanceAnimFrame();
                CopySurfaceRectTransparent(g_sceneImage, 0, 0, 0x140, 0xc8, g_drawSurface, 0, 0);
                CopySurface(g_drawSurface, g_panelImageUnk);
            }
        }
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld != 0) {
            if (INSIDE(hot.rect[5]) && g_player.shipType != -1 && !g_buttonHeld) {
                g_buttonHeld = 1;
                leave = 1;
                menuResult = RunPortMenu();
                switch (menuResult) {
                case 0:
                    CopySurface(g_panelImageUnk, g_drawSurface);
                    ShowSurface(g_drawSurface);
                    g_portScreenActiveUnk = 0;
                    g_departurePortUnk = -1;
                    break;
                case 1:
                    g_departurePortUnk = portIndex;
                    g_portScreenActiveUnk = 1;
                    CloseAnimStream();
                    FadeOutPalette(0);
                    LoadSeaMap();
                    LoadPortCoordsAndRegionTables();
                    return;
                case 2:
                    leave = 0;
                    break;
                }
                if (g_player.wagesOwed > 0 && menuResult == 0) {
                    if (g_player.wagesOwed <= g_player.gold) {
                        DrawPanel(0, 0, 0x14, 3, 1);
                        DrawText("Now that you can afford them, you pay the", g_messageArea, g_drawSurface, 0xa,
                            0xa, 0, 0);
                        DrawText("wages you owe your crew.", g_messageArea, g_drawSurface, 0xa, 0x14, 0, 0);
                        PlayDigiClip("pv01.raw", g_player.nation);
                        WaitForDoneButton(0xc8, 0x14);
                        CloseSoundStream();
                        g_ledgers[0].expense5Unk += g_player.wagesOwed;
                        g_player.gold -= g_player.wagesOwed;
                        g_player.wagesOwed = 0;
                        g_player.morale += 3;
                        if (g_player.morale > 100)
                            g_player.morale = 100;
                    } else {
                        DrawPanel(0, 0, 0x14, 5, 1);
                        sprintf(msg, "%s %d %s", "You still owe", g_player.wagesOwed, "in wages to your crew.");
                        DrawText(msg, g_messageArea, g_drawSurface, 0xa, 0xa, 0, 0);
                        DrawText("Are you sure you want to leave without", g_messageArea, g_drawSurface, 0xa, 0x14,
                            0, 0);
                        DrawText("enough gold to pay them?", g_messageArea, g_drawSurface, 0xa, 0x1e, 0, 0);
                        DrawSmallPanel(0x64, 0x28, 6, 2, 3);
                        DrawSmallPanel(0x94, 0x28, 6, 2, 3);
                        DrawText("YES", g_smallFont, g_drawSurface, 0x6a, 0x2e, 0, 0);
                        DrawText("NO", g_smallFont, g_drawSurface, 0x9a, 0x2e, 0, 0);
                        ShowSurface(g_drawSurface);
                        PlayDigiClip("pv02.raw", g_player.nation);
                        if (ConfirmPortPrompt() == 1) {
                            g_player.morale -= 0x14;
                            if (g_player.morale < 0)
                                g_player.morale = 0;
                        } else {
                            leave = 0;
                            CloseAnimStream();
                            LoadPortScene(portIndex);
                        }
                        CloseSoundStream();
                    }
                }
                if (!g_player.hasHelmsman && menuResult == 0) {
                    DrawPanel(0, 0, 0x14, 4, 1);
                    DrawText("You do not have a helmsman. Are you sure you", g_messageArea, g_drawSurface, 0xa,
                        0xa, 0, 0);
                    DrawText("want to leave the port?", g_messageArea, g_drawSurface, 0xa, 0x14, 0, 0);
                    DrawSmallPanel(0x64, 0x28, 6, 2, 3);
                    DrawSmallPanel(0x94, 0x28, 6, 2, 3);
                    DrawText("YES", g_smallFont, g_drawSurface, 0x6a, 0x2e, 0, 0);
                    DrawText("NO", g_smallFont, g_drawSurface, 0x9a, 0x2e, 0, 0);
                    ShowSurface(g_drawSurface);
                    PlayDigiClip("pv38.raw", g_player.nation);
                    if (ConfirmPortPrompt() == 0)
                        leave = 0;
                    CloseSoundStream();
                }
                if (menuResult == 0) {
                    if (g_player.nation == g_ports[portIndex].sizeUnk) {
                        if (RunTaxCollector() == 0)
                            leave = 0;
                    }
                }
                if (leave != 0) {
                    CloseAnimStream();
                    RollCrewDesertion();
                    if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1) {
                        DrawPanel(0, 0, 0x14, 3, 1);
                        DrawText("None of your crew are alive!", g_messageArea, g_drawSurface, 0xa, 0xa, 0, 0);
                        WaitForDoneButton(0x88, 0x14);
                        ReplaceLostShip(1);
                    }
                    FadeOutPalette(0);
                    LoadLbm("buf4.lbm", g_sceneImage, 0);
                    if (g_stormActive)
                        LoadPaletteFile(g_palette, "storm.pal");
                    else
                        LoadPaletteFile(g_palette, "calm.pal");
                    g_currentPort = -1;
                    LoadSeaMap();
                    LoadPortCoordsAndRegionTables();
                    for (i = 0; i < 3; i++) {
                        if (g_ships[i].shipType != -1) {
                            g_ships[i].savedSeaCellUnk = HW_SEA_CELL(g_ships[i].worldRow >> 6, g_ships[i].worldCol >> 6);
                            HW_SEA_CELL(g_ships[i].worldRow >> 6, g_ships[i].worldCol >> 6) = i + 100;
                        }
                    }
                    DrawShipPanel();
                    LoadShipClassImageUnk();
                    CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
                    g_isSailingUnk = 0;
                    g_player.holdWater = 0;
                    AssignPlayerCrew();
                    UpdateGoldAndCrewStatus(1);
                    if (g_tavernOutcomeUnk == 0)
                        SpawnShipGroup(0, g_ports[portIndex].sizeUnk);
                    if (g_tavernOutcomeUnk == 1)
                        SpawnShipGroup(1, g_ports[portIndex].sizeUnk);
                    RerollRandomZone();
                    PlayMusic("navigate.xmi");
                    return;
                }
            } else if (ESTATE_HOT && !g_buttonHeld && g_player.homePort == portIndex && g_player.estateLevelUnk > 0) {
                g_buttonHeld = 1;
                CloseAnimStream();
                RunEstateScreen();
                LoadPortScene(portIndex);
                PlayPortMusic(portIndex);
                ShowSurface(g_drawSurface);
                FadeInPalette(g_palette, 0);
            } else if (INSIDE(hot.rect[0]) && !g_buttonHeld) {
                g_buttonHeld = 1;
                CloseAnimStream();
                RunTavernScreen(portIndex, personIndex);
                if (g_tavernPeople[personIndex].portIndex == -1)
                    personIndex = -1;
            } else if (INSIDE(hot.rect[4]) && !g_buttonHeld) {
                g_buttonHeld = 1;
                RunDockMenu(portIndex);
                CloseAnimStream();
                LoadPortScene(portIndex);
            } else if (INSIDE(hot.rect[1]) && !g_buttonHeld) {
                g_buttonHeld = 1;
                CloseAnimStream();
                RunMarketScreen(portIndex);
                LoadPortScene(portIndex);
                ShowSurface(g_drawSurface);
                FadeInPalette(g_palette, 0);
            } else if (INSIDE(hot.rect[3]) && g_ports[portIndex].sizeUnk != 5 && !g_buttonHeld) {
                g_buttonHeld = 1;
                RunBankScreen(portIndex);
            } else if (INSIDE(hot.rect[2]) && !g_buttonHeld) {
                g_buttonHeld = 1;
                RunCharthouse(portIndex);
                FadeOutPalette(0);
                CloseAnimStream();
                LoadPortScene(portIndex);
                ShowSurface(g_drawSurface);
                FadeInPalette(g_palette, 0);
            } else {
                g_buttonHeld = 1;
            }
        }
        /* The hover labels: the hot rectangle under the mouse shows its name. */
        if (INSIDE(hot.rect[0])) {
            CopySurface(g_panelImageUnk, g_drawSurface);
            DrawTileStripUnk(0x2f, stripY, 0xe);
            DrawText(g_ports[portIndex].name, g_messageArea, g_drawSurface, 0x34, stripY + 4, 0, 0);
            DrawText("Enter Tavern", g_messageArea, g_drawSurface, 0xa0, stripY + 4, 0, 0);
        } else if (INSIDE(hot.rect[5])) {
            CopySurface(g_panelImageUnk, g_drawSurface);
            DrawTileStripUnk(0x2f, stripY, 0xe);
            DrawText(g_ports[portIndex].name, g_messageArea, g_drawSurface, 0x34, stripY + 4, 0, 0);
            DrawText("Leave Port", g_messageArea, g_drawSurface, 0xa0, stripY + 4, 0, 0);
        } else if (INSIDE(hot.rect[4])) {
            CopySurface(g_panelImageUnk, g_drawSurface);
            DrawTileStripUnk(0x2f, stripY, 0xe);
            DrawText(g_ports[portIndex].name, g_messageArea, g_drawSurface, 0x34, stripY + 4, 0, 0);
            DrawText("Enter Dock", g_messageArea, g_drawSurface, 0xa0, stripY + 4, 0, 0);
        } else if (INSIDE(hot.rect[3]) && g_ports[portIndex].sizeUnk != 5) {
            CopySurface(g_panelImageUnk, g_drawSurface);
            DrawTileStripUnk(0x2f, stripY, 0xe);
            DrawText(g_ports[portIndex].name, g_messageArea, g_drawSurface, 0x34, stripY + 4, 0, 0);
            DrawText("Enter Bank", g_messageArea, g_drawSurface, 0xa0, stripY + 4, 0, 0);
        } else if (INSIDE(hot.rect[2])) {
            CopySurface(g_panelImageUnk, g_drawSurface);
            DrawTileStripUnk(0x2f, stripY, 0xe);
            DrawText(g_ports[portIndex].name, g_messageArea, g_drawSurface, 0x34, stripY + 4, 0, 0);
            DrawText("Enter Charthouse", g_messageArea, g_drawSurface, 0xa0, stripY + 4, 0, 0);
        } else if (INSIDE(hot.rect[1])) {
            CopySurface(g_panelImageUnk, g_drawSurface);
            DrawTileStripUnk(0x2f, stripY, 0xe);
            DrawText(g_ports[portIndex].name, g_messageArea, g_drawSurface, 0x34, stripY + 4, 0, 0);
            DrawText("Enter Market", g_messageArea, g_drawSurface, 0xa0, stripY + 4, 0, 0);
        } else if (ESTATE_HOT && g_player.homePort == portIndex && g_player.estateLevelUnk > 0) {
            CopySurface(g_panelImageUnk, g_drawSurface);
            DrawTileStripUnk(0x2f, stripY, 0xe);
            DrawText(g_ports[portIndex].name, g_messageArea, g_drawSurface, 0x34, stripY + 4, 0, 0);
            DrawText("Visit Estate", g_messageArea, g_drawSurface, 0xa0, stripY + 4, 0, 0);
        }
        if (g_player.homePort == portIndex && g_player.estateLevelUnk > 0)
            CopySurfaceRect(g_buf3ImageUnk, 0x114, 0x8c, 0x28, 0x1d, g_drawSurface, 0x82, 0x92);
        ShowSurface(g_drawSurface);
    }
}
