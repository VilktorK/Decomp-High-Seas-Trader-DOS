/* Part p41721 of the area game (unit u10B8B): the battery cannon menu of the repair screen
 * (RunBatteryCannonMenu). The original is the code at 0x41721 to 0x42931.
 *
 * The screen has two rows of buttons per battery: "<" sells a cannon of the battery's type, ">" buys one.
 * Each button is a box of the mouse position; a click on a box with the button not held runs its action,
 * then the screen is drawn again. A click that hits no box sets g_buttonHeld and waits for the next click.
 * "DONE" leaves the menu and stores the cargo and the gold.
 *
 * Each box repeats the screen draw before it goes on; the compiler folds these into one piece of code.
 */
#include <conio.h>
#include <math.h>
#include "hst.h"

/* FUNCTION: HST 0x00041721 */
int RunBatteryCannonMenu(int portIndex, int batteryIndex)
{
    float price;
    float gold;
    float cargo;

    cargo = g_player.cargoLoad;
    gold = g_player.gold;
    price = (g_ports[portIndex].sizeLevelUnk + 1) * 0.04 * g_priceScaleUnk + 0.6;
    DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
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
        if (g_mouseXInt > 0x86 && g_mouseYInt > 0xaf && g_mouseXInt < 0xb6 && g_mouseYInt < 0xbf &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x86, 0xaf, 6, 2, 4);
            DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0x8c, 0xb5, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            g_player.cargoLoad = cargo;
            g_player.gold = gold;
            return g_player.gold;
        }
        if (g_mouseXInt > 0x73 && g_mouseYInt > 0x65 && g_mouseXInt < 0x83 && g_mouseYInt < 0x75 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x73, 0x65, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x79, 0x6b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_playerBatteries[batteryIndex].cannonTypeUnk == 0 && g_playerBatteries[batteryIndex].gunCount > 0) {
                RemoveCannonFromBattery(batteryIndex);
                cargo -= 0.3;
                gold += ceil(price * 50);
                g_ledgers[0].income11Unk += ceil(price * 50);
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x83 && g_mouseYInt > 0x65 && g_mouseXInt < 0x93 && g_mouseYInt < 0x75 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x83, 0x65, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x89, 0x6b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if ((g_playerBatteries[batteryIndex].cannonTypeUnk == 0 ||
                 g_playerBatteries[batteryIndex].cannonTypeUnk == -1) &&
                g_playerBatteries[batteryIndex].gunCount < g_playerMaxCannonsPerBattery &&
                cargo + 0.3 <= g_player.cargoCapacity) {
                if (gold - ceil(price * 50) > 0) {
                    if (g_playerBatteries[batteryIndex].cannonTypeUnk == -1)
                        g_playerBatteries[batteryIndex].cannonTypeUnk = 0;
                    AddCannonToBattery(batteryIndex);
                    cargo += 0.3;
                    gold -= ceil(price * 50);
                    g_ledgers[0].expense2Unk += ceil(price * 50);
                }
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x73 && g_mouseYInt > 0x7f && g_mouseXInt < 0x83 && g_mouseYInt < 0x8f &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x73, 0x7f, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x79, 0x85, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_playerBatteries[batteryIndex].cannonTypeUnk == 1 && g_playerBatteries[batteryIndex].gunCount > 0) {
                RemoveCannonFromBattery(batteryIndex);
                cargo -= 1.0;
                gold += ceil(price * 130);
                g_ledgers[0].income11Unk += ceil(price * 130);
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x83 && g_mouseYInt > 0x7f && g_mouseXInt < 0x93 && g_mouseYInt < 0x8f &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x83, 0x7f, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x89, 0x85, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if ((g_playerBatteries[batteryIndex].cannonTypeUnk == 1 ||
                 g_playerBatteries[batteryIndex].cannonTypeUnk == -1) &&
                g_playerBatteries[batteryIndex].gunCount < g_playerMaxCannonsPerBattery &&
                cargo + 1.0 < g_player.cargoCapacity) {
                if (gold - ceil(price * 130) > 0) {
                    if (g_playerBatteries[batteryIndex].cannonTypeUnk == -1)
                        g_playerBatteries[batteryIndex].cannonTypeUnk = 1;
                    AddCannonToBattery(batteryIndex);
                    cargo += 1.0;
                    gold -= ceil(price * 130);
                    g_ledgers[0].expense2Unk += ceil(price * 130);
                }
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x73 && g_mouseYInt > 0x99 && g_mouseXInt < 0x83 && g_mouseYInt < 0xa9 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x73, 0x99, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x79, 0x9f, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_playerBatteries[batteryIndex].cannonTypeUnk == 2 && g_playerBatteries[batteryIndex].gunCount > 0) {
                RemoveCannonFromBattery(batteryIndex);
                cargo -= 1.2;
                gold += ceil(price * 235);
                g_ledgers[0].income11Unk += ceil(price * 235);
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x83 && g_mouseYInt > 0x99 && g_mouseXInt < 0x93 && g_mouseYInt < 0xa9 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x83, 0x99, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x89, 0x9f, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if ((g_playerBatteries[batteryIndex].cannonTypeUnk == 2 ||
                 g_playerBatteries[batteryIndex].cannonTypeUnk == -1) &&
                g_playerBatteries[batteryIndex].gunCount < g_playerMaxCannonsPerBattery &&
                cargo + 1.2 < g_player.cargoCapacity) {
                if (gold - ceil(price * 235) > 0) {
                    if (g_playerBatteries[batteryIndex].cannonTypeUnk == -1)
                        g_playerBatteries[batteryIndex].cannonTypeUnk = 2;
                    AddCannonToBattery(batteryIndex);
                    cargo += 1.2;
                    gold -= ceil(price * 235);
                    g_ledgers[0].expense2Unk += ceil(price * 235);
                }
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x108 && g_mouseYInt > 0x65 && g_mouseXInt < 0x118 && g_mouseYInt < 0x75 &&
            g_buttonHeld == 0 && g_ports[portIndex].sizeLevelUnk > 2) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x108, 0x65, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x10e, 0x6b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_playerBatteries[batteryIndex].cannonTypeUnk == 3 && g_playerBatteries[batteryIndex].gunCount > 0 &&
                g_ports[portIndex].sizeLevelUnk > 2) {
                RemoveCannonFromBattery(batteryIndex);
                cargo -= 2.0;
                gold += ceil(price * 435);
                g_ledgers[0].income11Unk += ceil(price * 435);
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x118 && g_mouseYInt > 0x65 && g_mouseXInt < 0x128 && g_mouseYInt < 0x75 &&
            g_buttonHeld == 0 && g_ports[portIndex].sizeLevelUnk > 2) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x118, 0x65, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x11e, 0x6b, NULL, 0);
            if ((g_playerBatteries[batteryIndex].cannonTypeUnk == 3 ||
                 g_playerBatteries[batteryIndex].cannonTypeUnk == -1) &&
                g_playerBatteries[batteryIndex].gunCount < g_playerMaxCannonsPerBattery &&
                cargo + 2.0 < g_player.cargoCapacity) {
                if (gold - ceil(price * 435) > 0 && g_ports[portIndex].sizeLevelUnk > 2) {
                    if (g_playerBatteries[batteryIndex].cannonTypeUnk == -1)
                        g_playerBatteries[batteryIndex].cannonTypeUnk = 3;
                    AddCannonToBattery(batteryIndex);
                    cargo += 2.0;
                    gold -= ceil(price * 435);
                    g_ledgers[0].expense2Unk += ceil(price * 435);
                }
            }
            ShowSurface(g_drawSurface);
            delay(50);
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x108 && g_mouseYInt > 0x7f && g_mouseXInt < 0x118 && g_mouseYInt < 0x8f &&
            g_buttonHeld == 0 && g_ports[portIndex].sizeLevelUnk > 4) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x108, 0x7f, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x10e, 0x85, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_playerBatteries[batteryIndex].cannonTypeUnk == 4 && g_playerBatteries[batteryIndex].gunCount > 0 &&
                g_ports[portIndex].sizeLevelUnk > 4) {
                RemoveCannonFromBattery(batteryIndex);
                cargo -= 2.5;
                gold += ceil(price * 580);
                g_ledgers[0].income11Unk += ceil(price * 580);
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x118 && g_mouseYInt > 0x7f && g_mouseXInt < 0x128 && g_mouseYInt < 0x8f &&
            g_buttonHeld == 0 && g_ports[portIndex].sizeLevelUnk > 4) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x118, 0x7f, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x11e, 0x85, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if ((g_playerBatteries[batteryIndex].cannonTypeUnk == 4 ||
                 g_playerBatteries[batteryIndex].cannonTypeUnk == -1) &&
                g_playerBatteries[batteryIndex].gunCount < g_playerMaxCannonsPerBattery &&
                cargo + 2.5 < g_player.cargoCapacity) {
                if (gold - ceil(price * 580) > 0 && g_ports[portIndex].sizeLevelUnk > 4) {
                    if (g_playerBatteries[batteryIndex].cannonTypeUnk == -1)
                        g_playerBatteries[batteryIndex].cannonTypeUnk = 4;
                    AddCannonToBattery(batteryIndex);
                    cargo += 2.5;
                    gold -= ceil(price * 580);
                    g_ledgers[0].expense2Unk += ceil(price * 580);
                }
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x108 && g_mouseYInt > 0x99 && g_mouseXInt < 0x118 && g_mouseYInt < 0xa9 &&
            g_buttonHeld == 0 && g_ports[portIndex].sizeLevelUnk > 6) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x108, 0x99, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x10e, 0x9f, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_playerBatteries[batteryIndex].cannonTypeUnk == 5 && g_playerBatteries[batteryIndex].gunCount > 0 &&
                g_ports[portIndex].sizeLevelUnk > 6) {
                RemoveCannonFromBattery(batteryIndex);
                cargo -= 3.0;
                gold += ceil(price * 800);
                g_ledgers[0].income11Unk += ceil(price * 800);
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        if (g_mouseXInt > 0x118 && g_mouseYInt > 0x99 && g_mouseXInt < 0x128 && g_mouseYInt < 0xa9 &&
            g_buttonHeld == 0 && g_ports[portIndex].sizeLevelUnk > 6) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x118, 0x99, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x11e, 0x9f, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if ((g_playerBatteries[batteryIndex].cannonTypeUnk == 5 ||
                 g_playerBatteries[batteryIndex].cannonTypeUnk == -1) &&
                g_playerBatteries[batteryIndex].gunCount < g_playerMaxCannonsPerBattery &&
                cargo + 3.0 < g_player.cargoCapacity) {
                if (gold - ceil(price * 800) > 0 && g_ports[portIndex].sizeLevelUnk > 6) {
                    if (g_playerBatteries[batteryIndex].cannonTypeUnk == -1)
                        g_playerBatteries[batteryIndex].cannonTypeUnk = 5;
                    AddCannonToBattery(batteryIndex);
                    cargo += 3.0;
                    gold -= ceil(price * 800);
                    g_ledgers[0].expense2Unk += ceil(price * 800);
                }
            }
            DrawCannonRepairScreen(portIndex, batteryIndex, gold, cargo);
            continue;
        }
        /* no box was hit: wait for the next click, without drawing the screen again */
        g_buttonHeld = 1;
    }
}
