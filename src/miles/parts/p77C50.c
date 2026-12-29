/* Part p77C50 of the Miles library (AIL 3.01): the MDI drivers and their sequences. It creates an MDI driver from an
 * installed driver (the image of the driver file or an image in memory), allocates and initializes the sequences of a
 * driver, starts, stops, resumes and ends them, sets their tempo, volume and callbacks, and runs the timbre calls of the
 * driver. The timer callback MssServiceSequences is in another part.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "miles/miles.h"
#include "platform/disk.h"

/* The user value of an MDI timer is the MdiDriver pointer: MssCreateMdiDriver passes it to AIL_set_timer_user_ptr
 * (0x78147 push ebp), and the timer interrupt passes it to the callback as its one argument. The pointer views of the
 * two timer calls are in miles.h. */

/* The size of an MDI driver record and of a sequence record: the sizes of the two structs. They are 0x1d0 and 0x6d4 under
 * Watcom, where pointers are 4 bytes; a host with wider pointers allocates the size of its own structs. */
#define MDI_RECORD_SIZE sizeof(MdiDriver)
#define SEQUENCE_SIZE sizeof(Sequence)
/* The io block of a driver is six ints: copied as one struct, which the compiler moves with rep movsd. */
#define MSS_COPY_IO(dst, src) (*(DriverIo *)(dst) = *(DriverIo *)(src))

/* An entry of the RBRN chunk, 6 bytes: the marker number and the offset of the branch in the EVNT data. The offset is a
 * dword at +2, which -zp4 cannot declare, so it is two words that are read as one. */
typedef struct BranchEntry {
    unsigned short marker;
    unsigned short offset[2];
} BranchEntry;

