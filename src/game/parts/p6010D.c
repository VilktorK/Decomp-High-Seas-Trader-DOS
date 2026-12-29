/* Part p6010D of the area game (unit u5DB71): the estate screen (RunEstateScreen), the passenger offers of the
 * port (GeneratePassengers), the helmsman's skill (GainHelmsmanSkill), the ship class pictures
 * (LoadShipClassImageUnk) and the ship panel (DrawShipPanel). The original is the code at 0x6010D to 0x60FA5.
 */
#include <math.h>
#include <stdlib.h>
#include "hst.h"

/* FUNCTION: HST 0x0006010D */
void RunEstateScreen(void)
{
    char palette[768];
    char noRoom;
    char messageShown;
    char *house;
    char *artSurface;
    int i;

    noRoom = 0;
    messageShown = 0;
    house = AllocSurface();
    artSurface = AllocSurface();
    FadeOutPalette(0);
    LoadLbm("art.lbm", artSurface, NULL);
    LoadPaletteFile(palette, "estate.pal");
    g_artSprites = CreateSpriteList(18, artSurface, 0, 47, 64, 1, 0, 0);
    if (g_player.estateLevelUnk == 1) {
        LoadLbm("small.lbm", house, NULL);
        CopySurface(house, g_drawSurface);
        for (i = 0; i < g_player.ownedArtCount; i++) {
            if (i > 1) {
                noRoom = 1;
                break;
            }
            PutSprite(g_player.ownedArt[i], g_artSprites, g_drawSurface, i * 124 + 75, 128, NULL);
        }
    }
    if (g_player.estateLevelUnk == 2) {
        LoadLbm("medium.lbm", house, NULL);
        CopySurface(house, g_drawSurface);
        for (i = 0; i < g_player.ownedArtCount; i++) {
            if (i > 3) {
                noRoom = 1;
                break;
            }
            PutSprite(g_player.ownedArt[i], g_artSprites, g_drawSurface, i * 74 + 27, 128, NULL);
        }
    }
    if (g_player.estateLevelUnk == 3) {
        LoadLbm("large.lbm", house, NULL);
        CopySurface(house, g_drawSurface);
        for (i = 0; i < g_player.ownedArtCount; i++) {
            if (i > 5) {
                noRoom = 1;
                break;
            }
            PutSprite(g_player.ownedArt[i], g_artSprites, g_drawSurface, i * 54 + 4, 128, NULL);
        }
    }
    CopySurface(g_drawSurface, house);
    if (noRoom == 0 && g_player.ownedArtCount > g_lastSeenArtCount) {
        DrawPanel(0, 0x78, 20, 5, 1);
        DrawText("Arriving home, you bring new mementos of your", g_messageArea, g_drawSurface, 10, 0x82, NULL, 0);
        DrawText("many voyages to the estate.", g_messageArea, g_drawSurface, 10, 0x8c, NULL, 0);
        g_lastSeenArtCount = g_player.ownedArtCount;
        FadeInPalette(palette, 0);
        WaitForDoneButton(0x88, 0xa0);
        messageShown = 1;
    } else if (noRoom != 0) {
        DrawPanel(0, 0x78, 20, 5, 1);
        DrawText("You do not have room in your collection for all", g_messageArea, g_drawSurface, 10, 0x82, NULL, 0);
        DrawText("your treasures. Perhaps it is time for a", g_messageArea, g_drawSurface, 10, 0x8c, NULL, 0);
        DrawText("larger estate!", g_messageArea, g_drawSurface, 10, 0x96, NULL, 0);
        FadeInPalette(palette, 0);
        WaitForDoneButton(0x88, 0xa0);
        messageShown = 1;
    }
    CopySurface(house, g_drawSurface);
    DrawTileStripUnk(0, 0x68, 0x14);
    switch (g_player.ownedArtCount) {
    case 0:
        DrawText("You have no treasures.", g_messageArea, g_drawSurface, 10, 0x6c, NULL, 0);
        break;
    case 1:
        DrawText("Your collection is quite small.", g_messageArea, g_drawSurface, 10, 0x6c, NULL, 0);
        break;
    case 2:
    case 3:
        DrawText("Your collection is small but growing.", g_messageArea, g_drawSurface, 10, 0x6c, NULL, 0);
        break;
    case 4:
        DrawText("Your collection is quite impressive.", g_messageArea, g_drawSurface, 10, 0x6c, NULL, 0);
        break;
    case 5:
        DrawText("You are often spoken of in high society.", g_messageArea, g_drawSurface, 10, 0x6c, NULL, 0);
        break;
    case 6:
        DrawText("You are the toast of the elite.", g_messageArea, g_drawSurface, 10, 0x6c, NULL, 0);
        break;
    }
    ShowSurface(g_drawSurface);
    if (messageShown == 0)
        FadeInPalette(palette, 0);
    PlayMusic("house2.xmi");
    WaitForDoneButton(0x110, 0x68);
    FadeOutPalette(0);
    free(g_artSprites);
    free(artSurface);
    free(house);
}

