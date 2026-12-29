/* The sound driver layer of the portable build: what the Miles library's real-mode drivers did in DOS, emulated at the
 * boundary of AIL_call_driver, and the audio output that the drivers' hardware made.
 *
 * In DOS the library calls its drivers through INT 66h (MssCallDriver, p730F4 0x73793). The drivers are the files of
 * original/DRIVERS that the game installs for a Sound Blaster Pro: SBPRO.DIG (digital output, AIL3DIG) and SBPRO2.MDI
 * (the FM music driver, AIL3MDI, translated in src/sound/fm). Their code is 16-bit, so it does not run here. This file
 * does not run it either: MssCallDriver answers each function number with the result the driver's own code gives, and
 * the state the code keeps in its image (the block table, the position word, the queue, the name) is kept in the
 * image, at the same offsets. The offsets and results were read from the driver's code (the handler at the vector of
 * the image, its dispatch tables, and each function); src/platform/port/miles_driver.md says which results are not read.
 *
 * The digital output is the Sound Blaster's DMA: two blocks of the DMA buffer played in turn, the card's interrupt at
 * the end of each block (the driver's ISR toggles the position word), and the DAC's rate from the time constant that
 * the driver programs. HstSoundRun moves the timers and the card together, in microseconds, and runs each tick and each
 * block end at its own time. HstMilesFill makes the audio: for each frame of the device it runs that time, then adds the
 * byte that the DAC plays and the frame of the FM synthesizer. The headless build calls HstSoundRun from its own clock.
 *
 * MssMixSample is the mixer's set-up of p7EC28 (0x7EC28) in C; the mix itself is SoundMix (src/sound/mixer).
 *
 * Build: this file is compiled with compat.h and HST_PACK=4, as src/miles is: MssMixSample and the driver code read the
 * Miles records by their field names, so their layout must be the one the Miles parts use.
 */
#include "compat.h"

#include <string.h>

#include "miles/miles.h"
#include "sound/sound.h"
#include "sound/fm/fm_driver.h"
#include "platform/disk.h"
#include "miles_port.h"
#ifdef HST_HEADLESS
#include "../headless/state.h"
#endif

char g_mssNullMemory[256];

#if !defined(HST_PACK) || HST_PACK != 4
#error "miles_driver.c must be compiled with -include src/platform/port/compat.h -DHST_PACK=4, as src/miles is"
#endif

/* The device rate of the portable build: the digital output, the FM synthesizer and the device all use it. */
#define HST_AUDIO_RATE 44100
/* The card that the drivers find: a Sound Blaster Pro 2 with the settings that its maker gave it, the first of the six
 * that SBPRO.DIG tries. */
#define CARD_PORT 0x220
#define CARD_IRQ 7
#define CARD_DMA 1
#define CARD_DSP_VERSION 0x0302
/* The driver's shutdown waits this many retraces after it turns the speaker off. */
#define CARD_OFF_RETRACES 22

/* SBPRO.DIG, offsets in the file (its own code: the handler at the vector 0x11A, the functions at 0x734 to 0xA74). */
#define DIG_MODE_TABLE 0x03BC       /* 0x301 returns cs:0x3BC: 16 flag bytes, then four entries of 14 bytes */
#define DIG_BLOCK_TABLE 0x04AC      /* 0x301 returns cs:0x4AC: the far pointers of block 0 and block 1 */
#define DIG_POSITION 0x04B4         /* the position word: block 0 or 1 that plays, -1 when stopped */
#define DIG_IO_NAME 0x04B6          /* the name of the environment variable */
#define DIG_IO_TABLE 0x04BE         /* the settings that the library tries: six io blocks */
#define DIG_IO_COUNT 6

/* An io block: the port, the IRQ, two DMA channels, and four ints. */
#define IO_BYTES 24
#define IO_WORDS 4
#define IO_DWORDS 4