/* FUNCTION: HST 0x00077C50 */
MdiDriver *__cdecl MssCreateMdiDriver(Driver *driverDescriptor, int *io)
{
    MdiDriver *mdi;
    DriverIo saved;
    DriverRegs regs;
    int *entry;
    int *ioEnv;
    int ok;
    int i;
    char *name;
    char *gtlName;

    MssLockSequenceMemory();
    mdi = MssAllocLockedMemory(MDI_RECORD_SIZE);
    if (mdi == NULL) {
        strcpy(g_errorMessage, "Could not allocate memory for driver\n");
        return NULL;
    }
    mdi->driver = driverDescriptor;
    if (mdi->driver->driverType != 1) {
        strcpy(g_errorMessage, ".MDI driver required\n");
        MssFreeLockedMemory(mdi, MDI_RECORD_SIZE);
        return NULL;
    }
    AIL_call_driver(mdi->driver, 0x301, 0, &regs);
    mdi->tableFar = ((unsigned int)regs.dx << 4) + regs.ax;
    mdi->outputBuffer = MSS_DRIVER_LINEAR(mdi->driver, ((unsigned int)regs.cx << 4) + regs.bx);

    /* The environment variable name and the GTL prefix are the far pointers that the table holds. */
    name = MSS_DRIVER_FAR(mdi->driver, *(unsigned int *)MSS_DRIVER_LINEAR(mdi->driver, mdi->tableFar));
    if (name != NULL && *name != '\0') {
        name = getenv(name);
        if (name != NULL && *name != '\0') {
            strncpy(mdi->outputBuffer, name, 0x80);
        }
    }

    gtlName = MSS_DRIVER_FAR(mdi->driver, *(unsigned int *)MSS_DRIVER_LINEAR(mdi->driver, mdi->tableFar + 4));
    if (gtlName != NULL && *gtlName != '\0') {
        strcpy(mdi->outputBuffer + 0x80, g_gtlFilenamePrefix);
        strcat(mdi->outputBuffer + 0x80, gtlName);
    } else {
        mdi->outputBuffer[0x80] = '\0';
    }

    memset(g_driverIoUnk, -1, sizeof(g_driverIoUnk));
    ok = 0;
    if (io != NULL) {
        MSS_COPY_IO(g_driverIoUnk, io);
        if (MssSetDriverIo(mdi, io) != 0) {
            ok = 1;
            MSS_COPY_IO(&saved, io);
        }
    }
    if (ok == 0) {
        ioEnv = AIL_get_IO_environment(mdi->driver);
        if (ioEnv != NULL) {
            MSS_COPY_IO(g_driverIoUnk, ioEnv);
            if (MssSetDriverIo(mdi, ioEnv) != 0) {
                ok = 1;
                MSS_COPY_IO(&saved, ioEnv);
            }
        }
    }
    if (ok == 0 && g_digUseRegionsUnk == 1) {
        for (i = 0; i < mdi->driver->image->tableCount; i++) {
            /* The offset stands in front of the segment here, unlike in MSS_FAR_LINEAR: the bytes follow that order. */
            entry = (int *)&((DriverIo *)MSS_DRIVER_LINEAR(mdi->driver,
                (mdi->driver->image->tableFarPointer & 0xffff)
                + ((mdi->driver->image->tableFarPointer >> 16) << 4)))[i];
            if (i == 0) {
                MSS_COPY_IO(g_driverIoUnk, entry);
            }
            if (MssSetDriverIo(mdi, entry) != 0) {
                ok = 1;
                MSS_COPY_IO(&saved, entry);
                break;
            }
        }
    }
    if (ok == 0) {
        strcpy(g_errorMessage, "XMIDI sound hardware not found\n");
        MssFreeLockedMemory(mdi, MDI_RECORD_SIZE);
        return NULL;
    }

    MSS_COPY_IO(g_driverIoUnk, &saved);
    AIL_call_driver(mdi->driver, 0x305, 0, 0);
    mdi->driver->heldUnk = 1;
    AIL_call_driver(mdi->driver, 0x501, 0, &regs);
    if (regs.ax == 0) {
        strcpy(g_errorMessage, "Could not initialize instrument manager\n");
        AIL_call_driver(mdi->driver, 0x306, 0, 0);
        mdi->driver->heldUnk = 0;
        MssFreeLockedMemory(mdi, MDI_RECORD_SIZE);
        return NULL;
    }

    mdi->sequenceCount = g_sequenceCount;
    mdi->sequences = (Sequence *)g_mallocFunc(g_sequenceCount * SEQUENCE_SIZE);
    if (mdi->sequences == NULL) {
        strcpy(g_errorMessage, "Could not allocate SEQUENCE structures\n");
        AIL_call_driver(mdi->driver, 0x306, 0, 0);
        mdi->driver->heldUnk = 0;
        MssFreeLockedMemory(mdi, MDI_RECORD_SIZE);
        return NULL;
    }
    for (i = 0; i < mdi->sequenceCount; i++) {
        mdi->sequences[i].state = AIL_SEQUENCE_FREE;
        mdi->sequences[i].driver = mdi;
    }

    mdi->eventCallback = NULL;
    mdi->timbreCallback = NULL;
    mdi->queuedMessageCount = 0;
    mdi->queuedByteCount = 0;
    mdi->holdCount = 0;
    mdi->fadeStep = 1000000 / g_timerHertz;
    for (i = 0; i < 16; i++) {
        mdi->channelState[i] = 0;
        mdi->channelOwner[i] = NULL;
        mdi->restoreSequence[i] = NULL;
        mdi->lastSender[i] = NULL;
        mdi->savedState[i] = 0;
        mdi->channelNotes[i] = 0;
    }

    mdi->timer = AIL_register_timer_ptr(MssServiceSequences);
    if (mdi->timer == MSS_TIMER_NONE) {
        strcpy(g_errorMessage, "Out of timer handles\n");
        AIL_call_driver(mdi->driver, 0x306, 0, 0);
        mdi->driver->heldUnk = 0;
        MssFreeLockedMemory(mdi->sequences, mdi->sequenceCount * SEQUENCE_SIZE);
        MssFreeLockedMemory(mdi, MDI_RECORD_SIZE);
        return NULL;
    }
    AIL_set_timer_user_ptr(mdi->timer, mdi);
    mdi->driver->shutdown = MssShutdownMdiDriver;
    mdi->driver->shutdownArg = mdi;

    i = 0;
    while (i < 16) {
        MssQueueMidiMessage(mdi, 0xb0 | i, 0x72, 0);
        MssQueueMidiMessage(mdi, 0xc0 | i, 0, 0);
        MssQueueMidiMessage(mdi, 0xe0 | i, 0, 0x40);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0x70, 0);
        MssQueueMidiMessage(mdi, 0xb0 | i, 1, 0);
        MssQueueMidiMessage(mdi, 0xb0 | i, 7, g_defaultVolume);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0xa, 0x40);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0xb, 0x7f);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0x40, 0);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0x5b, 0x28);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0x5d, 0);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0x64, 0);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0x65, 0);
        MssQueueMidiMessage(mdi, 0xb0 | i, 0x26, 0);
        MssQueueMidiMessage(mdi, 0xb0 | i, 6, g_pitchBendRange);
        MssFlushMidiBuffer(mdi);
        if ((i & 3) == 0) {
            AIL_delay(3);
        }
        i++;
    }
    AIL_set_timer_frequency(mdi->timer, g_timerHertz);
    AIL_start_timer(mdi->timer);
    return mdi;
}

