#include <conio.h>
#include <dos.h>
#include <stdlib.h>

#include "hst.h"

/* A mouse hit test of the sea screen: the left button is down, and the point lies strictly inside
 * the rectangle (x0, y0) to (x1, y1). The order of the tests is the order of the original. */
#define MOUSE_INSIDE(x0, x1, y0, y1) \
    (g_mouseLeftHeld != 0 && g_mouseXInt > (x0) && g_mouseYInt > (y0) && g_mouseXInt < (x1) && g_mouseYInt < (y1))

#define SEA_CELL_WIND_LIKE(c) ((c) <= 0xc7 || (c) >= 0xd4 ? 1 : 0)

/* FUNCTION: HST 0x0002FB93 */
void RunVoyage(void)
{
    int shipNo;
    int headingSector;
    char fireKey4;
    char steer;
    int cellCode;
    char sailFlag;
    char sailToggle;
    int dx;
    char altFound;
    char turned;
    int idx;
    int dy;
    char fireKey5;
    int targetY;
    int windDirUnk;
    char key;
    char movePending;
    int active;
    char turnedRight;
    int shipCellX;
    int cursorShaped;
    int crewTotal;
    int windSpeedUnk;
    int targetX;
    int shipCellY;

    movePending = 1;
    cursorShaped = 0;
    cellCode = 0;
    steer = 0;
    sailToggle = 0;
    fireKey4 = 0;
    fireKey5 = 0;
    HW_LEAVE(g_leftDateText, 0x30);
    DrawSeaDate();
    headingSector = g_playerHeading / 160;
    for (;;) {
        if (g_inPortUnk > 0) {
            UpdateTurn();
            g_month--;
            ShowMouseCursor();
            idx = g_inPortUnk;
            g_portScreenActiveUnk = 1;
            while (g_portScreenActiveUnk == 1) {
                g_departurePortUnk = -1;
                RunPortScreen(idx);
                if (g_portScreenActiveUnk != 0)
                    g_leaveVoyageUnk = RunCabinScreen(1);
                if (g_leaveVoyageUnk == 1) {
                    FadeOutPalette(0);
                    return;
                }
                if (g_departurePortUnk > -1)
                    idx = g_departurePortUnk;
                else
                    g_portScreenActiveUnk = 0;
            }
            LoadLbm("buf4.lbm", g_sceneImage, 0);
            LoadShipClassImageUnk();
            DrawShipPanel();
            CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
            if (g_stormActive != 0)
                LoadPaletteFile(g_palette, "storm.pal");
            else
                LoadPaletteFile(g_palette, "calm.pal");
            g_inPortUnk = 0;
            UpdateSeaFrame();
            DrawHeadingIndicatorUnk(2);
            StepViewSprite(2);
            DrawWindLevelSprite();
            DrawPlayerShipStatus();
            ShowSurface(g_drawSurface);
            FadeInPalette(g_palette, 0);
        }
        HW_PACE(g_inCombat ? 24800 : 17600, 1);
        if (g_leaveVoyageRequestUnk != 0)
            break;
        switch (RandomBelow(500)) {
        case 0:
            PlaySoundEffect(0xc);
            break;
        case 1:
            PlaySoundEffect(0xd);
            break;
        case 2:
            PlaySoundEffect(0xe);
            break;
        case 3:
            PlaySoundEffect(0xf);
            break;
        case 4:
            if (g_stormActive != 0)
                PlaySoundEffect(0x24);
            break;
        }
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseYInt < 0x7d && cursorShaped == 0) {
            ShapeCursor(1);
            cursorShaped = 1;
        } else if (g_mouseYInt > 0x7c && cursorShaped == 1) {
            ShapeCursor(0);
            cursorShaped = 0;
        }
        if (g_mouseLeftHeld == 0 && g_buttonHeld == 1)
            g_buttonHeld = 0;
        if (kbhit()) {
            key = HandleKeyPress();
            if (key == 1) {
                if (steer == 2)
                    steer = 0;
                else
                    steer = 2;
            }
            if (key == 2) {
                if (steer == 1)
                    steer = 0;
                else
                    steer = 1;
            }
            if (key == 3)
                sailToggle = 1;
            if (key == 4)
                fireKey4 = 1;
            if (key == 5)
                fireKey5 = 1;
            if (key == 6 && g_sailSettingUnk < 4)
                g_sailSettingUnk++;
            if (key == 7 && g_sailSettingUnk > 0)
                g_sailSettingUnk--;
        }
        sailFlag = 0;
        if (steer > 0)
            sailFlag = 1;
        if (sailToggle > 0)
            sailFlag = 1;
        if (fireKey4 != 0 || fireKey5 != 0)
            sailFlag = 1;
        if (g_mouseLeftHeld != 0 || sailFlag != 0) {
            /* Sail toggle: a click on the sail panel, or the key 3. */
            if (MOUSE_INSIDE(0x9a, 0xc8, 0x84, 0xb6) && g_buttonHeld == 0 || sailToggle != 0) {
                sailToggle = 0;
                g_isSailingUnk = 1 - g_isSailingUnk;
                if (g_isSailingUnk != 0)
                    PlaySoundEffect(0xa);
                else
                    PlaySoundEffect(0xb);
                g_buttonHeld = 1;
                AssignPlayerCrew();
            }
            /* Turn the view and the shipNo by the keys 1 and 2, or by a click on the steering wheel. */
            if (MOUSE_INSIDE(0x62, 0x7b, 0x86, 0xb6) || steer == 2) {
                if (MOUSE_INSIDE(0x62, 0x7b, 0x86, 0xb6))
                    steer = 0;
                turned = 0;
                PlayCurrentSound(0x10);
                if (g_inCombat == 0) {
                    if (g_crewShortUnk != 0) {
                        turned = 1;
                        g_viewHeading -= 2;
                        g_playerHeading -= 2;
                    } else {
                        turned = 1;
                        g_viewHeading -= 10;
                        g_playerHeading -= 10;
                    }
                    if (g_viewHeading < 0)
                        g_viewHeading += 0x780;
                    if (g_playerHeading < 0)
                        g_playerHeading += 0x780;
                } else if (g_isSailingUnk != 0) {
                    if (g_crewShortUnk != 0) {
                        turned = 1;
                        g_viewHeading -= 2;
                        g_playerHeading -= 2;
                    } else {
                        turned = 1;
                        g_viewHeading -= 10;
                        g_playerHeading -= 10;
                    }
                    if (g_playerHeading < 0)
                        g_playerHeading += 0x780;
                    if (g_viewHeading < 0)
                        g_viewHeading += 0x780;
                } else {
                    steer = 0;
                }
                if (turned != 0) {
                    if (g_crewShortUnk != 0) {
                        g_seaScrollUnk = g_seaScrollUnk - 1;
                        if (g_seaScrollUnk < 0) {
                            g_seaScrollUnk = 0x13f;
                            if (g_seaBandRowUnk == 0) {
                                g_seaBandRowUnk = 0x4b;
                                g_seaBandRow2Unk = 0;
                            } else {
                                g_seaBandRowUnk = 0;
                                g_seaBandRow2Unk = 0x4b;
                            }
                        }
                    } else {
                        g_seaScrollUnk = g_seaScrollUnk - 4;
                        if (g_seaScrollUnk < 0) {
                            g_seaScrollUnk = 0x13c;
                            if (g_seaBandRowUnk == 0) {
                                g_seaBandRowUnk = 0x4b;
                                g_seaBandRow2Unk = 0;
                            } else {
                                g_seaBandRowUnk = 0;
                                g_seaBandRow2Unk = 0x4b;
                            }
                        }
                    }
                    DrawHeadingIndicatorUnk(0);
                    StepViewSprite(0);
                    headingSector = g_playerHeading / 160;
                }
            }
            /* Turn by the keys 1 and 2 when the steering is set, or by a click on the other wheel. */
            if (MOUSE_INSIDE(0x7c, 0x95, 0x86, 0xb6) || steer == 1) {
                if (MOUSE_INSIDE(0x7c, 0x95, 0x86, 0xb6))
                    steer = 0;
                turnedRight = 0;
                PlayCurrentSound(0x10);
                if (g_inCombat == 0) {
                    if (g_crewShortUnk != 0) {
                        turnedRight = 1;
                        g_viewHeading += 2;
                        g_playerHeading += 2;
                    } else {
                        turnedRight = 1;
                        g_viewHeading += 10;
                        g_playerHeading += 10;
                    }
                    if (g_viewHeading > 0x77f)
                        g_viewHeading -= 0x780;
                    if (g_playerHeading > 0x77f)
                        g_playerHeading -= 0x780;
                } else if (g_isSailingUnk != 0) {
                    if (g_crewShortUnk != 0) {
                        turnedRight = 1;
                        g_viewHeading += 2;
                        g_playerHeading += 2;
                    } else {
                        turnedRight = 1;
                        g_viewHeading += 10;
                        g_playerHeading += 10;
                    }
                    if (g_playerHeading > 0x77f)
                        g_playerHeading -= 0x780;
                    if (g_viewHeading > 0x77f)
                        g_viewHeading -= 0x780;
                } else {
                    steer = 0;
                }
                if (turnedRight != 0) {
                    if (g_crewShortUnk != 0) {
                        g_seaScrollUnk = g_seaScrollUnk + 1;
                        if (g_seaScrollUnk > 0x13f) {
                            g_seaScrollUnk = 0;
                            if (g_seaBandRowUnk == 0) {
                                g_seaBandRowUnk = 0x4b;
                                g_seaBandRow2Unk = 0;
                            } else {
                                g_seaBandRowUnk = 0;
                                g_seaBandRow2Unk = 0x4b;
                            }
                        }
                    } else {
                        g_seaScrollUnk = g_seaScrollUnk + 4;
                        if (g_seaScrollUnk > 0x13c) {
                            g_seaScrollUnk = 0;
                            if (g_seaBandRowUnk == 0) {
                                g_seaBandRowUnk = 0x4b;
                                g_seaBandRow2Unk = 0;
                            } else {
                                g_seaBandRowUnk = 0;
                                g_seaBandRow2Unk = 0x4b;
                            }
                        }
                    }
                    DrawHeadingIndicatorUnk(1);
                    StepViewSprite(1);
                    headingSector = g_playerHeading / 160;
                }
            }
            if (g_mouseLeftHeld != 0 && g_mouseXInt > 0x60 && g_mouseYInt > 0xbd && g_mouseXInt < 0x7e &&
                g_mouseYInt <= 0xc7 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                g_viewHeading = g_viewHeading - 0x1e0;
                if (g_viewHeading < 0)
                    g_viewHeading = g_viewHeading + 0x780;
                g_seaScrollUnk = g_seaScrollUnk - 0x64;
                if (g_seaScrollUnk < 0) {
                    g_seaScrollUnk = 0xdc;
                    if (g_seaBandRowUnk == 0) {
                        g_seaBandRowUnk = 0x4b;
                        g_seaBandRow2Unk = 0;
                    } else {
                        g_seaBandRowUnk = 0;
                        g_seaBandRow2Unk = 0x4b;
                    }
                }
                g_voyageViewIndex = g_voyageViewIndex - 1;
                if (g_voyageViewIndex == -1)
                    g_voyageViewIndex = 3;
                if (g_voyageViewIndex == 0) {
                    g_viewHeading = g_playerHeading - 0xa0;
                    if (g_viewHeading < 0)
                        g_viewHeading = g_viewHeading + 0x780;
                }
                SetActiveEvent(8);
            }
            /* ESI holds g_mouseXInt from here (0x304BA) to the call of SailRoute, which starts its tick count with it. */
            HW_LEAVE(g_leftSailTicks, g_mouseXInt);
            if (g_mouseLeftHeld != 0 && g_mouseXInt > 0xa0 && g_mouseYInt > 0xbd && g_mouseXInt < 0xbe &&
                g_mouseYInt <= 0xc7 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                g_viewHeading = g_viewHeading + 0x1e0;
                if (g_viewHeading > 0x77f)
                    g_viewHeading = g_viewHeading - 0x780;
                g_seaScrollUnk = g_seaScrollUnk + 0x64;
                if (g_seaScrollUnk > 0xdc) {
                    g_seaScrollUnk = 0;
                    if (g_seaBandRowUnk == 0) {
                        g_seaBandRowUnk = 0x4b;
                        g_seaBandRow2Unk = 0;
                    } else {
                        g_seaBandRowUnk = 0;
                        g_seaBandRow2Unk = 0x4b;
                    }
                }
                g_voyageViewIndex = g_voyageViewIndex + 1;
                if (g_voyageViewIndex == 4) {
                    g_voyageViewIndex = 0;
                    g_viewHeading = g_playerHeading - 0xa0;
                    if (g_viewHeading < 0)
                        g_viewHeading = g_viewHeading + 0x780;
                }
                SetActiveEvent(8);
            }
            if (g_mouseLeftHeld != 0 && g_mouseXInt > 0x7f && g_mouseYInt > 0xbd && g_mouseXInt < 0x9f &&
                g_mouseYInt <= 0xc7) {
                g_viewHeading = g_playerHeading - 0xa0;
                if (g_viewHeading < 0)
                    g_viewHeading = g_viewHeading + 0x780;
                g_seaScrollUnk = g_seaScrollUnk + g_voyageViewIndex * 100;
                if (g_seaScrollUnk > 0xdc) {
                    g_seaScrollUnk = 0;
                    if (g_seaBandRowUnk == 0) {
                        g_seaBandRowUnk = 0x4b;
                        g_seaBandRow2Unk = 0;
                    } else {
                        g_seaBandRowUnk = 0;
                        g_seaBandRow2Unk = 0x4b;
                    }
                }
                g_voyageViewIndex = 0;
                SetActiveEvent(8);
            }
            /* The cabin and the idx: a click on the cabin door. */
            if (MOUSE_INSIDE(0xc2, 0xe2, 0xbd, 0xc7) && g_inCombat == 0) {
                g_departurePortUnk = -1;
                if (RunCabinScreen(0) == 1)
                    return;
                if (g_cabinActiveUnk != 0) {
                    g_cabinActiveUnk = 0;
                    idx = g_departurePortUnk;
                    if (idx > -1) {
                        g_portScreenActiveUnk = 1;
                        while (g_portScreenActiveUnk != 0) {
                            RunPortScreen(idx);
                            if (g_portScreenActiveUnk != 0)
                                RunCabinScreen(1);
                            if (g_departurePortUnk > -1)
                                idx = g_departurePortUnk;
                        }
                    }
                }
                /* The sea screen is set up again when no route was requested. */
                if (g_routeRequested == 0) {
                    LoadLbm("buf4.lbm", g_sceneImage, 0);
                    if (g_stormActive != 0) {
                        LoadPaletteFile(g_palette, "storm.pal");
                        LoadLbm("storm.lbm", g_seaViewImage, 0);
                    } else {
                        LoadPaletteFile(g_palette, "calm.pal");
                        LoadLbm("calm.lbm", g_seaViewImage, 0);
                    }
                    DrawShipPanel();
                    LoadShipClassImageUnk();
                    CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
                    DrawHeadingIndicatorUnk(2);
                    StepViewSprite(2);
                    DrawWindLevelSprite();
                    g_waveTimerUnk = 0;
                    if (g_inCombat == 0)
                        UpdateSeaFrame();
                    else
                        UpdateSeaScreen();
                    PlayMusic("navigate.xmi");
                    ShowSurface(g_drawSurface);
                    FadeInPalette(g_palette, 0);
                }
                g_seaScreenDirty = 1;
                g_redrawPanelUnk = 1;
            }
            if (MOUSE_INSIDE(0xd7, 0xff, 0x80, 0x8a) && g_inCombat == 0 || g_routeRequested != 0) {
                g_voyageEvent = -1;
                g_skipPaletteUnk = g_routeRequested != 0;
                g_routeRequested = 0;
                cellCode = 0;
                SailRoute(0);
                if (g_voyageEvent > -1 && g_voyageEvent < 0x64) {
                    SetActiveEvent(g_voyageEvent);
                } else {
                    switch (g_voyageEvent) {
                    case 100:
                        ShowCurrentRationsMessage();
                        break;
                    case 101:
                        ShowCrewComplaintMessage();
                        break;
                    case 102:
                        ShowNextRationsMessage();
                        break;
                    case 103:
                        ShowMutinyMessage();
                        break;
                    case 104:
                        ShowMutiny();
                        QuitToDos();
                        break;
                    case 105:
                        WarnUnpaidWages();
                        break;
                    case 106:
                        WarnUnchartedWaters();
                        break;
                    case 107:
                        WarnShortCrewForSails();
                        break;
                    }
                }
                g_voyageEvent = -1;
                g_seaScreenDirty = 1;
            } else if (MOUSE_INSIDE(0xd7, 0xff, 0x80, 0x8a) && g_inCombat != 0 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                CheckShipAltSpeedUnk();
            }
            /* The left-hand cannon batteries 4 to 7. */
            if (MOUSE_INSIDE(0x27, 0x2d, 0x8a, 0xb2) && g_buttonHeld == 0 && g_inCombat != 0) {
                g_buttonHeld = 1;
                if (g_mouseYInt > 0x8a && g_mouseYInt < 0x94) {
                    g_playerBatteries[4].manned = 1 - g_playerBatteries[4].manned;
                    PlaySoundEffect(0x25);
                    AssignPlayerCrew();
                    DrawCannonStatus();
                }
                if (g_mouseYInt > 0x94 && g_mouseYInt < 0x9e) {
                    g_playerBatteries[5].manned = 1 - g_playerBatteries[5].manned;
                    PlaySoundEffect(0x25);
                    AssignPlayerCrew();
                    DrawCannonStatus();
                }
                if (g_mouseYInt > 0x9e && g_mouseYInt < 0xa8) {
                    g_playerBatteries[6].manned = 1 - g_playerBatteries[6].manned;
                    PlaySoundEffect(0x25);
                    AssignPlayerCrew();
                    DrawCannonStatus();
                }
                if (g_mouseYInt > 0xa8 && g_mouseYInt < 0xb2) {
                    g_playerBatteries[7].manned = 1 - g_playerBatteries[7].manned;
                    PlaySoundEffect(0x25);
                    AssignPlayerCrew();
                    DrawCannonStatus();
                }
            }
            /* The right-hand cannon batteries 0 to 3. */
            if (MOUSE_INSIDE(0x55, 0x5b, 0x8a, 0xb2) && g_buttonHeld == 0 && g_inCombat != 0) {
                g_buttonHeld = 1;
                if (g_mouseYInt > 0x8a && g_mouseYInt < 0x94) {
                    g_playerBatteries[0].manned = 1 - g_playerBatteries[0].manned;
                    PlaySoundEffect(0x25);
                    AssignPlayerCrew();
                    DrawCannonStatus();
                }
                if (g_mouseYInt > 0x94 && g_mouseYInt < 0x9e) {
                    g_playerBatteries[1].manned = 1 - g_playerBatteries[1].manned;
                    PlaySoundEffect(0x25);
                    AssignPlayerCrew();
                    DrawCannonStatus();
                }
                if (g_mouseYInt > 0x9e && g_mouseYInt < 0xa8) {
                    g_playerBatteries[2].manned = 1 - g_playerBatteries[2].manned;
                    PlaySoundEffect(0x25);
                    AssignPlayerCrew();
                    DrawCannonStatus();
                }
                if (g_mouseYInt > 0xa8 && g_mouseYInt < 0xb2) {
                    g_playerBatteries[3].manned = 1 - g_playerBatteries[3].manned;
                    PlaySoundEffect(0x25);
                    AssignPlayerCrew();
                    DrawCannonStatus();
                }
            }
            /* Firing: the cannon groups of the sea screen, by the keys 4 and 5 and by the clicks. */
            if ((MOUSE_INSIDE(0x2d, 0x55, 0x8a, 0xb2) || sailFlag != 0) && g_inCombat != 0) {
                if (g_hudModeUnk == 0 || fireKey4 != 0 || fireKey5 != 0) {
                    if (MOUSE_INSIDE(0x2d, 0x41, 0x8a, 0xb3) || fireKey4 != 0) {
                        FireCannonGroup(0xd);
                        fireKey4 = 0;
                    }
                    if (MOUSE_INSIDE(0x41, 0x55, 0x8a, 0xb3) || fireKey5 != 0) {
                        fireKey5 = 0;
                        FireCannonGroup(0xc);
                    }
                }
                if (g_hudModeUnk == 1) {
                    if (MOUSE_INSIDE(0x2d, 0x41, 0x8a, 0x9f))
                        FireCannonGroup(0xa);
                    if (MOUSE_INSIDE(0x41, 0x55, 0x8a, 0x9f))
                        FireCannonGroup(8);
                    if (MOUSE_INSIDE(0x2d, 0x41, 0x9f, 0xb3))
                        FireCannonGroup(0xb);
                    if (MOUSE_INSIDE(0x41, 0x55, 0x9f, 0xb3))
                        FireCannonGroup(9);
                }
                if (g_hudModeUnk == 2) {
                    if (MOUSE_INSIDE(0x2d, 0x41, 0x8a, 0x95))
                        FireCannonGroup(4);
                    if (MOUSE_INSIDE(0x41, 0x55, 0x8a, 0x95))
                        FireCannonGroup(0);
                    if (MOUSE_INSIDE(0x2d, 0x41, 0x94, 0x9f))
                        FireCannonGroup(5);
                    if (MOUSE_INSIDE(0x41, 0x55, 0x94, 0x9f))
                        FireCannonGroup(1);
                    if (MOUSE_INSIDE(0x2d, 0x41, 0x9e, 0xa9))
                        FireCannonGroup(6);
                    if (MOUSE_INSIDE(0x41, 0x55, 0x9e, 0xa9))
                        FireCannonGroup(2);
                    if (MOUSE_INSIDE(0x2d, 0x41, 0xa8, 0xb3))
                        FireCannonGroup(7);
                    if (MOUSE_INSIDE(0x41, 0x55, 0xa8, 0xb3))
                        FireCannonGroup(3);
                }
                DrawCannonBatteries();
            }
            /* The combat: a click on the combat button toggles it, unless a shipNo with alternate speed is active. */
            if (MOUSE_INSIDE(0xe6, 0x105, 0xbd, 0xc7) && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                altFound = 0;
                if (g_inCombat != 0) {
                    for (idx = 0; idx < 3; idx++) {
                        if (g_ships[idx].shipType != -1) {
                            if (g_ships[idx].useAltSpeedUnk == 1)
                                altFound = 1;
                        }
                    }
                }
                if (altFound == 0) {
                    g_inCombat = 1 - g_inCombat;
                    if (g_inCombat != 0) {
                        /* The combat starts: the ships get targets on the sea map and the sea is drawn again. */
                        fireKey4 = 0;
                        fireKey5 = 0;
                        PlayMusic("combat.xmi");
                        for (idx = 0; idx < 7; idx++) {
                            g_combatXUnk[idx] = -1;
                            g_combatYUnk[idx] = -1;
                        }
                        for (idx = 0; idx < 3; idx++) {
                            if (g_ships[idx].shipType > -1) {
                                g_combatXUnk[idx] = g_ships[idx].worldRow;
                                g_combatYUnk[idx] = g_ships[idx].worldCol;
                                g_ships[idx].savedSeaCellUnk = g_windDirection + 0xc8;
                                if (g_ships[idx].isStationaryUnk == 0) {
                                    shipCellX = g_ships[idx].worldRow >> 6;
                                    shipCellY = g_ships[idx].worldCol >> 6;
                                    do {
                                        targetX = RandomBelow(40) + shipCellX - 20;
                                        targetY = RandomBelow(40) + shipCellY - 20;
                                    } while (TraceSeaLine(shipCellX, shipCellY, targetX, targetY,
                                        0) != 0);
                                    g_ships[idx].targetMapX = targetX;
                                    g_ships[idx].targetMapY = targetY;
                                    CalcShipTargetHeading(idx);
                                }
                            }
                        }
                        g_combatXUnk[6] = g_playerX;
                        g_combatYUnk[6] = g_playerY;
                        DrawShipPanel();
                        CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
                        DrawHeadingIndicatorUnk(2);
                        StepViewSprite(2);
                        DrawWindLevelSprite();
                        AssignPlayerCrew();
                        UpdateGoldAndCrewStatus(1);
                        DrawCannonStatus();
                        ShowSurface(g_drawSurface);
                        g_seaScreenDirty = 1;
                        if (HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) > 0xc7 &&
                            HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) < 0xd4)
                            g_seaFillCellUnk = g_windDirection + 0xc8;
                        else
                            g_seaFillCellUnk = 0;
                        for (targetY = 0; targetY < 0x1c2; targetY++) {
                            for (idx = 0; idx < 0x3e4; idx++) {
                                if (HW_SEA_CELL(idx, targetY) <= 0x63 ||
                                    HW_SEA_CELL(idx, targetY) >= 0x6e)
                                    HW_SEA_CELL(idx, targetY) = g_seaFillCellUnk;
                            }
                        }
                        UpdateSeaScreen();
                    } else {
                        /* The combat ends: the ships are put back on the sea map. */
                        PlayMusic("navigate.xmi");
                        FreeSeaMap();
                        LoadSeaMap();
                        for (idx = 0; idx < 3; idx++) {
                            if (g_ships[idx].shipType > -1) {
                                dx = g_ships[idx].worldRow - g_playerX;
                                dy = g_ships[idx].worldCol - g_playerY;
                                g_ships[idx].worldRow = dx + g_combatXUnk[6];
                                g_ships[idx].worldCol = dy + g_combatYUnk[6];
                                g_ships[idx].worldRowFine = g_ships[idx].worldRow << 8;
                                g_ships[idx].worldColFine = g_ships[idx].worldCol << 8;
                                if (HW_SEA_CELL(g_ships[idx].worldRow >> 6, g_ships[idx].worldCol >> 6) != 0 &&
                                    SEA_CELL_WIND_LIKE(HW_SEA_CELL(g_ships[idx].worldRow >> 6, g_ships[idx].worldCol >> 6))) {
                                    g_ships[idx].shipType = -1;
                                    g_ships[idx].useAltSpeedUnk = -1;
                                    g_activeShipCount--;
                                }
                            }
                        }
                        g_playerX = g_combatXUnk[6];
                        g_playerY = g_combatYUnk[6];
                        g_playerFineX = g_playerX << 8;
                        g_playerFineY = g_playerY << 8;
                        DrawShipPanel();
                        CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
                        DrawHeadingIndicatorUnk(2);
                        StepViewSprite(2);
                        DrawWindLevelSprite();
                        AssignPlayerCrew();
                        UpdateGoldAndCrewStatus(1);
                        ShowSurface(g_drawSurface);
                        g_seaScreenDirty = 1;
                        LoadPortCoordsAndRegionTables();
                        for (idx = 0; idx < 3; idx++) {
                            if (g_ships[idx].shipType != -1) {
                                if (g_ships[idx].useAltSpeedUnk != 0) {
                                    g_ships[idx].shipType = -1;
                                    g_ships[idx].useAltSpeedUnk = 0;
                                    g_activeShipCount--;
                                    HW_SEA_CELL(g_ships[idx].worldRow >> 6, g_ships[idx].worldCol >> 6) = g_ships[idx].savedSeaCellUnk;
                                } else {
                                    g_ships[idx].savedSeaCellUnk = HW_SEA_CELL(g_ships[idx].worldRow >> 6, g_ships[idx].worldCol >> 6);
                                    HW_SEA_CELL(g_ships[idx].worldRow >> 6, g_ships[idx].worldCol >> 6) = idx + 100;
                                }
                            }
                        }
                        UpdateSeaFrame();
                    }
                }
            }
            /* Automatic combat of the ships that are active. */
            if (MOUSE_INSIDE(0xc2, 0xe2, 0xbd, 0xc7) && g_inCombat != 0) {
                active = 0;
                for (idx = 0; idx < 3; idx++) {
                    if (g_ships[idx].useAltSpeedUnk != 0 && g_ships[idx].shipType > -1)
                        active++;
                }
                if (active != 0) {
                    RunAutoCombat();
                    DrawCannonStatus();
                }
            }
            /* The ammunition: a click on the ammunition panel selects the ammunition, or says there is none. */
            if (MOUSE_INSIDE(0x27, 0x5b, 0x80, 0x89) && g_inCombat != 0) {
                if (g_player.roundAmmo + g_player.chainAmmo + g_player.grapeAmmo == 0)
                    ShowAmmoMessage(0, 3);
                else
                    SelectAmmunitionType();
            }
            /* The panel mode: a click on the panel moves it on, back to 0 after 2. */
            if (MOUSE_INSIDE(0x27, 0x5b, 0xb3, 0xbc) && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                g_hudModeUnk = g_hudModeUnk + 1;
                if (g_hudModeUnk == 3)
                    g_hudModeUnk = 0;
                DrawCannonBatteries();
            }
            if (g_mouseLeftHeld != 0 && g_mouseXInt > 0 && g_mouseYInt > 0x36 && g_mouseXInt < 0x13f &&
                g_mouseYInt < 0x51 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                if (HandleSeaViewClick(g_mouseXInt + 7) == 1)
                    return;
                g_buttonHeld = 1;
            }
            if (g_playerHeading > 0x77f)
                g_playerHeading = g_playerHeading - 0x780;
            if (g_playerHeading < 0)
                g_playerHeading = g_playerHeading + 0x780;
        }
        if (g_isSailingUnk != 0) {
            if (cellCode == 0xfa)
                SetActiveEvent(0xa);
            if (cellCode == 0xfe)
                SetActiveEvent(9);
            g_player.moveCountdown = g_player.moveCountdown - 1;
            if (g_player.moveCountdown < 1) {
                movePending = 1;
                g_player.moveCountdown = g_player.moveDelay;
            }
        }
        if (movePending != 0) {
            movePending = 0;
            cellCode = HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6);
            if (cellCode > 0xc7 && cellCode < 0xd4) {
                windDirUnk = cellCode - 0xc8;
                windSpeedUnk = g_windSpeed + 10;
            } else {
                windDirUnk = g_windDirection;
                windSpeedUnk = g_windSpeed;
            }
            g_player.moveDelay = CalcPlayerMoveDelay(windSpeedUnk, windDirUnk, headingSector);
            if (g_crewShortUnk != 0)
                g_player.moveDelay = 8;
            if (g_playerHeading > 0x77f)
                g_playerHeading = g_playerHeading - 0x780;
            g_playerFineX = g_playerFineX + g_raySteps[g_playerHeading].rowStep * 2;
            g_playerFineY = g_playerFineY + g_raySteps[g_playerHeading].colStep * 2;
            g_playerX = g_playerFineX >> 8;
            g_playerY = g_playerFineY >> 8;
            cellCode = HW_SEA_CELL(g_playerFineX >> 14, g_playerFineY >> 14);
            if (cellCode != 0 && cellCode != 0xfa && SEA_CELL_WIND_LIKE(cellCode) &&
                (cellCode <= 0x14 || cellCode >= 0x1f ? 1 : 0)) {
                g_playerFineX = g_playerFineX - g_raySteps[g_playerHeading].rowStep * 2;
                g_playerFineY = g_playerFineY - g_raySteps[g_playerHeading].colStep * 2;
                g_playerX = g_playerFineX >> 8;
                g_playerY = g_playerFineY >> 8;
                if (cellCode > 0x63 && cellCode < 0x6e) {
                    ResolveShipEncounterUnk(cellCode - 0x64, 1);
                    g_seaScreenDirty = 1;
                }
            }
            if (cellCode == 0)
                g_activeEvent = 0;
            if ((g_playerX & 0x3f) != g_player.lastCellX || (g_playerY & 0x3f) != g_player.lastCellY) {
                g_redrawPanelUnk = 1;
                g_player.lastCellX = g_playerX >> 6;
                g_player.lastCellY = g_playerY >> 6;
            }
            if (g_playerX >> 6 > 0x3e3) {
                g_playerX = 0xf8c0;
                g_playerFineX = 0xf8c000;
            }
            if (g_playerX >> 6 < 0) {
                g_playerX = 0;
                g_playerFineX = 0;
            }
            if (g_playerY >> 6 > 0x1c1) {
                g_playerY = 0x7040;
                g_playerFineY = 0x704000;
            }
            if (g_playerY >> 6 < 0) {
                g_playerY = 0;
                g_playerFineY = 0;
            }
            if (cellCode == 0x15 && g_portZone0SeenUnk == 0)
                RevealNearbyPorts();
            if (cellCode == 0x16 && g_portZone1SeenUnk == 0)
                RevealNearbyPorts();
            if (cellCode > 0x14 && cellCode < 0x1e)
                HandleSeaCellEventUnk(cellCode);
            if (g_hasRoute != 0) {
                if (g_playerX >> 6 == g_player.routePoints[g_routeIndexUnk + 1].mapX &&
                    g_playerY >> 6 == g_player.routePoints[g_routeIndexUnk + 1].mapY)
                    g_routeIndexUnk++;
            }
        }
        if (g_enemyGunportsOpened != 0) {
            g_enemyGunportsOpened = 0;
            DrawPanel(0, 0, 0x14, 4, 1);
            DrawText("The approaching ship has just opened it's", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("gunports!", g_messageArea, g_drawSurface, 10, 20, 0, 0);
            PlayDigiClip("pv43.raw", g_player.nation);
            WaitForDoneButton(0x88, 0x1e);
            CloseSoundStream();
        }
        if (g_inPortUnk == 0) {
            crewTotal = g_player.sailorCount + g_player.soldierCount;
            crewTotal = crewTotal * 2 + g_player.apprenticeCount;
            if (crewTotal < g_shipClasses[g_player.shipType].crewRequiredUnk) {
                if (g_crewShortUnk == 0)
                    WarnShortCrewForSails();
                g_crewShortUnk = 1;
            } else {
                g_crewShortUnk = 0;
            }
            if (g_player.stormDamage[0] + g_player.stormDamage[1] + g_player.stormDamage[2] > 0x128) {
                if (g_player.sailcloth < 1 || g_player.mastDamage[0] + g_player.mastDamage[1] + g_player.mastDamage[2] > 0x128) {
                    DrawPanel(0, 0, 0x14, 3, 1);
                    DrawText("Captain, our sails are too damaged to continue!", g_messageArea, g_drawSurface, 10,
                        10, 0, 0);
                    WaitForDoneButton(0x88, 0x14);
                    ReplaceLostShip(1);
                }
            }
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1) {
                if (g_inCombat != 0)
                    UpdateSeaScreen();
                else
                    UpdateSeaFrame();
                DrawPanel(0, 0, 0x14, 3, 1);
                DrawText("None of your crew are alive!", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                WaitForDoneButton(0x88, 0x14);
                ReplaceLostShip(1);
            }
        }
        if (g_activeShipCount < 0)
            g_activeShipCount = 0;
        if (g_inCombat == 0)
            UpdateSeaFrame();
        else
            UpdateSeaScreen();
        delay(g_delayTable[DELAY_VOYAGE_FRAME]);
    }
    g_leaveVoyageRequestUnk = 0;
    g_leaveVoyageUnk = 1;
}
