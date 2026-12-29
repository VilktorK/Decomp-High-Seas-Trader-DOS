#include <stdlib.h>
#include <string.h>

#include "miles/miles.h"

/* The DIG timer's user value is the DigDriver pointer: the timer calls are AIL_register_timer_ptr and
 * AIL_set_timer_user_ptr of miles.h. */

/* FUNCTION: HST 0x00074310 */
void MssLockDigMemory(void)
{
    if (g_digMemoryLocked == 0) {
        MssLockLinearRange(MssLockDigMemory, MssUnlockDigMemory);
        MssLockMemory(&g_panGainTable, 0x80);
        MssLockMemory(&g_digCallbackActive, 4);
        MssLockMemory(&g_currentDig, 4);
        MssLockMemory(&g_digCallRegsUnk, 0xc);
        MssLockMemory(&g_digSavedFlags, 4);
        MssLockMemory(&g_digPlayingCount, 4);
        MssLockMemory(&g_digSamplesLeft, 4);
        MssLockMemory(&g_digPositionUnk, 4);
        MssLockMemory(&g_digSampleCursor, 4);
        MssLockMixerMemory();
        g_digMemoryLocked = 1;
    }
}

/* FUNCTION: HST 0x000743D0 */
void __cdecl MssStartDigPlayback(DigDriver *dig)
{
    DriverRegs regs;

    if (dig->dmaPlaying == 0) {
        regs.dx = dig->mode;
        regs.cx = dig->rate;
        AIL_call_driver(dig->driver, 0x401, &regs, 0);
        dig->dmaPlaying = 1;
    }
}

/* FUNCTION: HST 0x00074420 */
void __cdecl MssStopDigPlayback(DigDriver *dig)
{
    if (dig->dmaPlaying != 0) {
        AIL_call_driver(dig->driver, 0x402, 0, 0);
        dig->dmaPlaying = 0;
    }
}

/* FUNCTION: HST 0x00074450 */
void __cdecl MssUpdateSampleGains(Sample *sample)
{
    int scale, pan, level, i;

    if (sample->volume > 127) {
        sample->volume = 127;
    } else if (sample->volume < 0) {
        sample->volume = 0;
    }
    if (sample->pan > 127) {
        sample->pan = 127;
    } else if (sample->pan < 0) {
        sample->pan = 0;
    }
    scale = sample->volume;
    pan = sample->pan;
    if (scale != 0) {
        scale++;
    }
    if (sample->dig->mode == 2 || sample->dig->mode == 3) {
        int *right, *left;
        int panLeft, panRight;

        left = sample->leftGain;
        right = sample->rightGain;
        panLeft = g_panGainTable[127 - pan];
        panRight = g_panGainTable[pan];
        if (sample->flags & 1) {
            for (i = 0; i < 0x8000; i += 0x100) {
                level = i * scale >> 7;
                *left++ = level * panLeft >> 7;
                *right++ = level * panRight >> 7;
            }
            for (i = -0x8000; i < 0; i += 0x100) {
                level = i * scale >> 7;
                *left++ = level * panLeft >> 7;
                *right++ = level * panRight >> 7;
            }
        } else {
            for (i = -0x8000; i < 0x8000; i += 0x100) {
                level = i * scale >> 7;
                *left++ = level * panLeft >> 7;
                *right++ = level * panRight >> 7;
            }
        }
    } else {
        int *left;

        left = sample->leftGain;
        if (sample->flags & 1) {
            for (i = 0; i < 0x8000; i += 0x100) {
                *left++ = i * scale >> 7;
            }
            for (i = -0x8000; i < 0; i += 0x100) {
                *left++ = i * scale >> 7;
            }
        } else {
            for (i = -0x8000; i < 0x8000; i += 0x100) {
                *left++ = i * scale >> 7;
            }
        }
    }
}

