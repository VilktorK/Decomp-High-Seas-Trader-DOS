/* Part p762A0 of the Miles library (AIL 3.01), unit m762A0: the sequence memory lock, the MIDI output queue
 * (MssGetMidiMessageSize, MssFlushMidiBuffer, MssQueueMidiMessage, MssSendMidiBlock), the variable-length reader,
 * the byte swap, the XMID sequence finder and the channel value lookup.
 */

#include <string.h>

#include "miles/miles.h"
#include "platform/disk.h"

/* FUNCTION: HST 0x000762A0 */
void MssLockSequenceMemory(void)
{
    if (g_sequenceLocked == 0) {
        MssLockLinearRange(MssLockSequenceMemory, MssUnlockDriverMemory);
        MssLockMemory(g_gtlFilenamePrefix, 0x80);
        MssLockMemory(&g_sequenceServiceBusy, 4);
        MssLockMemory(&g_currentSequence, 4);
        MssLockMemory(&g_noteSlot, 4);
        MssLockMemory(&g_sequencesLeft, 4);
        MssLockMemory(&g_trackEnded, 4);
        MssLockMemory(&g_sequenceTickPeriodUnk, 4);
        MssLockMemory(&g_metaValueUnk, 4);
        MssLockMemory(&g_eventChannel, 4);
        MssLockMemory(&g_eventStatus, 4);
        MssLockMemory(&g_metaType, 4);
        MssLockMemory(&g_eventLength, 4);
        MssLockMemory(&g_sysexCursor, 4);
        g_sequenceLocked = 1;
    }
}

/* FUNCTION: HST 0x000763A0 */
int __cdecl MssGetMidiMessageSize(int status)
{
    switch (status & 0xf0) {
    case 0x80:
    case 0x90:
    case 0xa0:
    case 0xb0:
    case 0xe0:
        return 3;
    case 0xc0:
    case 0xd0:
        return 2;
    }
    return 0;
}

/* FUNCTION: HST 0x00076400 */
void __cdecl MssFlushMidiBuffer(MdiDriver *driver)
{
    DriverRegs regs;

    if (driver->queuedMessageCount > 0) {
        regs.cx = driver->queuedMessageCount;
        AIL_call_driver(driver->driver, 0x502, &regs, 0);
        driver->queuedMessageCount = 0;
        driver->queuedByteCount = 0;
    }
}

/* FUNCTION: HST 0x00076450 */
void __cdecl MssQueueMidiMessage(MdiDriver *driver, int status, int data1, int data2)
{
    int size;

    size = MssGetMidiMessageSize(status);
    if (size + driver->queuedByteCount > 0x200u)
        MssFlushMidiBuffer(driver);
    (driver->outputBuffer + 0x100)[driver->queuedByteCount++] = status & 0xff;
    (driver->outputBuffer + 0x100)[driver->queuedByteCount++] = data1 & 0xff;
    if (size == 3)
        (driver->outputBuffer + 0x100)[driver->queuedByteCount++] = data2 & 0xff;
    driver->queuedMessageCount++;
}

/* FUNCTION: HST 0x00076570 */
void __cdecl MssSendMidiBlock(MdiDriver *driver, char *data, unsigned int length)
{
    MssFlushMidiBuffer(driver);
    memmove(driver->outputBuffer + 0x100, data, length > 0x200 ? 0x200 : length);
    driver->queuedMessageCount++;
    MssFlushMidiBuffer(driver);
}

/* `byte` and `value` are unsigned int: a 32-bit `byte` is loaded with `xor` and `mov bl`, as the original does (an
 * unsigned char byte gives movzx and another register). The cursor is updated after the value, as the original does. */
/* FUNCTION: HST 0x00076630 */
unsigned int __cdecl MssReadVarLen(unsigned char **cursor)
{
    unsigned char *p;
    unsigned int value, byte;
    int count;

    count = 4;
    value = 0;
    do {
        p = *cursor;
        byte = *p;
        value = value << 7 | (byte & 0x7f);
        *cursor = p + 1;
        if ((byte & 0x80) == 0)
            return value;
        count--;
    } while (count != 0);
    return value;
}

/* FUNCTION: HST 0x00076660 */
unsigned int __cdecl MssByteSwap32(unsigned int value)
{
    return ((value & 0xff) << 24) + ((value & 0xff00) << 8) + ((value & 0xff0000) >> 8) + ((value & 0xff000000) >> 24);
}

/* FUNCTION: HST 0x000766A0 */
char *__cdecl MssFindXmidSequence(char *data, int sequenceNum)
{
    char *end;
    unsigned int offset;

    offset = 0;
    do {
        data = data + offset;
        if (strncmp(data, "FORM", 4) != 0 && strncmp(data, "CAT ", 4) != 0)
            return NULL;
        offset = MssByteSwap32(DISK_LE32(*(unsigned int *)(data + 4))) + 8;
    } while (strncmp(data + 8, "XMID", 4) != 0);
    if (strncmp(data, "FORM", 4) == 0) {
        if (sequenceNum == 0)
            return data;
        return NULL;
    }
    end = data + offset;
    data = data + 0xc;
    while (data < end) {
        if (strncmp(data + 8, "XMID", 4) == 0) {
            sequenceNum--;
            if (sequenceNum == -1)
                return data;
        }
        data = data + (MssByteSwap32(DISK_LE32(*(unsigned int *)(data + 4))) + 8);
    }
    return NULL;
}

/* The status is switched first, with the cases 0xC0, 0xE0 and 0xB0 in that order, then the controller. The controller
 * cases are in the order of their bodies in the original (Watcom's compare tree depends on it). Rows 9 to 12 and 16 are
 * indexed through channelState, the others through row. */
/* FUNCTION: HST 0x000767C0 */
int __cdecl MssGetChannelValue(int *channelState, int status, int controller)
{
    int channel, kind, *row;

    kind = status & 0xf0;
    channel = status & 0xf;
    row = channelState + channel;
    switch (kind) {
    case 0xc0:
        return row[0];
    case 0xe0:
        return (row[0x20] << 7) | row[0x10];
    case 0xb0:
        switch (controller) {
        case 0x6e: return row[0x30];
        case 0x6f: return row[0x40];
        case 0x70: return row[0x50];
        case 0x72: return row[0x60];
        case 0x73: return row[0x70];
        case 0x77: return row[0x80];
        case 0x01: return channelState[channel + 0x240 / 4];
        case 0x07: return channelState[channel + 0x280 / 4];
        case 0x0a: return channelState[channel + 0x2c0 / 4];
        case 0x0b: return channelState[channel + 0x300 / 4];
        case 0x40: return row[0x340 / 4];
        case 0x5b: return row[0x380 / 4];
        case 0x5d: return row[0x3c0 / 4];
        case 0x06: return channelState[channel + 0x400 / 4];
        }
        return -1;
    }
    return -1;
}