/* FUNCTION: HST 0x000782F0 */
MdiDriver *__cdecl MssInstallMdiDriverFile(char *filename, int *io)
{
    void *image;
    Driver *driver;
    MdiDriver *mdi;

    image = MssLoadFile(filename, 0);
    if (image == NULL) {
        strcpy(g_errorMessage, "Driver file not found\n");
        return NULL;
    }
    driver = AIL_install_driver(image, MssGetFileLength(filename));
    g_freeFunc(image);
    if (driver == NULL) {
        return NULL;
    }
    mdi = MssCreateMdiDriver(driver, io);
    if (mdi == NULL) {
        AIL_uninstall_driver(driver);
    }
    return mdi;
}

/* FUNCTION: HST 0x00078370 */
MdiDriver *__cdecl MssInstallMdiDriverImage(void *driverImage, unsigned int driverSize, int *io)
{
    Driver *driver;
    MdiDriver *mdi;

    driver = AIL_install_driver(driverImage, driverSize);
    if (driver == NULL) {
        return NULL;
    }
    mdi = MssCreateMdiDriver(driver, io);
    if (mdi == NULL) {
        AIL_uninstall_driver(driver);
    }
    return mdi;
}

/* FUNCTION: HST 0x000783B0 */
void __cdecl MssUninstallMdiDriver(MdiDriver *driver)
{
    AIL_uninstall_driver(driver->driver);
}

/* FUNCTION: HST 0x000783C0 */
void __cdecl MssSetGtlFilenamePrefix(char *prefix)
{
    int index;

    strcpy(g_gtlFilenamePrefix, prefix);
    for (index = strlen(g_gtlFilenamePrefix) - 1; index != 0; index--) {
        if (g_gtlFilenamePrefix[index] == '\\') {
            if (index == (int)strlen(g_gtlFilenamePrefix) - 1) {
                g_gtlFilenamePrefix[index] = '\0';
            }
            return;
        }
        if (g_gtlFilenamePrefix[index] == '.') {
            g_gtlFilenamePrefix[index] = '\0';
            return;
        }
    }
}

/* FUNCTION: HST 0x00078440 */
Sequence *__cdecl MssAllocateSequence(MdiDriver *driver)
{
    int i;
    Sequence *sequence;

    MssLockTimerCallbacks();
    for (i = 0; i < driver->sequenceCount; i++) {
        if (driver->sequences[i].state == AIL_SEQUENCE_FREE) {
            break;
        }
    }
    if (i == driver->sequenceCount) {
        strcpy(g_errorMessage, "Out of sequence handles\n");
        MssUnlockTimerCallbacks();
        return NULL;
    }
    sequence = &driver->sequences[i];
    sequence->state = AIL_SEQUENCE_DONE;
    MssResetSequence(sequence);
    MssUnlockTimerCallbacks();
    return sequence;
}

/* FUNCTION: HST 0x000784C0 */
void __cdecl MssReleaseSequence(Sequence *sequence)
{
    if (sequence != NULL) {
        AIL_stop_sequence(sequence);
        sequence->state = AIL_SEQUENCE_FREE;
    }
}