/* SBPRO2.MDI, offsets in the file (the handler at the vector 0xE2): 0x301 returns cs:0x210 and cs:0x220. */
#define MDI_TABLE 0x0210            /* the far pointers of the environment name and of the timbre file's name */
#define MDI_OUTPUT 0x0220           /* the output buffer: the name at +0x80, the queue and TIMB block at +0x100 */
#define MDI_NAME 0x02A0
#define MDI_QUEUE 0x0320
#define MDI_QUEUE_BYTES 0x200       /* the library copies up to 512 bytes into the queue */
#define MDI_IO_TABLE 0x0520         /* the one io block that the library tries */
#define MDI_GTL_NAME 0x0538

/* Registers of an emulated call, as the driver's handler sees them (the mailbox of 0xD4 to 0xDE in SBPRO.DIG). */
typedef struct DriverCallRegs {
    unsigned short ax;
    unsigned short bx;
    unsigned short cx;
    unsigned short dx;
    unsigned short si;
    unsigned short di;
} DriverCallRegs;

/* The state of the card that SBPRO.DIG keeps: the words at 0x56C to 0x572 and 0x564, and the DAC. */
typedef struct DigCard {
    int state;                  /* 0x572: 0 stopped, 1 counted, 2 stop requested, 3 playing */
    int resume;                 /* 0x570: block to resume at plus one, 0 when the card did not halt at a block end */
    unsigned int tc;            /* 0x56C: the time constant the last start (0x401) computed */
    unsigned int tcSaved;       /* 0x56E: the time constant the card last reprogrammed to */
    unsigned int dacTc;         /* the time constant the card runs at */
    int irqs;                   /* 0x564: the block interrupts counted in state 1 */
    int running;                /* the DMA runs: its bytes go to the DAC */
    int stereo;                 /* the mode of the last start: 1 for mode 2 (8-bit stereo), 0 for mode 0 (8-bit mono) */
    unsigned int blockSize;     /* bytes of one block: the DMA buffer holds two of them */
    unsigned char *dma;         /* host memory of block 0 */
    int block;                  /* the block that the DMA reads: 0 or 1 */
    unsigned int blockTime;     /* microseconds since it began to read that block */
} DigCard;

static DigCard g_digCard;
/* The DIG driver that the fill plays (set when it is installed, cleared when it is shut down). */
static Driver *g_digDriver;
/* The MDI driver's synthesizer is started (FmStart) before its first call. */
static int g_fmStarted;
/* The part of a microsecond that the frames of the device are ahead, in units of one microsecond / HST_AUDIO_RATE. */
static unsigned int g_timeRest;

/* The driver's image: the block that MssInstallDriver copies the file into (driver->linear, file offset 0), with numbers
 * at the offsets that the driver's code uses. The file has them little-endian. The library reads the image through its
 * records, so the init (0x300) turns the numbers that it reads into the processor's order (ImageNumbers); from then on
 * the image has that order, and DriverWord and DriverDword read it. */
static unsigned char *DriverBase(const Driver *driver)
{
    return (unsigned char *)driver->linear;
}

static unsigned int DriverWord(const Driver *driver, unsigned int offset)
{
    unsigned short value;

    memcpy(&value, DriverBase(driver) + offset, sizeof value);
    return value;
}

static void SetDriverWord(Driver *driver, unsigned int offset, unsigned int value)
{
    unsigned short word = (unsigned short)value;

    memcpy(DriverBase(driver) + offset, &word, sizeof word);
}

static unsigned int DriverDword(const Driver *driver, unsigned int offset)
{
    unsigned int value;

    memcpy(&value, DriverBase(driver) + offset, sizeof value);
    return value;
}

static void SetDriverDword(Driver *driver, unsigned int offset, unsigned int value)
{
    memcpy(DriverBase(driver) + offset, &value, sizeof value);
}

/* Turns words 16-bit numbers and then dwords 32-bit ones, from offset on. */
static void ImageNumbers(Driver *driver, unsigned int offset, int words, int dwords)
{
    for (; words > 0; words--, offset += 2)
        SetDriverWord(driver, offset, DISK_LE16((unsigned short)DriverWord(driver, offset)));
    for (; dwords > 0; dwords--, offset += 4)
        SetDriverDword(driver, offset, DISK_LE32(DriverDword(driver, offset)));
}

