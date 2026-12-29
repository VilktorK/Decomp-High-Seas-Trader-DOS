/* Part p75680 of the Miles library (AIL 3.01), unit m7430F: the sample records (MssInitSample to
 * MssGetSampleUserData), the buffer functions (MssGetMinimumBufferSize, MssLoadSampleBuffer, MssGetReadyBuffer) and
 * MssUnlockDigMemory (0x75BC0).
 *
 * The functions from MssLockSampleCode (0x75C78) to MssUnlockSampleCode (0x7626A) are in part p75C78 (unit m75C78,
 * built without the optimizer), not in this file.
 */

#include <string.h>

#include "miles/miles.h"

/* FUNCTION: HST 0x00075680 */
void __cdecl MssInitSample(Sample *sample)
{
    int volume;

    if (sample != NULL) {
        sample->state = AIL_SAMPLE_DONE;
        sample->bufferAddress[0] = NULL;
        sample->bufferLength[0] = 0;
        sample->bufferPosition[0] = 0;
        sample->bufferEmpty[0] = 0;
        sample->bufferAddress[1] = NULL;
        sample->bufferLength[1] = 0;
        sample->bufferPosition[1] = 0;
        sample->bufferEmpty[1] = 1;
        sample->currentBuffer = 0;
        sample->readyState = -2;
        sample->loopCount = 1;
        sample->format = 0;
        sample->flags = 0;
        sample->playbackRate = 0x2b11;
        sample->pan = 0x40;
        sample->sobCallback = NULL;
        sample->eobCallback = NULL;
        volume = g_defaultSampleVolume;
        sample->eosCallback = NULL;
        sample->volume = volume;
        MssUpdateSampleGains(sample);
    }
}

/* FUNCTION: HST 0x00075730 */
unsigned int __cdecl MssGetSampleStatus(Sample *sample)
{
    if (sample == NULL)
        return 0;
    return sample->state;
}

/* FUNCTION: HST 0x00075740 */
void __cdecl MssSetSampleAddress(Sample *sample, void *start, unsigned int length)
{
    if (sample != NULL) {
        sample->bufferAddress[1] = NULL;
        sample->bufferLength[1] = 0;
        sample->bufferAddress[0] = start;
        sample->bufferLength[0] = length;
    }
}

/* FUNCTION: HST 0x00075770 */
void __cdecl MssSetSampleType(Sample *sample, int format, unsigned int flags)
{
    if (sample != NULL && (format != sample->format || flags != sample->flags)) {
        sample->format = format;
        sample->flags = flags;
        MssUpdateSampleGains(sample);
    }
}

/* FUNCTION: HST 0x000757A0 */
int __cdecl MssGetSamplePlaybackRate(Sample *sample)
{
    if (sample == NULL)
        return 0;
    return sample->playbackRate;
}

/* FUNCTION: HST 0x000757B0 */
void __cdecl MssSetSamplePlaybackRate(Sample *sample, int playbackRate)
{
    if (sample != NULL)
        sample->playbackRate = playbackRate;
}

/* FUNCTION: HST 0x000757C0 */
int __cdecl MssGetSampleVolume(Sample *sample)
{
    if (sample == NULL)
        return 0;
    return sample->volume;
}

/* FUNCTION: HST 0x000757D0 */
void __cdecl MssSetSampleVolume(Sample *sample, int volume)
{
    if (sample != NULL && volume != sample->volume) {
        sample->volume = volume;
        MssUpdateSampleGains(sample);
    }
}

/* FUNCTION: HST 0x000757F0 */
int __cdecl MssGetSamplePan(Sample *sample)
{
    if (sample == NULL)
        return 0;
    return sample->pan;
}

/* FUNCTION: HST 0x00075800 */
void __cdecl MssSetSamplePan(Sample *sample, int pan)
{
    if (sample != NULL && pan != sample->pan) {
        sample->pan = pan;
        MssUpdateSampleGains(sample);
    }
}

/* FUNCTION: HST 0x00075820 */
unsigned int __cdecl MssGetSamplePosition(Sample *sample)
{
    if (sample == NULL)
        return 0;
    return sample->bufferPosition[sample->currentBuffer];
}

/* FUNCTION: HST 0x00075840 */
void __cdecl MssSetSamplePosition(Sample *sample, unsigned int position)
{
    if (sample != NULL)
        sample->bufferPosition[sample->currentBuffer] = position;
}

/* FUNCTION: HST 0x00075860 */
int __cdecl MssGetSampleLoopCount(Sample *sample)
{
    if (sample == NULL)
        return -1;
    return sample->loopCount;
}

/* FUNCTION: HST 0x00075880 */
void __cdecl MssSetSampleLoopCount(Sample *sample, int loopCount)
{
    if (sample != NULL)
        sample->loopCount = loopCount;
}

/* FUNCTION: HST 0x00075890 */
void __cdecl MssStartSample(Sample *sample)
{
    int cur;

    if (sample != NULL && sample->state != AIL_SAMPLE_FREE) {
        cur = sample->currentBuffer;
        if (sample->bufferLength[cur] != 0 && sample->bufferAddress[cur] != NULL) {
            sample->bufferPosition[cur] = 0;
            sample->state = AIL_SAMPLE_PLAYING;
            MssStartDigPlayback(sample->dig);
        }
    }
}

/* FUNCTION: HST 0x00075910 */
void __cdecl MssStopSample(Sample *sample)
{
    if (sample != NULL && sample->state == AIL_SAMPLE_PLAYING)
        sample->state = AIL_SAMPLE_STOPPED;
}

