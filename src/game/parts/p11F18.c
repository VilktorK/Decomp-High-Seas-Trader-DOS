/* Part p11F18 of the area game: UpdatePortMarkets (0x11F18).
 *
 * A random roll moves one random port's size level by one step: roll 1 lowers it, rolls 2 and 3
 * raise it, and rolls 0 and above 3 do nothing. The port's supply and demand are scaled by the new
 * level's ratio. Then the goods' supply and demand totals are summed over the 62 ports, and every
 * port's price base and demand move by the goods' supply-to-demand ratio (clamped to 0.75 to 1.25).
 */

#include "hst.h"

/* One good of the price loop at one port. The low clamp is written !(ratio >= 0.75f): with both totals
 * zero the ratio is not a number, and the original takes the 0.75 branch then. */
#define PORT_GOOD_STEP(i)                                                            \
    ratio = (float)g_goodTotals.supply[i] / (float)g_goodTotals.demand[i];           \
    if (!(ratio >= 0.75f))                                                           \
        ratio = 0.75f;                                                               \
    HW_STORED(ratio);                                                                \
    if (ratio > 1.25f)                                                               \
        ratio = 1.25f;                                                               \
    g_ports[port].goodPriceBase[i] = g_ports[port].goodPriceBase[i] / ratio;         \
    diff = g_goodTotals.supply[i] - g_goodTotals.demand[i];                          \
    ratio = (float)diff / (float)g_goodTotals.demand[i];                             \
    HW_STORED(ratio);                                                                \
    g_ports[port].goodDemandUnk[i] = g_ports[port].goodDemandUnk[i] * (1.0 + ratio);