/* ---------------------------------------------------------------------------------------------------------------
 * SBPRO.DIG (the digital output)
 * ------------------------------------------------------------------------------------------------------------- */

/* The DAC period in microseconds per byte: 256 minus the time constant, as the card computes it. */
static unsigned int DacPeriod(unsigned int tc)
{
    return 256u - (tc & 0xFFu);
}

/* The block interrupt at the end of a block: the driver's ISR at 0x672. The card's DMA has already passed into the next
 * block when the interrupt comes, so a halt leaves the DMA at the start of that block.
 */
static void DigBlockEnd(Driver *driver)
{
    int position = (int)(short)DriverWord(driver, DIG_POSITION);

    switch (g_digCard.state) {
    case 1:
        g_digCard.irqs++;
        break;
    case 2:
        /* A stop was asked for: halt here, remember the block to resume at, and show that nothing plays. */
        g_digCard.running = 0;
        g_digCard.resume = (position ^ 1) + 1;
        SetDriverWord(driver, DIG_POSITION, 0xFFFFu);
        g_digCard.state = 0;
        break;
    case 3:
        /* Playing: a changed time constant is programmed now, then the position word moves to the other block. */
        if (g_digCard.tc != g_digCard.tcSaved) {
            g_digCard.tcSaved = g_digCard.tc;
            g_digCard.dacTc = g_digCard.tc;
        }
        SetDriverWord(driver, DIG_POSITION, (unsigned int)(position ^ 1));
        break;
    default:
        break;
    }
}

/* Function 0x401: start the DMA in mode dx at rate cx. Returns 1, or -1 when the mode is not one the card plays (0 and 2
 * only: 8-bit mono and 8-bit stereo). */
static int DigStart(Driver *driver, unsigned int mode, unsigned int rate)
{
    unsigned int cx = rate & 0xFFFFu;
    unsigned int ax;
    unsigned int tc;
    unsigned int far0, far1;

    if (mode != 0 && mode != 2)
        return -1;
    if (mode != 0)
        cx = (cx << 1) & 0xFFFFu;
    if (cx == 0)
        return -1;
    ax = (1000000u / cx) & 0xFFFFu;
    tc = (256u - ax) & 0xFFFFu;
    g_digCard.tc = tc;
    g_digCard.stereo = mode == 2;

    if (g_digCard.state == 3 || g_digCard.state == 2) {
        g_digCard.state = 3;
        return 1;
    }
    if (g_digCard.resume == 0) {
        /* The first start: the DMA is set to the two blocks, the card takes the time constant, the position is block 0. */
        far0 = DriverDword(driver, DIG_BLOCK_TABLE);
        far1 = DriverDword(driver, DIG_BLOCK_TABLE + 4);
        g_digCard.blockSize = ((far1 & 0xFFFFu) - (far0 & 0xFFFFu)) & 0xFFFFu;
        g_digCard.dma = (unsigned char *)HW_DOS_MEMORY(far0 >> 16);
        if (g_digCard.dma != NULL)
            g_digCard.dma += far0 & 0xFFFFu;
        g_digCard.tcSaved = tc;
        g_digCard.dacTc = tc;
        g_digCard.block = 0;
        g_digCard.blockTime = 0;
        SetDriverWord(driver, DIG_POSITION, 0);
    } else {
        /* A resume: the card continues where it halted, at the block in resume - 1. */
        SetDriverWord(driver, DIG_POSITION, (unsigned int)(g_digCard.resume - 1) & 0xFFFFu);
        g_digCard.resume = 0;
    }
    g_digCard.running = 1;
    g_digCard.state = 3;
    return 1;
}

