/* Part p35046 of the area game: the captain's name cheats, the starting chart, the ship class table,
 * the nation and matrix lookups and the Game Options screen. The original is the code at 0x35046 to
 * 0x35C66 (unit u10B8B).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* The Koomey block sets the batteries to type 5 and 8 guns, then the typed ship code after the chart loops sets
 * them to 1 gun again. The original does both, so both are kept. Its g_playerMaxCannonsPerBattery = 8 is also
 * overwritten by the typed code. */
/* FUNCTION: HST 0x00035046 */
void ApplyCaptainNameCheat(void)
{
    int i;
    int j;
    int type;

    if (stricmp(g_player.captainName, "Gman") == 0) {
        g_player.crewHealth = 100;
        g_player.morale = 100;
        g_player.gold = 50000;
        g_player.water = 20000;
        g_player.meat = 20000;
        g_player.fruitStock = 20000;
        g_player.rum = 20000;
        g_player.cargoCapacity = 2000;
        g_player.rank = 2;
        g_player.shipType = 2;
        g_player.sailSpeed = g_shipClasses[2].sailSpeedUnk;
        g_player.sailSpeedUnk = g_shipClasses[2].altSailSpeedUnk;
        g_player.moveCountdown = g_player.sailSpeed;
        g_playerMaxCannonsPerBattery = g_shipClasses[2].maxCannonsPerBattery;
        for (i = 0; i < 8; i++) {
            g_playerBatteries[i].cannonTypeUnk = 1;
            g_playerBatteries[i].reloadTicksLeft = 0;
            g_playerBatteries[i].manned = 1;
            g_playerBatteries[i].gunCount = 1;
        }
        DrawShipPanel();
        LoadShipClassImageUnk();
    }
    if (stricmp(g_player.captainName, "Koomey") == 0) {
        g_player.shipType = 4;
        g_player.crewHealth = 100;
        g_player.morale = 100;
        g_player.gold = 1000000;
        g_player.water = 20000;
        g_player.meat = 20000;
        g_player.fruitStock = 20000;
        g_player.rum = 20000;
        g_player.cargoCapacity = 10000;
        g_playerMaxCannonsPerBattery = 8;
        for (i = 0; i < 8; i++) {
            g_playerBatteries[i].cannonTypeUnk = 5;
            g_playerBatteries[i].reloadTicksLeft = 0;
            g_playerBatteries[i].manned = 0;
            g_playerBatteries[i].gunCount = 8;
        }
        g_player.helmsmanSkill = 10;
        g_player.hasHelmsman = 1;
        g_player.roundAmmo = 1000;
        g_player.chainAmmo = 1000;
        g_player.grapeAmmo = 1000;
        g_player.sailcloth = 200;
        g_player.planks = 200;
        g_player.soldierCount = 200;
        g_player.sailorCount = 200;
        g_player.apprenticeCount = 200;
        for (i = 0; i < 20; i++) {
            g_player.chartLevel[i] = 0x672;
            g_player.chartAge[i] = 0;
            for (j = 0; j < 62; j++) {
                if (g_portInfos[j].mapX >= g_charts[i].minX && g_portInfos[j].mapY >= g_charts[i].minY &&
                    g_portInfos[j].mapX <= g_charts[i].maxX && g_portInfos[j].mapY <= g_charts[i].maxY)
                    g_portInfos[j].revealed = 1;
            }
            for (j = 0; j < 20; j++) {
                if (g_unchartedZones[j].zoneX >= g_charts[i].minX &&
                    g_unchartedZones[j].zoneY >= g_charts[i].minY &&
                        g_unchartedZones[j].zoneX <= g_charts[i].maxX &&
                            g_unchartedZones[j].zoneY <= g_charts[i].maxY) {
                    /* the original stores chartIndex twice: before and after mapX and mapY */
                    g_chartMarkers[j].chartIndex = i;
                    g_chartMarkers[j].mapX = g_unchartedZones[j].zoneX;
                    g_chartMarkers[j].mapY = g_unchartedZones[j].zoneY;
                    g_chartMarkers[j].chartIndex = i;
                }
            }
            for (j = 0; j < 30; j++) {
                if (g_portRecordsUnk.reveals[j].mapX >= g_charts[i].minX && g_portRecordsUnk.reveals[j].mapY >= g_charts[i].minY &&
                    g_portRecordsUnk.reveals[j].mapX <= g_charts[i].maxX && g_portRecordsUnk.reveals[j].mapY <= g_charts[i].maxY)
                    g_portRecordsUnk.reveals[j].revealed = 1;
                if (g_portRecordsUnk.reveals[j + 30].mapX >= g_charts[i].minX && g_portRecordsUnk.reveals[j +
                    30].mapY >= g_charts[i].minY && g_portRecordsUnk.reveals[j + 30].mapX <= g_charts[i].maxX &&
                        g_portRecordsUnk.reveals[j + 30].mapY <= g_charts[i].maxY)
                    g_portRecordsUnk.reveals[j + 30].revealed = 1;
            }
        }
        type = g_player.shipType;
        g_player.sailSpeed = g_shipClasses[type].sailSpeedUnk;
        g_player.sailSpeedUnk = g_shipClasses[type].altSailSpeedUnk;
        g_player.moveCountdown = g_player.sailSpeed;
        g_playerMaxCannonsPerBattery = g_shipClasses[type].maxCannonsPerBattery;
        for (i = 0; i < 8; i++) {
            g_playerBatteries[i].cannonTypeUnk = 1;
            g_playerBatteries[i].reloadTicksLeft = 0;
            g_playerBatteries[i].manned = 1;
            g_playerBatteries[i].gunCount = 1;
        }
        DrawShipPanel();
        LoadShipClassImageUnk();
    }
    if (stricmp(g_player.captainName, "freeze") == 0)
        g_freezeCheatUnk = 1;
}

