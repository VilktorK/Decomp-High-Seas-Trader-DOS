/* Part p643E0 of the area game: RunShipHail, the hail of a passing ship. The original is the code at
 * 0x643E0 to 0x65EA9, with its four jump tables (0x64374 to 0x643DF) in front of it.
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x000643E0 */
void RunShipHail(char shipIndex)
{
    int savedHealth;
    char enough;
    int stockTons;
    int tons;
    int gold;
    int savedMorale;
    int i;
    int sum;
    int ri;
    char word[20];
    char message[80];

    enough = 0;
    CopySurface(g_drawSurface, g_telescopeImage);
    DrawPanel(0, 0, 20, 2, 1);
    switch (g_ships[shipIndex].shipType) {
    case 0:
        strcpy(word, "Fluyt");
        break;
    case 1:
        strcpy(word, "Corvette");
        break;
    case 2:
        strcpy(word, "Merchant");
        break;
    case 3:
        strcpy(word, "Frigate");
        break;
    case 4:
        strcpy(word, "East Indiaman");
        break;
    case 5:
        strcpy(word, "Fourth-Rate");
        break;
    }
    sprintf(message, "%s %s %s", "Captain, the", word, "is hailing us!");
    DrawText(message, g_messageArea, g_drawSurface, 10, 10, 0, 0);
    PlayDigiClip("pv45.raw", g_player.nation);
    WaitForDoneButton(0xff, 8);
    CloseSoundStream();
    DrawPanel(0, 0, 20, 7, 1);
    switch (g_ships[shipIndex].combatSlotUnk) {
    case 0:
        sum = 0;
        for (i = 0; i < 12; i++)
            sum += g_ships[shipIndex].sectorHitUnk[i];
        for (i = 0; i < 12; i++)
            sum += g_ships[shipIndex].sectorWearUnk[i];
        tons = g_shipClasses[g_ships[shipIndex].shipType].repairPriceUnk * sum / 10;
        gold = (RandomBelow(11) + 5) * 0.1 * (tons * 40.0);
        sprintf(message, "%s %d", "Captain, my ship is leaking badly. If you have", tons);
        DrawText(message, g_messageArea, g_drawSurface, 10, 10, 0, 0);
        strcpy(word, "tons");
        SingularizeWord(word, tons);
        sprintf(message, "%s %s %d", word, "of planks, I'd gladly pay you", gold);
        DrawText(message, g_messageArea, g_drawSurface, 10, 20, 0, 0);
        sprintf(message, "%s %s", "gold.", "Can you help us?");
        DrawText(message, g_messageArea, g_drawSurface, 10, 30, 0, 0);
        if (tons * 10 <= g_player.planks)
            enough = 1;
        stockTons = g_player.planks / 10;
        PlayDigiClip("p05.raw", g_ships[shipIndex].nation);
        break;
    case 1:
        sum = 0;
        for (i = 0; i < 3; i++)
            sum += g_ships[shipIndex].conditionUnk[i];
        tons = g_shipClasses[g_ships[shipIndex].shipType].repairPriceUnk * sum / 10;
        gold = (RandomBelow(11) + 5) * 0.1 * (tons * 20.0);
        DrawText("Captain, my ship's sails have been torn to shreds", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        sprintf(message, "%s %d %s", "by a furious storm. I'll gladly pay", gold, "gold for");
        DrawText(message, g_messageArea, g_drawSurface, 10, 20, 0, 0);
        strcpy(word, "tons");
        SingularizeWord(word, tons);
        sprintf(message, "%d %s %s", tons, word, "of sailcloth.");
        DrawText(message, g_messageArea, g_drawSurface, 10, 30, 0, 0);
        DrawText("Will you help me?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
        if (tons * 10 <= g_player.sailcloth)
            enough = 1;
        stockTons = g_player.sailcloth / 10;
        PlayDigiClip("p06.raw", g_ships[shipIndex].nation);
        break;
    case 2:
        g_ships[shipIndex].roundAmmo = 0;
        g_ships[shipIndex].chainAmmo = 0;
        g_ships[shipIndex].grapeAmmo = 0;
        tons = (RandomBelow(4) + 2) * g_shipClasses[g_ships[shipIndex].shipType].repairPriceUnk;
        gold = (RandomBelow(11) + 5) * 0.1 * (tons * 15.0);
        DrawText("Captain, my ship is far from home in dangerous", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("waters, and we have expended all of our", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        DrawText("ammunition in battle with pirates. Would you be", g_messageArea, g_drawSurface, 10, 30, 0, 0);
        sprintf(message, "%s %d %s %d", "willing to exchange", gold, "gold for", tons);
        DrawText(message, g_messageArea, g_drawSurface, 10, 40, 0, 0);
        strcpy(word, "tons");
        SingularizeWord(word, tons);
        sprintf(message, "%s %s", word, "of round shot?");
        DrawText(message, g_messageArea, g_drawSurface, 10, 50, 0, 0);
        if (tons * 50 <= g_player.roundAmmo)
            enough = 1;
        stockTons = g_player.roundAmmo / 50;
        PlayDigiClip("p07.raw", g_ships[shipIndex].nation);
        break;
    case 3:
        savedHealth = g_ships[shipIndex].health;
        savedMorale = g_ships[shipIndex].morale;
        g_ships[shipIndex].health = savedHealth / 2;
        g_ships[shipIndex].morale = g_ships[shipIndex].morale / 4;
        i = (g_ships[shipIndex].apprenticeCount + (g_ships[shipIndex].sailorCount + g_ships[shipIndex].soldierCount)) / 500;
        tons = i;
        tons *= RandomBelow(4) + 1;
        if (tons < 1)
            tons = 1;
        gold = (RandomBelow(11) + 5) * 0.1 * (tons * 30.0);
        DrawText("Captain, my crew is starving for lack of meat,", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        sprintf(message, "%s %d", "and we are far from home. If you spare us", tons);
        DrawText(message, g_messageArea, g_drawSurface, 10, 20, 0, 0);
        strcpy(word, "tons");
        SingularizeWord(word, tons);
        sprintf(message, "%s %s %d %s", word, "to get us home, I'll pay", gold, "gold.");
        DrawText(message, g_messageArea, g_drawSurface, 10, 30, 0, 0);
        DrawText("Can you help us?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
        if (tons * 500 <= g_player.meat)
            enough = 1;
        stockTons = g_player.meat / 500;
        PlayDigiClip("p08.raw", g_ships[shipIndex].nation);
        break;
    case 4:
        savedHealth = g_ships[shipIndex].health;
        savedMorale = g_ships[shipIndex].morale;
        g_ships[shipIndex].health = savedHealth * 0.65;
        g_ships[shipIndex].morale = g_ships[shipIndex].morale * 0.4;
        i = (g_ships[shipIndex].apprenticeCount + (g_ships[shipIndex].sailorCount + g_ships[shipIndex].soldierCount)) / 500;
        tons = i;
        tons *= RandomBelow(4) + 1;
        if (tons < 1)
            tons = 1;
        gold = (RandomBelow(11) + 5) * 0.1 * (tons * 50.0);
        DrawText("Captain, long months at sea are making my crew-", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("men weak and sickly. They say that fruit will heal", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        DrawText("them, but sadly I have none. Please, if you have", g_messageArea, g_drawSurface, 10, 30, 0, 0);
        strcpy(word, "tons");
        SingularizeWord(word, tons);
        sprintf(message, "%d %s %s %d %s", tons, word, "to spare, I'll give you", gold, "gold.");
        DrawText(message, g_messageArea, g_drawSurface, 10, 40, 0, 0);
        DrawText("Can you spare it?", g_messageArea, g_drawSurface, 10, 50, 0, 0);
        if (tons * 500 <= g_player.fruitStock)
            enough = 1;
        stockTons = g_player.fruitStock / 500;
        PlayDigiClip("p09.raw", g_ships[shipIndex].nation);
        break;
    case 5:
        savedHealth = g_ships[shipIndex].health;
        savedMorale = g_ships[shipIndex].morale;
        g_ships[shipIndex].health = savedHealth * 0.2;
        g_ships[shipIndex].morale /= 2;
        i = (g_ships[shipIndex].apprenticeCount + (g_ships[shipIndex].sailorCount + g_ships[shipIndex].soldierCount)) / 500;
        tons = i;
        tons *= RandomBelow(4) + 1;
        if (tons < 1)
            tons = 1;
        gold = (RandomBelow(11) + 5) * 0.1 * (tons * 10.0);
        DrawText("Captain, we've run out of fresh water, and we are", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        strcpy(word, "tons");
        SingularizeWord(word, tons);
        sprintf(message, "%s %d %s", "falling ill. I'm begging your for", tons, word);
        DrawText(message, g_messageArea, g_drawSurface, 10, 20, 0, 0);
        sprintf(message, "%s %d %s", "of water, and have", gold, "gold as my payment.");
        DrawText(message, g_messageArea, g_drawSurface, 10, 30, 0, 0);
        DrawText("Will you help us?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
        if (tons * 500 <= g_player.water)
            enough = 1;
        stockTons = g_player.water / 500;
        PlayDigiClip("p10.raw", g_ships[shipIndex].nation);
        break;
    case 6:
        savedMorale = g_ships[shipIndex].morale;
        g_ships[shipIndex].morale = savedMorale * 0.6;
        i = (g_ships[shipIndex].apprenticeCount + (g_ships[shipIndex].sailorCount + g_ships[shipIndex].soldierCount)) / 500;
        tons = i;
        tons *= RandomBelow(4) + 1;
        if (tons < 1)
            tons = 1;
        gold = (RandomBelow(11) + 5) * 0.1 * (tons * 100.0);
        DrawText("Captain, morale aboard my ship is dangerously", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("low. I'm afraid I'll be swinging from the yardarm", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        strcpy(word, "tons");
        SingularizeWord(word, tons);
        sprintf(message, "%s %d %s %s", "unless I find", tons, word, "of rum, and quick!");
        DrawText(message, g_messageArea, g_drawSurface, 10, 30, 0, 0);
        sprintf(message, "%s %d %s", "Will you trade some for", gold, "gold,");
        DrawText(message, g_messageArea, g_drawSurface, 10, 40, 0, 0);
        DrawText("from one captain to another?", g_messageArea, g_drawSurface, 10, 50, 0, 0);
        if (tons * 500 <= g_player.rum)
            enough = 1;
        stockTons = g_player.rum / 500;
        PlayDigiClip("p11.raw", g_ships[shipIndex].nation);
        break;
    }
    DrawText("Your first mate privately notes that you", g_messageArea, g_drawSurface, 10, 60, 0, 0);
    if (enough != 0)
        DrawText("have enough supplies to give them.", g_messageArea, g_drawSurface, 10, 70, 0, 0);
    else
        DrawText("do not have all of the supplies they want.", g_messageArea, g_drawSurface, 10, 70, 0, 0);
    DrawSmallPanel(0x60, 0x58, 8, 2, 3);
    DrawText("SELL SUPPLIES", g_smallFont, g_drawSurface, 0x66, 0x5e, 0, 0);
    DrawSmallPanel(0xa0, 0x58, 8, 2, 3);
    DrawText("IGNORE REQUEST", g_smallFont, g_drawSurface, 0xa6, 0x5e, 0, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        do {
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 96 && g_mouseYInt > 88 && g_mouseXInt < 160 && g_mouseYInt < 104) {
            DrawSmallPanel(0x60, 0x58, 8, 2, 4);
            DrawTextInColor(0x2c, "SELL SUPPLIES", g_smallFont, g_drawSurface, 0x66, 0x5e, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x60, 0x58, 8, 2, 3);
            DrawText("SELL SUPPLIES", g_smallFont, g_drawSurface, 0x66, 0x5e, 0, 0);
            CopySurface(g_telescopeImage, g_drawSurface);
            DrawPanel(0, 0, 20, 4, 1);
            if (enough != 0) {
                sprintf(message, "%s %d", "You exchange the supplies for", gold);
                DrawText(message, g_messageArea, g_drawSurface, 10, 10, 0, 0);
                DrawText("gold.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
                g_player.gold += gold;
                g_ledgers[0].income10Unk += gold;
                g_player.honor += tons * 0.2;
                switch (g_ships[shipIndex].combatSlotUnk) {
                case 0:
                    g_player.planks -= tons * 10;
                    for (i = 0; i < 12; i++) {
                        g_ships[shipIndex].sectorHitUnk[i] = 0;
                        g_ships[shipIndex].sectorWearUnk[i] = 0;
                    }
                    break;
                case 1:
                    g_player.sailcloth -= tons * 10;
                    while (tons > 0 && (g_ships[shipIndex].conditionUnk[0] != 0 ||
                        g_ships[shipIndex].conditionUnk[1] != 0 || g_ships[shipIndex].conditionUnk[2] != 0)) {
                        ri = RandomBelow(3);
                        if (g_ships[shipIndex].conditionUnk[ri] > 0) {
                            g_ships[shipIndex].conditionUnk[ri]--;
                            tons--;
                        }
                    }
                    break;
                case 2:
                    g_player.roundAmmo -= tons * 50;
                    g_ships[shipIndex].roundAmmo = 50000;
                    break;
                case 3:
                    g_player.meat -= tons * 500;
                    g_ships[shipIndex].health = savedHealth;
                    g_ships[shipIndex].morale = savedMorale;
                    break;
                case 4:
                    g_player.fruitStock -= tons * 500;
                    g_ships[shipIndex].health = savedHealth;
                    g_ships[shipIndex].morale = savedMorale;
                    break;
                case 5:
                    g_player.water -= tons * 500;
                    g_ships[shipIndex].health = savedHealth;
                    g_ships[shipIndex].morale = savedMorale;
                    break;
                case 6:
                    g_player.rum -= tons * 500;
                    g_ships[shipIndex].morale = savedMorale;
                    break;
                }
                PlayDigiClip("p12.raw", g_ships[shipIndex].nation);
                WaitForDoneButton(0x88, 0x1e);
                CloseSoundStream();
            } else {
                sprintf(message, "%s %d", "You exchange what supplies you have for", gold);
                DrawText(message, g_messageArea, g_drawSurface, 10, 10, 0, 0);
                DrawText("gold.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
                g_player.gold = HW_EXACT(g_player.gold) + (float)((float)((float)gold * (float)stockTons) / (float)tons);
                HW_ADD_EXACT(g_ledgers[0].income10Unk, (float)((float)((float)gold * (float)stockTons) / (float)tons));
                g_player.honor += stockTons * 0.2;
                switch (g_ships[shipIndex].combatSlotUnk) {
                case 0:
                    stockTons *= 10;
                    g_player.planks -= stockTons;
                    while (stockTons > 0) {
                        for (i = 0; i < 12; i++) {
                            if (g_ships[shipIndex].sectorWearUnk[i] > 0)
                                stockTons--;
                            g_ships[shipIndex].sectorWearUnk[i]--;
                        }
                        for (i = 0; i < 12; i++) {
                            if (g_ships[shipIndex].sectorHitUnk[i] > 0)
                                stockTons--;
                            g_ships[shipIndex].sectorHitUnk[i]--;
                        }
                    }
                    break;
                case 1:
                    stockTons *= 10;
                    g_player.sailcloth -= stockTons;
                    while (stockTons > 0 && (g_ships[shipIndex].conditionUnk[0] != 0 ||
                        g_ships[shipIndex].conditionUnk[1] != 0 || g_ships[shipIndex].conditionUnk[2] != 0)) {
                        ri = RandomBelow(3);
                        if (g_ships[shipIndex].conditionUnk[ri] > 0) {
                            g_ships[shipIndex].conditionUnk[ri]--;
                            stockTons--;
                        }
                    }
                    break;
                case 2:
                    stockTons *= 50;
                    g_player.roundAmmo -= stockTons;
                    g_ships[shipIndex].roundAmmo += stockTons;
                    break;
                case 3:
                    g_player.meat -= stockTons * 500;
                    g_ships[shipIndex].health += savedHealth * (float)((float)stockTons / (float)tons);
                    g_ships[shipIndex].morale += savedMorale * (float)((float)stockTons / (float)tons);
                    break;
                case 4:
                    g_player.fruitStock -= stockTons * 500;
                    g_ships[shipIndex].health += savedHealth * (float)((float)stockTons / (float)tons);
                    g_ships[shipIndex].morale += savedMorale * (float)((float)stockTons / (float)tons);
                    break;
                case 5:
                    g_player.water -= stockTons * 500;
                    g_ships[shipIndex].health += savedHealth * (float)((float)stockTons / (float)tons);
                    g_ships[shipIndex].morale += savedMorale * (float)((float)stockTons / (float)tons);
                    break;
                case 6:
                    g_player.rum -= stockTons * 500;
                    g_ships[shipIndex].morale += savedMorale * (float)((float)stockTons / (float)tons);
                    break;
                }
                PlayDigiClip("p12.raw", g_ships[shipIndex].nation);
                WaitForDoneButton(0x88, 0x1e);
                CloseSoundStream();
            }
            if (RandomBelow(100) < 50) {
                g_ships[shipIndex].combatSlotUnk = -1;
                LoadShipClassImageUnk();
                return;
            }
            break;
        }
        if (g_mouseXInt > 160 && g_mouseYInt > 88 && g_mouseXInt < 224 && g_mouseYInt < 104) {
            DrawSmallPanel(0xa0, 0x58, 8, 2, 4);
            DrawTextInColor(0x2c, "IGNORE REQUEST", g_smallFont, g_drawSurface, 0xa6, 0x5e, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xa0, 0x58, 8, 2, 3);
            DrawText("IGNORE REQUEST", g_smallFont, g_drawSurface, 0xa6, 0x5e, 0, 0);
            CopySurface(g_telescopeImage, g_drawSurface);
            DrawPanel(0, 0, 20, 4, 1);
            DrawText("You order the captain to stop whining and get", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("off your ship.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
            PlayDigiClip("p13.raw", g_ships[shipIndex].nation);
            WaitForDoneButton(0x88, 0x1e);
            CloseSoundStream();
            if (RandomBelow(100) <= 74) {
                LoadShipClassImageUnk();
                g_ships[shipIndex].combatSlotUnk = -1;
                return;
            }
            break;
        }
    }
    g_player.cargoLoad = CalcTotalTons();
    LoadShipClassImageUnk();
    g_ships[shipIndex].combatSlotUnk = -1;
    g_ships[shipIndex].targetMapX = (g_ships[shipIndex].worldRow >> 6) -
        (g_raySteps[g_ships[shipIndex].targetHeading].rowStep << 4 >> 8);
    g_ships[shipIndex].targetMapY = (g_ships[shipIndex].worldCol >> 6) -
        (g_raySteps[g_ships[shipIndex].targetHeading].colStep << 4 >> 8);
    CalcShipTargetHeading(shipIndex);
    g_ships[shipIndex].headingFine = g_ships[shipIndex].targetHeading;
    g_ships[shipIndex].heading = g_ships[shipIndex].targetHeading / 160 + 1;
}