/* FUNCTION: HST 0x000784E0 */
int __cdecl MssInitSequence(Sequence *sequence, void *start, int sequenceNum)
{
    char *found;
    char *chunk;
    char *end;
    TimbreChunk *timbre;
    DriverRegs regs;
    unsigned int i, j;
    unsigned int entry;
    unsigned int bank, patch;

    if (sequence == NULL) {
        return 0;
    }
    sequence->state = AIL_SEQUENCE_DONE;
    found = MssFindXmidSequence(start, sequenceNum);
    if (found == NULL) {
        strcpy(g_errorMessage, "Invalid XMIDI sequence\n");
        return 0;
    }

    end = found + (MssByteSwap32(DISK_LE32(*(unsigned int *)(found + 4))) + 8);
    sequence->timbreChunk = NULL;
    sequence->branchChunk = NULL;
    sequence->trackStart = NULL;
    for (chunk = found + 0xc; chunk < end; ) {
        if (strncmp(chunk, "TIMB", 4) == 0) {
            sequence->timbreChunk = chunk;
        }
        if (strncmp(chunk, "RBRN", 4) == 0) {
            sequence->branchChunk = chunk;
        }
        if (strncmp(chunk, "EVNT", 4) == 0) {
            sequence->trackStart = chunk;
        }
        chunk += 8 + MssByteSwap32(DISK_LE32(*(unsigned int *)(chunk + 4)));
    }
    if (sequence->trackStart == NULL) {
        strcpy(g_errorMessage, "Invalid XMIDI sequence\n");
        return 0;
    }

    sequence->icaArray = NULL;
    sequence->prefixCallback = NULL;
    sequence->triggerCallback = NULL;
    sequence->sequenceCallback = NULL;
    sequence->loopCount = 1;
    MssRewindSequence(sequence);
    sequence->volumeFadeStep = 0;
    sequence->volumeFadeAccum = 0;
    sequence->tempo = 100;
    sequence->tempoTarget = 100;
    sequence->tempoFadeStep = 0;
    sequence->tempoFadeAccum = 0;
    sequence->tickAccum = 0;
    sequence->volume = g_defaultVolume;
    sequence->volumeTarget = g_defaultVolume;

    if (sequence->timbreChunk == NULL) {
        return 1;
    }
    memmove(&g_timbreChunk, sequence->timbreChunk, 0x200);
    timbre = &g_timbreChunk;
    if (sequence->driver->timbreCallback != NULL) {
        i = 0;
        while (i < DISK_LE16(timbre->timbreCount)) {
            entry = DISK_LE16(*(unsigned short *)&timbre->entries[i]);
            patch = entry & 0xff;
            bank = (entry & 0xff00) >> 8;
            if (sequence->driver->timbreCallback(sequence->driver, bank, patch) == 0) {
                i++;
            } else {
                for (j = i + 1; j < DISK_LE16(timbre->timbreCount); j++) {
                    timbre->entries[j - 1] = timbre->entries[j];
                }
                timbre->timbreCount = DISK_LE16(DISK_LE16(timbre->timbreCount) - 1);
                if (timbre->lengthUnk[1] < 2) {
                    timbre->lengthUnk[1] -= 2;
                    timbre->lengthUnk[0]--;
                } else {
                    timbre->lengthUnk[1] -= 2;
                }
            }
        }
    }
    if (timbre->timbreCount == 0) {
        return 1;
    }
    if (MssGetInterruptDepth() != 0) {
        strcpy(g_errorMessage, "No timbres loaded\n");
        return -1;
    }

    sequence->driver->holdCount++;
    MssFlushMidiBuffer(sequence->driver);
    memmove(sequence->driver->outputBuffer + 0x100, timbre, 0x200);
    AIL_call_driver(sequence->driver->driver, 0x503, 0, &regs);
    sequence->driver->holdCount--;
    if (regs.ax == 0) {
        sprintf(g_errorMessage, "Driver could not install timbre bank %u, patch %u\n",
                (short)regs.bx >> 8, (short)(regs.bx & 0xff));
        return -1;
    }
    return 1;
}

