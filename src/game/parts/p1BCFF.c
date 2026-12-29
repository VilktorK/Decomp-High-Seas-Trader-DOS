/* Part p1BCFF of the area game: TradeGoodUnit, which buys or sells one unit of one of the 15 goods at a
 * port. The original is the code at 0x1BCFF to 0x1D684 (one function, with two jump tables before it).
 *
 * The source has no return statement. Each exit leaves whatever EAX holds there (a stock count, a price, the
 * units traded, or the low word that fnstsw writes in the cargo clamp), and the caller (RunMarketScreen,
 * 0x1EEC3 and 0x1EF0D) ignores the value. Watcom warns W107 about the missing value; the bytes need it so.
 *
 * units is 1 for every trade and stays in its stack slot. Goods 9 to 14 of the sell path use the constant 1
 * through `one`, which Watcom folds (no stack slot; the code has cmp eax, 1 and fld1). Why it folds `one` and not
 * `units` is not known; a literal 1 gives fadd with -1.0 instead of fld1 and fsubr.
 */
#include "hst.h"

/* FUNCTION: HST 0x0001BCFF */
int TradeGoodUnit(int port, int good, int isBuy)
{
    int units;
    float factor;
    int one;

    units = 1;
    one = 1;     /* the constant 1 of goods 9 to 14, see above */
    factor = (g_ports[port].sizeLevelUnk + 1) * 0.01;
    if (isBuy) {
        if ((int)g_player.cargoLoad + units <= g_player.cargoCapacity) {
            switch (good) {
            case 0:
                if (g_pendingStock0Unk + g_portStock0 < units)
                    break;
                if (g_ports[port].goodPrice[0] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock0Unk > 0) {
                    g_pendingStock0Unk -= units;
                    g_savedCargo0 += units;
                    factor = g_ports[port].goodPrice[0] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[0] - factor) * units);
                } else {
                    g_newCargo0 += units;
                    g_portStock0 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[0] * units;
                }
                g_goodPendingUnits0 += units;
                break;
            case 1:
                if (g_pendingStock1Unk + g_portStock1 < units)
                    break;
                if (g_ports[port].goodPrice[1] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock1Unk > 0) {
                    g_pendingStock1Unk -= units;
                    g_savedCargo1 += units;
                    factor = g_ports[port].goodPrice[1] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[1] - factor) * units);
                } else {
                    g_newCargo1 += units;
                    g_portStock1 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[1] * units;
                }
                g_boughtUnits1 += units;
                break;
            case 2:
                if (g_pendingStock2Unk + g_portStock2 < units)
                    break;
                if (g_ports[port].goodPrice[2] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock2Unk > 0) {
                    g_pendingStock2Unk -= units;
                    g_savedCargo2 += units;
                    factor = g_ports[port].goodPrice[2] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[2] - factor) * units);
                } else {
                    g_newCargo2 += units;
                    g_portStock2 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[2] * units;
                }
                g_boughtUnits2 += units;
                break;
            case 3:
                if (g_pendingStock3Unk + g_portStock3 < units)
                    break;
                if (g_ports[port].goodPrice[3] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock3Unk > 0) {
                    g_pendingStock3Unk -= units;
                    g_savedCargo3 += units;
                    factor = g_ports[port].goodPrice[3] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[3] - factor) * units);
                } else {
                    g_newCargo3 += units;
                    g_portStock3 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[3] * units;
                }
                g_boughtUnits3 += units;
                break;
            case 4:
                if (g_pendingStock4Unk + g_portStock4 < units)
                    break;
                if (g_ports[port].goodPrice[4] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock4Unk > 0) {
                    g_pendingStock4Unk -= units;
                    g_savedCargo4 += units;
                    factor = g_ports[port].goodPrice[4] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[4] - factor) * units);
                } else {
                    g_newCargo4 += units;
                    g_portStock4 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[4] * units;
                }
                g_boughtUnits4 += units;
                break;
            case 5:
                if (g_pendingStock5Unk + g_portStock5 < units)
                    break;
                if (g_ports[port].goodPrice[5] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock5Unk > 0) {
                    g_pendingStock5Unk -= units;
                    g_savedCargo5 += units;
                    factor = g_ports[port].goodPrice[5] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[5] - factor) * units);
                } else {
                    g_newCargo5 += units;
                    g_portStock5 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[5] * units;
                }
                g_boughtUnits5 += units;
                break;
            case 6:
                if (g_pendingStock6Unk + g_portStock6 < units)
                    break;
                if (g_ports[port].goodPrice[6] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock6Unk > 0) {
                    g_pendingStock6Unk -= units;
                    g_savedCargo6 += units;
                    factor = g_ports[port].goodPrice[6] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[6] - factor) * units);
                } else {
                    g_newCargo6 += units;
                    g_portStock6 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[6] * units;
                }
                g_boughtUnits6 += units;
                break;
            case 7:
                if (g_pendingStock7Unk + g_portStock7 < units)
                    break;
                if (g_ports[port].goodPrice[7] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock7Unk > 0) {
                    g_pendingStock7Unk -= units;
                    g_savedCargo7 += units;
                    factor = g_ports[port].goodPrice[7] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[7] - factor) * units);
                } else {
                    g_newCargo7 += units;
                    g_portStock7 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[7] * units;
                }
                g_boughtUnits7 += units;
                break;
            case 8:
                if (g_pendingStock8Unk + g_portStock8 < units)
                    break;
                if (g_ports[port].goodPrice[8] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock8Unk > 0) {
                    g_pendingStock8Unk -= units;
                    g_savedCargo8 += units;
                    factor = g_ports[port].goodPrice[8] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[8] - factor) * units);
                } else {
                    g_newCargo8 += units;
                    g_portStock8 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[8] * units;
                }
                g_boughtUnits8 += units;
                break;
            case 9:
                if (g_pendingStock9Unk + g_portStock9 < units)
                    break;
                if (g_ports[port].goodPrice[9] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock9Unk > 0) {
                    g_pendingStock9Unk -= units;
                    g_savedCargo9 += units;
                    factor = g_ports[port].goodPrice[9] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[9] - factor) * units);
                } else {
                    g_newCargo9 += units;
                    g_portStock9 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[9] * units;
                }
                g_boughtUnits9 += units;
                break;
            case 10:
                if (g_pendingStock10Unk + g_portStock10 < units)
                    break;
                if (g_ports[port].goodPrice[10] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock10Unk > 0) {
                    g_pendingStock10Unk -= units;
                    g_savedCargo10 += units;
                    factor = g_ports[port].goodPrice[10] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[10] - factor) * units);
                } else {
                    g_newCargo10 += units;
                    g_portStock10 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[10] * units;
                }
                g_boughtUnits10 += units;
                break;
            case 11:
                if (g_pendingStock11Unk + g_portStock11 < units)
                    break;
                if (g_ports[port].goodPrice[11] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock11Unk > 0) {
                    g_pendingStock11Unk -= units;
                    g_savedCargo11 += units;
                    factor = g_ports[port].goodPrice[11] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[11] - factor) * units);
                } else {
                    g_newCargo11 += units;
                    g_portStock11 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[11] * units;
                }
                g_boughtUnits11 += units;
                break;
            case 12:
                if (g_pendingStock12Unk + g_portStock12 < units)
                    break;
                if (g_ports[port].goodPrice[12] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock12Unk > 0) {
                    g_pendingStock12Unk -= units;
                    g_savedCargo12 += units;
                    factor = g_ports[port].goodPrice[12] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[12] - factor) * units);
                } else {
                    g_newCargo12 += units;
                    g_portStock12 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[12] * units;
                }
                g_boughtUnits12 += units;
                break;
            case 13:
                if (g_pendingStock13Unk + g_portStock13 < units)
                    break;
                if (g_ports[port].goodPrice[13] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock13Unk > 0) {
                    g_pendingStock13Unk -= units;
                    g_savedCargo13 += units;
                    factor = g_ports[port].goodPrice[13] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[13] - factor) * units);
                } else {
                    g_newCargo13 += units;
                    g_portStock13 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[13] * units;
                }
                g_boughtUnits13 += units;
                break;
            case 14:
                if (g_pendingStock14Unk + g_portStock14 < units)
                    break;
                if (g_ports[port].goodPrice[14] * units > g_tradeGold)
                    break;
                g_player.cargoLoad += units;
                if (g_pendingStock14Unk > 0) {
                    g_pendingStock14Unk -= units;
                    g_savedCargo14 += units;
                    factor = g_ports[port].goodPrice[14] * factor;
                    if (1.0 > factor)
                        factor = 1.0;
                    HW_SUBTRACT_FLOAT(g_tradeGold, (g_ports[port].goodPrice[14] - factor) * units);
                } else {
                    g_newCargo14 += units;
                    g_portStock14 -= units;
                    g_tradeGold -= g_ports[port].goodPrice[14] * units;
                }
                g_boughtUnits14 += units;
                break;
            }
        }
    } else {
        switch (good) {
        case 0:
            if (g_newCargo0 + g_savedCargo0 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo0 > 0) {
                g_newCargo0 -= units;
                g_portStock0 += units;
                g_tradeGold += g_ports[port].goodPrice[0] * units;
            } else {
                g_portStock0 += units;
                g_savedCargo0 -= units;
                factor = g_ports[port].goodPrice[0] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[0] - factor) * units);
            }
            break;
        case 1:
            if (g_newCargo1 + g_savedCargo1 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo1 > 0) {
                g_newCargo1 -= units;
                g_portStock1 += units;
                g_tradeGold += g_ports[port].goodPrice[1] * units;
            } else {
                g_portStock1 += units;
                g_savedCargo1 -= units;
                factor = g_ports[port].goodPrice[1] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[1] - factor) * units);
            }
            break;
        case 2:
            if (g_newCargo2 + g_savedCargo2 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo2 > 0) {
                g_newCargo2 -= units;
                g_portStock2 += units;
                g_tradeGold += g_ports[port].goodPrice[2] * units;
            } else {
                g_portStock2 += units;
                g_savedCargo2 -= units;
                factor = g_ports[port].goodPrice[2] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[2] - factor) * units);
            }
            break;
        case 3:
            if (g_newCargo3 + g_savedCargo3 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo3 > 0) {
                g_newCargo3 -= units;
                g_portStock3 += units;
                g_tradeGold += g_ports[port].goodPrice[3] * units;
            } else {
                g_portStock3 += units;
                g_savedCargo3 -= units;
                factor = g_ports[port].goodPrice[3] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[3] - factor) * units);
            }
            break;
        case 4:
            if (g_newCargo4 + g_savedCargo4 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo4 > 0) {
                g_newCargo4 -= units;
                g_portStock4 += units;
                g_tradeGold += g_ports[port].goodPrice[4] * units;
            } else {
                g_portStock4 += units;
                g_savedCargo4 -= units;
                factor = g_ports[port].goodPrice[4] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[4] - factor) * units);
            }
            break;
        case 5:
            if (g_newCargo5 + g_savedCargo5 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo5 > 0) {
                g_newCargo5 -= units;
                g_portStock5 += units;
                g_tradeGold += g_ports[port].goodPrice[5] * units;
            } else {
                g_portStock5 += units;
                g_savedCargo5 -= units;
                factor = g_ports[port].goodPrice[5] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[5] - factor) * units);
            }
            break;
        case 6:
            if (g_newCargo6 + g_savedCargo6 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo6 > 0) {
                g_newCargo6 -= units;
                g_portStock6 += units;
                g_tradeGold += g_ports[port].goodPrice[6] * units;
            } else {
                g_portStock6 += units;
                g_savedCargo6 -= units;
                factor = g_ports[port].goodPrice[6] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[6] - factor) * units);
            }
            break;
        case 7:
            if (g_newCargo7 + g_savedCargo7 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo7 > 0) {
                g_newCargo7 -= units;
                g_portStock7 += units;
                g_tradeGold += g_ports[port].goodPrice[7] * units;
            } else {
                g_portStock7 += units;
                g_savedCargo7 -= units;
                factor = g_ports[port].goodPrice[7] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[7] - factor) * units);
            }
            break;
        case 8:
            if (g_newCargo8 + g_savedCargo8 < units)
                break;
            g_player.cargoLoad -= units;
            if (g_newCargo8 > 0) {
                g_newCargo8 -= units;
                g_portStock8 += units;
                g_tradeGold += g_ports[port].goodPrice[8] * units;
            } else {
                g_portStock8 += units;
                g_savedCargo8 -= units;
                factor = g_ports[port].goodPrice[8] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[8] - factor) * units);
            }
            break;
        case 9:
            if (g_newCargo9 + g_savedCargo9 < one)
                break;
            g_player.cargoLoad -= one;
            if (g_newCargo9 > 0) {
                g_newCargo9 -= units;
                g_portStock9 += units;
                g_tradeGold += g_ports[port].goodPrice[9] * units;
            } else {
                g_portStock9 = g_portStock9 + one;
                g_savedCargo9 = g_savedCargo9 - one;
                factor = g_ports[port].goodPrice[9] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[9] - factor) * units);
            }
            break;
        case 10:
            if (g_newCargo10 + g_savedCargo10 < one)
                break;
            g_player.cargoLoad -= one;
            if (g_newCargo10 > 0) {
                g_newCargo10 -= one;
                g_portStock10 = g_portStock10 + one;
                g_tradeGold += g_ports[port].goodPrice[10];
            } else {
                g_portStock10 = g_portStock10 + one;
                g_savedCargo10 = g_savedCargo10 - one;
                factor = g_ports[port].goodPrice[10] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[10] - factor) * units);
            }
            break;
        case 11:
            if (g_newCargo11 + g_savedCargo11 < one)
                break;
            g_player.cargoLoad -= one;
            if (g_newCargo11 > 0) {
                g_newCargo11 -= one;
                g_portStock11 = g_portStock11 + one;
                g_tradeGold += g_ports[port].goodPrice[11];
            } else {
                g_portStock11 = g_portStock11 + one;
                g_savedCargo11 = g_savedCargo11 - one;
                factor = g_ports[port].goodPrice[11] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[11] - factor) * units);
            }
            break;
        case 12:
            if (g_newCargo12 + g_savedCargo12 < one)
                break;
            g_player.cargoLoad -= one;
            if (g_newCargo12 > 0) {
                g_newCargo12 -= one;
                g_portStock12 = g_portStock12 + one;
                g_tradeGold += g_ports[port].goodPrice[12];
            } else {
                g_portStock12 = g_portStock12 + one;
                g_savedCargo12 = g_savedCargo12 - one;
                factor = g_ports[port].goodPrice[12] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[12] - factor) * units);
            }
            break;
        case 13:
            if (g_newCargo13 + g_savedCargo13 < one)
                break;
            g_player.cargoLoad -= one;
            if (g_newCargo13 > 0) {
                g_newCargo13 -= one;
                g_portStock13 = g_portStock13 + one;
                g_tradeGold += g_ports[port].goodPrice[13];
            } else {
                g_portStock13 = g_portStock13 + one;
                g_savedCargo13 = g_savedCargo13 - one;
                factor = g_ports[port].goodPrice[13] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[13] - factor) * units);
            }
            break;
        case 14:
            if (g_newCargo14 + g_savedCargo14 < one)
                break;
            g_player.cargoLoad -= one;
            if (g_newCargo14 > 0) {
                g_newCargo14 -= one;
                g_portStock14 = g_portStock14 + one;
                g_tradeGold += g_ports[port].goodPrice[14];
            } else {
                g_portStock14 = g_portStock14 + one;
                g_savedCargo14 = g_savedCargo14 - one;
                factor = g_ports[port].goodPrice[14] * factor;
                if (1.0 > factor)
                    factor = 1.0;
                HW_ADD_FLOAT(g_tradeGold, (g_ports[port].goodPrice[14] - factor) * units);
            }
            break;
        }
        if (0.0 > g_player.cargoLoad)
            g_player.cargoLoad = 0.0;
    }
}