/* FUNCTION: HST 0x000746D0 */
void __cdecl MssDigTimerCallback(void *user)
{
    DigDriver *dig;
    short block;

    if (g_digCallbackActive != 0) {
        return;
    }
    g_digCallbackActive = 1;
    g_currentDig = user;
    g_digSavedFlags = MssDisableInterrupts();
    if (g_currentDig->dmaPlaying == 0) {
        MssRestoreInterrupts(g_digSavedFlags);
        g_digCallbackActive = 0;
        return;
    }
    g_digPositionUnk = *g_currentDig->positionWord;
    if (g_digPositionUnk == -1 || g_digPositionUnk == g_currentDig->lastPosition) {
        MssRestoreInterrupts(g_digSavedFlags);
        g_digCallbackActive = 0;
        return;
    }
    g_currentDig->lastPosition = g_digPositionUnk;
    MssClearBuildBuffer(g_currentDig);
    g_digPlayingCount = 0;
    g_digSamplesLeft = g_currentDig->sampleCount;
    g_digSampleCursor = g_currentDig->samples;
    while (g_digSamplesLeft != 0) {
        if (g_digSampleCursor->state == AIL_SAMPLE_PLAYING) {
            g_digPlayingCount++;
            MssMixSample(g_digSampleCursor);
        }
        g_digSamplesLeft--;
        g_digSampleCursor++;
    }
    dig = g_currentDig;
    dig->playingCount = g_digPlayingCount;
    MssOutputBuildBuffer(dig, g_digPositionUnk ^ 1);
    dig = g_currentDig;
    if (dig->flags & 0x10) {
        g_digCallRegsUnk.cx = 0;
        block = g_digPositionUnk ^ 1;
        g_digCallRegsUnk.dx = block;
        AIL_call_driver(dig->driver, 0x405, &g_digCallRegsUnk, 0);
    }
    dig = g_currentDig;
    if (dig->playingCount != 0) {
        dig->idleBlocks = 0;
    } else if (dig->idleBlocks++ == 2) {
        MssStopDigPlayback(dig);
    }
    MssRestoreInterrupts(g_digSavedFlags);
    g_digCallbackActive = 0;
}

