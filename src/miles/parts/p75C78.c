/* Part p75C78 of the Miles library (AIL 3.01), unit m75C78: the sample code lock and unlock, the Creative Voice block
 * length and sample finish helpers, the Creative Voice and WAVE playback (MssRunVocBlocks, MssSetWaveSample,
 * MssAllocateFileSample, MssSetSampleFile), the end-of-sample callback and the Creative Voice end callback.
 */

#include <string.h>

#include "miles/miles.h"
#include "platform/disk.h"

/* FUNCTION: HST 0x00075C78 */
void MssLockSampleCode(void)
{
    if (g_sampleCodeLocked == 0) {
        MssLockLinearRange(MssLockSampleCode, MssUnlockSampleCode);
        g_sampleCodeLocked = 1;
    }
}

/* FUNCTION: HST 0x00075CA4 */
unsigned int __cdecl MssGetVocBlockLength(char *block)
{
    return DISK_LE32(*(unsigned int *)block) >> 8;
}

/* FUNCTION: HST 0x00075CAE */
void __cdecl MssFinishSample(Sample *sample)
{
    if (sample->eofCallback != NULL)
        sample->eofCallback(sample);
    if (sample->finishUnk > 0)
        AIL_release_sample_handle(sample);
    sample->finishUnk = -1;
}

/* FUNCTION: HST 0x00075D0C */
void __cdecl MssRunVocBlocks(Sample *sample, int start)
{
    int done;
    char *block;

    done = 0;
    while (done == 0) {
        block = sample->vocBlock;
        switch (*block) {
        case 0:
            MssFinishSample(sample);
            return;
        case 1:
            if (sample->vocMarkerHit != 0) {
                AIL_set_sample_address(sample, block + 6, MssGetVocBlockLength(block) - 2);
                AIL_set_sample_playback_rate(sample, 1000000U / (0x100U - *(unsigned char *)(block + 4)));
                AIL_set_sample_type(sample, 0, 0);
                if (start != 0)
                    AIL_start_sample(sample);
                done = 1;
            }
            break;
        case 4:
            if (sample->vocStartMarker != -1) {
                if (DISK_LE16(*(short *)(block + 4)) == sample->vocStartMarker)
                    sample->vocMarkerHit = 1;
                else
                    sample->vocMarkerHit = 0;
            }
            break;
        case 6:
            sample->vocLoopBlock = block;
            sample->vocLoopCount = DISK_LE16(*(unsigned short *)(block + 4));
            break;
        case 7:
            if (sample->vocLoopCount != 0xffff && sample->vocLoopCount-- == 0)
                break;
            block = sample->vocLoopBlock;
            break;
        case 8:
            if (sample->vocMarkerHit != 0) {
                if (block[7] != 0) {
                    AIL_set_sample_type(sample, 2, 0);
                    AIL_set_sample_playback_rate(sample, 128000000U / (65536U - DISK_LE16(*(unsigned short *)(block + 4))));
                } else {
                    AIL_set_sample_type(sample, 0, 0);
                    AIL_set_sample_playback_rate(sample, 256000000U / (65536U - DISK_LE16(*(unsigned short *)(block + 4))));
                }
                block = block + MssGetVocBlockLength(block) + 4;
                AIL_set_sample_address(sample, block + 6, MssGetVocBlockLength(block) - 2);
                if (start != 0)
                    AIL_start_sample(sample);
                done = 1;
            }
            break;
        case 9:
            if (sample->vocMarkerHit != 0) {
                AIL_set_sample_address(sample, block + 0x10, MssGetVocBlockLength(block) - 0xc);
                AIL_set_sample_playback_rate(sample, DISK_LE32(*(int *)(block + 4)));
                if (block[9] == 1 && DISK_LE16(*(short *)(block + 10)) == 0)
                    AIL_set_sample_type(sample, 0, 0);
                else if (block[9] == 2 && DISK_LE16(*(short *)(block + 10)) == 0)
                    AIL_set_sample_type(sample, 2, 0);
                else if (block[9] == 1 && DISK_LE16(*(short *)(block + 10)) == 4)
                    AIL_set_sample_type(sample, 1, 1);
                else if (block[9] == 2 && DISK_LE16(*(short *)(block + 10)) == 4)
                    AIL_set_sample_type(sample, 3, 1);
                if (start != 0)
                    AIL_start_sample(sample);
                done = 1;
            }
            break;
        }
        sample->vocBlock = block + MssGetVocBlockLength(block) + 4;
    }
}

/* FUNCTION: HST 0x00075F63 */
void __cdecl MssVocEndOfSample(Sample *sample)
{
    MssRunVocBlocks(sample, 1);
}

