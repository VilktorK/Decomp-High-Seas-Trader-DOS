/* Part p79000 of the Miles library (AIL 3.01), unit m762A0: the channels of a MIDI driver (lock, release and map
 * a channel, true channel), the channel messages and sysex messages that the driver queues, the controller state of
 * the wave synthesizer, the voice lookups of its patches, the pitch and volume of its voices, and the create and
 * destroy calls of the synthesizer. The records are in miles.h.
 */
#include <string.h>

#include "miles/miles.h"

/* The rows of channelTable in the wave synthesizer record are the controller tables of MssStoreChannelState: row k is at
 * 0x14 + 0x40 * k. */
enum {
    ROW_PROGRAM,        /* 0x14  program change */
    ROW_BEND_LOW,       /* 0x54  pitch bend, low byte */
    ROW_BEND_HIGH,      /* 0x94  pitch bend, high byte */
    ROW_CTRL110,        /* 0xD4 */
    ROW_CTRL111,        /* 0x114 */
    ROW_CTRL112,        /* 0x154 */
    ROW_CTRL114,        /* 0x194 the bank of a program change */
    ROW_CTRL115,        /* 0x1D4 */
    ROW_CTRL119,        /* 0x214 */
    ROW_CTRL1,          /* 0x254 modulation */
    ROW_CTRL7,          /* 0x294 volume */
    ROW_CTRL10,         /* 0x2D4 pan */
    ROW_CTRL11,         /* 0x314 expression */
    ROW_CTRL64,         /* 0x354 sustain */
    ROW_CTRL91,         /* 0x394 */
    ROW_CTRL93,         /* 0x3D4 */
    ROW_CTRL6,          /* 0x414 pitch bend range (data entry) */
    ROW_COUNT
};

/* FUNCTION: HST 0x00079000 */
int __cdecl MssLockChannel(MdiDriver *driver)
{
    int channel;
    int count;
    int k;
    Sequence *sequence;

    channel = -1;
    count = 0x7fffffff;
    driver->holdCount++;
    for (k = 8; k >= 1; k--) {
        if (k != 9 && driver->channelState[k] != 1 && driver->channelState[k] != 2 && driver->channelNotes[k] < count) {
            count = driver->channelNotes[k];
            channel = k;
        }
    }
    if (channel == -1) {
        for (k = 8; k >= 1; k--) {
            if (k != 9 && driver->channelState[k] != 1 && driver->channelNotes[k] < count) {
                count = driver->channelNotes[k];
                channel = k;
            }
        }
    }
    if (channel == -1) {
        driver->holdCount--;
        return 0;
    }
    MssQueueMidiMessage(driver, channel | 0xb0, 0x40, 0);
    count = driver->sequenceCount;
    for (sequence = driver->sequences; count != 0; sequence++) {
        if (sequence->state != 1) {
            for (k = 0; 32 > k; k++) {
                if (sequence->noteChannel[k] != -1 && channel == sequence->channelMap[sequence->noteChannel[k]]) {
                    MssSendSequenceMessage(sequence, sequence->noteChannel[k] | 0x80, sequence->noteNumber[k], 0, 0);
                    sequence->noteChannel[k] = -1;
                }
            }
        }
        count--;
    }
    driver->channelOwner[channel] = NULL;
    driver->savedState[channel] = driver->channelState[channel];
    driver->channelState[channel] = 1;
    driver->restoreSequence[channel] = driver->lastSender[channel];
    driver->holdCount--;
    return channel + 1;
}

