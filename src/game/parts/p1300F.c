#include <stdlib.h>

#include "hst.h"

/* UpdateCrewTurn reads a stack slot that it never set (0x5F3C6): what the turn's last call at that depth left there. For
 * a new event that is the EDX that its last RandomBelow saves. EDX holds five times the slot when there is no event, the
 * slot when the event is dropped, else what the search for a clash compared last: the high byte is the port of slot 11, or
 * its kind when that port is the event's too. */
#define EVENT_LEFT(kindOrPort) (conflicts > 0 ? eventSlot : (unsigned char)(kindOrPort) << 8)
#define LAST_SLOT_LEFT                                                                                       \
    EVENT_LEFT(g_eventSlots[11].port == g_eventSlots[eventSlot].port ? g_eventSlots[11].eventKind : g_eventSlots[11].port)

/* FUNCTION: HST 0x0001300F */
void RollEventSlot(char eventSlot)
{
    int roll;
    char found;
    char conflicts;
    int i;
    char choice;

    found = 0;
    g_eventSlots[eventSlot].secondEventType = -1;
    roll = RandomBelow(100);
    if (roll < 60) {
        g_eventSlots[eventSlot].eventKind = 0;
        HW_LEAVE(g_leftCrewTotal, 5 * eventSlot);
    } else if (roll < 64) {
        g_eventSlots[eventSlot].eventKind = 1;
        g_eventSlots[eventSlot].port = RandomBelow(8);
        while (g_eventSlots[eventSlot].port == 5)
            g_eventSlots[eventSlot].port = RandomBelow(8);
        while (!found) {
            switch (RandomBelow(8)) {
            case 0:
                if (g_eventSlots[eventSlot].port == 1 || g_eventSlots[eventSlot].port == 4) {
                    g_eventSlots[eventSlot].eventType = 0;
                    found = 1;
                }
                break;
            case 1:
                if (g_eventSlots[eventSlot].port == 0 || g_eventSlots[eventSlot].port == 7 ||
                    g_eventSlots[eventSlot].port == 2) {
                    g_eventSlots[eventSlot].eventType = 1;
                    found = 1;
                }
                break;
            case 2:
                if (g_eventSlots[eventSlot].port == 1) {
                    g_eventSlots[eventSlot].eventType = 2;
                    found = 1;
                }
                break;
            case 3:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 3;
                    found = 1;
                }
                break;
            case 4:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 0) {
                    g_eventSlots[eventSlot].eventType = 5;
                    found = 1;
                }
                break;
            case 5:
                if (g_eventSlots[eventSlot].port == 0) {
                    g_eventSlots[eventSlot].eventType = 0xe;
                    found = 1;
                }
                break;
            case 6:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 0xb;
                    found = 1;
                }
                break;
            case 7:
                if (g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 0xd;
                    found = 1;
                }
                break;
            }
        }
        conflicts = 0;
        for (i = 0; i < 12; i++) {
            if (g_eventSlots[i].port == g_eventSlots[eventSlot].port && g_eventSlots[i].eventKind > 0 &&
                g_eventSlots[i].eventKind < 5 && i != eventSlot) {
                conflicts++;
            }
        }
        HW_LEAVE(g_leftCrewTotal, LAST_SLOT_LEFT);
        if (conflicts > 0)
            g_eventSlots[eventSlot].eventKind = 0;
    } else if (roll < 67) {
        g_eventSlots[eventSlot].eventKind = 2;
        g_eventSlots[eventSlot].port = RandomBelow(8);
        while (g_eventSlots[eventSlot].port == 5)
            g_eventSlots[eventSlot].port = RandomBelow(8);
        while (!found) {
            switch (RandomBelow(8)) {
            case 0:
                if (g_eventSlots[eventSlot].port == 1 || g_eventSlots[eventSlot].port == 4) {
                    g_eventSlots[eventSlot].eventType = 0;
                    found = 1;
                }
                break;
            case 1:
                if (g_eventSlots[eventSlot].port == 0 || g_eventSlots[eventSlot].port == 7 ||
                    g_eventSlots[eventSlot].port == 2) {
                    g_eventSlots[eventSlot].eventType = 1;
                    found = 1;
                }
                break;
            case 2:
                if (g_eventSlots[eventSlot].port == 1) {
                    g_eventSlots[eventSlot].eventType = 2;
                    found = 1;
                }
                break;
            case 3:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 3;
                    found = 1;
                }
                break;
            case 4:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 0) {
                    g_eventSlots[eventSlot].eventType = 5;
                    found = 1;
                }
                break;
            case 5:
                if (g_eventSlots[eventSlot].port == 0) {
                    g_eventSlots[eventSlot].eventType = 0xe;
                    found = 1;
                }
                break;
            case 6:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 0xb;
                    found = 1;
                }
                break;
            case 7:
                if (g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 0xd;
                    found = 1;
                }
                break;
            }
        }
        conflicts = 0;
        for (i = 0; i < 12; i++) {
            if (g_eventSlots[i].port == g_eventSlots[eventSlot].port && g_eventSlots[i].eventKind > 0 &&
                g_eventSlots[i].eventKind < 5 && i != eventSlot) {
                conflicts++;
            }
        }
        HW_LEAVE(g_leftCrewTotal, LAST_SLOT_LEFT);
        if (conflicts > 0)
            g_eventSlots[eventSlot].eventKind = 0;
    } else if (roll < 70) {
        g_eventSlots[eventSlot].eventKind = 3;
        g_eventSlots[eventSlot].port = RandomBelow(8);
        while (g_eventSlots[eventSlot].port == 5)
            g_eventSlots[eventSlot].port = RandomBelow(8);
        while (!found) {
            switch (RandomBelow(8)) {
            case 0:
                if (g_eventSlots[eventSlot].port == 1 || g_eventSlots[eventSlot].port == 4) {
                    g_eventSlots[eventSlot].eventType = 0;
                    found = 1;
                }
                break;
            case 1:
                if (g_eventSlots[eventSlot].port == 0 || g_eventSlots[eventSlot].port == 7 ||
                    g_eventSlots[eventSlot].port == 2) {
                    g_eventSlots[eventSlot].eventType = 1;
                    found = 1;
                }
                break;
            case 2:
                if (g_eventSlots[eventSlot].port == 1) {
                    g_eventSlots[eventSlot].eventType = 2;
                    found = 1;
                }
                break;
            case 3:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 3;
                    found = 1;
                }
                break;
            case 4:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 0) {
                    g_eventSlots[eventSlot].eventType = 5;
                    found = 1;
                }
                break;
            case 5:
                if (g_eventSlots[eventSlot].port == 0) {
                    g_eventSlots[eventSlot].eventType = 0xe;
                    found = 1;
                }
                break;
            case 6:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 0xb;
                    found = 1;
                }
                break;
            case 7:
                if (g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 0xd;
                    found = 1;
                }
                break;
            }
        }
        conflicts = 0;
        for (i = 0; i < 12; i++) {
            if (g_eventSlots[i].port == g_eventSlots[eventSlot].port && g_eventSlots[i].eventKind > 0 &&
                g_eventSlots[i].eventKind < 5 && i != eventSlot) {
                conflicts++;
            }
        }
        HW_LEAVE(g_leftCrewTotal, LAST_SLOT_LEFT);
        if (conflicts > 0)
            g_eventSlots[eventSlot].eventKind = 0;
    } else if (roll < 80) {
        g_eventSlots[eventSlot].eventKind = 4;
        g_eventSlots[eventSlot].port = RandomBelow(8);
        while (g_eventSlots[eventSlot].port == 5)
            g_eventSlots[eventSlot].port = RandomBelow(8);
        while (!found) {
            switch (RandomBelow(8)) {
            case 0:
                if (g_eventSlots[eventSlot].port == 1 || g_eventSlots[eventSlot].port == 4) {
                    g_eventSlots[eventSlot].eventType = 0;
                    found = 1;
                }
                break;
            case 1:
                if (g_eventSlots[eventSlot].port == 0 || g_eventSlots[eventSlot].port == 7 ||
                    g_eventSlots[eventSlot].port == 2) {
                    g_eventSlots[eventSlot].eventType = 1;
                    found = 1;
                }
                break;
            case 2:
                if (g_eventSlots[eventSlot].port == 1) {
                    g_eventSlots[eventSlot].eventType = 2;
                    found = 1;
                }
                break;
            case 3:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 3;
                    found = 1;
                }
                break;
            case 4:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 0) {
                    g_eventSlots[eventSlot].eventType = 5;
                    found = 1;
                }
                break;
            case 5:
                if (g_eventSlots[eventSlot].port == 0) {
                    g_eventSlots[eventSlot].eventType = 0xe;
                    found = 1;
                }
                break;
            case 6:
                if (g_eventSlots[eventSlot].port == 6 || g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 0xb;
                    found = 1;
                }
                break;
            case 7:
                if (g_eventSlots[eventSlot].port == 3) {
                    g_eventSlots[eventSlot].eventType = 0xd;
                    found = 1;
                }
                break;
            }
        }
        conflicts = 0;
        for (i = 0; i < 12; i++) {
            if (g_eventSlots[i].port == g_eventSlots[eventSlot].port && g_eventSlots[i].eventKind > 0 &&
                g_eventSlots[i].eventKind < 5 && i != eventSlot) {
                conflicts++;
            }
        }
        HW_LEAVE(g_leftCrewTotal, LAST_SLOT_LEFT);
        if (conflicts > 0)
            g_eventSlots[eventSlot].eventKind = 0;
    } else if (roll < 90) {
        g_eventSlots[eventSlot].eventKind = 5;
        g_eventSlots[eventSlot].port = RandomBelow(62);
        while (g_eventSlots[eventSlot].port == 23 || g_eventSlots[eventSlot].port == 25 ||
               g_eventSlots[eventSlot].port == 61 || g_eventSlots[eventSlot].port == 27 ||
               g_eventSlots[eventSlot].port == 60) {
            g_eventSlots[eventSlot].port = RandomBelow(62);
        }
        if (g_ports[g_eventSlots[eventSlot].port].sizeLevelUnk > 5)
            g_eventSlots[eventSlot].eventKind = 0;
        else
            g_eventSlots[eventSlot].eventType = 0x63;
        conflicts = 0;
        for (i = 0; i < 12; i++) {
            if (g_eventSlots[i].port == g_eventSlots[eventSlot].port && g_eventSlots[i].eventKind > 4 &&
                i != eventSlot) {
                conflicts++;
            }
        }
        HW_LEAVE(g_leftCrewTotal, EVENT_LEFT(g_eventSlots[11].port));
        if (conflicts > 0)
            g_eventSlots[eventSlot].eventKind = 0;
    } else if (roll < 100) {
        g_eventSlots[eventSlot].eventKind = 6;
        g_eventSlots[eventSlot].port = RandomBelow(62);
        while (g_eventSlots[eventSlot].port == 23 || g_eventSlots[eventSlot].port == 25 ||
               g_eventSlots[eventSlot].port == 61 || g_eventSlots[eventSlot].port == 27 ||
               g_eventSlots[eventSlot].port == 60 ||
               g_ports[g_eventSlots[eventSlot].port].sizeUnk == 5) {
            g_eventSlots[eventSlot].port = RandomBelow(62);
        }
        g_eventSlots[eventSlot].eventType = 0x63;
        conflicts = 0;
        for (i = 0; i < 12; i++) {
            if (g_eventSlots[i].port == g_eventSlots[eventSlot].port && g_eventSlots[i].eventKind > 0 &&
                g_eventSlots[i].eventKind < 5 && i != eventSlot) {
                conflicts++;
            }
        }
        if (conflicts > 0)
            g_eventSlots[eventSlot].eventKind = 0;
        /* i is the port from here on */
        i = g_eventSlots[eventSlot].port;
        if (g_eventSlots[eventSlot].eventKind != 0) {
            choice = 0;
            if (g_ports[i].neighbourCandidateUnk[0] > -1 &&
                GetNationRelation(g_ports[i].sizeUnk, g_ports[g_ports[i].neighbourCandidateUnk[0]].sizeUnk) == 1) {
                choice = 1;
            } else if (g_ports[i].neighbourCandidateUnk[1] > -1 &&
                       GetNationRelation(g_ports[i].sizeUnk,
                                         g_ports[g_ports[i].neighbourCandidateUnk[1]].sizeUnk) == 1) {
                choice = 2;
            } else if (g_ports[i].neighbourCandidateUnk[2] > -1 &&
                       GetNationRelation(g_ports[i].sizeUnk,
                                         g_ports[g_ports[i].neighbourCandidateUnk[2]].sizeUnk) == 1) {
                choice = 3;
            }
            if (choice > 0) {
                switch (choice) {
                case 1:
                    g_ports[i].neighbourPort = g_ports[i].neighbourCandidateUnk[0];
                    break;
                case 2:
                    g_ports[i].neighbourPort = g_ports[i].neighbourCandidateUnk[1];
                    break;
                case 3:
                    g_ports[i].neighbourPort = g_ports[i].neighbourCandidateUnk[2];
                    break;
                }
            } else {
                g_eventSlots[eventSlot].eventKind = 0;
            }
        }
        HW_LEAVE(g_leftCrewTotal, g_eventSlots[eventSlot].eventKind == 0 ? eventSlot : g_ports[i].neighbourPort);
    }
    choice = RandomBelow(4);
    g_eventSlots[eventSlot].countdown = choice + 3;
}

