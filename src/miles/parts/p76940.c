/* Part p76940 of the Miles library (AIL 3.01): the MIDI channel state of a sequence, the sending of a sequence
 * message with its XMIDI controllers, the release of the sounding notes, and the reset and service of the sequences
 * of an MDI driver. The header of the unit is miles/miles.h, which declares the functions and variables of this part.
 *
 * The channel state of a sequence is the 17 x 16 int array Sequence.channelState (+0xD0). Row r of the array is the
 * 0x40 bytes at channelState + r * 16 ints; the column is the MIDI channel 0 to 15.
 */
#include <string.h>

#include "miles/miles.h"

/* The io block of a driver as MssSetDriverIo reads it: the first four values are words (signed when they are compared),
 * the other four are ints. The same 24 bytes are the io block of the driver image (DriverImage.ioBlock at +0x16) and
 * the default table of the driver (the table at the far pointer of DriverImage.tableFarPointer). */
typedef struct DriverIoWords {
    short words[4];
    int ints[4];
} DriverIoWords;

/* FUNCTION: HST 0x00076940 */
void __cdecl MssSaveChannelState(int *channelState, int statusChannel, int data1, int data2)
{
    int channel;
    int status;
    int *slot;

    status = statusChannel & 0xf0;
    channel = statusChannel & 0xf;
    slot = channelState + channel;
    switch (status) {
    case 0xc0:
        slot[0] = (unsigned char)data1;
        break;
    case 0xe0:
        slot[0x40 / 4] = (unsigned char)data1;
        slot[0x80 / 4] = (unsigned char)data2;
        break;
    case 0xb0:
        /* Row r of channelState is the 16 ints at channelState + r * 16. The stores through slot are rows 3 to 8 and
         * 13 to 15; the stores through channelState[channel + ...] (the index again) are rows 9 to 12 and 16. The case
         * order is the original's emission order: Watcom emits the bodies in source order. */
        switch (data1) {
        case 0x6e: slot[0x0c0 / 4] = (unsigned char)data2; break;
        case 0x6f: slot[0x100 / 4] = (unsigned char)data2; break;
        case 0x70: slot[0x140 / 4] = (unsigned char)data2; break;
        case 0x72: slot[0x180 / 4] = (unsigned char)data2; break;
        case 0x73: slot[0x1c0 / 4] = (unsigned char)data2; break;
        case 0x77: slot[0x200 / 4] = (unsigned char)data2; break;
        case 0x01: channelState[channel + 0x240 / 4] = (unsigned char)data2; break;
        case 0x07: channelState[channel + 0x280 / 4] = (unsigned char)data2; break;
        case 0x0a: channelState[channel + 0x2c0 / 4] = (unsigned char)data2; break;
        case 0x0b: channelState[channel + 0x300 / 4] = (unsigned char)data2; break;
        case 0x40: slot[0x340 / 4] = (unsigned char)data2; break;
        case 0x5b: slot[0x380 / 4] = (unsigned char)data2; break;
        case 0x5d: slot[0x3c0 / 4] = (unsigned char)data2; break;
        case 0x06: channelState[channel + 0x400 / 4] = (unsigned char)data2; break;
        }
        break;
    }
}