/* FUNCTION: HST 0x00011F18 */
void UpdatePortMarkets(void)
{
    int port;
    int roll;
    int diff;
    HwFloat ratio;

    port = RandomBelow(62);
    roll = RandomBelow(100);
    HW_LEAVE(g_leftCrewTotal, 0x411F42);        /* the address that the call returned to: far more than any crew */
    if (roll == 0)
        return;
    if (roll > 3)
        return;
    if (roll == 1) {
        if (g_ports[port].sizeLevelUnk == 0)
            return;
        g_ports[port].savedSizeLevelUnk = g_ports[port].sizeLevelUnk;
        g_ports[port].sizeLevelUnk--;
        ratio = (float)g_sizeScaleUnk[g_ports[port].sizeLevelUnk] / (float)g_sizeScaleUnk[g_ports[port].sizeLevelUnk + 1];
    } else if (roll == 2 || roll == 3) {
        if (g_ports[port].sizeLevelUnk == 9)
            return;
        g_ports[port].savedSizeLevelUnk = g_ports[port].sizeLevelUnk;
        g_ports[port].sizeLevelUnk++;
        ratio = (float)g_sizeScaleUnk[g_ports[port].sizeLevelUnk] / (float)g_sizeScaleUnk[g_ports[port].sizeLevelUnk - 1];
    }
    HW_STORED(ratio);

    g_ports[port].goodSupplyUnk[0] = g_ports[port].goodSupplyUnk[0] * ratio;
    g_ports[port].goodSupplyUnk[1] = g_ports[port].goodSupplyUnk[1] * ratio;
    g_ports[port].goodSupplyUnk[2] = g_ports[port].goodSupplyUnk[2] * ratio;
    g_ports[port].goodSupplyUnk[3] = g_ports[port].goodSupplyUnk[3] * ratio;
    g_ports[port].goodSupplyUnk[4] = g_ports[port].goodSupplyUnk[4] * ratio;
    g_ports[port].goodSupplyUnk[5] = g_ports[port].goodSupplyUnk[5] * ratio;
    g_ports[port].goodSupplyUnk[6] = g_ports[port].goodSupplyUnk[6] * ratio;
    g_ports[port].goodSupplyUnk[7] = g_ports[port].goodSupplyUnk[7] * ratio;
    g_ports[port].goodSupplyUnk[8] = g_ports[port].goodSupplyUnk[8] * ratio;
    g_ports[port].goodSupplyUnk[9] = g_ports[port].goodSupplyUnk[9] * ratio;
    g_ports[port].goodSupplyUnk[10] = g_ports[port].goodSupplyUnk[10] * ratio;
    g_ports[port].goodSupplyUnk[11] = g_ports[port].goodSupplyUnk[11] * ratio;
    g_ports[port].goodSupplyUnk[12] = g_ports[port].goodSupplyUnk[12] * ratio;
    g_ports[port].goodSupplyUnk[13] = g_ports[port].goodSupplyUnk[13] * ratio;
    g_ports[port].goodSupplyUnk[14] = g_ports[port].goodSupplyUnk[14] * ratio;
    g_ports[port].goodDemandUnk[0] = g_ports[port].goodDemandUnk[0] * ratio;
    g_ports[port].goodDemandUnk[1] = g_ports[port].goodDemandUnk[1] * ratio;
    g_ports[port].goodDemandUnk[2] = g_ports[port].goodDemandUnk[2] * ratio;
    g_ports[port].goodDemandUnk[3] = g_ports[port].goodDemandUnk[3] * ratio;
    g_ports[port].goodDemandUnk[4] = g_ports[port].goodDemandUnk[4] * ratio;
    g_ports[port].goodDemandUnk[5] = g_ports[port].goodDemandUnk[5] * ratio;
    g_ports[port].goodDemandUnk[6] = g_ports[port].goodDemandUnk[6] * ratio;
    g_ports[port].goodDemandUnk[7] = g_ports[port].goodDemandUnk[7] * ratio;
    g_ports[port].goodDemandUnk[8] = g_ports[port].goodDemandUnk[8] * ratio;
    g_ports[port].goodDemandUnk[9] = g_ports[port].goodDemandUnk[9] * ratio;
    g_ports[port].goodDemandUnk[10] = g_ports[port].goodDemandUnk[10] * ratio;
    g_ports[port].goodDemandUnk[11] = g_ports[port].goodDemandUnk[11] * ratio;
    g_ports[port].goodDemandUnk[12] = g_ports[port].goodDemandUnk[12] * ratio;
    g_ports[port].goodDemandUnk[13] = g_ports[port].goodDemandUnk[13] * ratio;
    g_ports[port].goodDemandUnk[14] = g_ports[port].goodDemandUnk[14] * ratio;

    g_goodTotals.demand[0] = 0;
    g_goodTotals.demand[1] = 0;
    g_goodTotals.demand[2] = 0;
    g_goodTotals.demand[3] = 0;
    g_goodTotals.demand[4] = 0;
    g_goodTotals.demand[5] = 0;
    g_goodTotals.demand[6] = 0;
    g_goodTotals.demand[7] = 0;
    g_goodTotals.demand[8] = 0;
    g_goodTotals.demand[9] = 0;
    g_goodTotals.demand[10] = 0;
    g_goodTotals.demand[11] = 0;
    g_goodTotals.demand[12] = 0;
    g_goodTotals.demand[13] = 0;
    g_goodTotals.demand[14] = 0;
    g_goodTotals.supply[0] = 0;
    g_goodTotals.supply[1] = 0;
    g_goodTotals.supply[2] = 0;
    g_goodTotals.supply[3] = 0;
    g_goodTotals.supply[4] = 0;
    g_goodTotals.supply[5] = 0;
    g_goodTotals.supply[6] = 0;
    g_goodTotals.supply[7] = 0;
    g_goodTotals.supply[8] = 0;
    g_goodTotals.supply[9] = 0;
    g_goodTotals.supply[10] = 0;
    g_goodTotals.supply[11] = 0;
    g_goodTotals.supply[12] = 0;
    g_goodTotals.supply[13] = 0;
    g_goodTotals.supply[14] = 0;

    for (port = 0; port < 62; port++) {
        g_goodTotals.supply[0] += g_ports[port].goodSupplyUnk[0];
        g_goodTotals.supply[1] += g_ports[port].goodSupplyUnk[1];
        g_goodTotals.supply[2] += g_ports[port].goodSupplyUnk[2];
        g_goodTotals.supply[3] += g_ports[port].goodSupplyUnk[3];
        g_goodTotals.supply[4] += g_ports[port].goodSupplyUnk[4];
        g_goodTotals.supply[5] += g_ports[port].goodSupplyUnk[5];
        g_goodTotals.supply[6] += g_ports[port].goodSupplyUnk[6];
        g_goodTotals.supply[7] += g_ports[port].goodSupplyUnk[7];
        g_goodTotals.supply[8] += g_ports[port].goodSupplyUnk[8];
        g_goodTotals.supply[9] += g_ports[port].goodSupplyUnk[9];
        g_goodTotals.supply[10] += g_ports[port].goodSupplyUnk[10];
        g_goodTotals.supply[11] += g_ports[port].goodSupplyUnk[11];
        g_goodTotals.supply[12] += g_ports[port].goodSupplyUnk[12];
        g_goodTotals.supply[13] += g_ports[port].goodSupplyUnk[13];
        g_goodTotals.supply[14] += g_ports[port].goodSupplyUnk[14];
        g_goodTotals.demand[0] += g_ports[port].goodDemandUnk[0];
        g_goodTotals.demand[1] += g_ports[port].goodDemandUnk[1];
        g_goodTotals.demand[2] += g_ports[port].goodDemandUnk[2];
        g_goodTotals.demand[3] += g_ports[port].goodDemandUnk[3];
        g_goodTotals.demand[4] += g_ports[port].goodDemandUnk[4];
        g_goodTotals.demand[5] += g_ports[port].goodDemandUnk[5];
        g_goodTotals.demand[6] += g_ports[port].goodDemandUnk[6];
        g_goodTotals.demand[7] += g_ports[port].goodDemandUnk[7];
        g_goodTotals.demand[8] += g_ports[port].goodDemandUnk[8];
        g_goodTotals.demand[9] += g_ports[port].goodDemandUnk[9];
        g_goodTotals.demand[10] += g_ports[port].goodDemandUnk[10];
        g_goodTotals.demand[11] += g_ports[port].goodDemandUnk[11];
        g_goodTotals.demand[12] += g_ports[port].goodDemandUnk[12];
        g_goodTotals.demand[13] += g_ports[port].goodDemandUnk[13];
        g_goodTotals.demand[14] += g_ports[port].goodDemandUnk[14];
    }

    for (port = 0; port < 62; port++) {
        PORT_GOOD_STEP(0)
        PORT_GOOD_STEP(1)
        PORT_GOOD_STEP(2)
        PORT_GOOD_STEP(3)
        PORT_GOOD_STEP(4)
        PORT_GOOD_STEP(5)
        PORT_GOOD_STEP(6)
        PORT_GOOD_STEP(7)
        PORT_GOOD_STEP(8)
        PORT_GOOD_STEP(9)
        PORT_GOOD_STEP(10)
        PORT_GOOD_STEP(11)
        PORT_GOOD_STEP(12)
        PORT_GOOD_STEP(13)
        PORT_GOOD_STEP(14)
    }
}