/* FUNCTION: HST 0x000748C0 */
int __cdecl MssConfigureDigDriver(DigDriver *dig)
{
    int order[4];
    int wasPlaying;
    int minBlock;
    int best;
    int i, j, index;
    int maxBlock;
    unsigned int address;
    int setting;

    wasPlaying = dig->dmaPlaying;
    if (wasPlaying != 0) {
        for (j = 0; j < dig->sampleCount; j++) {
            dig->samples[j].savedState = dig->samples[j].state;
            if (dig->samples[j].state == AIL_SAMPLE_PLAYING) {
                dig->samples[j].state = AIL_SAMPLE_STOPPED;
            }
        }
        MssStopDigPlayback(dig);
        MssClearBuildBuffer(dig);
        MssOutputBuildBuffer(dig, 0);
        MssOutputBuildBuffer(dig, 1);
    }

    switch (g_digPrefer16Bit * 2 | g_digPreferStereo) {
    case 0:
        order[0] = 0; order[1] = 1; order[2] = 2; order[3] = 3;
        break;
    case 1:
        order[0] = 1; order[1] = 0; order[2] = 3; order[3] = 2;
        break;
    case 2:
        order[0] = 2; order[1] = 3; order[2] = 0; order[3] = 1;
        break;
    case 3:
        order[0] = 3; order[1] = 2; order[2] = 1; order[3] = 0;
        break;
    }
    j = 0;
    while (j < 4) {
        if (dig->modeTable->supported[order[j]] != 0) {
            dig->mode = order[j];
            break;
        }
        j++;
    }
    dig->flags = *(int *)dig->modeTable->entries[dig->mode].flags;

    switch (g_digRateSettingUnk) {
    case 0:
        dig->rate = dig->modeTable->entries[dig->mode].rates[0];
        break;
    case 1:
        dig->rate = dig->modeTable->entries[dig->mode].rates[1];
        break;
    case 2:
        dig->rate = dig->modeTable->entries[dig->mode].rates[2];
        break;
    default:
        order[0] = dig->modeTable->entries[dig->mode].rates[0];
        order[1] = dig->modeTable->entries[dig->mode].rates[1];
        setting = g_digRateSettingUnk;
        order[2] = dig->modeTable->entries[dig->mode].rates[2];
        best = 0x7fffffff;
        for (i = 0; i < 3; i++) {
            if (abs(setting - order[i]) <= best) {
                best = abs(setting - order[i]);
                index = i;
            }
        }
        dig->rate = order[index];
        break;
    }

    switch (dig->mode) {
    case 0:
        dig->channels = 1;
        dig->bytesPerSample = 1;
        break;
    case 2:
        dig->channels = 2;
        dig->bytesPerSample = 1;
        break;
    case 1:
        dig->channels = 1;
        dig->bytesPerSample = 2;
        break;
    case 3:
        dig->channels = 2;
        dig->bytesPerSample = 2;
        break;
    }
    dig->blockSize = dig->rate * g_dmaBlockMs / 1000 * dig->bytesPerSample * dig->channels;

    minBlock = dig->modeTable->entries[dig->mode].minBlock;
    maxBlock = dig->modeTable->entries[dig->mode].maxBlock;
    if (g_usesVdm != 0) {
        if (maxBlock > 0x800) {
            maxBlock = 0x800;
        }
        if (minBlock > 0x800) {
            strcpy(g_errorMessage, "Minimum DMA buffer size too large for VDM\n");
            return 0;
        }
    }

    best = 0x7fffffff;
    for (i = 8; i <= g_dmaBufferSize / 2; i *= 2) {
        if (abs(i - dig->blockSize) <= best) {
            best = abs(i - dig->blockSize);
            index = i;
        }
    }
    dig->blockSize = index;
    if (index < minBlock) {
        dig->blockSize = minBlock;
    }
    if (maxBlock < dig->blockSize) {
        dig->blockSize = maxBlock;
    }

    address = dig->dmaFarPointer;
    if (g_usesVdm != 0) {
        address >>= 12;
        address += 0xfff;
        address &= 0xff << 12;
        address <<= 12;
    }
    dig->blockTable[0] = address;
    dig->blockTable[1] = address + dig->blockSize;
    dig->blockAddress[0] = MSS_FAR_LINEAR(dig->blockTable[0]);
    dig->blockAddress[1] = MSS_FAR_LINEAR(dig->blockTable[1]);

    if (wasPlaying != 0) {
        for (j = 0; j < dig->sampleCount; j++) {
            dig->samples[j].state = dig->samples[j].savedState;
        }
        MssClearBuildBuffer(dig);
        MssOutputBuildBuffer(dig, 0);
        MssOutputBuildBuffer(dig, 1);
        MssStartDigPlayback(dig);
    }
    return 1;
}

/* FUNCTION: HST 0x00074D40 */
int __cdecl MssSetDigIoEnvironment(DigDriver *dig, int *io)
{
    DriverIo env;
    DriverRegs regs;
    DriverImage *image;
    char *table;
    int i;

    env = *(DriverIo *)io;
    image = dig->driver->image;
    if (image->tableCount > 0) {
        table = MSS_DRIVER_LINEAR(dig->driver, MSS_FAR_LINEAR(image->tableFarPointer));
        if ((int)((short *)env.values)[0] < 1)
            ((short *)env.values)[0] = ((short *)table)[0];
        if ((int)((short *)env.values)[1] < 1)
            ((short *)env.values)[1] = ((short *)table)[1];
        if ((int)((short *)env.values)[2] < 1)
            ((short *)env.values)[2] = ((short *)table)[2];
        if ((int)((short *)env.values)[3] < 1)
            ((short *)env.values)[3] = ((short *)table)[3];
        for (i = 0; i < 4; i++) {
            if (env.values[i + 2] < 1)
                env.values[i + 2] = ((int *)table)[i + 2];
        }
    }
    *(DriverIo *)dig->driver->image->ioBlock = env;
    if (g_digSetupModeUnk == 0) {
        regs.dx = 1;
        return AIL_call_driver(dig->driver, 0x304, &regs, 0);
    }
    regs.dx = 3;
    return AIL_call_driver(dig->driver, 0x304, &regs, 0);
}

