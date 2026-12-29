/* Part p3AB5A of the area game (unit u10B8B): the gossip screen (ShowGossipScreen) and the page of its
 * messages (DrawGossipPage), the nation and port size names (CopyNationName, CopyPortSizeName) and the two
 * DONE buttons (WaitForDoneButton, WaitForCombatDoneButton). The original is the code at 0x3AB5A to 0x3B8F7
 * and its 332 bytes after it.
 */
#include <conio.h>
#include <i86.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x0003AB5A */
void DrawGossipPage(int firstMessage, int messageCount)
{
    int i;
    int y;

    y = 10;
    DrawPanel(0, 0, 20, 12, 1);
    for (i = firstMessage; i < firstMessage + 10; i += 2) {
        DrawText(g_gossipMessages[i], g_messageArea, g_drawSurface, 10, y, NULL, 0);
        y += 10;
        DrawText(g_gossipMessages[i + 1], g_messageArea, g_drawSurface, 10, y, NULL, 0);
        if (g_gossipMessages[i + 1][0] == 0)
            y += 10;
        else
            y += 20;
    }
    if (firstMessage > 0) {
        DrawSmallPanel(0x58, 0xa9, 6, 2, 3);
        DrawText("PREV", g_smallFont, g_drawSurface, 0x5e, 0xaf, NULL, 0);
    }
    DrawSmallPanel(0x88, 0xa9, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x8e, 0xaf, NULL, 0);
    if (firstMessage + 10 < messageCount) {
        DrawSmallPanel(0xb8, 0xa9, 6, 2, 3);
        DrawText("NEXT", g_smallFont, g_drawSurface, 0xbe, 0xaf, NULL, 0);
    }
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0003AD0F */
void CopyNationName(char *dest, unsigned int nation)
{
    switch (nation) {
    case 0:
        strcpy(dest, "Dutch");
        break;
    case 1:
        strcpy(dest, "French");
        break;
    case 2:
        strcpy(dest, "Spanish");
        break;
    case 3:
        strcpy(dest, "English");
        break;
    case 4:
        strcpy(dest, "Portuguese");
        break;
    }
}

/* FUNCTION: HST 0x0003AD62 */
/* A size level of 10 or more writes nothing: dest keeps its old text, as in the original. */
void CopyPortSizeName(char *dest, unsigned int sizeLevel)
{
    switch (sizeLevel) {
    case 0:
    case 1:
        strcpy(dest, "Outpost");
        break;
    case 2:
    case 3:
        strcpy(dest, "Settlement");
        break;
    case 4:
    case 5:
        strcpy(dest, "Village");
        break;
    case 6:
    case 7:
        strcpy(dest, "Town");
        break;
    case 8:
    case 9:
        strcpy(dest, "City");
        break;
    }
}

/* FUNCTION: HST 0x0003ADDF */
void ShowGossipScreen(int port, int personIndex)
{
    int firstMessage;
    char regionName[20];
    char goodName[20];
    char goodName2[20];
    int messageCount;
    int slot;
    int i;

    firstMessage = 0;
    for (i = 0; i < 100; i++)
        memset(g_gossipMessages[i], 0, 70);
    messageCount = 0;
    for (slot = 0; slot < 12; slot++) {
        g_portEvents[slot].port = -1;
        g_portEvents[slot].eventType = -1;
        switch (g_eventSlots[slot].eventKind) {
        case 0:
            break;
        case 1:
            CopyRegionName(regionName, g_eventSlots[slot].port);
            CopyGoodName(goodName, g_eventSlots[slot].eventType);
            if (g_eventSlots[slot].secondEventType == -1) {
                sprintf(g_gossipMessages[messageCount], "%s %s %s %s.", "Storms in", regionName, "affect", goodName);
                if (messageCount < 99)
                    messageCount++;
                g_gossipMessages[messageCount][0] = 0;
            } else {
                CopyGoodName(goodName2, g_eventSlots[slot].secondEventType);
                sprintf(g_gossipMessages[messageCount], "%s %s %s %s", "Storms in", regionName, "affect", goodName);
                if (messageCount < 99)
                    messageCount++;
                sprintf(g_gossipMessages[messageCount], "%s %s.", "and", goodName2);
            }
            if (messageCount < 99)
                messageCount++;
            break;
        case 2:
            CopyRegionName(regionName, g_eventSlots[slot].port);
            CopyGoodName(goodName, g_eventSlots[slot].eventType);
            if (g_eventSlots[slot].secondEventType == -1) {
                sprintf(g_gossipMessages[messageCount], "%s %s %s %s.", "Locusts in", regionName, "affect", goodName);
                if (messageCount < 99)
                    messageCount++;
                g_gossipMessages[messageCount][0] = 0;
            } else {
                CopyGoodName(goodName2, g_eventSlots[slot].secondEventType);
                sprintf(g_gossipMessages[messageCount], "%s %s %s %s", "Locusts in", regionName, "affect", goodName);
                if (messageCount < 99)
                    messageCount++;
                sprintf(g_gossipMessages[messageCount], "%s %s.", "and", goodName2);
            }
            if (messageCount < 99)
                messageCount++;
            break;
        case 3:
            CopyRegionName(regionName, g_eventSlots[slot].port);
            CopyGoodName(goodName, g_eventSlots[slot].eventType);
            if (g_eventSlots[slot].secondEventType == -1) {
                sprintf(g_gossipMessages[messageCount], "%s %s %s %s.", "Disease affects", goodName, "in", regionName);
                if (messageCount < 99)
                    messageCount++;
                g_gossipMessages[messageCount][0] = 0;
            } else {
                CopyGoodName(goodName2, g_eventSlots[slot].secondEventType);
                sprintf(g_gossipMessages[messageCount], "%s %s %s %s", "Disease affects", goodName, "and", goodName2);
                if (messageCount < 99)
                    messageCount++;
                sprintf(g_gossipMessages[messageCount], "%s %s.", "in", regionName);
            }
            if (messageCount < 99)
                messageCount++;
            break;
        case 4:
            CopyRegionName(regionName, g_eventSlots[slot].port);
            CopyGoodName(goodName, g_eventSlots[slot].eventType);
            sprintf(g_gossipMessages[messageCount], "%s %s %s", "Good harvests of", goodName, "reported in");
            if (messageCount < 99)
                messageCount++;
            sprintf(g_gossipMessages[messageCount], "%s.", regionName);
            if (messageCount < 99)
                messageCount++;
            break;
        case 5:
            sprintf(g_gossipMessages[messageCount], "%s %s!", "Pirates are raiding", g_ports[g_eventSlots[slot].port].name);
            if (messageCount < 99)
                messageCount++;
            g_gossipMessages[messageCount][0] = 0;
            if (messageCount < 99)
                messageCount++;
            g_portEvents[slot].port = g_eventSlots[slot].port;
            g_portEvents[slot].eventType = 5;
            break;
        case 6:
            sprintf(g_gossipMessages[messageCount], "%s %s", g_ports[g_eventSlots[slot].port].name, "is under attack!");
            if (messageCount < 99)
                messageCount++;
            g_gossipMessages[messageCount][0] = 0;
            if (messageCount < 99)
                messageCount++;
            g_portEvents[slot].port = g_eventSlots[slot].port;
            g_portEvents[slot].eventType = 6;
            break;
        }
    }
    for (i = 0; i < 62; i++) {
        if (g_ports[i].savedSizeUnk != g_ports[i].sizeUnk) {
            CopyNationName(regionName, g_ports[i].sizeUnk);
            sprintf(g_gossipMessages[messageCount], "%s %s %s %s.", g_ports[i].name, "is now a", regionName, "port");
            if (messageCount < 99)
                messageCount++;
            if (messageCount < 99)
                messageCount++;
        }
        if (g_ports[i].savedSizeLevelUnk < g_ports[i].sizeLevelUnk) {
            sprintf(g_gossipMessages[messageCount], "%s %s %s", "The population of", g_ports[i].name, "has grown!");
            if (messageCount < 99)
                messageCount++;
            CopyPortSizeName(regionName, g_ports[i].sizeLevelUnk);
            sprintf(g_gossipMessages[messageCount], "%s %s.", "It is now a", regionName);
            if (messageCount < 99)
                messageCount++;
        }
        if (g_ports[i].savedSizeLevelUnk > g_ports[i].sizeLevelUnk) {
            sprintf(g_gossipMessages[messageCount], "%s %s %s", "The population of", g_ports[i].name, "has declined.");
            if (messageCount < 99)
                messageCount++;
            CopyPortSizeName(regionName, g_ports[i].sizeLevelUnk);
            sprintf(g_gossipMessages[messageCount], "%s %s.", "It is now a", regionName);
            if (messageCount < 99)
                messageCount++;
        }
    }
    g_gossipCount = messageCount;
    if (messageCount == 0) {
        CopySurface(g_sceneImage, g_drawSurface);
        DrawTavernScene(personIndex);
        if (g_homeGoldTierUnk > -1)
            CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
        DrawPanel(0, 0, 20, 3, 1);
        DrawText("Everything's quiet, Captain.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
        PlayDigiClip("d01.raw", -1);
        WaitForDoneButton(0x88, 0x14);
        return;
    }
    if (messageCount < 5)
        PlayDigiClip("d02.raw", -1);
    else if (messageCount > 4)
        PlayDigiClip("d03.raw", -1);
    DrawGossipPage(firstMessage, g_gossipCount);
    for (;;) {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld == 0)
            continue;
        if (g_mouseXInt > 0x88 && g_mouseYInt > 0xa9 && g_mouseXInt < 0xb8 && g_mouseYInt < 0xb9 && g_buttonHeld == 0)
            break;
        if (g_mouseXInt > 0x58 && g_mouseYInt > 0xa9 && g_mouseXInt < 0x88 && g_mouseYInt < 0xb9
            && firstMessage > 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x58, 0xa9, 6, 2, 4);
            DrawText("PREV", g_smallFont, g_drawSurface, 0x5e, 0xaf, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            firstMessage -= 10;
            DrawGossipPage(firstMessage, g_gossipCount);
            delay(75);
        } else if (g_mouseXInt > 0xb8 && g_mouseYInt > 0xa9 && g_mouseXInt < 0xe8 && g_mouseYInt < 0xb9
            && firstMessage + 10 < messageCount && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xb8, 0xa9, 6, 2, 4);
            DrawText("NEXT", g_smallFont, g_drawSurface, 0xbe, 0xaf, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            firstMessage += 10;
            DrawGossipPage(firstMessage, g_gossipCount);
            delay(75);
        } else {
            g_buttonHeld = 1;
        }
    }
    g_buttonHeld = 1;
    DrawSmallPanel(0x88, 0xa9, 6, 2, 4);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x8e, 0xaf, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x88, 0xa9, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x8e, 0xaf, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0003B7A7 */
void WaitForDoneButton(int x, int y)
{
    DrawSmallPanel(x, y, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, x + 6, y + 6, NULL, 0);
    ShowSurface(g_drawSurface);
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
        if (x >= g_mouseXInt)
            continue;
        if (y >= g_mouseYInt)
            continue;
        if (x + 0x30 <= g_mouseXInt)
            continue;
        if (y + 0x10 <= g_mouseYInt)
            continue;
        break;
    }
    DrawSmallPanel(x, y, 6, 2, 4);
    DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, x + 6, y + 6, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(x, y, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, x + 6, y + 6, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0003B8F7 */
void WaitForCombatDoneButton(int x, int y)
{
    DrawSmallPanel(x, y, 6, 2, 1);
    DrawTextInColor(0x24, "DONE", g_smallFont, g_drawSurface, x + 6, y + 6, NULL, 0);
    ShowSurface(g_drawSurface);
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
        if (x >= g_mouseXInt)
            continue;
        if (y >= g_mouseYInt)
            continue;
        if (x + 0x30 <= g_mouseXInt)
            continue;
        if (y + 0x10 <= g_mouseYInt)
            continue;
        break;
    }
    DrawSmallPanel(x, y, 6, 2, 2);
    DrawTextInColor(0x24, "DONE", g_smallFont, g_drawSurface, x + 6, y + 6, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(x, y, 6, 2, 1);
    DrawTextInColor(0x24, "DONE", g_smallFont, g_drawSurface, x + 6, y + 6, NULL, 0);
    ShowSurface(g_drawSurface);
}