/* FUNCTION: HST 0x000605B5 */
void GeneratePassengers(int slotCount, int portIndex)
{
    char rel;
    int bestGold;
    int bestPort;
    int i;
    int roll;
    int r;
    int k;
    int port;
    int other;
    int j;
    int price;
    int dist;
    double dyD;
    double dxD;

    bestGold = 10000;
    g_passengerOffers[0].kind = -1;
    g_passengerOffers[1].kind = -1;
    g_passengerOffers[0].available = 0;
    g_passengerOffers[1].available = 0;
    for (i = 0; i < slotCount; i++) {
        g_passengerOffers[i].available = 1;
        roll = RandomBelow(100);
        if (g_ports[portIndex].sizeUnk == 5)
            rel = 5;
        else if (g_player.nation == g_ports[portIndex].sizeUnk)
            rel = 4;
        else
            rel = GetNationRelation(g_ports[portIndex].sizeUnk, g_player.nation);
        switch (rel) {
        case 1:
        case 2:
            if (roll < 50)
                g_passengerOffers[i].kind = -1;
            else if (roll < 60)
                g_passengerOffers[i].kind = 2;
            else if (roll < 80)
                g_passengerOffers[i].kind = 3;
            else
                g_passengerOffers[i].kind = 4;
            break;
        case 3:
            if (roll < 70)
                g_passengerOffers[i].kind = -1;
            else if (roll < 85)
                g_passengerOffers[i].kind = 2;
            else if (roll < 95)
                g_passengerOffers[i].kind = 3;
            else
                g_passengerOffers[i].kind = 4;
            break;
        case 4:
            if (roll < 80)
                g_passengerOffers[i].kind = -1;
            else
                g_passengerOffers[i].kind = 2;
            break;
        case 5:
            g_passengerOffers[i].kind = -1;
            break;
        }
        if (g_passengerOffers[i].kind == -1) {
            r = RandomBelow(21);
            if (r <= 11 + g_ports[portIndex].sizeLevelUnk)
                g_passengerOffers[i].kind = 1;
            else
                g_passengerOffers[i].kind = 0;
            if (i == 0)
                g_passengerOffers[i].tag3Unk = RandomBelow(2);
            else
                g_passengerOffers[i].tag3Unk = 1;
        } else {
            g_passengerOffers[i].tag3Unk = 2;
        }
        if (g_passengerOffers[i].kind == 1) {
            g_passengerOffers[i].variantUnk = RandomBelow(3);
            g_passengerOffers[i].good = 4;
            while (g_passengerOffers[i].good == 4 || g_passengerOffers[i].good == 9 || g_passengerOffers[i].good == 13)
                g_passengerOffers[i].good = RandomBelow(15);
            g_passengerOffers[i].tons = RandomBelow(20) + 1;
            r = RandomBelow(100);
            if (r < 50) {
                for (j = 0; j < 10; j++) {
                    k = RandomBelow(62);
                    while (k == portIndex)
                        k = RandomBelow(62);
                    switch (g_passengerOffers[i].good) {
                    case 0:
                        price = g_ports[k].goodPriceBase[0];
                        break;
                    case 1:
                        price = g_ports[k].goodPriceBase[1];
                        break;
                    case 2:
                        price = g_ports[k].goodPriceBase[2];
                        break;
                    case 3:
                        price = g_ports[k].goodPriceBase[3];
                        break;
                    case 5:
                        price = g_ports[k].goodPriceBase[5];
                        break;
                    case 6:
                        price = g_ports[k].goodPriceBase[6];
                        break;
                    case 7:
                        price = g_ports[k].goodPriceBase[7];
                        break;
                    case 8:
                        price = g_ports[k].goodPriceBase[8];
                        break;
                    case 10:
                        price = g_ports[k].goodPriceBase[10];
                        break;
                    case 11:
                        price = g_ports[k].goodPriceBase[11];
                        break;
                    case 12:
                        price = g_ports[k].goodPriceBase[12];
                        break;
                    case 14:
                        price = g_ports[k].goodPriceBase[14];
                        break;
                    }
                    if (price < bestGold) {
                        bestGold = price;
                        bestPort = k;
                    }
                }
            } else {
                do {
                    r = (char)RandomBelow(62);
                } while (g_portInfos[r].eventKind != g_portInfos[portIndex].eventKind || r == portIndex);
                bestPort = r;
            }
            g_passengerOffers[i].destinationPort = bestPort;
            dyD = labs(g_portInfos[bestPort].mapY - g_portInfos[portIndex].mapY);
            dxD = labs(g_portInfos[bestPort].mapX - g_portInfos[portIndex].mapX);
            dyD *= dyD;
            dxD *= dxD;
            dist = sqrt(dyD += dxD);
            g_passengerOffers[i].goldReward = (dist * 45 / 600 + 5) * g_passengerOffers[i].tons;
        }
        if (g_passengerOffers[i].kind == 0) {
            r = RandomBelow(100);
            if (r < 50) {
                k = (char)RandomBelow(62);
                while (k == portIndex)
                    k = (char)RandomBelow(62);
                g_passengerOffers[i].destinationPort = k;
            } else {
                do {
                    other = (char)RandomBelow(62);
                } while (g_portInfos[other].eventKind != g_portInfos[portIndex].eventKind || other == portIndex);
                g_passengerOffers[i].destinationPort = other;
            }
            g_passengerOffers[i].good = -1;
            g_passengerOffers[i].goldReward = g_passengerOffers[i].tons = 0;
            g_passengerOffers[i].variantUnk = RandomBelow(3);
        }
        if (g_passengerOffers[i].kind == 2) {
            g_passengerOffers[i].variantUnk = RandomBelow(3);
            g_passengerOffers[i].good = RandomBelow(3);
            if (g_passengerOffers[i].good == 0)
                g_passengerOffers[i].good = 4;
            if (g_passengerOffers[i].good == 1)
                g_passengerOffers[i].good = 9;
            if (g_passengerOffers[i].good == 2)
                g_passengerOffers[i].good = 13;
            g_passengerOffers[i].tons = RandomBelow(21) + 5;
            r = RandomBelow(100);
            if (r < 50) {
                for (j = 0; j < 10; j++) {
                    port = RandomBelow(62);
                    while (port == portIndex)
                        port = RandomBelow(62);
                    switch (g_passengerOffers[i].good) {
                    case 4:
                        price = g_ports[port].goodPriceBase[4];
                        break;
                    case 9:
                        price = g_ports[port].goodPriceBase[9];
                        break;
                    case 13:
                        price = g_ports[port].goodPriceBase[13];
                        break;
                    }
                    if (price < bestGold) {
                        bestGold = price;
                        bestPort = port;
                    }
                }
            } else {
                do
                    r = (char)RandomBelow(62);
                while (g_portInfos[r].eventKind != g_portInfos[portIndex].eventKind || r == portIndex);
                bestPort = r;
            }
            g_passengerOffers[i].destinationPort = bestPort;
            dyD = labs(g_portInfos[bestPort].mapY - g_portInfos[portIndex].mapY);
            dxD = labs(g_portInfos[bestPort].mapX - g_portInfos[portIndex].mapX);
            dyD *= dyD;
            dxD *= dxD;
            dist = sqrt(dyD += dxD);
            g_passengerOffers[i].goldReward = (dist * 90 / 600 + 10) * g_passengerOffers[i].tons;
        }
        if (g_passengerOffers[i].kind == 3) {
            k = RandomBelow(62);
            while (k == portIndex || g_ports[k].sizeUnk != g_player.nation)
                k = RandomBelow(62);
            g_passengerOffers[i].good = -1;
            g_passengerOffers[i].destinationPort = k;
            g_passengerOffers[i].goldReward = RandomBelow(51) + 50;
            g_passengerOffers[i].tons = 0;
        }
        if (g_passengerOffers[i].kind == 4) {
            g_passengerOffers[i].good = -1;
            g_passengerOffers[i].destinationPort = g_player.homePort;
            g_passengerOffers[i].goldReward = RandomBelow(2001) + 1000;
            g_passengerOffers[i].tons = 0;
        }
    }
}