/* Function 0x402: stop. A playing card goes to state 2 and halts at the next block end. Returns 1 when it was playing. */
static int DigStop(void)
{
    if (g_digCard.state == 3) {
        g_digCard.state = 2;
        return 1;
    }
    return 0;
}

/* The card plays, so its time runs. */
static int DigPlays(void)
{
    return g_digCard.running && g_digCard.dma != NULL && g_digCard.blockSize != 0;
}

/* Microseconds until the DMA reaches the end of its block. */
static unsigned int DigBlockLeft(void)
{
    return g_digCard.blockSize * DacPeriod(g_digCard.dacTc) - g_digCard.blockTime;
}

/* Moves the DMA by microseconds, at most DigBlockLeft. At the end of the block it goes on with the other one, and the
 * block interrupt comes. */
static void DigRun(unsigned int microseconds)
{
    if (!DigPlays())
        return;
    g_digCard.blockTime += microseconds;
    if (DigBlockLeft() != 0)
        return;
#ifdef HST_HEADLESS
    HeadlessSoundBlock(g_digCard.dma + g_digCard.block * g_digCard.blockSize, (int)g_digCard.blockSize,
                       (int)DacPeriod(g_digCard.dacTc), g_digCard.stereo);
#endif
    g_digCard.block ^= 1;
    g_digCard.blockTime = 0;
    if (g_digDriver != NULL)
        DigBlockEnd(g_digDriver);
}

/* The sample that the DAC plays now. Mono is one byte, the same on both channels; stereo takes the two bytes of the
 * frame. The bytes are unsigned 8-bit, centred on 128. */
static void DigSample(int *left, int *right)
{
    unsigned int offset;

    *left = 0;
    *right = 0;
    if (!DigPlays())
        return;
    offset = g_digCard.blockTime / DacPeriod(g_digCard.dacTc);
    if (g_digCard.stereo)
        offset &= ~1u;
    offset += (unsigned int)g_digCard.block * g_digCard.blockSize;
    *left = ((int)g_digCard.dma[offset] - 128) << 8;
    *right = g_digCard.stereo ? ((int)g_digCard.dma[offset + 1] - 128) << 8 : *left;
}

/* The hardware check (0x304), with the port, the IRQ and the DMA channel of the image's io block. The driver resets the
 * DSP at the port and asks for its version. Then it plays four bytes and looks after each of 35 retraces whether their
 * interrupt came: with the card's IRQ and DMA it comes before the first one ends. The result is the version, or 0. */
static int DigDetect(Driver *driver)
{
    const short *io = (const short *)driver->image->ioBlock;

    if (io[0] != CARD_PORT)
        return 0;
    if (io[1] != CARD_IRQ || io[2] != CARD_DMA) {
        MssWaitRetraces(35);
        return 0;
    }
    MssWaitRetraces(1);
    return CARD_DSP_VERSION;
}

/* The init (0x300): the image's table fields and the position word, as 0x1AF and 0x706 of the driver write them. The
 * service rate is -1: no service timer, since MssInstallDriver starts one only for a positive rate. */
static void DigInit(Driver *driver)
{
    unsigned int segment = driver->farPointer & 0xFFFF0000u;
    int i;

    for (i = 0; i < 4; i++)
        ImageNumbers(driver, DIG_MODE_TABLE + 16 + i * 14, 5, 1);
    for (i = 0; i < DIG_IO_COUNT; i++)
        ImageNumbers(driver, DIG_IO_TABLE + i * IO_BYTES, IO_WORDS, IO_DWORDS);
    SetDriverWord(driver, DIG_POSITION, 0xFFFFu);
    SetDriverDword(driver, 0x0C, segment + DIG_IO_TABLE);
    SetDriverWord(driver, 0x10, DIG_IO_COUNT);
    SetDriverDword(driver, 0x12, segment + DIG_IO_NAME);
    SetDriverWord(driver, 0x2E, 0xFFFFu);
    g_digCard.state = 0;
    g_digCard.resume = 0;
    g_digCard.running = 0;
}