/* FUNCTION: HST 0x00078890 */
void __cdecl MssStartSequence(Sequence *sequence)
{
    if (sequence != NULL && sequence->state != AIL_SEQUENCE_FREE) {
        AIL_stop_sequence(sequence);
        MssRewindSequence(sequence);
        sequence->state = AIL_SEQUENCE_PLAYING;
    }
}

/* FUNCTION: HST 0x000788D0 */
void __cdecl MssStopSequence(Sequence *sequence)
{
    MdiDriver *driver;
    int i, channel;

    if (sequence == NULL || sequence->state != AIL_SEQUENCE_PLAYING) {
        return;
    }
    sequence->state = AIL_SEQUENCE_STOPPED;
    MssReleaseSequenceNotes(sequence);
    driver = sequence->driver;
    i = 0;
    while (i < 16) {
        channel = sequence->channelMap[i];
        if (sequence->channelState[13][i] >= 0x40) {
            MssQueueMidiMessage(driver, 0xb0 | channel, 0x40, 0);
        }
        if (sequence->channelState[4][i] >= 0x40) {
            driver->channelState[channel] = 0;
        }
        if (sequence->channelState[5][i] >= 0x40) {
            MssQueueMidiMessage(driver, 0xb0 | channel, 0x70, 0);
        }
        if (sequence->channelState[3][i] >= 0x40) {
            AIL_release_channel(driver, channel + 1);
        }
        i++;
    }
}

/* FUNCTION: HST 0x000789A0 */
void __cdecl MssResumeSequence(Sequence *sequence)
{
    int i, channel;
    MdiDriver *driver;

    if (sequence != NULL && sequence->state == AIL_SEQUENCE_STOPPED) {
        driver = sequence->driver;
        i = 0;
        while (i < 16) {
            if (sequence->channelState[3][i] >= 0x40) {
                channel = AIL_lock_channel(driver) - 1;
                if (channel == -1) {
                    channel = i;
                }
                sequence->channelMap[i] = channel;
            }
            i++;
        }
        for (i = 0; i < 16; i++) {
            MssRestoreChannelState(sequence, i);
        }
        sequence->state = AIL_SEQUENCE_PLAYING;
    }
}

/* FUNCTION: HST 0x00078A30 */
void __cdecl MssEndSequence(Sequence *sequence)
{
    if (sequence != NULL && sequence->state != AIL_SEQUENCE_FREE) {
        AIL_stop_sequence(sequence);
        sequence->state = AIL_SEQUENCE_DONE;
    }
}

/* FUNCTION: HST 0x00078A60 */
void __cdecl MssSetSequenceLoopCount(Sequence *sequence, int loopCount)
{
    if (sequence != NULL) {
        sequence->loopCount = loopCount;
    }
}

/* FUNCTION: HST 0x00078A70 */
void __cdecl MssSetSequenceTempo(Sequence *sequence, int tempo, int milliseconds)
{
    if (sequence == NULL) {
        return;
    }
    sequence->driver->holdCount++;
    sequence->tempoTarget = tempo;
    if (sequence->tempo != sequence->tempoTarget) {
        if (milliseconds == 0) {
            sequence->tempo = sequence->tempoTarget;
        } else {
            sequence->tempoFadeStep = milliseconds * 1000 / abs(sequence->tempo - sequence->tempoTarget);
            sequence->tempoFadeAccum = 0;
        }
    }
    sequence->driver->holdCount--;
}

/* FUNCTION: HST 0x00078AE0 */
void __cdecl MssSetSequenceVolume(Sequence *sequence, int volume, int milliseconds)
{
    if (sequence == NULL) {
        return;
    }
    sequence->driver->holdCount++;
    sequence->volumeTarget = volume;
    if (sequence->volume == sequence->volumeTarget) {
        sequence->driver->holdCount--;
        return;
    }
    if (milliseconds == 0) {
        sequence->volume = sequence->volumeTarget;
    } else {
        sequence->volumeFadeStep = milliseconds * 1000 / abs(sequence->volume - sequence->volumeTarget);
        sequence->volumeFadeAccum = 0;
    }
    MssApplyChannelVolumes(sequence);
    sequence->driver->holdCount--;
}

