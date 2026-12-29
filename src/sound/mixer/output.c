/* The output conversion of the portable build (see output.h). The 60 converters that MssMixRoutineTable holds at index
 * 0 to 127 are one conversion here, decoded from the format bits that SoundOutputBuildBuffer computes. The rows O00 to
 * O7F of docs/translation/mixers/TRANSLATION-MANIFEST.md name each converter. Samples are written byte by byte, so
 * the output is the same on every processor and byte order.
 */
#include <stddef.h>

#include "sound/mixer/output.h"

#define OUT_SIGNED 0x01
#define OUT_SWAP 0x02
#define OUT_BIG 0x04
#define OUT_PLANAR 0x08
#define OUT_STEREO 0x10
#define OUT_16BIT 0x20
#define OUT_CLIP 0x40

/* The value limited to the 16-bit range. */
static int ClampToInt16(int value)
{
    if (value > 32767)
        return 32767;
    if (value < -32768)
        return -32768;
    return value;
}

/* Writes one build value as the device sample at at, in the format of flags. */
static void PutSample(unsigned char *at, int value, int flags)
{
    unsigned int bits;

    if ((flags & OUT_CLIP) != 0)
        value = ClampToInt16(value);
    bits = (unsigned int)value;
    if ((flags & OUT_SIGNED) == 0)
        bits ^= 0x8000u;
    if ((flags & OUT_16BIT) == 0) {
        at[0] = (unsigned char)((bits >> 8) & 0xFFu);
    } else if ((flags & OUT_BIG) != 0) {
        at[0] = (unsigned char)((bits >> 8) & 0xFFu);
        at[1] = (unsigned char)(bits & 0xFFu);
    } else {
        at[0] = (unsigned char)(bits & 0xFFu);
        at[1] = (unsigned char)((bits >> 8) & 0xFFu);
    }
}

/* Converts count frames of build into the device buffers: first for channel 0, second for channel 1 of a planar
 * format. Interleaved formats put channel 1 right after channel 0 of the same frame.
 */
static void ConvertFrames(int flags, const int *build, int count, unsigned char *first, unsigned char *second)
{
    const int channels = (flags & OUT_STEREO) != 0 ? 2 : 1;
    const int width = (flags & OUT_16BIT) != 0 ? 2 : 1;
    const int swap = channels == 2 && (flags & OUT_SWAP) != 0;
    int frame;

    for (frame = 0; frame < count; frame++) {
        int channel;
        for (channel = 0; channel < channels; channel++) {
            /* Memory channel 0 holds build channel 1 when the channels are swapped. */
            int from = swap ? 1 - channel : channel;
            int value = build[frame * channels + from];
            unsigned char *at;

            if ((flags & OUT_PLANAR) != 0)
                at = (channel == 0 ? first : second) + frame * width;
            else
                at = first + (frame * channels + channel) * width;
            PutSample(at, value, flags);
        }
    }
}

void SoundOutputBuildBuffer(const OutputJob *job, int slot)
{
    int flags = job->format & 0x0F;
    const unsigned int half = job->size / 2;
    unsigned char *first;
    unsigned char *second = NULL;

    if (job->mode == 2 || job->mode == 3)
        flags |= OUT_STEREO;
    if (job->mode == 1 || job->mode == 3)
        flags |= OUT_16BIT;
    if (job->clip != 0)
        flags |= OUT_CLIP;

    if ((job->format & 0x20) != 0) {
        /* Two planes: the slot starts half a buffer further on, and the second plane one size after the first. */
        flags |= OUT_PLANAR;
        first = job->dma[0] + half * (unsigned int)slot;
        second = job->dma[0] + job->size + half * (unsigned int)slot;
    } else {
        first = job->dma[slot];
        if ((job->format & OUT_PLANAR) != 0)
            second = first + half;
    }
    ConvertFrames(flags, job->build, job->count, first, second);
}

void SoundClearBuildBuffer(int *build, unsigned int bytes)
{
    unsigned char *at = (unsigned char *)build;
    unsigned int i;

    for (i = 0; i < bytes; i++)
        at[i] = 0;
}