/* FUNCTION: HST 0x000791A0 */
void __cdecl MssReleaseChannel(MdiDriver *driver, int channel)
{
    int index, count, k;
    Sequence *sequence;

    index = channel - 1;
    if (driver->channelState[index] == 1) {
        driver->holdCount++;
        driver->channelState[index] = driver->savedState[index];
        driver->lastSender[index] = driver->restoreSequence[index];
        MssQueueMidiMessage(driver, index | 0xb0, 0x40, 0);
        count = driver->sequenceCount;
        sequence = driver->sequences;
        while (count != 0) {
            if (sequence->state != 1) {
                k = 0;
                while (k < 32) {
                    if (sequence->noteChannel[k] != -1 && sequence->channelMap[sequence->noteChannel[k]] == index) {
                        MssSendSequenceMessage(sequence, sequence->noteChannel[k] | 0x80, sequence->noteNumber[k], 0, 0);
                        sequence->noteChannel[k] = -1;
                    }
                    k++;
                }
            }
            count--;
            sequence++;
        }
        if (driver->restoreSequence[index] != NULL && driver->restoreSequence[index]->state != 1)
            MssRestoreChannelState(driver->restoreSequence[index], index);
        driver->holdCount--;
    }
}

/* FUNCTION: HST 0x000792D0 */
void __cdecl MssMapSequenceChannel(Sequence *sequence, int sequenceChannel, int driverChannel)
{
    if (sequence != NULL) {
        sequence->channelMap[sequenceChannel - 1] = driverChannel - 1;
        if (sequence->driver->channelState[driverChannel - 1] == 1 && sequence != sequence->driver->channelOwner[driverChannel - 1])
            sequence->driver->channelOwner[driverChannel - 1] = sequence;
    }
}

/* FUNCTION: HST 0x00079310 */
int __cdecl MssTrueSequenceChannel(Sequence *sequence, int sequenceChannel)
{
    if (sequence == NULL)
        return 0;
    return sequence->channelMap[sequenceChannel - 1] + 1;
}

/* FUNCTION: HST 0x00079330 */
void __cdecl MssSendChannelVoiceMessage(MdiDriver *driver, Sequence *sequence, int status, int data1, int data2)
{
    DriverRegs regs;

    driver->holdCount++;
    if (sequence == NULL) {
        if (driver->eventCallback == NULL || driver->eventCallback(driver, NULL, status, data1, data2) == 0)
            MssQueueMidiMessage(driver, status, data1, data2);
    } else {
        MssSendSequenceMessage(sequence, status, data1, data2, 0);
    }
    if (driver->queuedMessageCount > 0) {
        regs.cx = (unsigned short)driver->queuedMessageCount;
        AIL_call_driver(driver->driver, 0x502, &regs, 0);
        driver->queuedMessageCount = 0;
        driver->queuedByteCount = 0;
    }
    driver->holdCount--;
}

/* FUNCTION: HST 0x000793E0 */
/* The copy is the driver under another name: declared first and assigned after the read call, it takes its own
 * register, so the second flush pushes it (the first flush pushes the driver). */
void __cdecl MssSendSysexMessage(MdiDriver *driver, void *sysexMessage)
{
    unsigned char *cursor;
    unsigned int length;

    driver->holdCount++;
    cursor = (unsigned char *)sysexMessage + 1;
    length = MssReadVarLen(&cursor);
    length = (cursor - (unsigned char *)sysexMessage) + length;
    MssSendMidiBlock(driver, sysexMessage, length);
    driver->holdCount--;
}

/* FUNCTION: HST 0x00079470 */
/* The unlock partner of MssLockSequenceMemory (p75680). */
void MssUnlockDriverMemory(void)
{
    if (g_sequenceLocked != 0) {
        MssUnlockLinearRange(MssLockSequenceMemory, MssUnlockDriverMemory);
        MssUnlockMemory(g_gtlFilenamePrefix, 0x80);
        MssUnlockMemory(&g_sequenceServiceBusy, 4);
        MssUnlockMemory(&g_currentSequence, 4);
        MssUnlockMemory(&g_noteSlot, 4);
        MssUnlockMemory(&g_sequencesLeft, 4);
        MssUnlockMemory(&g_trackEnded, 4);
        MssUnlockMemory(&g_sequenceTickPeriodUnk, 4);
        MssUnlockMemory(&g_metaValueUnk, 4);
        MssUnlockMemory(&g_eventChannel, 4);
        MssUnlockMemory(&g_eventStatus, 4);
        MssUnlockMemory(&g_metaType, 4);
        MssUnlockMemory(&g_eventLength, 4);
        MssUnlockMemory(&g_sysexCursor, 4);
        g_sequenceLocked = 0;
    }
}