/* The DIG driver's function table: the dispatch of its handler at 0x11A, with the result of each function. The AX
 * default of the handler is -1; the functions that the handler does not know leave it. */
static void DigCall(Driver *driver, int function, const DriverCallRegs *in, DriverCallRegs *out)
{
    out->ax = 0xFFFFu;
    switch (function) {
    case 0x300:
        DigInit(driver);
        out->ax = 1;
        break;
    case 0x301:                 /* the mode table and the block table, as cs:offset */
        out->dx = (unsigned short)(driver->farPointer >> 16);
        out->ax = DIG_MODE_TABLE;
        out->cx = (unsigned short)(driver->farPointer >> 16);
        out->bx = DIG_BLOCK_TABLE;
        g_digDriver = driver;
        break;
    case 0x302:                 /* the service of the driver's timer: nothing to do */
        out->ax = 1;
        break;
    case 0x304:
        out->ax = (unsigned short)DigDetect(driver);
        break;
    case 0x305:                 /* hook the block interrupt */
        out->ax = 1;
        break;
    case 0x306: {               /* the speaker off, a wait with interrupts off, the reset of the card, and the unhook */
        unsigned int flags = MssSaveEflagsAndDisable();

        MssWaitRetraces(CARD_OFF_RETRACES);
        MssRestoreEflags(flags);
        g_digCard.running = 0;
        g_digDriver = NULL;
        out->ax = 1;
        break;
    }
    case 0x401:
        out->ax = (unsigned short)(short)DigStart(driver, in->dx, in->cx);
        break;
    case 0x402:
        out->ax = (unsigned short)(short)(DigStop() ? 1 : 0);
        break;
    case 0x403:
    case 0x404:
        out->ax = 1;
        break;
    default:
        /* 0x405 returns -1 in the driver (read from its code). 0x303 (the environment value) and 0x400 are not read:
         * the result is -1 here (miles_driver.md). */
        break;
    }
}

/* ---------------------------------------------------------------------------------------------------------------
 * SBPRO2.MDI (the FM music driver: src/sound/fm)
 * ------------------------------------------------------------------------------------------------------------- */

/* The synthesizer starts once, before the library first calls the driver: the image is read and the tables are set. The
 * library's own calls then detect the chip, start the driver and open the timbre file. */
static void MdiStartSynthesizer(void)
{
    if (!g_fmStarted) {
        FmLoad(HST_AUDIO_RATE);
        g_fmStarted = 1;
    }
}

/* The init (0x300), as 0x3CC0 of the driver writes it: the table (no environment name, and the GTL name ".OPL" that the
 * library appends to its prefix), the io block (port 0x220, IRQ and DMA -1, from the driver's data at 0x756), the image's
 * table fields, and the service rate -1. The environment parse at 0x3C88 (the BLASTER value) is not read: it runs only
 * when the environment value is set. */
static void MdiInit(Driver *driver)
{
    unsigned char *image = DriverBase(driver);
    unsigned int segment = driver->farPointer & 0xFFFF0000u;

    memcpy(image + MDI_IO_TABLE, image + 0x756, 6);
    ImageNumbers(driver, MDI_IO_TABLE, IO_WORDS, IO_DWORDS);
    image[MDI_GTL_NAME] = '.';
    memcpy(image + MDI_GTL_NAME + 1, image + 0x74E, 4);
    SetDriverDword(driver, MDI_TABLE, 0);
    SetDriverDword(driver, MDI_TABLE + 4, segment + MDI_GTL_NAME);
    SetDriverWord(driver, 0x218, 0x12);
    SetDriverWord(driver, 0x21A, 0x10);
    SetDriverWord(driver, 0x21C, 1);
    SetDriverWord(driver, 0x21E, 0x0A);
    SetDriverDword(driver, 0x0C, segment + MDI_IO_TABLE);
    SetDriverWord(driver, 0x10, 1);
    SetDriverDword(driver, 0x12, 0);
    SetDriverWord(driver, 0x2E, 0xFFFFu);
}

