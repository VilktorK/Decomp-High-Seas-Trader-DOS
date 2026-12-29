/* Part p1F2E3 of the area game: the bank screen (RunBankScreen), the passengers who leave at their
 * port (SettlePassengersAtPort), the ratings of the player's ship and of the ships for sale
 * (CalcPlayerShipRatingUnk, CalcShipRatingUnk), the ships offered at a port (GenerateShipOffers) and the
 * news that a commissioned ship is ready (AnnounceShipReady). The original is the code at 0x1F2E3 to 0x2055E.
 */
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x0001F2E3 */
void RunBankScreen(int port)
{
    char flag;
    char text[52];
    unsigned int amount;

    flag = 0;
    amount = 1;
    DrawBankScreen(port, amount);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        HW_IDLE();
        if (g_mouseLeftHeld == 0 && flag != 0)
            flag = 0;
        if (g_mouseLeftHeld != 0) {
            if (g_mouseXInt > 0x5a && g_mouseYInt > 0x7b && g_mouseXInt < 0x9a && g_mouseYInt < 0x8b
                && flag == 0) {
                flag = 1;
                DrawSmallPanel(0x5a, 0x7b, 8, 2, 4);
                sprintf(text, "%s %d", "UNIT:", amount);
                DrawTextInColor(0x2c, text, g_smallFont, g_drawSurface, 0x60, 0x81, 0, 0);
                ShowSurface(g_drawSurface);
                delay(0x32);
                amount = amount * 10;
                if (amount > 100000)
                    amount = 1;
                DrawBankScreen(port, amount);
            } else if (g_mouseXInt > 0x9a && g_mouseYInt > 0x7b && g_mouseXInt < 0xca && g_mouseYInt < 0x8b
                       && flag == 0) {
                break;
            } else if (g_mouseXInt > 0x7a && g_mouseYInt > 0x60 && g_mouseXInt < 0x8a && g_mouseYInt < 0x70
                       && amount <= g_player.gold) {
                flag = 1;
                DrawSmallPanel(0x7a, 0x60, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x80, 0x66, 0, 0);
                ShowSurface(g_drawSurface);
                delay(0x32);
                g_bankAccounts[g_ports[port].sizeUnk].bankBalance += amount;
                g_player.gold -= amount;
                DrawBankScreen(port, amount);
                delay(g_scrollDelay);
                delay(g_delayTable[DELAY_BANK]);
            } else if (g_mouseXInt > 0x8a && g_mouseYInt > 0x60 && g_mouseXInt < 0x9a && g_mouseYInt < 0x70
                       && amount <= g_bankAccounts[g_ports[port].sizeUnk].bankBalance) {
                flag = 1;
                DrawSmallPanel(0x8a, 0x60, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x90, 0x66, 0, 0);
                ShowSurface(g_drawSurface);
                delay(0x32);
                g_bankAccounts[g_ports[port].sizeUnk].bankBalance -= amount;
                g_player.gold += amount;
                DrawBankScreen(port, amount);
                delay(g_scrollDelay);
                delay(g_delayTable[DELAY_BANK]);
            } else {
                flag = 1;
            }
        }
    }
    DrawSmallPanel(0x9a, 0x7b, 6, 2, 4);
    DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0xa0, 0x81, 0, 0);
    ShowSurface(g_drawSurface);
    delay(0x32);
    DoNothingUnk();
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0001F677 */
void SettlePassengersAtPort(int port)
{
    int count;
    int tons;
    char text[80];
    int i;
    int j;
    int kind0;

    count = g_player.passengerCount;
    if (count >= 1 && g_passengers[0].kind != -1) {
        for (i = 0; i < count; i++) {
            kind0 = g_passengers[0].kind;
            if (kind0 == -1)
                break;
            if (g_passengers[i].destinationPort == port) {
                if (g_passengers[i].kind > 0) {
                    g_ledgers[0].passengerIncomeUnk += g_passengers[i].goldReward;
                    g_player.gold += g_passengers[i].goldReward;
                }
                DrawPanel(0, 0, 0x14, 5, 1);
                if (g_passengers[i].kind == 0) {
                    g_player.honor = g_player.honor + 3.0f;
                    DrawText("Your penniless passenger is overwhelmed by your", g_messageArea, g_drawSurface, 10,
                        10, 0, 0);
                    DrawText("gratitude. 'I do not know how to thank you for", g_messageArea, g_drawSurface, 10,
                        20, 0, 0);
                    DrawText("your kindness.'", g_messageArea, g_drawSurface, 10, 30, 0, 0);
                }
                if (g_passengers[i].kind == 1) {
                    g_player.honor = 1.0f + g_player.honor;
                    DrawText("A passenger disembarks, pleased with the", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    sprintf(text, "%s %d", "speedy service, and hands you", g_passengers[i].goldReward);
                    DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
                    DrawText("gold.", g_messageArea, g_drawSurface, 10, 30, 0, 0);
                }
                if (g_passengers[i].kind == 2) {
                    DrawText("Your passenger warily eyes the docks, then hands", g_messageArea, g_drawSurface, 10,
                        10, 0, 0);
                    sprintf(text, "%s %d %s", "you", g_passengers[i].goldReward, "and melts into the crowd.");
                    DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
                }
                if (g_passengers[i].kind == 3) {
                    g_player.scoreUnk = g_player.scoreUnk + 6.0f;
                    DrawText("The prisoner's compatriots await their friend on", g_messageArea, g_drawSurface, 10,
                        10, 0, 0);
                    sprintf(text, "%s %d %s", "the docks. They hand you", g_passengers[i].goldReward, "gold, shake your hand");
                    DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
                    DrawText("and go.", g_messageArea, g_drawSurface, 10, 30, 0, 0);
                }
                if (g_passengers[i].kind == 4) {
                    g_player.scoreUnk = g_player.scoreUnk + 10.0f;
                    DrawText("The day after your mysterious passenger", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    DrawText("disembarks, you recieve a small chest bearing", g_messageArea, g_drawSurface, 10, 20,
                        0, 0);
                    DrawText("your country's symbol. It contains a letter of", g_messageArea, g_drawSurface, 10,
                        30, 0, 0);
                    sprintf(text, "%s %d %s", "gratitude, and", g_passengers[i].goldReward, "gold.");
                    DrawText(text, g_messageArea, g_drawSurface, 10, 40, 0, 0);
                }
                PlayDigiClip("pv59.raw", g_player.nation);
                WaitForDoneButton(0x88, 0x32);
                CloseSoundStream();
                g_passengers[3].destinationPort = -1;
                g_passengers[3].goldReward = -1;
                g_passengers[3].tag2Unk = -1;
                g_passengers[3].refUnk = -1;
                g_passengers[3].turnsAboard = -1;
                g_passengers[3].tagUnk = -1;
                g_passengers[3].kind = -1;
                g_passengers[3].tag3Unk = -1;
                for (j = i; j < 3; j++) {
                    if (j > 2)
                        break;
                    g_passengers[j].destinationPort = g_passengers[j + 1].destinationPort;
                    g_passengers[j].goldReward = g_passengers[j + 1].goldReward;
                    g_passengers[j].tag2Unk = g_passengers[j + 1].tag2Unk;
                    g_passengers[j].refUnk = g_passengers[j + 1].refUnk;
                    g_passengers[j].turnsAboard = g_passengers[j + 1].turnsAboard;
                    g_passengers[j].tagUnk = g_passengers[j + 1].tagUnk;
                    g_passengers[j].kind = g_passengers[j + 1].kind;
                    g_passengers[j].tag3Unk = g_passengers[j + 1].tag3Unk;
                    g_passengers[j + 1].destinationPort = -1;
                    g_passengers[j + 1].goldReward = -1;
                    g_passengers[j + 1].tag2Unk = -1;
                    g_passengers[j + 1].refUnk = -1;
                    g_passengers[j + 1].turnsAboard = -1;
                    g_passengers[j + 1].tagUnk = -1;
                    g_passengers[j + 1].kind = -1;
                    g_passengers[j + 1].tag3Unk = -1;
                }
                i--;
                g_player.passengerCount--;
            } else {
                if (kind0 == -1)
                    break;
                g_passengers[i].turnsAboard++;
                if (g_passengers[i].turnsAboard == 4) {
                    if (g_passengers[i].kind == 0)
                        g_player.honor = g_player.honor + -3.0f;
                    if (g_passengers[i].kind == 1)
                        g_player.honor = g_player.honor + -1.0f;
                    if (g_passengers[i].kind == 3)
                        g_player.scoreUnk = g_player.scoreUnk + -4.0f;
                    if (g_passengers[i].kind == 4)
                        g_player.scoreUnk = g_player.scoreUnk + -8.0f;
                    DrawPanel(0, 0, 0x14, 3, 1);
                    DrawText("A passenger abruptly leaves the ship while", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    sprintf(text, "%s %s!", "grumbling, I could swim faster to",
                        g_ports[g_passengers[i].destinationPort].name);
                    DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
                    PlayDigiClip("pv59.raw", g_player.nation);
                    WaitForDoneButton(0x88, 0x1e);
                    CloseSoundStream();
                    g_passengers[3].destinationPort = -1;
                    g_passengers[3].goldReward = -1;
                    g_passengers[3].tag2Unk = -1;
                    g_passengers[3].refUnk = -1;
                    g_passengers[3].turnsAboard = -1;
                    g_passengers[3].tagUnk = -1;
                    g_passengers[3].kind = -1;
                    g_passengers[3].tag3Unk = -1;
                    for (j = i; j < 3; j++) {
                        if (j > 2)
                            break;
                        g_passengers[j].destinationPort = g_passengers[j + 1].destinationPort;
                        g_passengers[j].goldReward = g_passengers[j + 1].goldReward;
                        g_passengers[j].tag2Unk = g_passengers[j + 1].tag2Unk;
                        g_passengers[j].refUnk = g_passengers[j + 1].refUnk;
                        g_passengers[j].turnsAboard = g_passengers[j + 1].turnsAboard;
                        g_passengers[j].tagUnk = g_passengers[j + 1].tagUnk;
                        g_passengers[j].kind = g_passengers[j + 1].kind;
                        g_passengers[j].tag3Unk = g_passengers[j + 1].tag3Unk;
                        g_passengers[j + 1] = g_passengers[3];
                    }
                    i--;
                    g_player.passengerCount--;
                    PlayDigiClip("pv60.raw", g_player.nation);
                }
            }
        }
        tons = CalcTotalTons();
        g_player.cargoLoad = (float)tons;
        CopySurface(g_sceneImage, g_drawSurface);
        ShowSurface(g_drawSurface);
    }
}

/* FUNCTION: HST 0x0001FE06 */
int CalcPlayerShipRatingUnk(void)
{
    int mastSum;
    int hullSum;
    int i;

    hullSum = 0;
    mastSum = 0;
    i = 0;
    do {
        hullSum = hullSum + g_player.upperHullDamage[i] + g_player.lowerHullDamage[i];
        i++;
    } while (i < 12);
    i = 0;
    do {
        mastSum = mastSum + g_player.stormDamage[i] + g_player.mastDamage[i];
        i++;
    } while (i < 3);
    hullSum = hullSum / 6;
    hullSum = hullSum + mastSum / 6;
    g_player.ratingUnk = hullSum / 5;
    return g_player.ratingUnk;
}

/* FUNCTION: HST 0x0001FE77 */
int CalcShipRatingUnk(int shipIndex)
{
    int hullSum;
    int mastSum;
    int i;
    int rating;

    hullSum = 0;
    mastSum = 0;
    i = 0;
    do {
        hullSum = hullSum + g_ships[shipIndex].sectorHitUnk[i] + g_ships[shipIndex].sectorWearUnk[i];
        i++;
    } while (i < 12);
    i = 0;
    do {
        mastSum = mastSum + g_ships[shipIndex].conditionUnk[i] + g_ships[shipIndex].mastDamage[i];
        i++;
    } while (i < 3);
    hullSum = hullSum / 6;
    hullSum = hullSum + mastSum / 6;
    rating = hullSum / 5;
    g_ships[shipIndex].ratingUnk = rating;
    return rating;
}

/* FUNCTION: HST 0x0001FF1A */
int GenerateShipOffers(int port)
{
    int hullSum;
    int condSum;
    int i;
    int chance;
    int percent;
    int j;
    int value;
    int roll;
    float portRate;
    HwFloat rate;

    hullSum = 0;
    condSum = 0;
    if (g_ports[port].sizeLevelUnk < 4)
        g_shipOfferCount = RandomBelow(2);
    else if (g_ports[port].sizeLevelUnk < 7)
        g_shipOfferCount = RandomBelow(3);
    else
        g_shipOfferCount = RandomBelow(4);
    for (i = 0; i < g_shipOfferCount; i++) {
        if (g_ports[port].sizeLevelUnk < 4)
            g_shipOffers[i].shipType = RandomBelow(4);
        else
            g_shipOffers[i].shipType = RandomBelow(6);
        for (j = 0; j < 12; j++) {
            value = RandomBelow(75);
            value += 25;
            roll = RandomBelow(90);
            chance = roll - (90 - g_ports[port].sizeLevelUnk * 10);
            if (chance < 0)
                g_shipOffers[i].sectorHitUnk[j] = 0;
            else
                g_shipOffers[i].sectorHitUnk[j] = value;
            hullSum += g_shipOffers[i].sectorHitUnk[j];
            g_shipOffers[i].sectorHitTypeUnk[j] = RandomBelow(5);
        }
        for (j = 0; j < 12; j++) {
            value = RandomBelow(75);
            value += 25;
            roll = RandomBelow(90);
            chance = roll - (100 - g_ports[port].sizeLevelUnk * 2);
            if (chance < 0)
                g_shipOffers[i].sectorWearUnk[j] = 0;
            else
                g_shipOffers[i].sectorWearUnk[j] = value;
            hullSum += g_shipOffers[i].sectorWearUnk[j];
            g_shipOffers[i].sectorWearTypeUnk[j] = RandomBelow(5);
        }
        /* original bug: port is the counter here, so the rest of the function reads port 8 */
        for (port = 0; port < 8; port++)
            g_shipOffers[i].unusedUnk[port] = -1;
        for (j = 0; j < 3; j++) {
            value = RandomBelow(75);
            value += 25;
            roll = RandomBelow(90);
            chance = roll - (90 - g_ports[port].sizeLevelUnk * 10);
            if (chance < 0)
                g_shipOffers[i].conditionUnk[j] = 0;
            else
                g_shipOffers[i].conditionUnk[j] = value;
            condSum += g_shipOffers[i].conditionUnk[j];
        }
        for (j = 0; j < 3; j++) {
            value = RandomBelow(75);
            value += 25;
            roll = RandomBelow(90);
            chance = roll - (90 - g_ports[port].sizeLevelUnk * 10);
            if (chance < 0)
                g_shipOffers[i].conditionUnk[j + 3] = 0;
            else
                g_shipOffers[i].conditionUnk[j + 3] = value;
            condSum += g_shipOffers[i].conditionUnk[j + 3];
            g_shipOffers[i].conditionTypeUnk[j] = RandomBelow(5);
        }
        if (g_shipOffers[i].shipType == 0)
            g_shipOffers[i].price = 3000;
        else if (g_shipOffers[i].shipType == 1)
            g_shipOffers[i].price = 6000;
        else if (g_shipOffers[i].shipType == 2)
            g_shipOffers[i].price = 10000;
        else if (g_shipOffers[i].shipType == 3)
            g_shipOffers[i].price = 12000;
        else if (g_shipOffers[i].shipType == 4)
            g_shipOffers[i].price = 15000;
        else
            g_shipOffers[i].price = 20000;
        hullSum = hullSum / 24;
        condSum = condSum / 6;
        hullSum = hullSum + condSum;
        hullSum = hullSum / 2;
        g_shipOffers[i].ratingUnk = hullSum;
        percent = 100 - hullSum / 2;
        portRate = (10 - g_ports[port].sizeLevelUnk) * 0.05;
        rate = percent * 0.01;
        rate += portRate;
        HW_STORED(rate);
        g_shipOffers[i].price = g_shipOffers[i].price * rate;
        rate = g_shipOffers[i].price * g_priceScaleUnk;
        g_shipOffers[i].price = rate;
    }
}

/* FUNCTION: HST 0x000203FB */
void AnnounceShipReady(int port)
{
    char text[52];

    if (g_shipOnOrder < 1)
        return;
    if (port != g_commission.port)
        return;
    if (g_commission.monthsLeft != 0)
        return;
    DrawPanel(0, 0, 0x14, 6, 1);
    DrawText("News from the dock!", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    sprintf(text, "%s ", "Sir, your ");
    switch (g_commission.shipType) {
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
    strcat(text, " ");
    strcat(text, "is ready!");
    DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
    DrawText("You can board her as soon as you sell", g_messageArea, g_drawSurface, 10, 30, 0, 0);
    DrawText("your current ship.", g_messageArea, g_drawSurface, 10, 40, 0, 0);
    WaitForDoneButton(0x88, 0x32);
}
