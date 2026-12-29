/* Part p14377 of the area game: the port events that change the goods of the ports (ApplyEventGoodsEffects,
 * ApplyPortShortage, FinishPortEventUnk), the monthly honor rating (UpdateMonthlyRatingUnk) and the sailing
 * delay of a ship and of the player's ship (CalcShipMoveDelay, CalcPlayerMoveDelay). The original is the
 * code at 0x14377 to 0x1555D.
 */
#include <math.h>
#include <stdlib.h>

#include "hst.h"

/* One good of a port of the event's region: the stock rises by 12% of its base, the price falls by 25%. */
#undef REGION_GOOD
#define REGION_GOOD(g)                                                                                          \
    g_ports[g_regionPortTable[region][i]].goodStock[g] +=                                                       \
        g_ports[g_regionPortTable[region][i]].goodStockBase[g] * 0.12;                                          \
    g_ports[g_regionPortTable[region][i]].goodPrice[g] -=                                                       \
        g_ports[g_regionPortTable[region][i]].goodPriceBase[g] * 0.25

/* One good of a port of another region of the spread: the stock rises by 8% of its base, the price falls by 12%. */
#undef SPREAD_GOOD
#define SPREAD_GOOD(g)                                                                                          \
    g_ports[g_regionPortTable[k][j]].goodStock[g] +=                                                            \
        g_ports[g_regionPortTable[k][j]].goodStockBase[g] * 0.08;                                               \
    g_ports[g_regionPortTable[k][j]].goodPrice[g] -=                                                            \
        g_ports[g_regionPortTable[k][j]].goodPriceBase[g] * 0.12

/* FUNCTION: HST 0x00014377 */
void ApplyEventGoodsEffects(char eventSlot)
{
    char region;
    char i;
    char k;
    char j;

    HW_LEAVE(g_leftCrewTotal, 0x1F7F);          /* the control word that __chp loads, one push deeper */
    region = g_eventSlots[eventSlot].port;
    for (i = 0; i < 14; i++) {
        if (g_regionPortTable[region][i] == 99)
            break;
        switch (g_eventSlots[eventSlot].eventType) {
        case 0:
            REGION_GOOD(0);
            break;
        case 1:
            REGION_GOOD(1);
            break;
        case 2:
            REGION_GOOD(2);
            break;
        case 3:
            REGION_GOOD(3);
            break;
        case 5:
            REGION_GOOD(5);
            break;
        case 14:
            REGION_GOOD(14);
            break;
        case 11:
            REGION_GOOD(11);
            break;
        case 13:
            REGION_GOOD(13);
            break;
        }
    }

    i = g_eventSlots[eventSlot].eventType;
    if (g_regionSpreadFlags[region][i] != 0) {
        for (k = 0; k < 8; k++) {
            if (k == region)
                continue;
            for (j = 0; j < 14; j++) {
                if (g_regionPortTable[k][j] == 99)
                    break;
                switch (i) {
                case 0:
                    SPREAD_GOOD(0);
                    break;
                case 1:
                    SPREAD_GOOD(1);
                    break;
                case 2:
                    SPREAD_GOOD(2);
                    break;
                case 3:
                    SPREAD_GOOD(3);
                    break;
                case 4:
                    SPREAD_GOOD(5);
                    break;
                case 5:
                    SPREAD_GOOD(14);
                    break;
                case 6:
                    SPREAD_GOOD(11);
                    break;
                case 7:
                    SPREAD_GOOD(13);
                    break;
                }
            }
        }
    }
}