/* FUNCTION: HST 0x00078B60 */
unsigned int __cdecl MssGetSequenceStatus(Sequence *sequence)
{
    if (sequence == NULL) {
        return 0;
    }
    return sequence->state;
}

/* FUNCTION: HST 0x00078B70 */
int __cdecl MssGetSequenceLoopCount(Sequence *sequence)
{
    if (sequence == NULL) {
        return -1;
    }
    return sequence->loopCount;
}

/* FUNCTION: HST 0x00078B90 */
int __cdecl MssGetSequenceTempo(Sequence *sequence)
{
    if (sequence == NULL) {
        return 0;
    }
    return sequence->tempo;
}

/* FUNCTION: HST 0x00078BA0 */
int __cdecl MssGetSequenceVolume(Sequence *sequence)
{
    if (sequence == NULL) {
        return 0;
    }
    return sequence->volume;
}

/* FUNCTION: HST 0x00078BB0 */
int __cdecl MssGetTimbreStatus(MdiDriver *driver, int bank, int patch)
{
    DriverRegs regs;

    regs.cx = (unsigned short)((bank << 8) | patch);
    return AIL_call_driver(driver->driver, 0x504, &regs, 0);
}

/* FUNCTION: HST 0x00078BF0 */
int __cdecl MssInstallTimbre(MdiDriver *driver, int bank, int patch)
{
    DriverRegs regs;

    if (driver->timbreCallback != NULL) {
        if (driver->timbreCallback(driver, bank, patch) != 0) {
            return 1;
        }
    }
    g_timbreRequest.patch = (char)patch;
    g_timbreRequest.bank = (char)bank;
    driver->holdCount++;
    MssFlushMidiBuffer(driver);
    memmove(driver->outputBuffer + 0x100, &g_timbreRequest, sizeof(TimbreRequest));
    AIL_call_driver(driver->driver, 0x503, 0, &regs);
    driver->holdCount--;
    if (regs.ax == 0) {
        sprintf(g_errorMessage, "Driver could not install timbre bank %u, patch %u\n",
                (short)regs.bx >> 8, (short)(regs.bx & 0xff));
    }
    return (short)regs.ax;
}

/* FUNCTION: HST 0x00078CF0 */
void __cdecl MssProtectTimbre(MdiDriver *driver, int bank, int patch)
{
    DriverRegs regs;

    regs.cx = (unsigned short)((bank << 8) | patch);
    regs.dx = 1;
    AIL_call_driver(driver->driver, 0x505, &regs, 0);
}

/* FUNCTION: HST 0x00078D30 */
void __cdecl MssUnprotectTimbre(MdiDriver *driver, int bank, int patch)
{
    DriverRegs regs;

    regs.cx = (unsigned short)((bank << 8) | patch);
    regs.dx = 0;
    AIL_call_driver(driver->driver, 0x505, &regs, 0);
}

/* FUNCTION: HST 0x00078D70 */
int __cdecl MssCountActiveSequences(MdiDriver *driver)
{
    int i, count;

    count = 0;
    for (i = 0; i < driver->sequenceCount; i++) {
        if (driver->sequences[i].state == AIL_SEQUENCE_PLAYING) {
            count++;
        }
    }
    return count;
}

/* FUNCTION: HST 0x00078DA0 */
int __cdecl MssGetControllerValue(Sequence *sequence, int channel, int controller)
{
    if (sequence == NULL) {
        return -1;
    }
    return MssGetChannelValue(sequence->channelState[0], (channel - 1) | 0xb0, controller);
}

/* FUNCTION: HST 0x00078DD0 */
int __cdecl MssCountChannelNotes(Sequence *sequence, int channel)
{
    int i, count;

    if (sequence == NULL) {
        return 0;
    }
    count = 0;
    i = 0;
    while (i < 16) {
        if (sequence->noteChannel[i] == channel - 1) {
            count++;
        }
        i++;
    }
    return count;
}