/* FUNCTION: HST 0x00035478 */
void SetupStartingChart(void)
{
    int chart;
    int i;

    chart = 4;
    for (i = 0; i < 20; i++) {
        g_player.chartLevel[i] = 0;
        g_player.chartAge[i] = 0;
    }
    for (i = 0; i < 62; i++) {
        if (g_portInfos[i].mapX > g_charts[chart].minX && g_portInfos[i].mapY > g_charts[chart].minY
            && g_portInfos[i].mapX < g_charts[chart].maxX && g_portInfos[i].mapY < g_charts[chart].maxY)
            g_portInfos[i].revealed = 1;
        else
            g_portInfos[i].revealed = 0;
    }
    g_player.chartLevel[chart] = 0x672;
    PlaceChartMarkers(chart);
}

/* FUNCTION: HST 0x00035535 */
void InitShipClasses(void)
{
    int i;

    for (i = 0; i < 3; i++)
        g_ships[i].shipType = -1;
    g_shipClasses[0].capacityUnk = 300;
    g_shipClasses[1].capacityUnk = 150;
    g_shipClasses[2].capacityUnk = 500;
    g_shipClasses[3].capacityUnk = 350;
    g_shipClasses[4].capacityUnk = 700;
    g_shipClasses[5].capacityUnk = 600;
    g_shipClasses[0].altSailSpeedUnk = 8;
    g_shipClasses[1].altSailSpeedUnk = 10;
    g_shipClasses[2].altSailSpeedUnk = 7;
    g_shipClasses[3].altSailSpeedUnk = 9;
    g_shipClasses[4].altSailSpeedUnk = 6;
    g_shipClasses[5].altSailSpeedUnk = 8;
    g_shipClasses[0].sailSpeedUnk = 8;
    g_shipClasses[1].sailSpeedUnk = 10;
    g_shipClasses[2].sailSpeedUnk = 7;
    g_shipClasses[3].sailSpeedUnk = 9;
    g_shipClasses[4].sailSpeedUnk = 6;
    g_shipClasses[5].sailSpeedUnk = 8;
    g_shipClasses[0].maxCannonsPerBattery = 1;
    g_shipClasses[1].maxCannonsPerBattery = 2;
    g_shipClasses[2].maxCannonsPerBattery = 2;
    g_shipClasses[3].maxCannonsPerBattery = 4;
    g_shipClasses[4].maxCannonsPerBattery = 5;
    g_shipClasses[5].maxCannonsPerBattery = 8;
    g_shipClasses[0].cannonCountUnk = 6;
    g_shipClasses[1].cannonCountUnk = 6;
    g_shipClasses[2].cannonCountUnk = 20;
    g_shipClasses[3].cannonCountUnk = 16;
    g_shipClasses[4].cannonCountUnk = 24;
    g_shipClasses[5].cannonCountUnk = 24;
    g_shipClasses[0].crewCapacity = 100;
    g_shipClasses[1].crewCapacity = 100;
    g_shipClasses[2].crewCapacity = 200;
    g_shipClasses[3].crewCapacity = 200;
    g_shipClasses[4].crewCapacity = 250;
    g_shipClasses[5].crewCapacity = 300;
    g_shipClasses[0].crewRequiredUnk = 24;
    g_shipClasses[1].crewRequiredUnk = 28;
    g_shipClasses[2].crewRequiredUnk = 36;
    g_shipClasses[3].crewRequiredUnk = 40;
    g_shipClasses[4].crewRequiredUnk = 52;
    g_shipClasses[5].crewRequiredUnk = 60;
    g_shipClasses[0].crewWage = 3;
    g_shipClasses[1].crewWage = 3;
    g_shipClasses[2].crewWage = 2;
    g_shipClasses[3].crewWage = 2;
    g_shipClasses[4].crewWage = 1;
    g_shipClasses[5].crewWage = 1;
    g_shipClasses[0].factorUnk = 1.0;
    g_shipClasses[1].factorUnk = 1.0;
    g_shipClasses[2].factorUnk = 0.75;
    g_shipClasses[3].factorUnk = 0.75;
    g_shipClasses[4].factorUnk = 0.5;
    g_shipClasses[5].factorUnk = 0.5;
    g_shipClasses[0].repairPriceUnk = 1;
    g_shipClasses[1].repairPriceUnk = 1;
    g_shipClasses[2].repairPriceUnk = 2;
    g_shipClasses[3].repairPriceUnk = 2;
    g_shipClasses[4].repairPriceUnk = 3;
    g_shipClasses[5].repairPriceUnk = 3;
}

