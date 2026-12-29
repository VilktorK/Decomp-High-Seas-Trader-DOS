/* The output conversion of the portable build: the int32 build buffer of a mix becomes the device samples of one
 * DMA slot. SoundOutputBuildBuffer and SoundClearBuildBuffer are the portable forms of the routines MssOutputBuildBuffer
 * and MssClearBuildBuffer of the original (p7EC28). src/platform/port/miles_output.c gives those Miles names with the
 * DIG driver's arguments, and the converters of MssMixRoutineTable 0 to 127 are in output.c. The rows of
 * docs/translation/mixers/TRANSLATION-MANIFEST.md say which branch went where.
 */
#ifndef HST_SOUND_MIXER_OUTPUT_H
#define HST_SOUND_MIXER_OUTPUT_H

/* The fields of the DIG driver that the conversion reads. The port fills these from its own device setup.
 * The job is built in miles_output.c, which is compiled with the Miles packing (HST_PACK 4, compat.h), and it is read
 * here, which is compiled unpacked. The padding word keeps dma on an 8-byte offset, so both layouts are the same (48
 * bytes on a 64-bit host); without it the packed layout would put dma at offset 28.
 */
typedef struct OutputJob {
    /* Format bits: 0x1 signed samples (no flip of bit 15), 0x2 swapped channels, 0x4 big-endian 16-bit samples,
     * 0x8 planar (channel 1 in its own buffer, half a slot on), 0x20 two planes: slot s is the half at s * size / 2
     * from dma[0], and the second plane starts one size after dma[0].
     */
    int format;
    /* 0 mono 8-bit, 1 mono 16-bit, 2 stereo 8-bit, 3 stereo 16-bit. */
    int mode;
    /* Nonzero: clip each value to the 16-bit range before the conversion. */
    int clip;
    /* Frames to convert (one int32 per mono frame, two per stereo frame). Zero converts nothing. */
    int count;
    /* The build buffer: count frames of int32 values, channel 0 then channel 1 for stereo. */
    const int *build;
    /* Bytes of one slot's buffer, or with the two-plane format of one plane (both slots). */
    unsigned int size;
    /* Padding that keeps the layouts of the packed and the unpacked build the same. Not used. */
    unsigned int padding;
    /* The DMA buffers of slot 0 and slot 1. With the two-plane format, dma[0] is the base of both planes. */
    unsigned char *dma[2];
} OutputJob;

/* Converts the build buffer of job into the DMA slot (0 or 1) that job names. Writes only the bytes of the slot
 * and, for planar formats, of the second channel of the slot.
 */
void SoundOutputBuildBuffer(const OutputJob *job, int slot);

/* Zeroes the first bytes bytes of the build buffer at build. */
void SoundClearBuildBuffer(int *build, unsigned int bytes);

#endif