/* The two records that this part allocates: their sizes are the structs' sizes, not numbers. They are 0x88 and 0x894
 * bytes in the DOS build (where the code is the original's), and the portable build's pointers make them larger. */
#define DIG_RECORD_SIZE ((int)sizeof(DigDriver))
#define SAMPLE_RECORD_SIZE ((int)sizeof(Sample))

/* FUNCTION: HST 0x00074E40 */
void __cdecl MssShutdownDigDriver(DigDriver *dig)
{
    if (dig->dmaPlaying != 0) {
        MssStopDigPlayback(dig);
        MssClearBuildBuffer(dig);
        MssOutputBuildBuffer(dig, 0);
        MssOutputBuildBuffer(dig, 1);
        AIL_delay(10);
    }
    AIL_release_timer_handle(dig->timer);
    MssFreeDosMemory(dig->dmaLinear, dig->dmaFarPointer, dig->dmaSelector);
    MssFreeLockedMemory(dig->samples, dig->sampleCount * SAMPLE_RECORD_SIZE);
    MssFreeLockedMemory(dig->mixBuffer, dig->mixBufferBytes);
    MssFreeLockedMemory(dig, DIG_RECORD_SIZE);
}

/* FUNCTION: HST 0x00074EF0 */
DigDriver *__cdecl MssCreateDigDriver(Driver *driver, int *io)
{
    DigDriver *dig;
    DriverRegs regs;
    DriverIo saved;
    DriverIo *table;
    DriverIo *entry;
    int *ioEnv;
    int ok;
    int size;
    void *linear;
    unsigned int farPointer;
    unsigned int selector;
    unsigned int start;
    int i, j;

    MssLockDigMemory();
    dig = MssAllocLockedMemory(DIG_RECORD_SIZE);
    if (dig == NULL) {
        strcpy(g_errorMessage, "Could not allocate memory for driver\n");
        return NULL;
    }
    dig->driver = driver;
    if (dig->driver->driverType != 0) {
        strcpy(g_errorMessage, ".DIG driver required\n");
        MssFreeLockedMemory(dig, DIG_RECORD_SIZE);
        return NULL;
    }
    AIL_call_driver(dig->driver, 0x301, NULL, &regs);
    dig->modeTable = (DigModeTable *)MSS_DRIVER_LINEAR(dig->driver, (regs.dx << 4) + regs.ax);
    dig->blockTable = (unsigned int *)MSS_DRIVER_LINEAR(dig->driver, (regs.cx << 4) + regs.bx);
    dig->positionWord = (short *)(dig->blockTable + 2);
    dig->lastPosition = -1;
    dig->dmaPlaying = 0;
    dig->idleBlocks = 0;
    dig->playingCount = 0;

    memset(g_driverIoUnk, -1, sizeof(g_driverIoUnk));
    ok = 0;
    if (io != NULL) {
        *(DriverIo *)g_driverIoUnk = *(DriverIo *)io;
        if (MssSetDigIoEnvironment(dig, io) != 0) {
            ok = 1;
            saved = *(DriverIo *)io;
        }
    }
    if (ok == 0) {
        ioEnv = AIL_get_IO_environment(dig->driver);
        if (ioEnv != NULL) {
            *(DriverIo *)g_driverIoUnk = *(DriverIo *)ioEnv;
            if (MssSetDigIoEnvironment(dig, ioEnv) != 0) {
                ok = 1;
                saved = *(DriverIo *)ioEnv;
            }
        }
    }
    if (ok == 0 && g_digUseRegionsUnk == 1) {
        for (i = 0; i < dig->driver->image->tableCount; i++) {
            table = (DriverIo *)MSS_DRIVER_FAR(dig->driver, dig->driver->image->tableFarPointer);
            entry = &table[i];
            if (i == 0) {
                *(DriverIo *)g_driverIoUnk = *entry;
            }
            if (MssSetDigIoEnvironment(dig, entry->values) != 0) {
                ok = 1;
                saved = *entry;
                break;
            }
        }
    }
    if (ok == 0) {
        strcpy(g_errorMessage, "Digital sound hardware not found\n");
        MssFreeLockedMemory(dig, DIG_RECORD_SIZE);
        return NULL;
    }

    *(DriverIo *)g_driverIoUnk = saved;
    if (g_usesVdm != 0) {
        size = 0x2000;
    } else {
        size = g_dmaBufferSize;
    }
    j = (size + 15) / 16;
    dig->dmaLinear = NULL;
    /* Until a buffer does not cross a 64 KB page. The next one is allocated before the last one is freed. */
    do {
        if (MssAllocDosMemory(j, &linear, &farPointer, &selector) == 0) {
            strcpy(g_errorMessage, "Could not allocate DMA buffers\n");
            MssFreeLockedMemory(dig, DIG_RECORD_SIZE);
            return NULL;
        }
        if (dig->dmaLinear != NULL) {
            MssFreeDosMemory(dig->dmaLinear, dig->dmaFarPointer, dig->dmaSelector);
        }
        dig->dmaLinear = linear;
        dig->dmaFarPointer = farPointer;
        dig->dmaSelector = selector;
        start = (farPointer >> 12) & (0xf << 16);
        i = ((farPointer >> 12) + size - 1) & (0xf << 16);
    } while (start != i);

    if (MssConfigureDigDriver(dig) == 0) {
        MssFreeDosMemory(dig->dmaLinear, dig->dmaFarPointer, dig->dmaSelector);
        MssFreeLockedMemory(dig, DIG_RECORD_SIZE);
        return NULL;
    }
    AIL_call_driver(dig->driver, 0x305, 0, 0);
    dig->driver->heldUnk = 1;
    dig->framesPerBlock = dig->blockSize / (dig->channels * dig->bytesPerSample);
    dig->samplesPerBlock = dig->blockSize / dig->bytesPerSample;
    dig->mixBufferBytes = dig->samplesPerBlock * 4;
    dig->mixBuffer = MssAllocLockedMemory(dig->mixBufferBytes);
    if (dig->mixBuffer == NULL) {
        strcpy(g_errorMessage, "Could not allocate build buffer\n");
        if (driver->savedUnk != -1) {
            AIL_restore_USE16_ISR(driver->savedUnk);
        }
        AIL_call_driver(dig->driver, 0x306, 0, 0);
        dig->driver->heldUnk = 0;
        MssFreeDosMemory(dig->dmaLinear, dig->dmaFarPointer, dig->dmaSelector);
        MssFreeLockedMemory(dig, DIG_RECORD_SIZE);
        return NULL;
    }
    dig->sampleCount = g_mixerChannelCount;
    dig->samples = MssAllocLockedMemory(dig->sampleCount * SAMPLE_RECORD_SIZE);
    if (dig->samples == NULL) {
        strcpy(g_errorMessage, "Could not allocate SAMPLE structures\n");
        if (driver->savedUnk != -1) {
            AIL_restore_USE16_ISR(driver->savedUnk);
        }
        AIL_call_driver(dig->driver, 0x306, 0, 0);
        dig->driver->heldUnk = 0;
        MssFreeDosMemory(dig->dmaLinear, dig->dmaFarPointer, dig->dmaSelector);
        MssFreeLockedMemory(dig->mixBuffer, dig->mixBufferBytes);
        MssFreeLockedMemory(dig, DIG_RECORD_SIZE);
        return NULL;
    }
    for (j = 0; j < dig->sampleCount; j++) {
        dig->samples[j].state = AIL_SAMPLE_FREE;
        dig->samples[j].dig = dig;
    }

    dig->timer = AIL_register_timer_ptr(MssDigTimerCallback);
    if (dig->timer == MSS_TIMER_NONE) {
        strcpy(g_errorMessage, "Out of timer handles\n");
        if (driver->savedUnk != -1) {
            AIL_restore_USE16_ISR(driver->savedUnk);
        }
        AIL_call_driver(dig->driver, 0x306, 0, 0);
        dig->driver->heldUnk = 0;
        MssFreeDosMemory(dig->dmaLinear, dig->dmaFarPointer, dig->dmaSelector);
        MssFreeLockedMemory(dig->samples, dig->sampleCount * SAMPLE_RECORD_SIZE);
        MssFreeLockedMemory(dig->mixBuffer, dig->mixBufferBytes);
        MssFreeLockedMemory(dig, DIG_RECORD_SIZE);
        return NULL;
    }
    AIL_set_timer_user_ptr(dig->timer, dig);
    AIL_set_timer_frequency(dig->timer, g_preferences[0]);
    AIL_start_timer(dig->timer);
    dig->driver->shutdown = MssShutdownDigDriver;
    dig->driver->shutdownArg = dig;
    MssClearBuildBuffer(dig);
    MssOutputBuildBuffer(dig, 0);
    MssOutputBuildBuffer(dig, 1);
    return dig;
}

