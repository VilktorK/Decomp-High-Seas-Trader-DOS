/* Part p3C518 of the area game (unit u10B8B): the tavern passenger talk and the offer. ShowPassengerTalk
 * shows what the passenger in a tavern slot says; RunPassengerOffer runs the YES and NO buttons and takes the
 * passenger aboard. Four empty functions with only the stack check come first. The original is the code at
 * 0x3C4F0 to 0x3D78E.
 */
#include <conio.h>
#include <i86.h>
#include <stdio.h>
#include "hw.h"

#include "hst.h"

/* FUNCTION: HST 0x0003C4F0 */
void DoNothing3Unk(void)
{
}

/* FUNCTION: HST 0x0003C4FA */
void DoNothing4Unk(void)
{
}

/* FUNCTION: HST 0x0003C504 */
void DoNothing5Unk(void)
{
}

/* FUNCTION: HST 0x0003C50E */
void DoNothing6Unk(void)
{
}

/* FUNCTION: HST 0x0003C518 */
void ShowPassengerTalk(int passengerSlot)
{
    char goodName[20];
    char text[100];

    DrawPanel(0, 0, 20, 8, 1);
    if (g_nationHostileMonthsUnk[g_ports[g_passengerOffers[passengerSlot].destinationPort].sizeUnk] > -1) {
        sprintf(text, "%s %s", "The reputation of", g_player.captainName);
        DrawText(text, g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("precedes you. This passenger will not talk", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        DrawText("to you.", g_messageArea, g_drawSurface, 10, 30, 0, 0);
        WaitForDoneButton(0x88, 0x28);
        return;
    }
    if (g_passengerOffers[passengerSlot].kind == 0) {
        switch (g_passengerOffers[passengerSlot].variantUnk) {
        case 0:
            DrawText("Please sir, I have no gold to offer you, but I'm", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            sprintf(text, "%s %s%s", "urgently trying to reach",
                g_ports[g_passengerOffers[passengerSlot].destinationPort].name, ".");
            DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
            DrawText("Can you help me?", g_messageArea, g_drawSurface, 10, 30, 0, 0);
            break;
        case 1:
            DrawText("Woe is me! Thieves have taken all of my gold and", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("belongings, and I am very far from my family in", g_messageArea, g_drawSurface, 10, 20, 0, 0);
            sprintf(text, "%s%s %s", g_ports[g_passengerOffers[passengerSlot].destinationPort].name, ".",
                "Could you find the charity in");
            DrawText(text, g_messageArea, g_drawSurface, 10, 30, 0, 0);
            DrawText("your heart to take me home?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
            break;
        case 2:
            DrawText("I've just received a letter from my long-lost", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            sprintf(text, "%s %s%s", "love, who is waiting for me in",
                g_ports[g_passengerOffers[passengerSlot].destinationPort].name, ".");
            DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
            DrawText("I have no money, so I'm begging you, will you", g_messageArea, g_drawSurface, 10, 30, 0, 0);
            DrawText("take me there?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
            break;
        }
    }
    if (g_passengerOffers[passengerSlot].kind == 1) {
        switch (g_passengerOffers[passengerSlot].variantUnk) {
        case 0:
            CopyGoodName(goodName, g_passengerOffers[passengerSlot].good);
            sprintf(text, "%s %d %s %s", "I've got", g_passengerOffers[passengerSlot].tons, "tons of", goodName);
            DrawText(text, g_messageArea, g_drawSurface, 10, 10, 0, 0);
            sprintf(text, "%s %s. %s", "that's due in", g_ports[g_passengerOffers[passengerSlot].destinationPort].name, ". If you're heading that way,");
            DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
            sprintf(text, "%s %d %s", "I can offer", g_passengerOffers[passengerSlot].goldReward, "gold for its safe");
            DrawText(text, g_messageArea, g_drawSurface, 10, 30, 0, 0);
            DrawText("passage. What do you say?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
            break;
        case 1:
            sprintf(text, "%s %s?", "Are you traveling to", g_ports[g_passengerOffers[passengerSlot].destinationPort].name);
            DrawText(text, g_messageArea, g_drawSurface, 10, 10, 0, 0);
            CopyGoodName(goodName, g_passengerOffers[passengerSlot].good);
            sprintf(text, "%s %d %s %s", "I've got", g_passengerOffers[passengerSlot].tons, "tons of", goodName);
            DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
            sprintf(text, "%s %d %s", "on the docks, and", g_passengerOffers[passengerSlot].goldReward, "gold for the");
            DrawText(text, g_messageArea, g_drawSurface, 10, 30, 0, 0);
            DrawText("ship that carries it. Interested?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
            break;
        case 2:
            sprintf(text, "%s %d %s", "I'm offering", g_passengerOffers[passengerSlot].goldReward,
                "gold to take my cargo to");
            DrawText(text, g_messageArea, g_drawSurface, 10, 10, 0, 0);
            sprintf(text, "%s %s", g_ports[g_passengerOffers[passengerSlot].destinationPort].name,
                ". Have you got room aboard your");
            DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
            sprintf(text, "%s %d", "ship for another", g_passengerOffers[passengerSlot].tons);
            DrawText(text, g_messageArea, g_drawSurface, 10, 30, 0, 0);
            CopyGoodName(goodName, g_passengerOffers[passengerSlot].good);
            sprintf(text, "%s %s%s", "tons of", goodName, "?");
            DrawText(text, g_messageArea, g_drawSurface, 10, 40, 0, 0);
            break;
        }
    }
    if (g_passengerOffers[passengerSlot].kind == 2) {
        switch (g_passengerOffers[passengerSlot].variantUnk) {
        case 0:
            sprintf(text, "%s %d %s", "Interested in making a deal? I have", g_passengerOffers[passengerSlot].tons,
                "tons of");
            DrawText(text, g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("some special cargo, that is eagerly awaited in", g_messageArea, g_drawSurface, 10, 20, 0, 0);
            sprintf(text, "%s%s %d %s", g_ports[g_passengerOffers[passengerSlot].destinationPort].name,
                ". I'll pay", g_passengerOffers[passengerSlot].goldReward, "gold for its speedy");
            DrawText(text, g_messageArea, g_drawSurface, 10, 30, 0, 0);
            DrawText("transportation and no questions asked.", g_messageArea, g_drawSurface, 10, 40, 0, 0);
            DrawText("What do you say?", g_messageArea, g_drawSurface, 10, 50, 0, 0);
            break;
        case 1:
            sprintf(text, "%s %s %s %d", "Er, I'm headed to, uh,",
                g_ports[g_passengerOffers[passengerSlot].destinationPort].name, "with",
                    g_passengerOffers[passengerSlot].tons);
            DrawText(text, g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("tons of, umm, personal items. Take me there, and", g_messageArea, g_drawSurface, 10, 20, 0, 0);
            sprintf(text, "%s %d %s", "I'll give you", g_passengerOffers[passengerSlot].goldReward,
                "gold. Shall we shake on it,");
            DrawText(text, g_messageArea, g_drawSurface, 10, 30, 0, 0);
            DrawText("partner?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
            break;
        case 2:
            sprintf(text, "%s %d %s", "I'm looking to bring", g_passengerOffers[passengerSlot].tons,
                "tons of cargo -- don't");
            DrawText(text, g_messageArea, g_drawSurface, 10, 10, 0, 0);
            sprintf(text, "%s %s %s", "ask what it is -- to",
                g_ports[g_passengerOffers[passengerSlot].destinationPort].name, ", and I'll pay");
            DrawText(text, g_messageArea, g_drawSurface, 10, 20, 0, 0);
            sprintf(text, "%d %s", g_passengerOffers[passengerSlot].goldReward, "gold to the ship who takes me there.");
            DrawText(text, g_messageArea, g_drawSurface, 10, 30, 0, 0);
            DrawText("Will you do it? I don't like taking no for an", g_messageArea, g_drawSurface, 10, 40, 0, 0);
            DrawText("answer.", g_messageArea, g_drawSurface, 10, 50, 0, 0);
            break;
        }
        PlayDigiClip("pv41.raw", g_player.nation);
    }
    if (g_passengerOffers[passengerSlot].kind == 3) {
        DrawText("Fellow countryman, I was unjustly imprisoned", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("near this foul place for years, but just recently", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        DrawText("made my escape. Please, if you can take me to", g_messageArea, g_drawSurface, 10, 30, 0, 0);
        sprintf(text, "%s%s %d", g_ports[g_passengerOffers[passengerSlot].destinationPort].name,
            ", friends there will pay you", g_passengerOffers[passengerSlot].goldReward);
        DrawText(text, g_messageArea, g_drawSurface, 10, 40, 0, 0);
        DrawText("gold. Will you help me?", g_messageArea, g_drawSurface, 10, 50, 0, 0);
        PlayDigiClip("pv42.raw", g_player.nation);
    }
    if (g_passengerOffers[passengerSlot].kind == 4) {
        DrawText("Fellow countryman, I am on a mission of utmost", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("importance. If you care at all for the future of", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        sprintf(text, "%s %s %s", "our empire, then take me to",
            g_ports[g_passengerOffers[passengerSlot].destinationPort].name, "at once.");
        DrawText(text, g_messageArea, g_drawSurface, 10, 30, 0, 0);
        DrawText("Will you do it?", g_messageArea, g_drawSurface, 10, 40, 0, 0);
    }
    if (g_portInfos[g_passengerOffers[passengerSlot].destinationPort].revealed != 0) {
        if (GetNationStandingUnk(g_player.nation, g_ports[g_passengerOffers[passengerSlot].destinationPort].sizeUnk) == 1) {
            DrawText("According to your journal, that is an enemy", g_messageArea, g_drawSurface, 10, 70, 0, 0);
            DrawText("port.", g_messageArea, g_drawSurface, 10, 80, 0, 0);
        } else {
            DrawText("Your first mate notes that the port is", g_messageArea, g_drawSurface, 10, 70, 0, 0);
            DrawText("present on your charts.", g_messageArea, g_drawSurface, 10, 80, 0, 0);
        }
    } else {
        DrawText("Your first mate leans close and says 'We", g_messageArea, g_drawSurface, 10, 70, 0, 0);
        DrawText("don't have a chart for that, Captain.'", g_messageArea, g_drawSurface, 10, 80, 0, 0);
    }
    DrawSmallPanel(0x3e, 0x69, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x44, 0x6f, 0, 0);
    DrawSmallPanel(0xd4, 0x69, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xdc, 0x6f, 0, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0003D23F */
void RunPassengerOffer(int passengerSlot, int portIndex)
{
    char emptyFlagUnk;

    CopySurface(g_drawSurface, g_sceneImage);
    ShowPassengerTalk(passengerSlot);
    if (g_nationHostileMonthsUnk[g_ports[g_passengerOffers[passengerSlot].destinationPort].sizeUnk] > -1)
        return;
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 0x3e && g_mouseYInt > 0x69 && g_mouseXInt < 0x6e && g_mouseYInt < 0x79 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x3e, 0x69, 6, 2, 4);
            DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x44, 0x6f, 0, 0);
            ShowSurface(g_drawSurface);
            delay(0x32);
            DrawSmallPanel(0x3e, 0x69, 6, 2, 3);
            DrawText("YES", g_smallFont, g_drawSurface, 0x44, 0x6f, 0, 0);
            ShowSurface(g_drawSurface);
            if (g_player.passengerCount == 3) {
                DrawPanel(0, 0, 20, 4, 1);
                DrawText("Sorry captain, but you can only hold three", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                DrawText("passengers.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
                WaitForDoneButton(0x88, 0x1e);
                return;
            }
            g_player.cargoLoad = (float)CalcTotalTons();
            emptyFlagUnk = 0;
            if (g_player.passengerCount == 0)
                emptyFlagUnk = 1;
            if (((float)g_passengerOffers[passengerSlot].tons) + g_player.cargoLoad +
                ((float)emptyFlagUnk) <= ((float)g_player.cargoCapacity)) {
                g_passengers[g_player.passengerCount].destinationPort = g_passengerOffers[passengerSlot].destinationPort;
                g_passengers[g_player.passengerCount].goldReward = g_passengerOffers[passengerSlot].goldReward;
                g_passengers[g_player.passengerCount].tag2Unk = g_passengerOffers[passengerSlot].good;
                g_passengers[g_player.passengerCount].refUnk = g_passengerOffers[passengerSlot].tons;
                g_passengers[g_player.passengerCount].tagUnk = g_passengerOffers[passengerSlot].variantUnk;
                g_passengers[g_player.passengerCount].kind = g_passengerOffers[passengerSlot].kind;
                g_passengers[g_player.passengerCount].tag3Unk = g_passengerOffers[passengerSlot].tag3Unk;
                g_player.cargoLoad = (float)CalcTotalTons();
                if ((g_passengers[g_player.passengerCount].kind == 2 || g_passengers[g_player.passengerCount].kind == 3) &&
                    RandomBelow(10) < 3u)
                    g_tavernOutcomeUnk = 0;
                if (g_passengers[g_player.passengerCount].kind == 4 && RandomBelow(10) < 5u)
                    g_tavernOutcomeUnk = 1;
                if (g_passengers[g_player.passengerCount].kind == 3)
                    g_player.scoreUnk = g_player.scoreUnk + 2.0f;
                if (g_passengers[g_player.passengerCount].kind == 4)
                    g_player.scoreUnk = g_player.scoreUnk + 2.0f;
                if (g_passengers[g_player.passengerCount].kind == 2 && g_tavernOutcomeUnk == 0)
                    g_player.honor = g_player.honor + -4.0f;
                if (g_player.honor < 0.0f)
                    g_player.honor = 0.0f;
                g_passengerOffers[passengerSlot].available = 0;
                g_player.passengerCount++;
                g_visitClassUnk--;
                return;
            }
            CopySurface(g_sceneImage, g_drawSurface);
            DrawPanel(0, 0, 20, 4, 1);
            DrawText("Sorry captain, there is no room for this", g_messageArea, g_drawSurface, 10, 10, 0, 0);
            DrawText("passenger.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
            WaitForDoneButton(0x88, 0x1e);
            return;
        }
        if (g_mouseXInt > 0xd4 && g_mouseYInt > 0x69 && g_mouseXInt < 0x104 && g_mouseYInt < 0x79 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xd4, 0x69, 6, 2, 4);
            DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xdc, 0x6f, 0, 0);
            ShowSurface(g_drawSurface);
            delay(0x32);
            DrawSmallPanel(0xd4, 0x69, 6, 2, 3);
            DrawText("NO", g_smallFont, g_drawSurface, 0xdc, 0x6f, 0, 0);
            ShowSurface(g_drawSurface);
            return;
        }
        g_buttonHeld = 1;
    }
}