/* FUNCTION: HST 0x00014AAC */
void ApplyPortShortage(char eventSlot)
{
    int port;

    port = g_eventSlots[eventSlot].port;
    g_ports[port].goodStock[0] -= g_ports[port].goodStockBase[0] * 0.12;
    g_ports[port].goodStock[1] -= g_ports[port].goodStockBase[1] * 0.12;
    g_ports[port].goodStock[2] -= g_ports[port].goodStockBase[2] * 0.12;
    g_ports[port].goodStock[3] -= g_ports[port].goodStockBase[3] * 0.12;
    g_ports[port].goodStock[4] -= g_ports[port].goodStockBase[4] * 0.12;
    g_ports[port].goodStock[5] -= g_ports[port].goodStockBase[5] * 0.12;
    g_ports[port].goodStock[6] -= g_ports[port].goodStockBase[6] * 0.12;
    g_ports[port].goodStock[7] -= g_ports[port].goodStockBase[7] * 0.12;
    g_ports[port].goodStock[8] -= g_ports[port].goodStockBase[8] * 0.12;
    g_ports[port].goodStock[9] -= g_ports[port].goodStockBase[9] * 0.12;
    g_ports[port].goodStock[10] -= g_ports[port].goodStockBase[10] * 0.12;
    g_ports[port].goodStock[11] -= g_ports[port].goodStockBase[11] * 0.12;
    g_ports[port].goodStock[12] -= g_ports[port].goodStockBase[12] * 0.12;
    g_ports[port].goodStock[13] -= g_ports[port].goodStockBase[13] * 0.12;
    g_ports[port].goodStock[14] -= g_ports[port].goodStockBase[14] * 0.12;
    g_ports[port].goodPrice[0] += g_ports[port].goodPriceBase[0] * 0.25;
    g_ports[port].goodPrice[1] += g_ports[port].goodPriceBase[1] * 0.25;
    g_ports[port].goodPrice[2] += g_ports[port].goodPriceBase[2] * 0.25;
    g_ports[port].goodPrice[3] += g_ports[port].goodPriceBase[3] * 0.25;
    g_ports[port].goodPrice[4] += g_ports[port].goodPriceBase[4] * 0.25;
    g_ports[port].goodPrice[5] += g_ports[port].goodPriceBase[5] * 0.25;
    g_ports[port].goodPrice[6] += g_ports[port].goodPriceBase[6] * 0.25;
    g_ports[port].goodPrice[7] += g_ports[port].goodPriceBase[7] * 0.25;
    g_ports[port].goodPrice[8] += g_ports[port].goodPriceBase[8] * 0.25;
    g_ports[port].goodPrice[9] += g_ports[port].goodPriceBase[9] * 0.25;
    g_ports[port].goodPrice[10] += g_ports[port].goodPriceBase[10] * 0.25;
    g_ports[port].goodPrice[11] += g_ports[port].goodPriceBase[11] * 0.25;
    g_ports[port].goodPrice[12] += g_ports[port].goodPriceBase[12] * 0.25;
    g_ports[port].goodPrice[13] += g_ports[port].goodPriceBase[13] * 0.25;
    g_ports[port].goodPrice[14] += g_ports[port].goodPriceBase[14] * 0.25;
}

/* FUNCTION: HST 0x00014EF4 */
void FinishPortEventUnk(char eventSlot)
{
    int port;

    port = g_eventSlots[eventSlot].port;
    g_ports[port].goodPrice[4] += g_ports[port].goodPriceBase[4] * 0.25;
    g_ports[port].goodPrice[12] += g_ports[port].goodPriceBase[12] * 0.25;
    g_ports[port].goodPrice[14] += g_ports[port].goodPriceBase[14] * 0.25;
    g_ports[port].goodPrice[13] += g_ports[port].goodPriceBase[13] * 0.25;
    g_ports[port].goodStock[4] -= g_ports[port].goodStockBase[4] * 0.12;
    g_ports[port].goodStock[12] -= g_ports[port].goodStockBase[12] * 0.12;
    g_ports[port].goodStock[14] -= g_ports[port].goodStockBase[14] * 0.12;
    g_ports[port].goodStock[13] -= g_ports[port].goodStockBase[13] * 0.12;
    g_ports[port].goodPrice[0] += g_ports[port].goodPriceBase[0] * 0.12;
    g_ports[port].goodPrice[1] += g_ports[port].goodPriceBase[1] * 0.12;
    g_ports[port].goodPrice[2] += g_ports[port].goodPriceBase[2] * 0.12;
    g_ports[port].goodPrice[3] += g_ports[port].goodPriceBase[3] * 0.12;
    g_ports[port].goodStock[0] -= g_ports[port].goodStockBase[0] * 0.08;
    g_ports[port].goodStock[1] -= g_ports[port].goodStockBase[1] * 0.08;
    g_ports[port].goodStock[2] -= g_ports[port].goodStockBase[2] * 0.08;
    g_ports[port].goodStock[3] -= g_ports[port].goodStockBase[3] * 0.08;
    if (g_eventSlots[eventSlot].countdown - 1 == 0) {
        HW_LEAVE(g_leftCrewTotal, port * (int)sizeof(g_ports[0]));      /* the port's offset, which rand saves in EDX */
        if (RandomBelow(100) < 50) {
            g_ports[port].savedSizeUnk = g_ports[port].sizeUnk;
            g_ports[port].sizeUnk = g_ports[g_ports[port].neighbourPort].sizeUnk;
        }
    }
}