/* The goods of one port: stock falls by 12 percent of its base, price rises by 25 percent (first pass). */
#define REGION_GOOD(port, g)                                                                                   \
    g_ports[port].goodStock[g] -= g_ports[port].goodStockBase[g] * 0.12;                                      \
    g_ports[port].goodPrice[g] += g_ports[port].goodPriceBase[g] * 0.25

/* The same goods of the other regions: stock falls by 8 percent, price rises by 12 percent (second pass). */
#define SPREAD_GOOD(port, g)                                                                                   \
    g_ports[port].goodStock[g] -= g_ports[port].goodStockBase[g] * 0.08;                                      \
    g_ports[port].goodPrice[g] += g_ports[port].goodPriceBase[g] * 0.12

/* FUNCTION: HST 0x00013B0F */
void ApplyRegionShortage(char eventSlot)
{
    char region;
    char i;
    char k;
    char count;
    char spreadRegion;
    char j;

    HW_LEAVE(g_leftCrewTotal, 0x127F);          /* the x87 control word that __chp pushes */
    count = 1;
    region = g_eventSlots[eventSlot].port;
    for (i = 0; i < 14; i++) {
        if (g_regionPortTable[region][i] == 0x63)
            break;
        if (g_eventSlots[eventSlot].secondEventType != -1)
            count = 2;
        for (k = 0; k < count; k++) {
            char type;

            if (k == 0)
                type = g_eventSlots[eventSlot].eventType;
            else
                type = g_eventSlots[eventSlot].secondEventType;
            switch (type) {
            case 0:
                REGION_GOOD(g_regionPortTable[region][i], 0);
                break;
            case 1:
                REGION_GOOD(g_regionPortTable[region][i], 1);
                break;
            case 2:
                REGION_GOOD(g_regionPortTable[region][i], 2);
                break;
            case 3:
                REGION_GOOD(g_regionPortTable[region][i], 3);
                break;
            case 5:
                REGION_GOOD(g_regionPortTable[region][i], 5);
                break;
            case 14:
                REGION_GOOD(g_regionPortTable[region][i], 14);
                break;
            case 11:
                REGION_GOOD(g_regionPortTable[region][i], 11);
                break;
            case 13:
                REGION_GOOD(g_regionPortTable[region][i], 13);
                break;
            }
        }
    }
    for (k = 0; k < 2; k++) {
        if (k == 1 && g_eventSlots[eventSlot].secondEventType == -1)
            return;
        /* i holds the event type from here on */
        if (k == 0)
            i = g_eventSlots[eventSlot].eventType;
        else
            i = g_eventSlots[eventSlot].secondEventType;
        if (g_regionSpreadFlags[region][i] == 0)
            continue;
        for (spreadRegion = 0; spreadRegion < 8; spreadRegion++) {
            if (spreadRegion == region)
                continue;
            for (j = 0; j < 14; j++) {
                if (g_regionPortTable[spreadRegion][j] == 0x63)
                    break;
                switch (i) {
                case 0:
                    SPREAD_GOOD(g_regionPortTable[spreadRegion][j], 0);
                    break;
                case 1:
                    SPREAD_GOOD(g_regionPortTable[spreadRegion][j], 1);
                    break;
                case 2:
                    SPREAD_GOOD(g_regionPortTable[spreadRegion][j], 2);
                    break;
                case 3:
                    SPREAD_GOOD(g_regionPortTable[spreadRegion][j], 3);
                    break;
                case 4:
                    SPREAD_GOOD(g_regionPortTable[spreadRegion][j], 5);
                    break;
                case 5:
                    SPREAD_GOOD(g_regionPortTable[spreadRegion][j], 14);
                    break;
                case 6:
                    SPREAD_GOOD(g_regionPortTable[spreadRegion][j], 11);
                    break;
                case 7:
                    SPREAD_GOOD(g_regionPortTable[spreadRegion][j], 13);
                    break;
                }
            }
        }
    }
}
