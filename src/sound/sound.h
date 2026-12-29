/* Sound for the portable build: the digital voice mixer and the FM synthesizer (Nuked OPL3, in
 * third_party/nuked-opl3). Implemented in src/sound. The DOS build plays sound through Miles and does
 * not use this header.
 */
#ifndef HST_SOUND_SOUND_H
#define HST_SOUND_SOUND_H

/* One call of the voice mixer: adds a playing sample into the build buffer of its driver. It is
 * the state that the Miles mixer reads (src/miles, parts p7CF20 and p7EC28 of the original):
 * MssMixSample sets it up, and the mix stops when source or build reaches its end.
 */
typedef struct MixJob {
    /* g_mixFlags, 0 to 127. The mixer is MssMixRoutineTable[128 + flags]: bit 0x1 stereo output,
     * 0x2 stereo source, 0x4 swapped source channels, 0x8 16-bit source, 0x10 signed source (no
     * volume table), 0x20 resampling by the rate step, 0x40 volume and pan table in use.
     */
    int flags;
    /* The files with Watcom's packing and the plain ones must lay out the pointers alike. */
    int padding;
    /* In: g_samplePos, the next source byte (ESI). */
    const unsigned char *source;
    /* g_mixSourceEnd: the mix stops when source reaches it. */
    const unsigned char *sourceEnd;
    /* In: g_buildBufferStart, the next int32 accumulator (EDI). Each output adds one int32 per channel,
     * so a stereo output advances build by two.
     */
    int *build;
    /* g_mixBufferEnd: the mix stops when build reaches it. */
    int *buildEnd;
    /* In: the fraction of the source position as a 32-bit fraction (ECX). MssMixSample passes
     * 0x80000000 at every call.
     */
    unsigned int fraction;
    /* g_mixFracStep: the fraction part of the 16.16 rate step, as a 32-bit fraction. Added to
     * fraction for each output.
     */
    unsigned int fractionStep;
    /* g_mixSourceStep: the source advance of one output in bytes. sourceStep[0] when the fraction
     * does not wrap, sourceStep[1] when it does (the integer step with one more, doubled for
     * stereo and 16-bit sources).
     */
    unsigned int sourceStep[2];
    /* In: the voice's volume and pan table (EDX, sample + 0x48), used when flags has 0x40. Two
     * tables of 256 int32 values: channel 0 at volume[0] to volume[255], channel 1 at volume[256]
     * to volume[511]. Each is indexed by the unsigned source byte.
     */
    const int *volume;
    /* Out: where the mix leaves source (ESI), the next byte to mix. */
    const unsigned char **sourceOut;
    /* Out: where the mix leaves build (EDI), the next accumulator to fill. */
    int **buildOut;
} MixJob;

/* Adds one voice into the build buffer as job describes, and stores where the mix stopped in
 * *job->sourceOut and *job->buildOut.
 */
void SoundMix(const MixJob *job);
/* Resets the FM synthesizer, at rate frames per second, and loads its driver. The driver's own calls then start it. */
void FmLoad(int rate);
/* FmLoad and the game's install of the driver. */
void FmStart(int rate);
/* Writes value to OPL3 register reg (0x000 to 0x1FF; bit 8 selects the second register bank). */
void FmWrite(int reg, int value);
/* Sends one MIDI-style channel message to the FM synthesizer: a status byte and two data bytes. */
void FmMessage(int status, int data1, int data2);
/* Advances the FM state by one driver tick. */
void FmTick(void);
/* The volumes of the player, in percent: of the FM synthesizer, and of the digital voices. */
extern int g_musicVolume;
extern int g_effectsVolume;
/* Renders count stereo frames into frames (2 shorts per frame, left then right). */
void FmFill(short *frames, int count);

#endif