static void MdiCall(Driver *driver, int function, const DriverCallRegs *in, DriverCallRegs *out)
{
    unsigned int bank, patch;
    unsigned char name[0x80];
    int i;

    out->ax = 0xFFFFu;
    switch (function) {
    case 0x300:
        MdiInit(driver);
        out->ax = 1;
        break;
    case 0x301:                 /* the table and the output buffer, as cs:offset */
        MdiStartSynthesizer();
        out->dx = (unsigned short)(driver->farPointer >> 16);
        out->ax = MDI_TABLE;
        out->cx = (unsigned short)(driver->farPointer >> 16);
        out->bx = MDI_OUTPUT;
        break;
    case 0x304:                 /* detection: 1 when the chip answers as an OPL, 0 at a port where no card is */
        out->ax = 0;
        if (*(const short *)driver->image->ioBlock == CARD_PORT)
            out->ax = (unsigned short)(short)FmDetectChip();
        break;
    case 0x305:
        out->ax = (unsigned short)(short)FmDriverStart();
        break;
    case 0x306:
        out->ax = (unsigned short)(short)FmDriverShutdown();
        break;
    case 0x501:                 /* open the timbre file named at 0x2A0 (copied first: the image may not end the name) */
        for (i = 0; i < (int)sizeof name - 1; i++) {
            name[i] = DriverBase(driver)[MDI_NAME + i];
            if (name[i] == 0)
                break;
        }
        name[sizeof name - 1] = 0;
        FmSetTimbreName((const char *)name);
        out->ax = (unsigned short)(short)FmOpenTimbreFile();
        break;
    case 0x502:                 /* the queue of messages: cx messages from 0x320 */
        FmProcessMessages(DriverBase(driver) + MDI_QUEUE, MDI_QUEUE_BYTES, (int)in->cx);
        FmTick();
        out->ax = 1;
        break;
    case 0x503:                 /* the TIMB block in the queue: its timbres that are not loaded */
        out->ax = (unsigned short)(short)FmInstallTimbres(DriverBase(driver) + MDI_QUEUE, MDI_QUEUE_BYTES);
        break;
    case 0x504:                 /* the status of one timbre: cx is bank << 8 | patch */
        bank = (in->cx >> 8) & 0xFFu;
        patch = in->cx & 0xFFu;
        out->ax = (unsigned short)(short)FmTimbreStatus((int)bank, (int)patch);
        break;
    case 0x505:                 /* lock or unlock one timbre (dx 1 protects it) */
        bank = (in->cx >> 8) & 0xFFu;
        patch = in->cx & 0xFFu;
        out->ax = (unsigned short)(short)FmSetTimbreLock((int)bank, (int)patch, (int)in->dx);
        break;
    default:
        /* 0x302 and 0x303 return -1 in the driver (read from its code). 0x500 and 0x506 are not read; the library's
         * install does not call them (miles_driver.md). */
        break;
    }
}

/* ---------------------------------------------------------------------------------------------------------------
 * MssCallDriver: the boundary. Each driver call is one emulated call.
 * ------------------------------------------------------------------------------------------------------------- */

/* FUNCTION: HST 0x00073793 */
int __cdecl MssCallDriver(Driver *driver, int function, DriverRegs *inRegs, DriverRegs *outRegs)
{
    DriverCallRegs in, out;

    memset(&in, 0, sizeof in);
    memset(&out, 0, sizeof out);
    in.ax = (unsigned short)function;
    in.bx = (unsigned short)driver->image->slot;
    if (inRegs != NULL) {
        in.cx = inRegs->cx;
        in.dx = inRegs->dx;
        in.si = inRegs->si;
        in.di = inRegs->di;
    }
    out = in;

    /* The timer lock holds the audio lock from the game's thread (miles_timer.c); on the audio thread it changes
     * nothing, since the platform holds the lock during fill. The DOS call locks the timer callbacks the same way. */
    MssLockTimerCallbacks();
    if (driver->driverType == 0)            /* SBPRO.DIG or SBPRO2.MDI: HwSoundCard lets the game install no other */
        DigCall(driver, function, &in, &out);
    else
        MdiCall(driver, function, &in, &out);
    MssUnlockTimerCallbacks();

    if (outRegs != NULL) {
        outRegs->ax = out.ax;
        outRegs->bx = out.bx;
        outRegs->cx = out.cx;
        outRegs->dx = out.dx;
        outRegs->si = out.si;
        outRegs->di = out.di;
    }
    return (int)(short)out.ax;
}

