/* The voice mixer of the portable build: SoundMix adds one playing sample into the int32 build buffer.
 *
 * It replaces the mixer routines that MssMixRoutineTable holds at index 128 + flags (manifest rows M00 to M6F in
 * docs/translation/mixers/TRANSLATION-MANIFEST.md). Each of those routines does the same loop with other source
 * fetches, so one loop serves all of them, decoded from the bits of the flags. Every source value is read byte by
 * byte, with the 16-bit words little-endian, so the code does not depend on the processor or the byte order.
 *
 * The loop has the shape of the original: the source is checked before each frame and the build buffer after it. So
 * a mix that starts with the build buffer already full still writes one frame past buildEnd, as the original does
 * (manifest, Conditions the original relies on). The caller must leave room for that frame.
 */
#include "sound/sound.h"

#define MIX_STEREO_OUT 0x01
#define MIX_STEREO_SRC 0x02
#define MIX_SWAP_SRC 0x04
#define MIX_SRC16 0x08
#define MIX_SIGNED 0x10
#define MIX_RESAMPLE 0x20
#define MIX_VOLUME 0x40

/* The int16 value of the raw 16-bit pattern: the routines add it as a signed word. */
static int ToSigned16(unsigned int raw)
{
    if (raw >= 0x8000u)
        return (int)raw - 65536;
    return (int)raw;
}

/* The sum of two int32 values with wrap-around, as the add of the routines. */
static int AddWrap(int sum, int value)
{
    return (int)((unsigned int)sum + (unsigned int)value);
}

void SoundMix(const MixJob *job)
{
    const int flags = job->flags & 0x7F;
    const int wide = (flags & MIX_SRC16) != 0;
    const int stereoSource = (flags & MIX_STEREO_SRC) != 0;
    const int swap = (flags & MIX_SWAP_SRC) != 0;
    const int channels = (flags & MIX_STEREO_OUT) != 0 ? 2 : 1;
    const int volume = (flags & MIX_VOLUME) != 0;
    const int resample = (flags & MIX_RESAMPLE) != 0;
    /* The 8-bit mono resamplers (flags 0x20, 0x21, 0x30, 0x31, 0x60, 0x61) advance the source by sourceStep[0] plus the
     * carry (adc esi, [step0]). Every other resampler adds sourceStep[carry]. The two rules agree when sourceStep[1] is
     * one more than sourceStep[0], which MssMixSample always sets for the first group (manifest, Conditions).
     */
    const int plainStep = (flags & (MIX_STEREO_SRC | MIX_SRC16)) == 0;
    /* Unsigned samples have bit 15 flipped, which turns offset binary into two's complement. */
    const unsigned int flip = (flags & MIX_SIGNED) != 0 ? 0 : 0x8000u;
    const int width = wide ? 2 : 1;
    /* Source bytes of one output frame when the source is not resampled. */
    const int frame = (stereoSource ? 2 : 1) * width;
    const unsigned char *source = job->source;
    int *build = job->build;
    unsigned int fraction = job->fraction;

    /* Each pass checks the source before the frame (the frame must start before sourceEnd) and the build buffer after
     * it. A frame that starts before sourceEnd reads all its bytes, so up to three bytes past it, as the original does:
     * the caller keeps those bytes readable.
     */
    for (;;) {
        int out;

        if (source >= job->sourceEnd)
            break;
        for (out = 0; out < channels; out++) {
            /* Output channel out reads the first source sample, or the second one when the channels are swapped. */
            int from = stereoSource ? (swap ? 1 - out : out) : 0;
            const unsigned char *at = source + from * width;
            int value;

            if (volume) {
                /* The volume table is indexed by the high byte: the byte of an 8-bit sample, or the second byte
                 * of a 16-bit one. Table 0 serves output channel 0; table 1, which starts 256 int32 later, serves
                 * channel 1.
                 */
                unsigned int index = wide ? at[1] : at[0];
                value = job->volume[out * 256 + (int)index];
            } else {
                /* An 8-bit sample is its byte in the high half of the 16-bit pattern. */
                unsigned int raw = wide ? (unsigned int)at[0] | ((unsigned int)at[1] << 8)
                                        : (unsigned int)at[0] << 8;
                value = ToSigned16(raw ^ flip);
            }
            build[out] = AddWrap(build[out], value);
        }

        if (resample) {
            /* The fraction advances by the rate step. A carry out of it moves the source on by one more step. */
            unsigned int next = fraction + job->fractionStep;
            int carry = next < fraction;
            fraction = next;
            source += plainStep ? job->sourceStep[0] + carry : job->sourceStep[carry];
        } else {
            source += frame;
        }
        build += channels;
        if (build >= job->buildEnd)
            break;
    }
    *job->sourceOut = source;
    *job->buildOut = build;
}