/* FUNCTION: HST 0x00076B00 */
void __cdecl MssSendSequenceMessage(Sequence *sequence, int statusChannel, int data1, int data2, int fromTrack)
{
    int driverChannel;
    MdiDriver *driver;
    int status;
    int channel;
    int locked;
    int k;

    driver = sequence->driver;
    status = statusChannel & 0xf0;
    channel = statusChannel & 0xf;
    driverChannel = sequence->channelMap[channel];
    if (status == 0xb0 || status == 0xc0 || status == 0xe0)
        MssSaveChannelState(sequence->channelState[0], status | channel, data1, data2);
    if (status == 0xb0) {
        if (fromTrack != 0 && sequence->channelState[7][channel] != -1) {
            data2 = sequence->channelState[7][channel];
            sequence->channelState[7][channel] = -1;
        }
        switch (data1) {
        case 0x73:
            sequence->channelState[7][channel] = ((unsigned char *)sequence->icaArray)[data2];
            break;
        case 0x6c:
            if (sequence->prefixCallback != NULL)
                sequence->channelState[7][channel] = (*sequence->prefixCallback)(sequence, channel, data2);
            break;
        case 0x06:
            MssSendSequenceMessage(sequence, channel | 0xb0, 0x64, 0, 0);
            MssSendSequenceMessage(sequence, channel | 0xb0, 0x65, 0, 0);
            MssSendSequenceMessage(sequence, channel | 0xb0, 0x26, 0, 0);
            break;
        case 0x07:
            data2 = sequence->volume * data2 / 127;
            if (data2 > 127)
                data2 = 127;
            if (data2 < 0)
                data2 = 0;
            break;
        case 0x76:
            sequence->beatInMeasure = 0;
            sequence->beatAccum = 0;
            sequence->measure = 0;
            sequence->beatAccum = sequence->beatAccum - sequence->tickStep;
            return;
        case 0x77:
            if (sequence->triggerCallback != NULL)
                sequence->triggerCallback(sequence, channel, data2);
            return;
        case 0x74:
            k = 0;
            while (k < 4 && sequence->loopCounts[k] != -1)
                k++;
            if (k == 4)
                return;
            sequence->loopCounts[k] = data2;
            sequence->loopReturn[k] = sequence->nextEvent;
            return;
        case 0x75:
            if (data2 < 0x40)
                return;
            k = 3;
            while (k >= 0 && sequence->loopCounts[k] == -1)
                k--;
            if (k == -1)
                return;
            if (sequence->loopCounts[k] == 0) {
                sequence->nextEvent = sequence->loopReturn[k];
                return;
            }
            sequence->loopCounts[k]--;
            if (sequence->loopCounts[k] != 0) {
                sequence->nextEvent = sequence->loopReturn[k];
                return;
            }
            sequence->loopCounts[k] = -1;
            return;
        case 0x6d:
            AIL_branch_index(sequence, data2);
            return;
        case 0x6f:
            if (driver->channelState[driverChannel] == 1)
                return;
            if (data2 < 0x40) {
                driver->channelState[driverChannel] = 0;
                return;
            }
            driver->channelState[driverChannel] = 2;
            return;
        case 0x6e:
            if (data2 >= 0x40) {
                if (driver->channelState[driverChannel] == 1)
                    return;
                locked = AIL_lock_channel(driver);
                if (locked == 0)
                    return;
                AIL_map_sequence_channel(sequence, channel + 1, locked);
                driver->channelOwner[locked - 1] = sequence;
            } else {
                if (driver->channelState[driverChannel] != 1)
                    return;
                MssReleaseChannelNotes(sequence, channel);
                AIL_release_channel(driver, driverChannel + 1);
                AIL_map_sequence_channel(sequence, channel + 1, channel + 1);
            }
            return;
        }
    }
    if (driver->channelState[driverChannel] == 1 && sequence != driver->channelOwner[driverChannel])
        return;
    if (status == 0x90)
        driver->channelNotes[driverChannel]++;
    else if (status == 0x80)
        driver->channelNotes[driverChannel]--;
    driver->lastSender[driverChannel] = sequence;
    if (driver->eventCallback != NULL) {
        if (driver->eventCallback(driver, sequence, status | driverChannel, data1, data2) != 0)
            return;
    }
    MssQueueMidiMessage(driver, status | driverChannel, data1, data2);
}

/* FUNCTION: HST 0x00076F50 */
void __cdecl MssReleaseSequenceNotes(Sequence *sequence)
{
    int i;
    int sent;
    int channel;

    sent = 0;
    /* a while loop, not a for: the for form is 3 bytes short of the original (loop tail, 0x76F9D); cause not known */
    i = 0;
    while (i < 32) {
        channel = sequence->noteChannel[i];
        if (channel != -1) {
            sent++;
            MssSendSequenceMessage(sequence, channel | 0x80, sequence->noteNumber[i], 0, 0);
            sequence->noteChannel[i] = -1;
        }
        i++;
    }
    sequence->noteCount = 0;
    MssFlushMidiBuffer(sequence->driver);
    if (sent != 0 && MssGetInterruptDepth() == 0)
        AIL_delay(3);
}

/* FUNCTION: HST 0x00077020 */
void __cdecl MssReleaseChannelNotes(Sequence *sequence, int channel)
{
    int i;

    /* a while loop, not a for: the for form loads the channel into EDX and has no join pad (0x77041, 0x77073); cause not known */
    i = 0;
    while (i < 32) {
        if (sequence->noteChannel[i] == channel) {
            MssSendSequenceMessage(sequence, sequence->noteChannel[i] | 0x80, sequence->noteNumber[i], 0, 0);
            sequence->noteChannel[i] = -1;
        }
        i++;
    }
    MssFlushMidiBuffer(sequence->driver);
}