/* FUNCTION: HST 0x00075930 */
void __cdecl MssResumeSample(Sample *sample)
{
    if (sample != NULL && sample->state == AIL_SAMPLE_STOPPED)
        sample->state = AIL_SAMPLE_PLAYING;
}

/* FUNCTION: HST 0x00075950 */
/* The original loads the end-of-buffer callback before it sets the state, and then tests the field again. The
 * assignment to eob keeps that load first; the test reads the field, which Watcom takes from the same register. */
void __cdecl MssEndSample(Sample *sample)
{
    SampleCallback eob;

    if (sample != NULL && sample->state != AIL_SAMPLE_FREE && sample->state != AIL_SAMPLE_DONE) {
        eob = sample->eobCallback;
        sample->state = AIL_SAMPLE_DONE;
        if (sample->eobCallback != NULL)
            sample->eobCallback(sample);
        if (sample->eosCallback != NULL)
            sample->eosCallback(sample);
    }
}

/* FUNCTION: HST 0x000759A0 */
SampleCallback __cdecl MssSetSampleSobCallback(Sample *sample, SampleCallback callback)
{
    SampleCallback previous;

    if (sample == NULL)
        return NULL;
    previous = sample->sobCallback;
    sample->sobCallback = callback;
    return previous;
}

/* FUNCTION: HST 0x000759C0 */
SampleCallback __cdecl MssSetSampleEobCallback(Sample *sample, SampleCallback callback)
{
    SampleCallback previous;

    if (sample == NULL)
        return NULL;
    previous = sample->eobCallback;
    sample->eobCallback = callback;
    return previous;
}

/* FUNCTION: HST 0x000759E0 */
SampleCallback __cdecl MssSetSampleEosCallback(Sample *sample, SampleCallback callback)
{
    SampleCallback previous;

    if (sample == NULL)
        return NULL;
    previous = sample->eosCallback;
    sample->eosCallback = callback;
    return previous;
}

/* FUNCTION: HST 0x00075A00 */
void __cdecl MssSetSampleUserData(Sample *sample, unsigned int index, int value)
{
    if (sample != NULL)
        sample->userData[index] = value;
}

/* FUNCTION: HST 0x00075A20 */
int __cdecl MssGetSampleUserData(Sample *sample, unsigned int index)
{
    if (sample == NULL)
        return 0;
    return sample->userData[index];
}

/* FUNCTION: HST 0x00075A50 */
/* The jump table in front of the function (0x75A38) is the switch on the format. Cases 1 and 2 have a body each: a
 * grouped `case 1: case 2:` gives Watcom no table. For a format above 3, nothing sets bytesPerSample, as in the
 * original, which reads the EDX of its caller there. The divisor is read from sample->bufferLength[1] at each use:
 * the original keeps one load of it in ebp, and a local `divisor` takes ebx instead (0.826, not a match). */
int __cdecl MssGetMinimumBufferSize(Sample *sample, int scaleUnk, int format)
{
    int bytesPerSample, result;

    switch (format) {
    case 0:
        bytesPerSample = 1;
        break;
    case 1:
        bytesPerSample = 2;
        break;
    case 2:
        bytesPerSample = 2;
        break;
    case 3:
        bytesPerSample = 4;
        break;
    }
    result = (((bytesPerSample * sample->bufferLength[0]) / (sample->playbackRate * sample->volume)) * scaleUnk)
             / sample->bufferLength[1];
    if (scaleUnk != sample->bufferLength[1] && scaleUnk * 2 != sample->bufferLength[1]
        && scaleUnk * 4 != sample->bufferLength[1])
        result += 4;
    return result;
}

/* FUNCTION: HST 0x00075AD0 */
void __cdecl MssLoadSampleBuffer(Sample *sample, unsigned int bufferNum, void *buffer, unsigned int length)
{
    if (sample != NULL) {
        sample->bufferEmpty[bufferNum] = (length == 0);
        sample->bufferPosition[bufferNum] = 0;
        sample->bufferLength[bufferNum] = length;
        sample->bufferAddress[bufferNum] = buffer;
        if (length != 0 && sample->state != AIL_SAMPLE_PLAYING) {
            sample->state = AIL_SAMPLE_PLAYING;
            MssStartDigPlayback(sample->dig);
        }
    }
}

/* FUNCTION: HST 0x00075B60 */
int __cdecl MssGetReadyBuffer(Sample *sample)
{
    if (sample == NULL)
        return -1;
    switch ((unsigned int)sample->readyState) {
    case 0xfffffffeU:
        sample->bufferEmpty[1] = 0;
        sample->readyState = -1;
        return 0;
    case 0xffffffffU:
        sample->readyState = sample->currentBuffer;
        return 1;
    }
    if (sample->readyState == sample->currentBuffer)
        return -1;
    sample->readyState = sample->currentBuffer;
    return sample->currentBuffer ^ 1;
}

/* FUNCTION: HST 0x00075BC0 */
void MssUnlockDigMemory(void)
{
    if (g_digMemoryLocked != 0) {
        MssUnlockLinearRange(MssLockDigMemory, MssUnlockDigMemory);
        MssUnlockMemory(&g_panGainTable, 0x80);
        MssUnlockMemory(&g_digCallbackActive, 4);
        MssUnlockMemory(&g_currentDig, 4);
        MssUnlockMemory(&g_digCallRegsUnk, 0xc);
        MssUnlockMemory(&g_digSavedFlags, 4);
        MssUnlockMemory(&g_digPlayingCount, 4);
        MssUnlockMemory(&g_digSamplesLeft, 4);
        MssUnlockMemory(&g_digPositionUnk, 4);
        MssUnlockMemory(&g_digSampleCursor, 4);
        g_digMemoryLocked = 0;
    }
}