/* FUNCTION: HST 0x00078E10 */
void __cdecl MssGetSequencePosition(Sequence *sequence, int *beat, int *measure)
{
    int beatInMeasure, measureNo, accum, i;

    if (sequence == NULL)
        return;
    sequence->driver->holdCount++;
    beatInMeasure = sequence->beatInMeasure;
    measureNo = sequence->measure;
    accum = sequence->beatAccum;
    for (i = 0; i < g_positionTicksUnk; i++) {
        accum += sequence->tickStep;
        if (accum >= sequence->beatLength) {
            accum -= sequence->beatLength;
            if (++beatInMeasure >= sequence->beatsPerMeasure) {
                measureNo++;
                beatInMeasure = 0;
            }
        }
    }
    if (measureNo < 0)
        measureNo = 0;
    if (measure != NULL)
        *measure = measureNo;
    if (beat != NULL)
        *beat = beatInMeasure;
    sequence->driver->holdCount--;
}

/* FUNCTION: HST 0x00078E80 */
void __cdecl MssBranchSequence(Sequence *sequence, unsigned int marker)
{
    BranchEntry *entries;
    int count, i;

    if (sequence == NULL) {
        return;
    }
    if (sequence->branchChunk == NULL) {
        return;
    }
    count = DISK_LE16(*(short *)(sequence->branchChunk + 8));
    entries = (BranchEntry *)(sequence->branchChunk + 10);
    for (i = 0; i < count; i++) {
        if (DISK_LE16(entries[i].marker) == marker) {
            break;
        }
    }
    if (i == count) {
        return;
    }
    sequence->nextEvent = sequence->trackStart + 8 + DISK_LE32(*(unsigned int *)entries[i].offset);
    sequence->ticksUntilNext = 0;
    if (g_branchStateFlagUnk == 0) {
        i = 0;
        while (i < 4) {
            sequence->loopCounts[i] = -1;
            i++;
        }
    }
}

/* FUNCTION: HST 0x00078F10 */
SequenceEventCallback __cdecl MssSetPrefixCallback(Sequence *sequence, SequenceEventCallback callback)
{
    SequenceEventCallback old;

    if (sequence == NULL) {
        return NULL;
    }
    old = sequence->prefixCallback;
    sequence->prefixCallback = callback;
    return old;
}

/* FUNCTION: HST 0x00078F30 */
SequenceEventCallback __cdecl MssSetTriggerCallback(Sequence *sequence, SequenceEventCallback callback)
{
    SequenceEventCallback old;

    if (sequence == NULL) {
        return NULL;
    }
    old = sequence->triggerCallback;
    sequence->triggerCallback = callback;
    return old;
}

/* FUNCTION: HST 0x00078F50 */
SequenceCallback __cdecl MssSetSequenceCallback(Sequence *sequence, SequenceCallback callback)
{
    SequenceCallback old;

    if (sequence == NULL) {
        return NULL;
    }
    old = sequence->sequenceCallback;
    sequence->sequenceCallback = callback;
    return old;
}

/* FUNCTION: HST 0x00078F70 */
ChannelEventCallback __cdecl MssSetEventCallback(MdiDriver *driver, ChannelEventCallback callback)
{
    ChannelEventCallback old;

    old = driver->eventCallback;
    driver->eventCallback = callback;
    return old;
}

/* FUNCTION: HST 0x00078F90 */
TimbreCallback __cdecl MssSetTimbreCallback(MdiDriver *driver, TimbreCallback callback)
{
    TimbreCallback old;

    old = driver->timbreCallback;
    driver->timbreCallback = callback;
    return old;
}

/* FUNCTION: HST 0x00078FB0 */
void __cdecl MssSetSequenceUserData(Sequence *sequence, unsigned int index, int value)
{
    if (sequence != NULL) {
        sequence->userData[index] = value;
    }
}

/* FUNCTION: HST 0x00078FD0 */
int __cdecl MssGetSequenceUserData(Sequence *sequence, unsigned int index)
{
    if (sequence == NULL) {
        return 0;
    }
    return sequence->userData[index];
}

/* FUNCTION: HST 0x00078FF0 */
void __cdecl MssSetIcaArray(Sequence *sequence, void *icaArray)
{
    if (sequence != NULL) {
        sequence->icaArray = icaArray;
    }
}