/* FUNCTION: HST 0x0007EEE7 */
/* The DPMI page locks of the mixer's state and table are not needed on the host: nothing is paged out. */
void __cdecl MssLockMixerMemory(void)
{
}

/* ---------------------------------------------------------------------------------------------------------------
 * MssMixSample: the set-up of the mixer (p7EC28, 0x7EC28), then SoundMix for each buffer of the sample. The
 * callbacks run as the original's loop runs them.
 * ------------------------------------------------------------------------------------------------------------- */

/* FUNCTION: HST 0x0007EC28 */
void __cdecl MssMixSample(Sample *sample)
{
    DigDriver *dig = sample->dig;
    int flags = 0;
    unsigned int divisor, step, magnitude;
    int diff;
    unsigned int fracStep = 0;
    unsigned int sourceStep[2];
    unsigned int intPart;
    int *build, *buildEnd;
    int cur;
    char *base;
    unsigned char *source, *sourceEnd;
    const unsigned char *sourceOut;
    int *buildOut;
    MixJob job;

    /* The flags of the routine (see the table of src/miles/dos/p7CF20.asm): the output and the source format. */
    if (dig->mode == 2 || dig->mode == 3)
        flags |= 0x01;
    if (sample->format == 2 || sample->format == 3) {
        flags |= 0x02;
        if ((sample->flags & 2) != 0)
            flags |= 0x04;
    }
    if (sample->format == 1 || sample->format == 3)
        flags |= 0x08;
    if (sample->volume != 127 || sample->pan != 64) {
        flags |= 0x40;
    } else if ((sample->flags & 1) != 0) {
        flags |= 0x10;
    }

    /* The step of the source in 16.16: the sample rate over the device rate, from (rate << 32) / (dig->rate << 16). */
    {
        int rate = sample->playbackRate > 0 ? sample->playbackRate : 1;
        divisor = (unsigned int)dig->rate << 16;
        step = divisor == 0 ? 0x10000u : (unsigned int)(((unsigned long long)(unsigned int)rate << 32) / divisor);
    }
    diff = (int)(step - 0x10000u);
    magnitude = diff > 0 ? (unsigned int)diff : (unsigned int)(-diff);
    sourceStep[0] = 0;
    sourceStep[1] = 0;
    if (magnitude > (unsigned int)g_rateTolerance) {
        intPart = step >> 16;
        fracStep = step << 16;
        sourceStep[0] = intPart;
        sourceStep[1] = intPart + 1;
        if ((flags & 0x02) != 0) {
            sourceStep[0] <<= 1;
            sourceStep[1] <<= 1;
        }
        if ((flags & 0x08) != 0) {
            sourceStep[0] <<= 1;
            sourceStep[1] <<= 1;
        }
        flags |= 0x20;
    }

    build = dig->mixBuffer;
    buildEnd = (int *)((char *)dig->mixBuffer + dig->mixBufferBytes);

    /* MixSampleLoop: one buffer of the sample at a time. */
    for (;;) {
        cur = sample->currentBuffer;
        base = sample->bufferAddress[cur];
        source = (unsigned char *)(base + sample->bufferPosition[cur]);
        sourceEnd = (unsigned char *)(base + sample->bufferLength[cur]);
        if (sample->sobCallback != NULL)
            sample->sobCallback(sample);

        /* MixRunRoutine: the mixer of the flags, from the source to the end of the buffer or of the build buffer. */
        job.flags = flags;
        job.source = source;
        job.sourceEnd = sourceEnd;
        job.build = build;
        job.buildEnd = buildEnd;
        job.fraction = 0x80000000u;
        job.fractionStep = fracStep;
        job.sourceStep[0] = sourceStep[0];
        job.sourceStep[1] = sourceStep[1];
        job.volume = sample->leftGain;
        job.sourceOut = &sourceOut;
        job.buildOut = &buildOut;
        SoundMix(&job);
        source = (unsigned char *)sourceOut;
        build = buildOut;

        sample->bufferPosition[cur] = (int)(source - (unsigned char *)base);
        if (source < sourceEnd)
            return;                 /* the build buffer is full */
        if (sample->eobCallback != NULL)
            sample->eobCallback(sample);

        /* MixLoopCount: loop forever (0), count the loops down (2 and up), or move to the other buffer (1). */
        if (sample->loopCount == 0) {
            /* restart */
        } else if (sample->loopCount == 1) {
            int other = sample->currentBuffer ^ 1;

            if (sample->bufferEmpty[other] != 0) {
                sample->state = AIL_SAMPLE_DONE;
                if (sample->eosCallback != NULL)
                    sample->eosCallback(sample);
                return;
            }
            if (sample->bufferLength[other] == 0)
                return;
            if (sample->bufferPosition[other] != 0)
                return;
            sample->currentBuffer = other;
        } else {
            sample->loopCount--;
        }
        /* MixRestartBuffer */
        sample->bufferPosition[sample->currentBuffer] = 0;
        if (build >= buildEnd)
            return;
    }
}