/* FUNCTION: HST 0x0003573A */
void DoNothingUnk(void)
{
}

/* sub_35745 in the original: push 4 and jmp into DoNothingUnk's call __CHK, so the same empty body. Name not known. */
/* FUNCTION: HST 0x00035745 */
void DoNothingUnk2(void)
{
}

/* FUNCTION: HST 0x0003574C */
char GetNationRelation(char nationA, char nationB)
{
    if (nationA < nationB)
        return g_nationRelation[nationA][nationB];
    if (nationA > nationB)
        return g_nationRelation[nationB][nationA];
    return 0;
}

/* FUNCTION: HST 0x0003578A */
char GetNationStandingUnk(char nationA, char nationB)
{
    if (nationA < nationB)
        return g_lastNationRelation[nationA][nationB];
    if (nationA > nationB)
        return g_lastNationRelation[nationB][nationA];
    return 0;
}

/* FUNCTION: HST 0x000357C8 */
char GetMatrixCellUnk(char column, char row)
{
    return g_pairMatrixUnk[row][column];
}

/* FUNCTION: HST 0x000357EE */
void DrawGameOptions(void)
{
    char text[40];

    /* Each on/off label is an if/else with its own sprintf. The two calls have the same tail, which Watcom
     * merges into one call, as the original has. A ternary here pushes the wrong code. */
    DrawPanel(0x21, 0x1d, 0x10, 0x0a, 1);
    DrawText("Game Options", g_messageArea, g_drawSurface, 0x73, 0x23, 0, 0);
    DrawSmallPanel(0x2c, 0x39, 2, 2, 3);
    if (g_soundReady)
        sprintf(text, "%s %s", "Sound", "On");
    else
        sprintf(text, "%s %s", "Sound", "Off");
    DrawText(text, g_messageArea, g_drawSurface, 0x3e, 0x3d, 0, 0);
    DrawSmallPanel(0x2c, 0x4d, 2, 2, 3);
    if (g_windOptionUnk)
        sprintf(text, "%s %s", "Wind", "On");
    else
        sprintf(text, "%s %s", "Wind", "Off");
    DrawText(text, g_messageArea, g_drawSurface, 0x3e, 0x51, 0, 0);
    DrawSmallPanel(0xb8, 0x39, 2, 2, 3);
    if (g_musicOn)
        sprintf(text, "%s %s", "Music", "On");
    else
        sprintf(text, "%s %s", "Music", "Off");
    DrawText(text, g_messageArea, g_drawSurface, 0xca, 0x3d, 0, 0);
    DrawSmallPanel(0xb8, 0x4d, 2, 2, 3);
    DrawText("Restart Game", g_messageArea, g_drawSurface, 0xca, 0x51, 0, 0);
    DrawSmallPanel(0xb8, 0x61, 2, 2, 3);
    DrawText("Load Game", g_messageArea, g_drawSurface, 0xca, 0x65, 0, 0);
    DrawSmallPanel(0xb8, 0x75, 2, 2, 3);
    DrawText("Save Game", g_messageArea, g_drawSurface, 0xca, 0x79, 0, 0);
    DrawSmallPanel(0x2c, 0x61, 2, 2, 3);
    DrawSmallPanel(0x3c, 0x61, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x32, 0x67, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0x42, 0x67, 0, 0);
    sprintf(text, "%s %d", "Game Speed", g_sailSettingUnk + 1);
    DrawText(text, g_messageArea, g_drawSurface, 0x52, 0x65, 0, 0);
    DrawSmallPanel(0x2c, 0x75, 2, 2, 3);
    DrawSmallPanel(0x3c, 0x75, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x32, 0x7b, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0x42, 0x7b, 0, 0);
    sprintf(text, "%s %d", "Scroll Speed", g_scrollSpeed + 1);
    DrawText(text, g_messageArea, g_drawSurface, 0x52, 0x79, 0, 0);
    DrawSmallPanel(0xb8, 0x89, 2, 2, 3);
    if (g_animationsOn)
        sprintf(text, "%s %s", "Anims", "On");
    else
        sprintf(text, "%s %s", "Anims", "Off");
    DrawText(text, g_messageArea, g_drawSurface, 0xca, 0x8d, 0, 0);
    DrawSmallPanel(0x61, 0xa7, 8, 2, 3);
    DrawText("CONTINUE GAME", g_smallFont, g_drawSurface, 0x67, 0xad, 0, 0);
    DrawSmallPanel(0xa1, 0xa7, 8, 2, 3);
    DrawText("END GAME", g_smallFont, g_drawSurface, 0xa7, 0xad, 0, 0);
    ShowSurface(g_drawSurface);
}