/* FUNCTION: HST 0x00075500 */
DigDriver *__cdecl MssInstallDigDriverFile(char *fileName, int *io)
{
    void *image;
    Driver *driver;
    DigDriver *dig;

    image = MssLoadFile(fileName, 0);
    if (image == 0) {
        strcpy(g_errorMessage, "Driver file not found\n");
        return 0;
    }
    driver = AIL_install_driver(image, MssGetFileLength(fileName));
    g_freeFunc(image);
    if (driver == 0) {
        return 0;
    }
    dig = MssCreateDigDriver(driver, io);
    if (dig == 0) {
        AIL_uninstall_driver(driver);
    }
    return dig;
}

/* FUNCTION: HST 0x00075580 */
DigDriver *__cdecl MssInstallDigDriverImage(void *driverImage, unsigned int driverSize, int *io)
{
    Driver *driver;
    DigDriver *dig;

    driver = AIL_install_driver(driverImage, driverSize);
    if (driver == 0) {
        return 0;
    }
    dig = MssCreateDigDriver(driver, io);
    if (dig == 0) {
        AIL_uninstall_driver(driver);
    }
    return dig;
}

/* FUNCTION: HST 0x000755C0 */
void __cdecl MssUninstallDigDriver(DigDriver *dig)
{
    AIL_uninstall_driver(dig->driver);
}

/* FUNCTION: HST 0x000755D0 */
int __cdecl MssCountPlayingSamples(DigDriver *dig)
{
    int i, count;

    count = 0;
    for (i = 0; i < dig->sampleCount; i++) {
        if (dig->samples[i].state == AIL_SAMPLE_PLAYING) {
            count++;
        }
    }
    return count;
}

/* FUNCTION: HST 0x00075600 */
Sample *__cdecl MssAllocateSample(DigDriver *dig)
{
    int i;
    Sample *sample;

    MssLockTimerCallbacks();
    for (i = 0; i < dig->sampleCount; i++) {
        if (dig->samples[i].state == AIL_SAMPLE_FREE) {
            break;
        }
    }
    if (i == dig->sampleCount) {
        strcpy(g_errorMessage, "Out of sample handles\n");
        MssUnlockTimerCallbacks();
        return 0;
    }
    sample = dig->samples + i;
    sample->state = AIL_SAMPLE_DONE;
    MssUnlockTimerCallbacks();
    return sample;
}

/* FUNCTION: HST 0x00075670 */
void __cdecl MssReleaseSample(Sample *sample)
{
    if (sample != 0) {
        sample->state = AIL_SAMPLE_FREE;
    }
}