/* FUNCTION: HST 0x00075F73 */
void __cdecl MssSetWaveSample(char *waveImage, Sample *sample)
{
    char *chunk;

    chunk = waveImage + 0xc;
    while (strnicmp(chunk, "fmt ", 4) != 0)
        chunk = chunk + DISK_LE32(*(int *)(chunk + 4)) + 8 + (DISK_LE32(*(int *)(chunk + 4)) & 1);
    if (DISK_LE16(*(short *)(chunk + 10)) == 1 && DISK_LE16(*(short *)(chunk + 0x16)) == 8) {
        AIL_set_sample_type(sample, 0, 0);
    } else if (DISK_LE16(*(short *)(chunk + 10)) == 2 && DISK_LE16(*(short *)(chunk + 0x16)) == 8) {
        AIL_set_sample_type(sample, 2, 0);
    } else if (DISK_LE16(*(short *)(chunk + 10)) == 1 && DISK_LE16(*(short *)(chunk + 0x16)) == 0x10) {
        AIL_set_sample_type(sample, 1, 1);
    } else if (DISK_LE16(*(short *)(chunk + 10)) == 2 && DISK_LE16(*(short *)(chunk + 0x16)) == 0x10) {
        AIL_set_sample_type(sample, 3, 1);
    }
    AIL_set_sample_playback_rate(sample, DISK_LE32(*(int *)(chunk + 0xc)));
    chunk = waveImage + 0xc;
    while (strnicmp(chunk, "data", 4) != 0)
        chunk = chunk + DISK_LE32(*(int *)(chunk + 4)) + 8 + (DISK_LE32(*(int *)(chunk + 4)) & 1);
    AIL_set_sample_address(sample, chunk + 8, DISK_LE32(*(unsigned int *)(chunk + 4)));
}

/* FUNCTION: HST 0x0007604B */
Sample *__cdecl MssAllocateFileSample(DigDriver *dig, void *fileImage, int startMarker)
{
    Sample *sample;
    char *image;
    int kind;

    MssLockSampleCode();
    if (strnicmp(fileImage, "Creative", 8) == 0) {
        kind = 0;
    } else {
        if (strnicmp((char *)fileImage + 8, "WAVE", 4) != 0) {
            strcpy(g_errorMessage, "Unrecognized digital audio file type\n");
            return NULL;
        }
        kind = 1;
    }
    image = fileImage;
    sample = AIL_allocate_sample_handle(dig);
    if (sample != NULL) {
        AIL_init_sample(sample);
        sample->eofCallback = NULL;
        switch (kind) {
        case 0:
            sample->vocBlock = image + DISK_LE16(*(unsigned short *)(image + 0x14));
            sample->vocStartMarker = startMarker;
            sample->vocMarkerHit = (startMarker == -1);
            sample->finishUnk = 1;
            AIL_register_EOS_callback(sample, MssVocEndOfSample);
            MssRunVocBlocks(sample, 0);
            break;
        case 1:
            sample->finishUnk = 1;
            AIL_register_EOS_callback(sample, MssFinishSample);
            MssSetWaveSample(image, sample);
            break;
        }
        if (sample->finishUnk == -1) {
            strcpy(g_errorMessage, "Invalid or missing data block\n");
            return NULL;
        }
        return sample;
    }
    return NULL;
}

/* FUNCTION: HST 0x00076176 */
int __cdecl MssSetSampleFile(Sample *sample, void *fileImage, int startMarker)
{
    char *image;
    int kind;

    kind = strnicmp(fileImage, "Creative", 8);
    if (kind != 0) {
        if (strnicmp((char *)fileImage + 8, "WAVE", 4) != 0) {
            strcpy(g_errorMessage, "Unrecognized digital audio file type\n");
            return 0;
        }
        kind = 1;
    }
    image = fileImage;
    switch (kind) {
    case 0:
        sample->vocBlock = image + DISK_LE16(*(unsigned short *)(image + 0x14));
        sample->vocStartMarker = startMarker;
        sample->vocMarkerHit = (startMarker == -1);
        sample->finishUnk = 0;
        MssRunVocBlocks(sample, 0);
        break;
    case 1:
        sample->finishUnk = 0;
        MssSetWaveSample(image, sample);
        break;
    }
    if (sample->finishUnk == -1) {
        strcpy(g_errorMessage, "Invalid or missing data block\n");
        return 0;
    }
    return 1;
}

/* FUNCTION: HST 0x0007624E */
SampleCallback __cdecl MssSetSampleEofCallback(Sample *sample, SampleCallback callback)
{
    SampleCallback previous;

    if (sample == NULL)
        return NULL;
    previous = sample->eofCallback;
    sample->eofCallback = callback;
    return previous;
}

/* FUNCTION: HST 0x0007626A */
void MssUnlockSampleCode(void)
{
    if (g_sampleCodeLocked != 0) {
        MssUnlockLinearRange(MssLockSampleCode, MssUnlockSampleCode);
        g_sampleCodeLocked = 0;
    }
}
