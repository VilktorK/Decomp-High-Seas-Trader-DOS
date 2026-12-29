/* Part p672CE of unit u66E86: the turn (UpdateTurn) and the sea-chart markers, at 0x672CE to 0x67A81. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x000672CE */
void UpdateTurn(void)
{
    int i;
    int j;
    int k;
    int relation;

    ResetPortGoods();
    if (g_inPortUnk == 0) {
        UpdatePortMarkets();
        for (i = 0; i < 12; i++) {
            g_eventSlots[i].countdown--;
            if (g_eventSlots[i].countdown < 1) {
                g_eventSlots[i].eventKind = -1;
                g_eventCount--;
            }
        }
        if (g_eventCount < 12) {
            for (i = 0; i < 12; i++) {
                if (g_eventSlots[i].eventKind == -1) {
                    RollEventSlot(i);
                    g_eventCount++;
                }
            }
        }
        for (i = 0; i < 12; i++) {
            switch (g_eventSlots[i].eventKind) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
                ApplyRegionShortage(i);
                break;
            case 4:
                ApplyEventGoodsEffects(i);
                break;
            case 5:
                ApplyPortShortage(i);
                break;
            case 6:
                FinishPortEventUnk(i);
                break;
            }
        }
        for (k = 0; k < 62; k++) {
            if (g_ports[k].goodStock[0] < 0)
                g_ports[k].goodStock[0] = 0;
            if (g_ports[k].goodStock[1] < 0)
                g_ports[k].goodStock[1] = 0;
            if (g_ports[k].goodStock[2] < 0)
                g_ports[k].goodStock[2] = 0;
            if (g_ports[k].goodStock[3] < 0)
                g_ports[k].goodStock[3] = 0;
            if (g_ports[k].goodStock[4] < 0)
                g_ports[k].goodStock[4] = 0;
            if (g_ports[k].goodStock[5] < 0)
                g_ports[k].goodStock[5] = 0;
            if (g_ports[k].goodStock[6] < 0)
                g_ports[k].goodStock[6] = 0;
            if (g_ports[k].goodStock[7] < 0)
                g_ports[k].goodStock[7] = 0;
            if (g_ports[k].goodStock[8] < 0)
                g_ports[k].goodStock[8] = 0;
            if (g_ports[k].goodStock[9] < 0)
                g_ports[k].goodStock[9] = 0;
            if (g_ports[k].goodStock[10] < 0)
                g_ports[k].goodStock[10] = 0;
            if (g_ports[k].goodStock[11] < 0)
                g_ports[k].goodStock[11] = 0;
            if (g_ports[k].goodStock[12] < 0)
                g_ports[k].goodStock[12] = 0;
            if (g_ports[k].goodStock[13] < 0)
                g_ports[k].goodStock[13] = 0;
            if (g_ports[k].goodStock[14] < 0)
                g_ports[k].goodStock[14] = 0;
            if (g_ports[k].goodPrice[0] < 10)
                g_ports[k].goodPrice[0] = 10;
            if (g_ports[k].goodPrice[1] < 10)
                g_ports[k].goodPrice[1] = 10;
            if (g_ports[k].goodPrice[2] < 10)
                g_ports[k].goodPrice[2] = 10;
            if (g_ports[k].goodPrice[3] < 10)
                g_ports[k].goodPrice[3] = 10;
            if (g_ports[k].goodPrice[4] < 10)
                g_ports[k].goodPrice[4] = 10;
            if (g_ports[k].goodPrice[5] < 10)
                g_ports[k].goodPrice[5] = 10;
            if (g_ports[k].goodPrice[6] < 10)
                g_ports[k].goodPrice[6] = 10;
            if (g_ports[k].goodPrice[7] < 10)
                g_ports[k].goodPrice[7] = 10;
            if (g_ports[k].goodPrice[8] < 10)
                g_ports[k].goodPrice[8] = 10;
            if (g_ports[k].goodPrice[9] < 10)
                g_ports[k].goodPrice[9] = 10;
            if (g_ports[k].goodPrice[10] < 10)
                g_ports[k].goodPrice[10] = 10;
            if (g_ports[k].goodPrice[11] < 10)
                g_ports[k].goodPrice[11] = 10;
            if (g_ports[k].goodPrice[12] < 10)
                g_ports[k].goodPrice[12] = 10;
            if (g_ports[k].goodPrice[13] < 10)
                g_ports[k].goodPrice[13] = 10;
            if (g_ports[k].goodPrice[14] < 10)
                g_ports[k].goodPrice[14] = 10;
        }
        if (g_passengerTravel == 0) {
            PayCrewWages();
            UpdateCrewTurn();
            UpdateRateTotalsUnk();
            g_player.morale -= (int)(g_player.monthsSinceResetUnk * 1.5);
            if (g_player.morale < 0)
                g_player.morale = 0;
            g_player.monthsSinceResetUnk++;
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1) {
                if (g_inVoyageLeg == 0) {
                    if (g_inCombat != 0)
                        UpdateSeaScreen();
                    else
                        UpdateSeaFrame();
                    DrawPanel(0, 0, 20, 3, 1);
                    DrawText("None of your crew are alive!", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    WaitForDoneButton(0x88, 0x14);
                    ReplaceLostShip(1);
                } else {
                    g_voyageStop = 1;
                }
            }
        }
    }
    if (g_shipOnOrder == 1) {
        g_commission.monthsLeft--;
        if (g_commission.monthsLeft < 0)
            g_commission.monthsLeft = 0;
    }
    if (g_inVoyageLeg == 0 && g_passengerTravel == 0)
        DrawSeaDate();
    g_month++;
    if (g_month > 11) {
        g_month = 0;
        g_gameYear++;
        UpdateMonthlyRatingUnk();
        UpdateBankRatesUnk();
        AssessMonthlyTax();
        RollYearLedger();
    }
    if (g_inPortUnk == 0) {
        for (i = 0; i < 20; i++) {
            if (g_player.chartAge[i] != -1)
                g_player.chartAge[i]++;
        }
    }
    for (i = 0; i < 6; i++) {
        g_nationHostileMonthsUnk[i]--;
        if (g_nationHostileMonthsUnk[i] < 1)
            g_nationHostileMonthsUnk[i] = -1;
    }
    if (g_inPortUnk == 0) {
        for (j = 1; j < 5; j++) {
            for (k = 0; k < 4; k++) {
                if (g_nationRelation[k][j] != 0 && RandomBelow(25) < 1) {
                    do {
                        relation = RandomBelow(3) + 1;
                    } while (relation == g_nationRelation[k][j]);
                    g_nationRelation[k][j] = relation;
                    if (relation == 3) {
                        if (g_player.nation == k)
                            g_nationHostileMonthsUnk[j] = -1;
                        else if (g_player.nation == j)
                            g_nationHostileMonthsUnk[k] = -1;
                    }
                }
            }
        }
    }
}

/* FUNCTION: HST 0x0006797B */
void PlaceChartMarkers(int chartIndex)
{
    int zone, marker;

    for (zone = 0; zone < 20; zone++) {
        if (g_charts[chartIndex].minX - 1 < g_unchartedZones[zone].zoneX
            && g_charts[chartIndex].minY - 1 < g_unchartedZones[zone].zoneY
            && g_unchartedZones[zone].zoneX < g_charts[chartIndex].maxX + 1
            && g_unchartedZones[zone].zoneY < g_charts[chartIndex].maxY + 1) {
            for (marker = 0; marker < 100; marker++) {
                if ((g_chartMarkers[marker].mapX == g_unchartedZones[zone].zoneX
                     && g_chartMarkers[marker].mapY == g_unchartedZones[zone].zoneY)
                    || g_chartMarkers[marker].chartIndex == -1) {
                    g_chartMarkers[marker].mapX = g_unchartedZones[zone].zoneX;
                    g_chartMarkers[marker].mapY = g_unchartedZones[zone].zoneY;
                    g_chartMarkers[marker].chartIndex = chartIndex;
                    g_unchartedZones[zone].chartIndex = chartIndex;
                    break;
                }
            }
        }
    }
}
