/* The digital output of the Miles library with the DIG driver's arguments: MssOutputBuildBuffer and MssClearBuildBuffer
 * of the original (p7EC28, 0x7EE29 and 0x7EEBB), as src/miles calls them (p74310.c). The conversion is in
 * src/sound/mixer/output.c (SoundOutputBuildBuffer and SoundClearBuildBuffer), which takes the fields of its job; this
 * file fills the job from the DIG driver the way the original's routines read it.
 *
 * MssOutputBuildBuffer(dig, slot) reads dig->flags (the format), dig->mode, dig->playingCount (the clip flag), the frames
 * per block, the mix buffer and the block addresses, and writes DMA block slot (0 or 1). The DOS routine's block addresses
 * are linear addresses in DOS memory: here they are host addresses in dig->dmaLinear, the block of dig->dmaFarPointer.
 * Not kept: the DOS routines also set the global g_mixFlags. Nothing in the portable build reads it.
 *
 * Build: this file is compiled with compat.h and HST_PACK=4, as src/miles is, because it uses the Miles records. The
 * OutputJob it passes is laid out the same way in output.c (output.h fixes its packing).
 */
#include "compat.h"

#include "miles/miles.h"
#include "sound/mixer/output.h"

#if !defined(HST_PACK) || HST_PACK != 4
#error "miles_output.c must be compiled with -include src/platform/port/compat.h -DHST_PACK=4, as src/miles is"
#endif

/* The host address of the DMA block at linear address linear (dig->blockAddress): the DMA buffer is the block of
 * dig->dmaFarPointer, at dig->dmaLinear, so the block moves by its distance from that far pointer. */
static unsigned char *DmaBlockAddress(const DigDriver *dig, unsigned int linear)
{
    return (unsigned char *)dig->dmaLinear + (linear - MSS_FAR_LINEAR(dig->dmaFarPointer));
}

void __cdecl MssOutputBuildBuffer(DigDriver *dig, int slot)
{
    OutputJob job;

    job.format = dig->flags;
    job.mode = dig->mode;
    job.clip = dig->playingCount != 0;
    job.count = dig->framesPerBlock;
    job.build = dig->mixBuffer;
    job.size = (unsigned int)dig->blockSize;
    /* Both blocks are given: a planar format writes the two channels of a slot from block 0 (output.c, dma[0]). */
    job.dma[0] = DmaBlockAddress(dig, dig->blockAddress[0]);
    job.dma[1] = DmaBlockAddress(dig, dig->blockAddress[1]);
    SoundOutputBuildBuffer(&job, slot);
}

void __cdecl MssClearBuildBuffer(DigDriver *dig)
{
    SoundClearBuildBuffer(dig->mixBuffer, (unsigned int)dig->mixBufferBytes);
}