/* ---------------------------------------------------------------------------------------------------------------
 * The audio device: the fill function that PlatformStartAudio calls on the audio thread.
 * ------------------------------------------------------------------------------------------------------------- */

/* The microseconds of one frame of the device: 22 or 23, so that HST_AUDIO_RATE frames are one second. */
static unsigned int FrameMicroseconds(void)
{
    unsigned int total = g_timeRest + 1000000u;

    g_timeRest = total % HST_AUDIO_RATE;
    return total / HST_AUDIO_RATE;
}

unsigned int HstSoundNext(void)
{
    unsigned int next = HstMilesNextTick();

    if (DigPlays() && DigBlockLeft() < next)
        next = DigBlockLeft();
    return next;
}

void HstSoundRun(unsigned int microseconds)
{
    HstMilesTimerRun(microseconds);
    DigRun(microseconds);
}

int g_musicVolume = 100;
int g_effectsVolume = 100;

/* Half the sum of the DAC and the synthesizer at their volumes. At 100 percent it always fits. */
static short MixOutput(int effects, int music)
{
    int sum = (effects * g_effectsVolume + music * g_musicVolume) / 200;

    return (short)(sum < -32768 ? -32768 : sum > 32767 ? 32767 : sum);
}

/* The fill of the device: for each frame, the time of that frame with every tick and block end in it, then the byte of
 * the DAC and the frame of the synthesizer. */
void HstMilesFill(short *frames, int count)
{
    while (count > 0) {
        unsigned int microseconds = FrameMicroseconds(), next;
        int left, right;

        while ((next = HstSoundNext()) <= microseconds) {
            HstSoundRun(next);
            microseconds -= next;
        }
        HstSoundRun(microseconds);
        DigSample(&left, &right);
        if (g_fmStarted)
            FmFill(frames, 1);
        else
            frames[0] = frames[1] = 0;
        frames[0] = MixOutput(left, frames[0]);
        frames[1] = MixOutput(right, frames[1]);
        frames += 2;
        count--;
    }
}

/* Starts the synthesizer and the audio device at HST_AUDIO_RATE. Called once, before the game installs its drivers (or
 * from the first MDI driver call, whichever comes first). Returns what PlatformStartAudio returns.
 */
int HstMilesStartAudio(void)
{
    MdiStartSynthesizer();
    return PlatformStartAudio(HST_AUDIO_RATE, HstMilesFill);
}