/* FUNCTION: HST 0x00060D44 */
void GainHelmsmanSkill(void)
{
    int roll;

    if (g_player.hasHelmsman != 0) {
        roll = RandomBelow(10);
        if (roll < 3) {
            g_player.helmsmanSkill += RandomBelow((120 - g_player.helmsmanSkill) / 20);
            if (g_player.helmsmanSkill > 100) {
                g_player.helmsmanSkill = 100;
            }
        }
    }
}

/* FUNCTION: HST 0x00060DA6 */
void LoadShipClassImageUnk(void)
{
    switch (g_player.shipType) {
    case 0:
    case 1:
        LoadLbm("buf2_1.lbm", g_telescopeImage, NULL);
        break;
    case 2:
    case 3:
        LoadLbm("buf2_2.lbm", g_telescopeImage, NULL);
        break;
    case 4:
    case 5:
        LoadLbm("buf2_3.lbm", g_telescopeImage, NULL);
        break;
    }
}

/* FUNCTION: HST 0x00060DF9 */
void DrawShipPanel(void)
{
    if (g_inCombat == 0) {
        switch (g_player.shipType) {
        case 0:
        case 1:
            LoadLbm("buf1_1.lbm", g_panelImageUnk, NULL);
            break;
        case 2:
        case 3:
            LoadLbm("buf1_2.lbm", g_panelImageUnk, NULL);
            break;
        case 4:
        case 5:
            LoadLbm("buf1_3.lbm", g_panelImageUnk, NULL);
            break;
        }
        DrawTextInColor(0x24, "CABIN", g_smallFont, g_panelImageUnk, 0xcb, 0xc0, NULL, 0);
        DrawTextInColor(0x24, "CANNON", g_smallFont, g_panelImageUnk, 0xe9, 0xc0, NULL, 0);
    } else {
        switch (g_player.shipType) {
        case 0:
        case 1:
            LoadLbm("buf1b_1.lbm", g_panelImageUnk, NULL);
            break;
        case 2:
        case 3:
            LoadLbm("buf1b_2.lbm", g_panelImageUnk, NULL);
            break;
        case 4:
        case 5:
            LoadLbm("buf1b_3.lbm", g_panelImageUnk, NULL);
            break;
        }
        DrawTextInColor(0x24, "AUTO", g_smallFont, g_panelImageUnk, 0xcb, 0xc0, NULL, 0);
        DrawTextInColor(0x24, "CANNON", g_smallFont, g_panelImageUnk, 0xe9, 0xc0, NULL, 0);
        DrawTextInColor(0x24, "SURRENDER", g_smallFont, g_panelImageUnk, 0xd8, 0x83, NULL, 0);
        DrawTextInColor(0x24, "BANKS", g_smallFont, g_panelImageUnk, 0x36, 0xb5, NULL, 0);
    }
}
