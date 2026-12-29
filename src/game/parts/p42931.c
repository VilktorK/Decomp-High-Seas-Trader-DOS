/* Part p42931 of the area game (unit u3EB51): the reload of the ship screen pictures and meter sprites
 * (ReloadShipScreenGraphics), the Cost dialog with NO and YES buttons (ConfirmCost), and the repair
 * and upgrade of every sector of a port's ship (RepairAllAtPort, UpgradeAllAtPort). The original is the
 * code at 0x42931 to 0x4315A (2089 bytes).
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x00042931 */
void ReloadShipScreenGraphics(void)
{
    int i;

    free(g_shipPicture0);
    g_shipPicture0 = 0;
    free(g_shipPicture1);
    g_shipPicture1 = 0;
    free(g_shipPicture2);
    g_shipPicture2 = 0;
    free(g_boardImage);
    g_boardImage = 0;
    free(g_meterSpritesUnk);
    free(g_damageSpritesUnk);
    free(g_meterSpritesLarge3Unk);
    free(g_meterSpritesLarge4Unk);
    free(g_meterSpritesSmall1Unk);
    free(g_meterSpritesSmall2Unk);
    free(g_meterSpritesSmall3Unk);
    free(g_meterSpritesSmall4Unk);
    for (i = 0; i < 3; i++) {
        if (g_ships[i].shipType != -1)
            ReloadShipPicture(i);
    }
    g_meterSpritesUnk = CreateSpriteList(0x3e, g_telescopeImage, 0x64, 0xc, 0x10, 1, 0, 0);
    g_damageSpritesUnk = CreateSpriteList(0x10, g_telescopeImage, 0x94, 0x20, 0x10, 1, 0, 0);
    CopySurface(g_sceneImage, g_drawSurface);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00042A6A */
char ConfirmCost(int cost)
{
    char text[40];

    g_buttonHeld = 1;
    DrawPanel(0, 0x6e, 10, 4, 1);
    sprintf(text, "%s: %d", "Cost", cost);
    DrawText(text, g_messageArea, g_drawSurface, 10, 0x78, 0, 0);
    DrawText("Are you sure?", g_messageArea, g_drawSurface, 10, 0x82, 0, 0);
    DrawSmallPanel(0x11, 0x98, 8, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0x17, 0x9e, 0, 0);
    DrawSmallPanel(0x51, 0x98, 8, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x57, 0x9e, 0, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            HW_IDLE();
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 0x11 && g_mouseYInt > 0x98 && g_mouseXInt < 0x51 && g_mouseYInt < 0xa8
            && g_buttonHeld == 0)
            break;
        if (g_mouseXInt > 0x51 && g_mouseYInt > 0x98 && g_mouseXInt < 0x91 && g_mouseYInt < 0xa8
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x51, 0x98, 8, 2, 4);
            DrawText("YES", g_smallFont, g_drawSurface, 0x57, 0x9e, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x51, 0x98, 8, 2, 3);
            DrawText("YES", g_smallFont, g_drawSurface, 0x57, 0x9e, 0, 0);
            ShowSurface(g_drawSurface);
            return 1;
        }
    }
    g_buttonHeld = 1;
    DrawSmallPanel(0x11, 0x98, 8, 2, 4);
    DrawText("NO", g_smallFont, g_drawSurface, 0x17, 0x9e, 0, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x11, 0x98, 8, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0x17, 0x9e, 0, 0);
    return 0;
}

/* FUNCTION: HST 0x00042DA6 */
void RepairAllAtPort(int portIndex)
{
    char i;
    int sum;
    int cost;
    int price;

    cost = 0;
    sum = 0;
    price = g_shipClasses[g_player.shipType].repairPriceUnk * (1.0 + g_ports[portIndex].sizeLevelUnk * 0.02);
    for (i = 0; i < 12; i++)
        sum += g_player.upperHullDamage[i];
    for (i = 0; i < 12; i++)
        sum += g_player.lowerHullDamage[i];
    cost += sum * (price * 2);
    sum = 0;
    for (i = 0; i < 3; i++)
        sum += g_player.stormDamage[i];
    cost += sum * price;
    sum = 0;
    for (i = 0; i < 3; i++)
        sum += g_player.mastDamage[i];
    cost += sum * (price * 3);
    if (ConfirmCost(cost) == 1) {
        if (cost <= g_player.gold) {
            for (i = 0; i < 12; i++) {
                g_player.upperHullDamage[i] = 0;
                g_player.lowerHullDamage[i] = 0;
            }
            for (i = 0; i < 3; i++) {
                g_player.stormDamage[i] = 0;
                g_player.mastDamage[i] = 0;
            }
            g_player.gold -= cost;
            g_ledgers[0].expense4Unk += cost;
        } else {
            DrawPanel(0, 0, 0x14, 3, 1);
            DrawText("Sorry, you haven't the funds.", g_textFont, g_drawSurface, 10, 10, 0, 0);
            WaitForDoneButton(0x88, 0x14);
        }
    }
}

/* FUNCTION: HST 0x00042F23 */
void UpgradeAllAtPort(int portIndex)
{
    char i;
    int cost;
    int price;

    cost = 0;
    for (i = 0; i < 12; i++) {
        if (g_player.upperHullQualityUnk[i] < g_ports[portIndex].repairQuality) {
            price = g_player.upperHullDamage[i];
            price = 100 - price;
            price *= g_ports[portIndex].repairQuality - g_player.upperHullQualityUnk[i];
            price *= 10 + g_ports[portIndex].sizeLevelUnk;
            price /= 100;
            cost += price;
        }
        if (g_player.lowerHullQualityUnk[i] < g_ports[portIndex].repairQuality) {
            price = g_player.lowerHullDamage[i];
            price = 100 - price;
            price *= g_ports[portIndex].repairQuality - g_player.lowerHullQualityUnk[i];
            price *= 10 + g_ports[portIndex].sizeLevelUnk;
            price /= 100;
            cost += price;
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_player.componentQualityUnk[i] < g_ports[portIndex].repairQuality) {
            price = g_player.mastDamage[i];
            price = 100 - price;
            price *= g_ports[portIndex].repairQuality - g_player.componentQualityUnk[i];
            price *= 10 + g_ports[portIndex].sizeLevelUnk;
            price /= 100;
            cost += price;
        }
    }
    if (ConfirmCost(cost) == 1) {
        if (cost <= g_player.gold) {
            for (i = 0; i < 12; i++) {
                g_player.upperHullQualityUnk[i] = g_ports[portIndex].repairQuality;
                g_player.lowerHullQualityUnk[i] = g_ports[portIndex].repairQuality;
            }
            for (i = 0; i < 3; i++)
                g_player.componentQualityUnk[i] = g_ports[portIndex].repairQuality;
            g_player.gold -= cost;
            g_ledgers[0].expense4Unk += cost;
        } else {
            DrawPanel(0, 0, 0x14, 3, 1);
            DrawText("Sorry, you haven't the funds.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            WaitForDoneButton(0x88, 0x14);
        }
    }
}