/* FUNCTION: HST 0x000151B3 */
void UpdateMonthlyRatingUnk(void)
{
    int expenses;
    int income;
    int profit;
    int rating;

    expenses = g_ledgers[0].expense0Unk;
    expenses += g_ledgers[0].expense1Unk;
    expenses += g_ledgers[0].expense2Unk;
    expenses += g_ledgers[0].expense3Unk;
    expenses += g_ledgers[0].expense4Unk;
    expenses += g_ledgers[0].expense5Unk;
    expenses += g_ledgers[0].expense6Unk;
    expenses += g_ledgers[0].expense7Unk;
    expenses += g_ledgers[0].expense8Unk;
    income = g_ledgers[0].income9Unk;
    income += g_ledgers[0].income10Unk;
    income += g_ledgers[0].income11Unk;
    income += g_ledgers[0].income12Unk;
    income += g_ledgers[0].passengerIncomeUnk;
    profit = income - expenses;
    if (profit >= 1) {
        /* Ranks above 4 have no divisor: rating keeps the value that nothing set (the original's bug). */
        switch (g_player.rank) {
        case 0:
            rating = profit / 1000;
            break;
        case 1:
            rating = profit / 5000;
            break;
        case 2:
            rating = profit / 10000;
            break;
        case 3:
            rating = profit / 15000;
            break;
        case 4:
            rating = profit / 25000;
            break;
        }
        if (rating > 10)
            rating = 10;
        if (rating < 0)
            rating = 0;
        g_player.honor += rating;
    }
}

/* FUNCTION: HST 0x00015292 */
int CalcShipMoveDelay(int windSpeed, int windDirection, int heading, int shipIndex)
{
    int angle;
    float conditionFactor;
    HwFloat hullFactor;
    int condition;
    int delay;
    float windFactor;
    int i;

    condition = 0;
    windFactor = 1.0;
    if (g_windOptionUnk != 0) {
        angle = labs(windDirection - heading);
        if (angle > 5)
            angle = 12 - angle;
        windFactor = windSpeed * g_windAngleFactor[angle] / 15.0;
        if (1.0 < windFactor)
            windFactor = 1.0;
    }
    for (i = 0; i < 3; i++)
        condition += g_ships[shipIndex].conditionUnk[i];
    condition = 300 - condition;
    conditionFactor = condition / 300.0;
    hullFactor = (g_ships[shipIndex].hullMaxUnk - g_ships[shipIndex].hullUnk) / g_ships[shipIndex].hullMaxUnk * 0.1;
    hullFactor += 0.9;
    HW_STORED(hullFactor);
    if (g_ships[shipIndex].useAltSpeedUnk != 0)
        delay = ceil(g_ships[shipIndex].altSailSpeedUnk * conditionFactor * hullFactor * windFactor);
    else
        delay = ceil(g_ships[shipIndex].sailSpeedUnk * conditionFactor * hullFactor * windFactor);
    g_ships[shipIndex].scaledSailSpeedUnk = g_ships[shipIndex].sailSpeedUnk * conditionFactor * hullFactor;
    if (delay < 0)
        delay = 0;
    return 10 - delay;
}

/* FUNCTION: HST 0x000153F2 */
int CalcPlayerMoveDelay(int windSpeed, int windDirection, int heading)
{
    int angle;
    int condition;
    float windFactor;
    HwFloat hullFactor;
    int delay;
    float conditionFactor;
    int i;

    condition = 0;
    windFactor = 1.0;
    if (g_windOptionUnk != 0) {
        angle = labs(windDirection - heading);
        if (angle > 5)
            angle = 12 - angle;
        windFactor = windSpeed * g_windAngleFactor[angle];
        g_playerWindAngleSpeedUnk = windFactor;
        windFactor = windFactor / 15.0;
        if (1.0 < windFactor)
            windFactor = 1.0;
    }
    g_playerWindFactorUnk = windFactor;
    for (i = 0; i < 3; i++)
        condition += g_player.stormDamage[i];
    condition = 300 - condition;
    conditionFactor = condition / 300.0;
    g_playerConditionFactorUnk = conditionFactor;
    hullFactor = (g_player.cargoCapacity - g_player.cargoLoad) / g_player.cargoCapacity * 0.1;
    hullFactor += 0.9;
    HW_STORED(hullFactor);
    g_playerHullFactorUnk = hullFactor;
    if (g_inCombat == 0)
        delay = ceil(g_player.sailSpeed * conditionFactor * hullFactor * windFactor);
    else
        delay = ceil(g_player.sailSpeedUnk * conditionFactor * hullFactor * windFactor);
    HW_LEAVE(g_leftChartText, 0);
    g_playerScaledSailSpeedUnk = g_player.sailSpeedUnk * conditionFactor * hullFactor;
    if (delay < 0)
        delay = 0;
    g_playerMoveSpeedUnk = delay;
    return 10 - delay;
}