/* FUNCTION: HST 0x000770D0 */
void __cdecl MssRestoreChannelState(Sequence *sequence, int channel)
{
    if (sequence->channelState[6][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 0x72, sequence->channelState[6][channel], 0);
    if (sequence->channelState[0][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xc0, sequence->channelState[0][channel], 0, 0);
    if (sequence->channelState[2][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xe0, sequence->channelState[1][channel], sequence->channelState[2][channel], 0);
    if (sequence->channelState[4][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 0x6f, sequence->channelState[4][channel], 0);
    if (sequence->channelState[5][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 0x70, sequence->channelState[5][channel], 0);
    if (sequence->channelState[9][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 1, sequence->channelState[9][channel], 0);
    if (sequence->channelState[10][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 7, sequence->channelState[10][channel], 0);
    if (sequence->channelState[11][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 0xa, sequence->channelState[11][channel], 0);
    if (sequence->channelState[12][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 0xb, sequence->channelState[12][channel], 0);
    if (sequence->channelState[13][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 0x40, sequence->channelState[13][channel], 0);
    if (sequence->channelState[14][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 0x5b, sequence->channelState[14][channel], 0);
    if (sequence->channelState[15][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 0x5d, sequence->channelState[15][channel], 0);
    if (sequence->channelState[16][channel] != -1)
        MssSendSequenceMessage(sequence, channel | 0xb0, 6, sequence->channelState[16][channel], 0);
}

/* FUNCTION: HST 0x000772E0 */
void __cdecl MssResetSequence(Sequence *sequence)
{
    int i;

    for (i = 0; i < 16; i++)
        sequence->channelMap[i] = i;
    memset(sequence->channelState, -1, sizeof(sequence->channelState));
    i = 0;
    do {
        sequence->loopCounts[i] = -1;
        i++;
    } while (i < 4);
    i = 0;
    do {
        sequence->noteChannel[i] = -1;
        i++;
    } while (i < 32);
    sequence->noteCount = 0;
    sequence->ticksUntilNext = 0;
    sequence->beatInMeasure = 0;
    sequence->measure = -1;
    sequence->beatAccum = 0;
    sequence->tickStep = 0;
    sequence->beatsPerMeasure = 4;
    sequence->beatLength = 0x7a1200;
    sequence->passCount = 0;
    sequence->loopCount = 1;
}

/* FUNCTION: HST 0x00077390 */
void __cdecl MssRewindSequence(Sequence *sequence)
{
    MssResetSequence(sequence);
    sequence->nextEvent = sequence->trackStart + 8;
}

/* FUNCTION: HST 0x000773B0 */
void __cdecl MssApplyChannelVolumes(Sequence *sequence)
{
    int channel;

    /* a while loop, not a for: cause not known */
    channel = 0;
    while (channel < 16) {
        if (sequence->channelState[10][channel] != -1)
            MssSendSequenceMessage(sequence, channel | 0xb0, 7, sequence->channelState[10][channel], 0);
        channel++;
    }
}

/* FUNCTION: HST 0x000773F0 */
void __cdecl MssServiceSequences(MdiDriver *driver)
{
    if (driver->holdCount != 0 || g_sequenceServiceBusy != 0)
        return;
    g_sequencesLeft = driver->sequenceCount;
    g_sequenceServiceBusy = 1;
    g_currentSequence = driver->sequences;
    /* a guarded do loop: with a while loop passCount and the sequence loop step take other registers */
    if (g_sequencesLeft != 0) do {
        if (g_currentSequence->state == AIL_SEQUENCE_PLAYING) {
            g_trackEnded = 0;
            g_currentSequence->passCount++;
            g_currentSequence->tickAccum += g_currentSequence->tempo;
            while (g_currentSequence->tickAccum >= 100) {
                g_currentSequence->tickAccum -= 100;
                if (g_currentSequence->noteCount > 0) {
                    for (g_noteSlot = 0; g_noteSlot < 32; g_noteSlot++) {
                        if (g_currentSequence->noteChannel[g_noteSlot] != -1) {
                            /* += -1, here and on noteCount: the original adds the register that holds -1 (0x774BB) */
                            g_currentSequence->noteTimeLeft[g_noteSlot] += -1;
                            if (g_currentSequence->noteTimeLeft[g_noteSlot] <= 0) {
                                MssSendSequenceMessage(g_currentSequence,
                                                       g_currentSequence->noteChannel[g_noteSlot] | 0x80,
                                                       g_currentSequence->noteNumber[g_noteSlot], 0, 0);
                                g_currentSequence->noteChannel[g_noteSlot] = -1;
                                g_currentSequence->noteCount += -1;
                                if (g_currentSequence->noteCount == 0)
                                    break;
                            }
                        }
                    }
                }
                g_currentSequence->ticksUntilNext--;
                if (g_currentSequence->ticksUntilNext <= 0) {
                    while ((g_eventStatus = (unsigned char)*g_currentSequence->nextEvent) >= 0x80 && g_trackEnded == 0) {
                        switch (g_eventStatus) {
                        case 0xff:
                            g_metaType = (unsigned char)g_currentSequence->nextEvent[1];
                            g_currentSequence->nextEvent += 2;
                            g_eventLength = MssReadVarLen((unsigned char **)&g_currentSequence->nextEvent);
                            switch (g_metaType) {
                            case 0x2f:
                                g_trackEnded = 1;
                                if (g_currentSequence->loopCount == 0 || --g_currentSequence->loopCount != 0) {
                                    g_currentSequence->beatInMeasure = 0;
                                    g_currentSequence->measure = -1;
                                    g_currentSequence->beatAccum = 0;
                                    g_currentSequence->nextEvent = g_currentSequence->trackStart + 8;
                                } else {
                                    AIL_stop_sequence(g_currentSequence);
                                    g_currentSequence->state = AIL_SEQUENCE_DONE;
                                    if (g_currentSequence->sequenceCallback != NULL)
                                        g_currentSequence->sequenceCallback(g_currentSequence);
                                }
                                break;
                            case 0x51:
                                g_metaValueUnk = ((unsigned char)g_currentSequence->nextEvent[1] << 8)
                                                 + ((unsigned char)g_currentSequence->nextEvent[0] << 16)
                                                 + (unsigned char)g_currentSequence->nextEvent[2];
                                g_currentSequence->beatLength = g_metaValueUnk << 4;
                                break;
                            case 0x58:
                                g_currentSequence->beatsPerMeasure = (unsigned char)g_currentSequence->nextEvent[0];
                                g_metaValueUnk = (unsigned char)g_currentSequence->nextEvent[1] - 2;
                                g_sequenceTickPeriodUnk = 16000000 / g_timerHertz;
                                if (g_metaValueUnk < 0) {
                                    g_metaValueUnk = -g_metaValueUnk;
                                    g_currentSequence->tickStep = g_sequenceTickPeriodUnk >> g_metaValueUnk;
                                } else {
                                    g_currentSequence->tickStep = g_sequenceTickPeriodUnk << g_metaValueUnk;
                                }
                                g_currentSequence->beatAccum = 0;
                                g_currentSequence->beatInMeasure = 0;
                                g_currentSequence->beatAccum -= g_currentSequence->tickStep;
                                g_currentSequence->measure++;
                                break;
                            }
                            g_currentSequence->nextEvent += g_eventLength;
                            break;
                        case 0xf0:
                        case 0xf7:
                            g_sysexCursor = g_currentSequence->nextEvent + 1;
                            g_eventLength = MssReadVarLen((unsigned char **)&g_sysexCursor);
                            g_eventLength += g_sysexCursor - g_currentSequence->nextEvent;
                            MssSendMidiBlock(driver, g_currentSequence->nextEvent, g_eventLength);
                            g_currentSequence->nextEvent += g_eventLength;
                            break;
                        default:
                            g_eventChannel = g_eventStatus & 0xf;
                            g_eventStatus &= 0xf0;
                            MssSendSequenceMessage(g_currentSequence, (unsigned char)g_currentSequence->nextEvent[0],
                                                   (unsigned char)g_currentSequence->nextEvent[1],
                                                   (unsigned char)g_currentSequence->nextEvent[2], 1);
                            if (g_eventStatus != 0x90) {
                                g_currentSequence->nextEvent += MssGetMidiMessageSize(*g_currentSequence->nextEvent);
                            } else {
                                int freeSlot;

                                for (g_noteSlot = 0; g_noteSlot < 32; g_noteSlot++) {
                                    if (g_currentSequence->noteChannel[g_noteSlot] == -1)
                                        break;
                                }
                                if (g_noteSlot == 32) {
                                    strcpy(g_errorMessage, "Internal note queue overflow\n");
                                    AIL_stop_sequence(g_currentSequence);
                                    g_sequenceServiceBusy = 0;
                                    g_currentSequence->state = AIL_SEQUENCE_DONE;
                                    return;
                                }
                                freeSlot = g_noteSlot;
                                g_currentSequence->noteCount++;
                                g_currentSequence->noteChannel[freeSlot] = g_eventChannel;
                                g_currentSequence->noteNumber[freeSlot] = (unsigned char)g_currentSequence->nextEvent[1];
                                g_currentSequence->nextEvent += 3;
                                g_currentSequence->noteTimeLeft[g_noteSlot] = MssReadVarLen((unsigned char **)&g_currentSequence->nextEvent);
                            }
                            break;
                        }
                    }
                    if (g_trackEnded == 0)
                        g_currentSequence->ticksUntilNext = (unsigned char)*g_currentSequence->nextEvent++;
                }
                if (g_trackEnded == 0) {
                    g_currentSequence->beatAccum += g_currentSequence->tickStep;
                    if (g_currentSequence->beatAccum >= g_currentSequence->beatLength) {
                        g_currentSequence->beatAccum -= g_currentSequence->beatLength;
                        g_currentSequence->beatInMeasure++;
                        if (g_currentSequence->beatInMeasure >= g_currentSequence->beatsPerMeasure) {
                            g_currentSequence->beatInMeasure = 0;
                            g_currentSequence->measure++;
                        }
                    }
                }
            }
            if (g_trackEnded == 0) {
                if (g_currentSequence->volume != g_currentSequence->volumeTarget) {
                    g_currentSequence->volumeFadeAccum += g_currentSequence->driver->fadeStep;
                    while (g_currentSequence->volumeFadeAccum >= g_currentSequence->volumeFadeStep) {
                        g_currentSequence->volumeFadeAccum -= g_currentSequence->volumeFadeStep;
                        if (g_currentSequence->volumeTarget > g_currentSequence->volume)
                            g_currentSequence->volume++;
                        else
                            g_currentSequence->volume--;
                        if (g_currentSequence->volume == g_currentSequence->volumeTarget)
                            break;
                    }
                    if ((g_currentSequence->passCount & 7) == 0)
                        MssApplyChannelVolumes(g_currentSequence);
                }
                if (g_currentSequence->tempo != g_currentSequence->tempoTarget) {
                    g_currentSequence->tempoFadeAccum += g_currentSequence->driver->fadeStep;
                    while (g_currentSequence->tempoFadeAccum >= g_currentSequence->tempoFadeStep) {
                        g_currentSequence->tempoFadeAccum -= g_currentSequence->tempoFadeStep;
                        if (g_currentSequence->tempoTarget > g_currentSequence->tempo)
                            g_currentSequence->tempo++;
                        else
                            g_currentSequence->tempo--;
                        if (g_currentSequence->tempo == g_currentSequence->tempoTarget)
                            break;
                    }
                }
            }
        }
        g_sequencesLeft--;
        g_currentSequence++;
    } while (g_sequencesLeft != 0);
    MssFlushMidiBuffer(driver);
    g_sequenceServiceBusy = 0;
}

/* FUNCTION: HST 0x00077B20 */
int __cdecl MssSetDriverIo(MdiDriver *driver, int *io)
{
    DriverIoWords block;
    DriverImage *image;
    DriverIoWords *table;
    int i;

    block = *(DriverIoWords *)io;
    image = driver->driver->image;
    if (image->tableCount > 0) {
        table = (DriverIoWords *)MSS_DRIVER_LINEAR(driver->driver, MSS_FAR_LINEAR(image->tableFarPointer));
        if ((int)block.words[0] < 1)
            block.words[0] = table->words[0];
        if ((int)block.words[1] < 1)
            block.words[1] = table->words[1];
        if ((int)block.words[2] < 1)
            block.words[2] = table->words[2];
        if ((int)block.words[3] < 1)
            block.words[3] = table->words[3];
        for (i = 0; i < 4; i++) {
            if (block.ints[i] < 1)
                block.ints[i] = table->ints[i];
        }
    }
    *(DriverIoWords *)driver->driver->image->ioBlock = block;
    return AIL_call_driver(driver->driver, 0x304, 0, 0);
}

/* FUNCTION: HST 0x00077BF0 */
void __cdecl MssShutdownMdiDriver(MdiDriver *driver)
{
    int i;

    for (i = 0; i < driver->sequenceCount; i++)
        AIL_end_sequence(&driver->sequences[i]);
    AIL_release_timer_handle(driver->timer);
    MssFreeLockedMemory(driver->sequences, driver->sequenceCount * sizeof(Sequence));
    MssFreeLockedMemory(driver, sizeof(MdiDriver));
}
