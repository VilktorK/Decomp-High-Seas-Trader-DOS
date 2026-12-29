#ifndef HST_MILES_H
#define HST_MILES_H

/*
 * The internal interface of the Miles Sound System (AIL 3.01) in High Seas Trader: the records that the library
 * keeps, its variables and its Mss functions. The public calls are in ail.h, which this file includes.
 *
 * The area is compiled with -4r -s -zp4 (data/flags.csv): 4-byte packing, register calling convention by default.
 * The offsets in the records are the ones the code uses. A field that the code never reads is named Unk and
 * stays as bytes, so each record has its full size.
 *
 * Every Mss function is __cdecl (stack arguments, removed by the caller), except the functions declared without
 * __cdecl. Those are the functions without arguments that save ebx, ecx and edx (the default register convention,
 * docs/compiler-patterns.md), and the three that take their arguments in registers; the register order of the three
 * is in the comment above them.
 */

#include <stdio.h>
#include "ail.h"

/* Callbacks of the library itself. The allocator takes its size in EAX and returns the block in EAX. */
typedef void *(*MallocFunc)(int size);
typedef void (*FreeFunc)(void *block);

/* Constants of the timer table. A timer handle is 4 times its slot. */
#define MSS_TIMER_SLOTS 15          /* slots that AIL_register_timer hands out */
#define MSS_TIMER_CHAIN_SLOT 15     /* the slot of the timer that chains to the old INT 08h handler */
#define MSS_TIMER_NONE 0xFFFFFFFFU  /* returned when every slot is in use */

typedef struct DriverImage DriverImage;

/* Record of an installed driver, 0x28 bytes. The DOS memory of the driver is the far pointer, selector and linear
 * address at +0x00, +0x04 and +0x08; the image is the same block as the linear address. */
struct Driver {
    unsigned int farPointer;        /* +0x00 real-mode far pointer of the block (segment in the high word) */
    unsigned int selector;          /* +0x04 */
    void *linear;                   /* +0x08 */
    DriverImage *image;             /* +0x0C the driver image: the block itself */
    int driverType;                 /* +0x10 0 for AIL3DIG, 1 for AIL3MDI */
    int heldUnk;                    /* +0x14 zero when installed */
    int savedUnk;                   /* +0x18 -1 when installed */
    unsigned int timer;             /* +0x1C timer handle of the service timer, or MSS_TIMER_NONE */
    void (__cdecl *shutdown)(void *arg);    /* +0x20 shutdown function of the owner, called with +0x24 */
    void *shutdownArg;              /* +0x24 the DigDriver or MdiDriver record */
};

/* The driver image: the file that the driver is loaded from, in real-mode memory. Offsets are the file's. A far
 * pointer is two words here, offset then segment, so that the struct needs no padding under -zp4. */
struct DriverImage {
    char typeTag[8];                /* +0x00 "AIL3DIG" or "AIL3MDI"; the first seven bytes are compared */
    unsigned char unk08[4];         /* +0x08 */
    unsigned int tableFarPointer;   /* +0x0C far pointer to the driver's table of entries, segment in the high word */
    unsigned short tableCount;      /* +0x10 number of entries in that table */
    unsigned short environmentNameOffset;   /* +0x12 far pointer to the environment variable name */
    unsigned short environmentNameSegment;  /* +0x14 */
    unsigned char ioBlock[24];      /* +0x16 six dwords: the io block, copied to g_ioEnvironment */
    short serviceRate;              /* +0x2E service rate in ticks per second for the driver's timer */
    unsigned short unk30;           /* +0x30 set to zero when installed */
    short slot;                     /* +0x32 index of the driver in g_driverHandles; the BX of driver calls (read with movsx) */
    unsigned short vector;          /* +0x34 real-mode interrupt that the driver answers (0x66) */
    unsigned short savedVectorOffset;   /* +0x36 the vector that was set before the install (far pointer) */
    unsigned short savedVectorSegment;  /* +0x38 */
    char environmentValue[128];     /* +0x3A value of the environment variable, at most 128 bytes */
};

/* The real-mode far pointers of the driver (segment in the high word) are addresses in a block of real-mode memory:
 * the block has the linear address base and the far pointer blockFar, and linear = segment * 16 + offset. A far pointer
 * that lies in the block is base moved by the distance of the two linear addresses. No pointer goes through an int. */
#define MSS_FAR_LINEAR(far) ((((far) >> 16) << 4) + ((far) & 0xffff))
#define MSS_FAR_IN_BLOCK(base, blockFar, far) ((char *)(base) + (MSS_FAR_LINEAR(far) - MSS_FAR_LINEAR(blockFar)))

/* The driver's own addresses as host addresses. The DOS build (Watcom) reads them as flat addresses from 0, as the
 * original does, so its expansions are the original's expressions and its code does not change. The portable build reads
 * them in the image: driver->linear is the linear address of driver->farPointer, so an address of the image is
 * driver->linear moved by its distance from farPointer. MSS_DRIVER_FAR takes a far pointer, MSS_DRIVER_LINEAR a linear
 * address (MSS_FAR_LINEAR of a far pointer, or a value computed from one; the parameter is not named linear, which is a
 * member of Driver). */
#ifdef __WATCOMC__
#define MSS_DRIVER_FAR(driver, far) MSS_FAR_IN_BLOCK(0, 0, far)
#define MSS_DRIVER_LINEAR(driver, address) ((char *)0 + (address))
#else
/* A null far pointer is not in the image: DOS reads low memory there, which holds no text that the library acts on. */
extern char g_mssNullMemory[256];
#define MSS_DRIVER_LINEAR(driver, address) ((address) == 0 ? g_mssNullMemory \
    : (char *)(driver)->linear + ((address) - MSS_FAR_LINEAR((driver)->farPointer)))
#define MSS_DRIVER_FAR(driver, far) MSS_DRIVER_LINEAR(driver, MSS_FAR_LINEAR(far))
#endif

/* The mode table that driver function 0x301 returns (its far pointer is in dx:ax). The first 16 bytes flag the output
 * modes that the driver supports, nonzero for each one; the entries of 14 bytes follow at +0x10, one per mode. Under
 * -zp4 an int would sit at offset 12 of an entry, so the flags of an entry are four bytes, read as an int. */
typedef struct DigModeEntry {
    unsigned short rates[3];        /* +0x00 sample rate of rate settings 0, 1 and 2 */
    unsigned short minBlock;        /* +0x06 smallest DMA block, in bytes */
    unsigned short maxBlock;        /* +0x08 largest DMA block, in bytes */
    unsigned char flags[4];         /* +0x0A the flags of the output mode, an int; 0x10 asks for driver function 0x405 */
} DigModeEntry;

typedef struct DigModeTable {
    unsigned char supported[16];    /* +0x00 nonzero for each output mode that the driver supports */
    DigModeEntry entries[4];        /* +0x10 the entries of modes 0 to 3 */
} DigModeTable;

/* The DIG driver record, 0x88 bytes. Its first dword is the descriptor of the driver. */
struct DigDriver {
    Driver *driver;                 /* +0x00 */
    DigModeTable *modeTable;        /* +0x04 the mode table that driver function 0x301 returns */
    unsigned int *blockTable;       /* +0x08 the two block far pointers that driver function 0x301 returns */
    unsigned int timer;             /* +0x0C timer that calls MssDigTimerCallback */
    int blockSize;                  /* +0x10 bytes in one DMA block */
    int rate;                       /* +0x14 sample rate that driver function 0x401 starts with */
    int mode;                       /* +0x18 output mode index that driver function 0x401 starts with */
    int flags;                      /* +0x1C bit 0x10 asks for driver function 0x405 */
    unsigned int dmaFarPointer;     /* +0x20 far pointer of the DMA buffer */
    unsigned int dmaSelector;       /* +0x24 its selector */
    void *dmaLinear;                /* +0x28 its linear address */
    unsigned int blockAddress[2];   /* +0x2C the two DMA block addresses */
    short *positionWord;            /* +0x34 the word that the driver writes for the block it is playing */
    int lastPosition;               /* +0x38 the position word of the last callback */
    int channels;                   /* +0x3C channel count of the output */
    int bytesPerSample;             /* +0x40 bytes per sample of the output */
    int samplesPerBlock;            /* +0x44 block size in samples: blockSize / bytesPerSample */
    int framesPerBlock;             /* +0x48 block size in frames: blockSize / (channels * bytesPerSample) */
    int mixBufferBytes;             /* +0x4C size of the mix buffer in bytes */
    int *mixBuffer;                 /* +0x50 the mix buffer, 4 bytes per entry */
    int dmaPlaying;                 /* +0x54 1 while the DMA runs */
    int idleBlocks;                 /* +0x58 callbacks in a row with no sample playing; the third one stops the DMA */
    Sample *samples;                /* +0x5C the sample records, 2196 bytes each */
    int sampleCount;                /* +0x60 how many of them there are */
    int playingCount;               /* +0x64 how many are playing at the last callback */
    unsigned char unk68[32];        /* +0x68 */
};

/* An io block of the driver settings: six ints (AIL_install_DIG_driver_file and the functions below it take it as int *).
 * MssSetDigIoEnvironment reads its first four words as signed words and the other four ints. */
typedef struct DriverIo {
    int values[6];
} DriverIo;

/* A sequence record, 0x6D4 bytes: the state of one XMIDI sequence. The channel state arrays are 17 rows of 16
 * ints from +0xD0. Their rows used by the code: row 3 is the channel lock (+0x190), row 5 the protection (+0x210),
 * row 7 the pending value of an indirect controller (+0x290), row 10 the channel volume (+0x350) and row 13 the
 * sustain (+0x410). The callbacks sit at +0x1C, +0x20 and +0x24: the controllers 0x6C and 0x77 call +0x1C and
 * +0x20 (see MssSendSequenceMessage). */
struct Sequence {
    MdiDriver *driver;              /* +0x00 */
    int state;                      /* +0x04 AIL_SEQUENCE_FREE, _DONE (initialized), _PLAYING or _STOPPED */
    char *timbreChunk;              /* +0x08 the TIMB chunk of the sequence (MssInitSequence) */
    char *branchChunk;              /* +0x0C the RBRN chunk (MssInitSequence) */
    char *trackStart;               /* +0x10 start of the track data */
    char *nextEvent;                /* +0x14 the next event */
    void *icaArray;                 /* +0x18 indirect controller array (AIL_register_ICA_array) */
    SequenceEventCallback prefixCallback;   /* +0x1C */
    SequenceEventCallback triggerCallback;  /* +0x20 */
    SequenceCallback sequenceCallback;      /* +0x24 run when the loops are used up */
    int loopCount;                  /* +0x28 */
    int ticksUntilNext;             /* +0x2C ticks until the next event; the code stores and counts it as a dword */
    int passCount;                  /* +0x30 */
    int volume;                     /* +0x34 */
    int volumeTarget;               /* +0x38 */
    int volumeFadeAccum;            /* +0x3C */
    int volumeFadeStep;             /* +0x40 */
    int tempo;                      /* +0x44 */
    int tempoTarget;                /* +0x48 */
    int tempoFadeAccum;             /* +0x4C */
    int tempoFadeStep;              /* +0x50 */
    int tickAccum;                  /* +0x54 100 per step */
    int beatInMeasure;              /* +0x58 */
    int measure;                    /* +0x5C */
    int beatsPerMeasure;            /* +0x60 */
    int tickStep;                   /* +0x64 added to beatAccum each pass */
    int beatAccum;                  /* +0x68 */
    int beatLength;                 /* +0x6C tempo times 16 */
    char *loopReturn[4];            /* +0x70 the loop stack */
    int loopCounts[4];              /* +0x80 the loop counts of the loop stack */
    int channelMap[16];             /* +0x90 driver channel of each sequence channel (the identity after a reset) */
    int channelState[17][16];       /* +0xD0 see above */
    int noteCount;                  /* +0x510 notes in the note queue */
    int noteChannel[32];            /* +0x514 channel of each queued note, -1 when free */
    int noteNumber[32];             /* +0x594 */
    int noteTimeLeft[32];           /* +0x614 */
    int userData[16];               /* +0x694 the sixteen user values of AIL_set_sequence_user_data */
};

/* An MDI driver record, 0x1D0 bytes. Its +0x08 is the driver's output buffer; the queued bytes are at +0x100 of it. */
struct MdiDriver {
    Driver *driver;                 /* +0x00 */
    unsigned int tableFar;          /* +0x04 linear address of the driver's table ((dx << 4) + ax from call 0x301); the dword there is a far pointer to the name, the next one to the GTL name */
    char *outputBuffer;             /* +0x08 the output buffer; the queued bytes start at +0x100 of it, up to 512 */
    unsigned int timer;             /* +0x0C service timer, MssServiceSequences */
    int fadeStep;                   /* +0x10 added to the fade accumulators on each pass */
    int holdCount;                  /* +0x14 the driver is held while this is nonzero */
    Sequence *sequences;            /* +0x18 */
    int sequenceCount;              /* +0x1C */
    int channelState[16];           /* +0x20 per driver channel: 0 free, 1 locked, 2 protected */
    Sequence *channelOwner[16];     /* +0x60 the sequence that owns the channel (MssLockChannel writes +0x5C; see the notes) */
    Sequence *restoreSequence[16];  /* +0xA0 the sequence to restore when the channel is released */
    Sequence *lastSender[16];       /* +0xE0 the sequence that last sent on the channel */
    int savedState[16];             /* +0x120 the channel state that MssLockChannel saves, one per channel */
    int channelNotes[16];           /* +0x160 sounding notes per channel */
    ChannelEventCallback eventCallback;     /* +0x1A0 the send hook, which AIL_register_event_callback sets */
    TimbreCallback timbreCallback;  /* +0x1A4 AIL_register_timbre_callback */
    int queuedMessageCount;         /* +0x1A8 sysex messages queued for driver function 0x502 */
    int queuedByteCount;            /* +0x1AC queued bytes at +0x100 of the output buffer */
    WaveSynth *synth;               /* +0x1B0 the wave synthesizer that plays this driver */
    unsigned char unk1B4[28];       /* +0x1B4 */
};

/* A patch table entry, 32 bytes. A bank of -1 ends the table. The sample of the patch lies at offset from the
 * synthesizer's patch table; rootKey, sampleRate, format and flags are the arguments of its sample setup. */
typedef struct PatchEntry PatchEntry;

/* A wave synthesizer record, 0x65C bytes: the callbacks it saved, the controller table of each channel, and the
 * voices (one per row of the voice arrays). */
struct WaveSynth {
    MdiDriver *mdiDriver;           /* +0x00 the MDI driver that the synthesizer registers its callbacks on */
    DigDriver *digDriver;           /* +0x04 the DIG driver that allocates its samples */
    void *patchTable;               /* +0x08 512 entries of PatchEntry */
    ChannelEventCallback eventCallbackSaved;    /* +0x0C the callback that AIL_register_event_callback returned */
    TimbreCallback timbreCallbackSaved;         /* +0x10 the callback that AIL_register_timbre_callback returned */
    int channelTable[17][16];       /* +0x14 the controller state of each channel: row k is at 0x14 + 0x40 * k */
    PatchEntry *channelPatch[16];   /* +0x454 the patch of each channel, set by a program change */
    Sample *voiceSample[16];        /* +0x494 the sample handle of each voice */
    int voiceCount;                 /* +0x4D4 */
    int voiceChannel[16];           /* +0x4D8 the channel of each voice, -1 when free; the table index of MssUpdateVoicePitch */
    int voiceNote[16];              /* +0x518 the note of each voice */
    int voiceRootKey[16];           /* +0x558 the root key of its patch */
    int voiceRate[16];              /* +0x598 the sample rate of its patch */
    int voiceVelocity[16];          /* +0x5D8 */
    unsigned int voiceSerial[16];   /* +0x618 the serial of each voice; the lowest is stolen first */
    unsigned int serialCounter;     /* +0x658 */
};

struct PatchEntry {
    int bank;                       /* +0x00 */
    int patch;                      /* +0x04 */
    int rootKey;                    /* +0x08 the key of the sample's root note */
    int offset;                     /* +0x0C the sample data, from the synthesizer's patch table */
    int length;                     /* +0x10 */
    int format;                     /* +0x14 */
    int flags;                      /* +0x18 */
    int sampleRate;                 /* +0x1C */
};

/* An entry of a timbre chunk: its patch number, then its bank. */
typedef struct TimbreEntry {
    char patch;
    char bank;
} TimbreEntry;

/* The TIMB chunk of a sequence, copied as it is. */
typedef struct TimbreChunk {
    unsigned char unk00[4];
    unsigned char lengthUnk[2];     /* +0x04 */
    unsigned char unk06[2];         /* +0x06 */
    unsigned short timbreCount;     /* +0x08 */
    TimbreEntry entries[251];       /* +0x0A */
} TimbreChunk;

/* The request block of MssInstallTimbre, 12 bytes. */
typedef struct TimbreRequest {
    unsigned char requestUnk[10];   /* +0x00 */
    char patch;                     /* +0x0A */
    char bank;                      /* +0x0B */
} TimbreRequest;

/* Variables of the library, with their addresses in the exe. */

/* GLOBAL: HST 0x000971D0 */
extern int g_fileError;
/* GLOBAL: HST 0x000971D4 */
extern MallocFunc g_mallocFunc;
/* GLOBAL: HST 0x000971D8 */
extern FreeFunc g_freeFunc;

/* GLOBAL: HST 0x00097A6C */
extern int g_logMemoryLocked;

/* The timer table: six arrays of sixteen entries, one entry for each timer slot. Entry 15 is the chain timer that
 * MssInstallTimerInterrupt starts; the Miles calls use slots 0 to 14. */
/* GLOBAL: HST 0x00097D58 */
extern TimerCallback g_timerCallbacks[MSS_TIMER_SLOTS];
/* GLOBAL: HST 0x00097D98 */
extern int g_timerState[MSS_TIMER_SLOTS];
/* GLOBAL: HST 0x00097DD4 */
extern int g_chainTimerState;
/* GLOBAL: HST 0x00097DD8 */
extern unsigned int g_timerElapsedUs[16];
/* GLOBAL: HST 0x00097E18 */
extern unsigned int g_timerPeriodUs[16];
/* GLOBAL: HST 0x00097E58 */
extern int g_timerPendingCalls[MSS_TIMER_SLOTS];
/* GLOBAL: HST 0x00097E94 */
extern int g_chainTimerPending;
/* GLOBAL: HST 0x00097E98 */
extern unsigned int g_timerUserValues[MSS_TIMER_SLOTS];
/* GLOBAL: HST 0x00097ED8 */
extern unsigned int g_oldTimerIsrOffset;
/* GLOBAL: HST 0x00097EDC */
extern unsigned short g_oldTimerIsrSegment;
/* GLOBAL: HST 0x00097EDE */
extern unsigned int g_oldTimerVectorUnk;
/* GLOBAL: HST 0x00097EE2 */
extern unsigned int g_pitDivisor;
/* GLOBAL: HST 0x00097EE6 */
extern unsigned int g_timerIntervalUs;
/* GLOBAL: HST 0x00097EEA */
extern int g_timerInterruptDepth;
/* GLOBAL: HST 0x00097EEE */
extern int g_timerLockCount;
/* GLOBAL: HST 0x00097EF2 */
extern short g_timerDataSegment;
/* GLOBAL: HST 0x00097EF4 */
extern int g_installedIsrIrq;
/* GLOBAL: HST 0x00097EF8 */
extern unsigned int g_savedIsrSelector;
/* GLOBAL: HST 0x00097EFC */
extern unsigned int g_savedIsrOffset;
/* GLOBAL: HST 0x00097F00 */
extern char g_isrStack[2560];
/* GLOBAL: HST 0x00098900 */
extern short g_timerSavedSs;
/* GLOBAL: HST 0x00098904 */
extern void *g_timerSavedEsp;

/* GLOBAL: HST 0x00098908 */
extern int g_driverTimerBusy;
/* GLOBAL: HST 0x0009890C */
extern int g_libraryMemoryLocked;
/* GLOBAL: HST 0x00098910 */
extern unsigned char g_panGainTable[128];
/* GLOBAL: HST 0x00098990 */
extern int g_digCallbackActive;
/* GLOBAL: HST 0x00098994 */
extern int g_digMemoryLocked;
/* GLOBAL: HST 0x00098998 */
extern int g_sampleCodeLocked;
/* GLOBAL: HST 0x0009899C */
extern char g_gtlFilenamePrefix[128];
/* GLOBAL: HST 0x00098A1C */
extern int g_sequenceServiceBusy;
/* GLOBAL: HST 0x00098A20 */
extern int g_sequenceLocked;
/* GLOBAL: HST 0x00098A24 */
extern TimbreRequest g_timbreRequest;
/* GLOBAL: HST 0x00098A30 */
extern int g_synthMemoryLocked;

/* GLOBAL: HST 0x00098B30 */
extern int g_mixFlags;
/* GLOBAL: HST 0x00098B34 */
extern int g_samplePos;
/* GLOBAL: HST 0x00098B38 */
extern char *g_mixSourceEnd;
/* GLOBAL: HST 0x00098B3C */
extern int *g_buildBufferStart;
/* GLOBAL: HST 0x00098B40 */
extern int *g_mixBufferEnd;
/* GLOBAL: HST 0x00098B44 */
extern unsigned int g_mixFracStep;
/* GLOBAL: HST 0x00098B48 */
extern unsigned int g_mixSourceStep[2];
/* GLOBAL: HST 0x00098B4C */
extern int g_stepIntPlusOneUnk;
/* GLOBAL: HST 0x00098B50 */
extern int g_mixStateEndUnk;

/* GLOBAL: HST 0x000BC8B4 */
extern FILE *g_logFile;
/* GLOBAL: HST 0x000BC8B8 */
extern int g_logEnabled;
/* GLOBAL: HST 0x000BC8BC */
extern int g_logNestedCalls;
/* GLOBAL: HST 0x000BC8C0 */
extern volatile int g_logClockHours;
/* GLOBAL: HST 0x000BC8C4 */
extern unsigned int g_logTimer;
/* GLOBAL: HST 0x000BC8C8 */
extern int g_logCallDepth;
/* GLOBAL: HST 0x000BC8CC */
extern volatile int g_logClockSeconds;
/* GLOBAL: HST 0x000BC8D0 */
extern volatile int g_logClockMinutes;
/* GLOBAL: HST 0x000BC8D4 */
extern volatile int g_logClockHundredths;
/* GLOBAL: HST 0x000BC8D8 */
extern char g_startTime[30];

/* GLOBAL: HST 0x000BC90C */
extern Driver *g_driverHandles[16];
/* GLOBAL: HST 0x000BC94C */
extern int g_driverIoUnk[6];
/* GLOBAL: HST 0x000BC964 */
extern char g_errorMessage[256];

/* Preferences, set with AIL_set_preference. The startup sets them to: 0 200 (Hz of the DIG callback), 1 1, 2 0x8000
 * (DMA buffer), 3 100 (ms per DMA block), 4 16 (sample records per driver), 5 100 (default sample volume), 6 655
 * (rate tolerance), 7 0 (16-bit first), 8 0 (stereo first), 9 1 (setup mode), 10 120 (tempo; the sequence tick
 * is 500000 / 120 microseconds), 11 8 (sequence count), 12 127 (default volume), 13 1 (position ticks), 14 0,
 * 15 2 (pitch bend range), 16 1 (use regions), 17 1 (use VDM). */
/* GLOBAL: HST 0x000BCA64 */
extern int g_preferences[18];
#define g_digRateSettingUnk g_preferences[1]
#define g_dmaBufferSize g_preferences[2]
#define g_dmaBlockMs g_preferences[3]
#define g_mixerChannelCount g_preferences[4]
#define g_defaultSampleVolume g_preferences[5]
#define g_rateTolerance g_preferences[6]
#define g_digPrefer16Bit g_preferences[7]
#define g_digPreferStereo g_preferences[8]
#define g_digSetupModeUnk g_preferences[9]
#define g_timerHertz g_preferences[10]
#define g_sequenceCount g_preferences[11]
#define g_defaultVolume g_preferences[12]
#define g_positionTicksUnk g_preferences[13]
#define g_branchStateFlagUnk g_preferences[14]
#define g_pitchBendRange g_preferences[15]
#define g_digUseRegionsUnk g_preferences[16]
#define g_usesVdm g_preferences[17]
/* GLOBAL: HST 0x000BCAAC */
extern unsigned int g_savedInterruptFlags;
/* GLOBAL: HST 0x000BCAB0 */
extern int g_ioEnvironment[6];

/* GLOBAL: HST 0x000BCB08 */
extern DriverRegs g_digCallRegsUnk;
/* GLOBAL: HST 0x000BCB14 */
extern Sample *g_digSampleCursor;
/* GLOBAL: HST 0x000BCB18 */
extern int g_digSamplesLeft;
/* GLOBAL: HST 0x000BCB1C */
extern DigDriver *g_currentDig;
/* GLOBAL: HST 0x000BCB20 */
extern int g_digPositionUnk;
/* GLOBAL: HST 0x000BCB24 */
extern unsigned int g_digSavedFlags;
/* GLOBAL: HST 0x000BCB28 */
extern int g_digPlayingCount;

/* GLOBAL: HST 0x000BCB2C */
extern char *g_sysexCursor;
/* GLOBAL: HST 0x000BCB30 */
extern int g_eventChannel;
/* GLOBAL: HST 0x000BCB34 */
extern Sequence *g_currentSequence;
/* GLOBAL: HST 0x000BCB38 */
extern int g_noteSlot;
/* GLOBAL: HST 0x000BCB3C */
extern int g_sequencesLeft;
/* GLOBAL: HST 0x000BCB40 */
extern int g_sequenceTickPeriodUnk;
/* GLOBAL: HST 0x000BCB44 */
extern int g_metaValueUnk;
/* GLOBAL: HST 0x000BCB48 */
extern unsigned int g_eventStatus;
/* GLOBAL: HST 0x000BCB4C */
extern int g_trackEnded;
/* GLOBAL: HST 0x000BCB50 */
extern int g_eventLength;
/* GLOBAL: HST 0x000BCB54 */
extern int g_metaType;
/* GLOBAL: HST 0x000BCB58 */
extern TimbreChunk g_timbreChunk;

/* Tables of data (not code): the note table of the synthesizer, the mixer's routine table and the five tables
 * that the library copies from its own data. */
/* GLOBAL: HST 0x0007CF20 */
extern unsigned int MssMixRoutineTable[256];

/* Memory, DPMI and files (p10018). */
/* GLOBAL: HST 0x00010018 */
extern int __cdecl MssReadBlock(int source, int offset, int flags, void *dest, int size);
/* GLOBAL: HST 0x0001005F */
extern MallocFunc __cdecl MssSetMallocFunc(MallocFunc mallocFunc);
/* GLOBAL: HST 0x0001006F */
extern FreeFunc __cdecl MssSetFreeFunc(FreeFunc freeFunc);
/* GLOBAL: HST 0x0001007F */
extern void *__cdecl MssAllocLockedMemory(int size);
/* GLOBAL: HST 0x000100A0 */
extern void __cdecl MssFreeLockedMemory(void *block, int size);
/* GLOBAL: HST 0x000100C1 */
extern int __cdecl MssAllocDosMemory(int paragraphs, void **linear, unsigned int *farPointer, unsigned int *selector);
/* GLOBAL: HST 0x00010146 */
extern void __cdecl MssFreeDosMemory(void *linear, unsigned int farPointer, int selector);
/* GLOBAL: HST 0x00010172 */
extern int __cdecl MssLockLinearRange(void *start, void *end);
/* GLOBAL: HST 0x000101DB */
extern int __cdecl MssUnlockLinearRange(void *start, void *end);
/* GLOBAL: HST 0x00010200 */
extern void __cdecl MssLockMemory(void *block, int size);
/* GLOBAL: HST 0x00010217 */
extern void __cdecl MssUnlockMemory(void *block, int size);
/* GLOBAL: HST 0x0001022E */
extern int __cdecl MssGetLxImageSize(int source, int flags);
/* GLOBAL: HST 0x0001035D */
extern void *__cdecl MssLoadLxImage(int source, int flags, void *image);
/* GLOBAL: HST 0x000107D2 */
extern int __cdecl MssGetFileError(void);
/* GLOBAL: HST 0x000107D8 */
extern int __cdecl MssGetFileLength(char *filename);
/* GLOBAL: HST 0x00010824 */
extern void *__cdecl MssLoadFile(char *filename, void *buffer);
/* GLOBAL: HST 0x000108C1 */
extern int __cdecl MssWriteFile(char *filename, void *data, int size);
/* GLOBAL: HST 0x00010926 */
extern int __cdecl MssRewriteFile(char *filename, void *data, int size);

/* Log (p6C8C2, p6F017 and p703F9 wrap the public calls). */
/* GLOBAL: HST 0x0006C8C2 */
extern void MssLockLogMemory(void);
/* GLOBAL: HST 0x0006C96A */
extern void __cdecl MssAdvanceLogClock(unsigned int user);
/* GLOBAL: HST 0x0006C9D6 */
extern int MssWriteLogPrefix(void);
/* GLOBAL: HST 0x00071279 */
extern void MssUnlockLogMemory(void);

/* The shape of a public AIL function of the log, as the functions of p6C8C2 (and p6DC9B, p6F017, p703F9) have it:
 *
 *     int logged;                              the flag of the log test; unsigned int result; for a function with a result
 *     MSS_API_ENTER(logged);                   the call depth goes up; logged is the log test, and the time stamp
 *                                              (or the indent of the nested call) is written when it is on
 *     if (logged) fprintf(g_logFile, "AIL_name(...)\n", ...);
 *     result = MssName(...);                   the work; void functions have no result
 *     MSS_API_RESULT("Result = ...\n", result); functions with a result: the indent and the result, when the log is on
 *     MSS_API_LEAVE();                         the call depth goes down
 *     return result;
 *
 * MSS_LOG_GATE is the test of the log: it is on when logging is enabled, the call is the top one or AIL_SYS_DEBUG
 * logs nested calls, and no timer interrupt is running. The result line of a nested call is indented, 14 spaces and
 * one 0xFA byte per level below the first; MssWriteLogPrefix does the same for the line of a call.
 */
#define MSS_LOG_GATE (g_logEnabled != 0 && (g_logCallDepth == 1 || g_logNestedCalls != 0) \
                      && MssReadInterruptDepth() == 0)
#define MSS_API_ENTER(logged) \
    g_logCallDepth++; \
    (logged) = MSS_LOG_GATE && MssWriteLogPrefix()
#define MSS_API_RESULT(format, value) \
    if (MSS_LOG_GATE) { \
        unsigned int i; \
        for (i = 0; i < 14; i++) \
            fprintf(g_logFile, " "); \
        for (i = 1; i < g_logCallDepth; i++) \
            fprintf(g_logFile, "\xfa"); \
        fprintf(g_logFile, format, value); \
    }
#define MSS_API_LEAVE() g_logCallDepth--

/* Interrupts and timer locks (p6C8C2 and p730F4). The disable and restore pair save and restore EFLAGS. */
/* GLOBAL: HST 0x0006CD85 */
extern void __cdecl MssLockTimerCallbacks(void);
/* GLOBAL: HST 0x0006CD8A */
extern void __cdecl MssUnlockTimerCallbacks(void);
/* GLOBAL: HST 0x0006CFF1 */
extern unsigned int __cdecl MssDisableInterrupts(void);
/* GLOBAL: HST 0x0006CFF6 */
extern void __cdecl MssRestoreInterrupts(unsigned int flags);
/* GLOBAL: HST 0x0006D187 */
extern int __cdecl MssGetInterruptDepth(void);
/* GLOBAL: HST 0x000730F4 */
extern void __cdecl MssIncTimerLockCount(void);
/* GLOBAL: HST 0x00073101 */
extern void __cdecl MssDecTimerLockCount(void);
/* GLOBAL: HST 0x00073728 */
extern unsigned int __cdecl MssSaveEflagsAndDisable(void);
/* GLOBAL: HST 0x0007372C */
extern void __cdecl MssRestoreEflags(unsigned int flags);

/* The timer interrupt (INT 08h) and the PIT (p730F4). MssTimerInterrupt is the handler; it takes no arguments. */
/* GLOBAL: HST 0x0007310E */
/* The INT 08h handler: an interrupt routine that ends with iretd or retf, not a call from C. p730F4 also has
 * SwitchStackUnk (0x73741) and ResumeStackUnk (0x73777): stack routines that no C code calls, with no proven signature,
 * so they are not declared here. */
extern void MssTimerInterrupt(void);
/* GLOBAL: HST 0x00073234 */
extern void __cdecl MssSetPitDivisor(unsigned int divisor);
/* GLOBAL: HST 0x00073264 */
extern void __cdecl MssSetPitInterval(unsigned int microseconds);
/* GLOBAL: HST 0x00073297 */
extern void __cdecl MssUpdateTimerInterval(void);
/* GLOBAL: HST 0x000732FC */
extern void __cdecl MssInstallTimerInterrupt(void);
/* GLOBAL: HST 0x000733EA */
extern void __cdecl MssRestoreTimerVector(void);
/* GLOBAL: HST 0x00073425 */
extern unsigned int __cdecl MssGetRealVect(unsigned int vect);
/* GLOBAL: HST 0x00073451 */
extern void __cdecl MssSetRealVect(unsigned int vect, unsigned int handler);
/* GLOBAL: HST 0x000734CD */
extern void __cdecl MssSetUse16Isr(int irq, unsigned int isr, unsigned int dataSegment);
/* GLOBAL: HST 0x000736E3 */
extern void __cdecl MssRestoreUse16Isr(int irq);
/* GLOBAL: HST 0x00073793 */
extern int __cdecl MssCallDriver(Driver *driver, int function, DriverRegs *inRegs, DriverRegs *outRegs);
/* GLOBAL: HST 0x0007386D */
extern void __cdecl MssWaitRetraces(int retraces);
/* GLOBAL: HST 0x000738AA */
extern int __cdecl MssReadInterruptDepth(void);
/* GLOBAL: HST 0x000738B6 */
extern unsigned int __cdecl MssAllocTimer(TimerCallback callback);
/* GLOBAL: HST 0x000738FD */
extern TimerUser __cdecl MssSetTimerUser(unsigned int timer, TimerUser user);
/* GLOBAL: HST 0x00073925 */
extern void __cdecl MssReleaseTimer(unsigned int timer);
/* GLOBAL: HST 0x0007394C */
extern void __cdecl MssReleaseAllTimers(void);
/* GLOBAL: HST 0x00073970 */
extern void __cdecl MssStartTimer(unsigned int timer);
/* GLOBAL: HST 0x000739A0 */
extern void __cdecl MssStartAllTimers(void);
/* GLOBAL: HST 0x000739C4 */
extern void __cdecl MssStopTimer(unsigned int timer);
/* GLOBAL: HST 0x000739F4 */
extern void __cdecl MssStopAllTimers(void);
/* GLOBAL: HST 0x00073A18 */
extern void __cdecl MssSetTimerPeriod(unsigned int timer, unsigned int microseconds);
/* GLOBAL: HST 0x00073A48 */
extern void __cdecl MssSetTimerFrequency(unsigned int timer, unsigned int hertz);
/* GLOBAL: HST 0x00073A78 */
extern void __cdecl MssSetTimerDivisor(unsigned int timer, unsigned int divisor);
/* GLOBAL: HST 0x00073ABA */
extern unsigned int __cdecl MssGetPitDivisor(void);
/* GLOBAL: HST 0x00073AC6 */
extern void __cdecl MssLockTimerMemory(void);

/* The two timer calls with a pointer as the user value, under their own names. ail.h declares AIL_register_timer
 * (TimerCallback) and AIL_set_timer_user with the user value as a number (TimerUser), and m6C8C2 defines them with that
 * type, so the public names keep it. The parts pass records as the user value: MssCreateDigDriver (0x7549D) and
 * MssCreateMdiDriver (0x78147) push the record for AIL_set_timer_user, and the timer interrupt pushes the user value and
 * calls the callback with it as its one argument (p730F4, 0x731B5). Each pair is one function of the library. */
#ifdef __WATCOMC__
#define AIL_register_timer_ptr(callback) AIL_register_timer((TimerCallback)(callback))
#define AIL_set_timer_user_ptr(timer, user) AIL_set_timer_user((timer), (unsigned int)(user))
#else
/* GLOBAL: HST 0x0006D18C */
extern unsigned int __cdecl AIL_register_timer_ptr(void (__cdecl *callback)(void *user));
/* GLOBAL: HST 0x0006D277 */
extern TimerUser __cdecl AIL_set_timer_user_ptr(unsigned int timer, void *user);
#endif

/* Library startup, drivers and the locks of the library (p73B5E). */
/* GLOBAL: HST 0x00073B5E */
extern void MssLockLibraryMemory(void);
/* GLOBAL: HST 0x000740C6 */
extern void MssUnlockLibraryMemory(void);
/* GLOBAL: HST 0x00073BE7 */
extern void __cdecl MssDriverTimerCallback(void *user);
/* GLOBAL: HST 0x00073C36 */
extern int __cdecl MssSetPreference(int number, int value);
/* GLOBAL: HST 0x00073C4F */
extern Driver *__cdecl MssInstallDriver(void *driverImage, unsigned int driverSize);
/* GLOBAL: HST 0x00073E7F */
extern void __cdecl MssUninstallDriver(Driver *driver);
/* GLOBAL: HST 0x00073F22 */
extern int *__cdecl MssGetIoEnvironment(Driver *driver);
/* GLOBAL: HST 0x00073F93 */
extern void __cdecl MssStartupLibrary(void);
/* GLOBAL: HST 0x00074099 */
extern void __cdecl MssShutdownLibrary(void);

/* Digital output (p74310, p75680). */
/* GLOBAL: HST 0x00074310 */
extern void MssLockDigMemory(void);
/* GLOBAL: HST 0x00075BC0 */
extern void MssUnlockDigMemory(void);
/* GLOBAL: HST 0x000743D0 */
extern void __cdecl MssStartDigPlayback(DigDriver *dig);
/* GLOBAL: HST 0x00074420 */
extern void __cdecl MssStopDigPlayback(DigDriver *dig);
/* GLOBAL: HST 0x00074450 */
extern void __cdecl MssUpdateSampleGains(Sample *sample);
/* GLOBAL: HST 0x000746D0 */
extern void __cdecl MssDigTimerCallback(void *user);
/* GLOBAL: HST 0x000748C0 */
extern int __cdecl MssConfigureDigDriver(DigDriver *dig);
/* GLOBAL: HST 0x00074D40 */
extern int __cdecl MssSetDigIoEnvironment(DigDriver *dig, int *io);
/* GLOBAL: HST 0x00074E40 */
extern void __cdecl MssShutdownDigDriver(DigDriver *dig);
/* GLOBAL: HST 0x00074EF0 */
extern DigDriver *__cdecl MssCreateDigDriver(Driver *driver, int *io);
/* GLOBAL: HST 0x00075500 */
extern DigDriver *__cdecl MssInstallDigDriverFile(char *fileName, int *io);
/* GLOBAL: HST 0x00075580 */
extern DigDriver *__cdecl MssInstallDigDriverImage(void *driverImage, unsigned int driverSize, int *io);
/* GLOBAL: HST 0x000755C0 */
extern void __cdecl MssUninstallDigDriver(DigDriver *dig);
/* GLOBAL: HST 0x000755D0 */
extern int __cdecl MssCountPlayingSamples(DigDriver *dig);
/* GLOBAL: HST 0x00075600 */
extern Sample *__cdecl MssAllocateSample(DigDriver *dig);
/* GLOBAL: HST 0x00075670 */
extern void __cdecl MssReleaseSample(Sample *sample);

/* Samples (p75680). The sample code is locked by MssLockSampleCode, and the sequence memory by MssLockSequenceMemory. */
/* GLOBAL: HST 0x00075680 */
extern void __cdecl MssInitSample(Sample *sample);
/* GLOBAL: HST 0x00075730 */
extern unsigned int __cdecl MssGetSampleStatus(Sample *sample);
/* GLOBAL: HST 0x00075740 */
extern void __cdecl MssSetSampleAddress(Sample *sample, void *start, unsigned int length);
/* GLOBAL: HST 0x00075770 */
extern void __cdecl MssSetSampleType(Sample *sample, int format, unsigned int flags);
/* GLOBAL: HST 0x000757A0 */
extern int __cdecl MssGetSamplePlaybackRate(Sample *sample);
/* GLOBAL: HST 0x000757B0 */
extern void __cdecl MssSetSamplePlaybackRate(Sample *sample, int playbackRate);
/* GLOBAL: HST 0x000757C0 */
extern int __cdecl MssGetSampleVolume(Sample *sample);
/* GLOBAL: HST 0x000757D0 */
extern void __cdecl MssSetSampleVolume(Sample *sample, int volume);
/* GLOBAL: HST 0x000757F0 */
extern int __cdecl MssGetSamplePan(Sample *sample);
/* GLOBAL: HST 0x00075800 */
extern void __cdecl MssSetSamplePan(Sample *sample, int pan);
/* GLOBAL: HST 0x00075820 */
extern unsigned int __cdecl MssGetSamplePosition(Sample *sample);
/* GLOBAL: HST 0x00075840 */
extern void __cdecl MssSetSamplePosition(Sample *sample, unsigned int position);
/* GLOBAL: HST 0x00075860 */
extern int __cdecl MssGetSampleLoopCount(Sample *sample);
/* GLOBAL: HST 0x00075880 */
extern void __cdecl MssSetSampleLoopCount(Sample *sample, int loopCount);
/* GLOBAL: HST 0x00075890 */
extern void __cdecl MssStartSample(Sample *sample);
/* GLOBAL: HST 0x00075910 */
extern void __cdecl MssStopSample(Sample *sample);
/* GLOBAL: HST 0x00075930 */
extern void __cdecl MssResumeSample(Sample *sample);
/* GLOBAL: HST 0x00075950 */
extern void __cdecl MssEndSample(Sample *sample);
/* GLOBAL: HST 0x000759A0 */
extern SampleCallback __cdecl MssSetSampleSobCallback(Sample *sample, SampleCallback callback);
/* GLOBAL: HST 0x000759C0 */
extern SampleCallback __cdecl MssSetSampleEobCallback(Sample *sample, SampleCallback callback);
/* GLOBAL: HST 0x000759E0 */
extern SampleCallback __cdecl MssSetSampleEosCallback(Sample *sample, SampleCallback callback);
/* GLOBAL: HST 0x00075A00 */
extern void __cdecl MssSetSampleUserData(Sample *sample, unsigned int index, int value);
/* GLOBAL: HST 0x00075A20 */
extern int __cdecl MssGetSampleUserData(Sample *sample, unsigned int index);
/* GLOBAL: HST 0x00075A50 */
extern int __cdecl MssGetMinimumBufferSize(Sample *sample, int scaleUnk, int format);
/* GLOBAL: HST 0x00075AD0 */
extern void __cdecl MssLoadSampleBuffer(Sample *sample, unsigned int bufferNum, void *buffer, unsigned int length);
/* GLOBAL: HST 0x00075B60 */
extern int __cdecl MssGetReadyBuffer(Sample *sample);
/* GLOBAL: HST 0x00075C78 */
extern void MssLockSampleCode(void);
/* GLOBAL: HST 0x0007626A */
extern void MssUnlockSampleCode(void);
/* GLOBAL: HST 0x00075CA4 */
extern unsigned int __cdecl MssGetVocBlockLength(char *block);
/* GLOBAL: HST 0x00075CAE */
extern void __cdecl MssFinishSample(Sample *sample);
/* GLOBAL: HST 0x00075D0C */
extern void __cdecl MssRunVocBlocks(Sample *sample, int start);
/* GLOBAL: HST 0x00075F63 */
extern void __cdecl MssVocEndOfSample(Sample *sample);
/* GLOBAL: HST 0x00075F73 */
extern void __cdecl MssSetWaveSample(char *waveImage, Sample *sample);
/* GLOBAL: HST 0x0007604B */
extern Sample *__cdecl MssAllocateFileSample(DigDriver *dig, void *fileImage, int startMarker);
/* GLOBAL: HST 0x00076176 */
extern int __cdecl MssSetSampleFile(Sample *sample, void *fileImage, int startMarker);
/* GLOBAL: HST 0x0007624E */
extern SampleCallback __cdecl MssSetSampleEofCallback(Sample *sample, SampleCallback callback);
/* GLOBAL: HST 0x000762A0 */
extern void MssLockSequenceMemory(void);

/* MIDI messages and sequence playback (p76940). The MIDI output functions take the MDI driver: they use its queue. */
/* GLOBAL: HST 0x000763A0 */
extern int __cdecl MssGetMidiMessageSize(int status);
/* GLOBAL: HST 0x00076400 */
extern void __cdecl MssFlushMidiBuffer(MdiDriver *driver);
/* GLOBAL: HST 0x00076450 */
extern void __cdecl MssQueueMidiMessage(MdiDriver *driver, int status, int data1, int data2);
/* GLOBAL: HST 0x00076570 */
extern void __cdecl MssSendMidiBlock(MdiDriver *driver, char *data, unsigned int length);
/* GLOBAL: HST 0x00076630 */
extern unsigned int __cdecl MssReadVarLen(unsigned char **cursor);
/* GLOBAL: HST 0x00076660 */
extern unsigned int __cdecl MssByteSwap32(unsigned int value);
/* GLOBAL: HST 0x000766A0 */
extern char *__cdecl MssFindXmidSequence(char *data, int sequenceNum);
/* GLOBAL: HST 0x000767C0 */
extern int __cdecl MssGetChannelValue(int *channelState, int status, int controller);
/* GLOBAL: HST 0x00076940 */
extern void __cdecl MssSaveChannelState(int *channelState, int statusChannel, int data1, int data2);
/* GLOBAL: HST 0x00076B00 */
extern void __cdecl MssSendSequenceMessage(Sequence *sequence, int statusChannel, int data1, int data2, int fromTrack);
/* GLOBAL: HST 0x00076F50 */
extern void __cdecl MssReleaseSequenceNotes(Sequence *sequence);
/* GLOBAL: HST 0x00077020 */
extern void __cdecl MssReleaseChannelNotes(Sequence *sequence, int channel);
/* GLOBAL: HST 0x000770D0 */
extern void __cdecl MssRestoreChannelState(Sequence *sequence, int channel);
/* GLOBAL: HST 0x000772E0 */
extern void __cdecl MssResetSequence(Sequence *sequence);
/* GLOBAL: HST 0x00077390 */
extern void __cdecl MssRewindSequence(Sequence *sequence);
/* GLOBAL: HST 0x000773B0 */
extern void __cdecl MssApplyChannelVolumes(Sequence *sequence);
/* GLOBAL: HST 0x000773F0 */
extern void __cdecl MssServiceSequences(MdiDriver *driver);

/* MDI drivers and their sequences (p77C50). */
/* GLOBAL: HST 0x00077B20 */
extern int __cdecl MssSetDriverIo(MdiDriver *driver, int *io);
/* GLOBAL: HST 0x00077BF0 */
extern void __cdecl MssShutdownMdiDriver(MdiDriver *driver);
/* GLOBAL: HST 0x00077C50 */
extern MdiDriver *__cdecl MssCreateMdiDriver(Driver *driverDescriptor, int *io);
/* GLOBAL: HST 0x000782F0 */
extern MdiDriver *__cdecl MssInstallMdiDriverFile(char *filename, int *io);
/* GLOBAL: HST 0x00078370 */
extern MdiDriver *__cdecl MssInstallMdiDriverImage(void *driverImage, unsigned int driverSize, int *io);
/* GLOBAL: HST 0x000783B0 */
extern void __cdecl MssUninstallMdiDriver(MdiDriver *driver);
/* GLOBAL: HST 0x000783C0 */
extern void __cdecl MssSetGtlFilenamePrefix(char *prefix);
/* GLOBAL: HST 0x00078440 */
extern Sequence *__cdecl MssAllocateSequence(MdiDriver *driver);
/* GLOBAL: HST 0x000784C0 */
extern void __cdecl MssReleaseSequence(Sequence *sequence);
/* GLOBAL: HST 0x000784E0 */
extern int __cdecl MssInitSequence(Sequence *sequence, void *start, int sequenceNum);
/* GLOBAL: HST 0x00078890 */
extern void __cdecl MssStartSequence(Sequence *sequence);
/* GLOBAL: HST 0x000788D0 */
extern void __cdecl MssStopSequence(Sequence *sequence);
/* GLOBAL: HST 0x000789A0 */
extern void __cdecl MssResumeSequence(Sequence *sequence);
/* GLOBAL: HST 0x00078A30 */
extern void __cdecl MssEndSequence(Sequence *sequence);
/* GLOBAL: HST 0x00078A60 */
extern void __cdecl MssSetSequenceLoopCount(Sequence *sequence, int loopCount);
/* GLOBAL: HST 0x00078A70 */
extern void __cdecl MssSetSequenceTempo(Sequence *sequence, int tempo, int milliseconds);
/* GLOBAL: HST 0x00078AE0 */
extern void __cdecl MssSetSequenceVolume(Sequence *sequence, int volume, int milliseconds);
/* GLOBAL: HST 0x00078B60 */
extern unsigned int __cdecl MssGetSequenceStatus(Sequence *sequence);
/* GLOBAL: HST 0x00078B70 */
extern int __cdecl MssGetSequenceLoopCount(Sequence *sequence);
/* GLOBAL: HST 0x00078B90 */
extern int __cdecl MssGetSequenceTempo(Sequence *sequence);
/* GLOBAL: HST 0x00078BA0 */
extern int __cdecl MssGetSequenceVolume(Sequence *sequence);
/* GLOBAL: HST 0x00078BB0 */
extern int __cdecl MssGetTimbreStatus(MdiDriver *driver, int bank, int patch);
/* GLOBAL: HST 0x00078BF0 */
extern int __cdecl MssInstallTimbre(MdiDriver *driver, int bank, int patch);
/* GLOBAL: HST 0x00078CF0 */
extern void __cdecl MssProtectTimbre(MdiDriver *driver, int bank, int patch);
/* GLOBAL: HST 0x00078D30 */
extern void __cdecl MssUnprotectTimbre(MdiDriver *driver, int bank, int patch);
/* GLOBAL: HST 0x00078D70 */
extern int __cdecl MssCountActiveSequences(MdiDriver *driver);
/* GLOBAL: HST 0x00078DA0 */
extern int __cdecl MssGetControllerValue(Sequence *sequence, int channel, int controller);
/* GLOBAL: HST 0x00078DD0 */
extern int __cdecl MssCountChannelNotes(Sequence *sequence, int channel);
/* GLOBAL: HST 0x00078E10 */
extern void __cdecl MssGetSequencePosition(Sequence *sequence, int *beat, int *measure);
/* GLOBAL: HST 0x00078E80 */
extern void __cdecl MssBranchSequence(Sequence *sequence, unsigned int index);
/* GLOBAL: HST 0x00078F10 */
extern SequenceEventCallback __cdecl MssSetPrefixCallback(Sequence *sequence, SequenceEventCallback callback);
/* GLOBAL: HST 0x00078F30 */
extern SequenceEventCallback __cdecl MssSetTriggerCallback(Sequence *sequence, SequenceEventCallback callback);
/* GLOBAL: HST 0x00078F50 */
extern SequenceCallback __cdecl MssSetSequenceCallback(Sequence *sequence, SequenceCallback callback);
/* GLOBAL: HST 0x00078F70 */
extern ChannelEventCallback __cdecl MssSetEventCallback(MdiDriver *driver, ChannelEventCallback callback);
/* GLOBAL: HST 0x00078F90 */
extern TimbreCallback __cdecl MssSetTimbreCallback(MdiDriver *driver, TimbreCallback callback);
/* GLOBAL: HST 0x00078FB0 */
extern void __cdecl MssSetSequenceUserData(Sequence *sequence, unsigned int index, int value);
/* GLOBAL: HST 0x00078FD0 */
extern int __cdecl MssGetSequenceUserData(Sequence *sequence, unsigned int index);
/* GLOBAL: HST 0x00078FF0 */
extern void __cdecl MssSetIcaArray(Sequence *sequence, void *icaArray);

/* Channels, voices and the wave synthesizer (p79000). MssFindPatchEntry and the two voice updates take their
 * arguments in registers and have no __cdecl: MssFindPatchEntry(EAX patchTable, EDX bank, EBX patch),
 * MssUpdateVoiceVolumeAndPan(EAX synth, EDX voice) and MssUpdateVoicePitch(EAX synth, EDX voice). */
/* GLOBAL: HST 0x00079000 */
extern int __cdecl MssLockChannel(MdiDriver *driver);
/* GLOBAL: HST 0x000791A0 */
extern void __cdecl MssReleaseChannel(MdiDriver *driver, int channel);
/* GLOBAL: HST 0x000792D0 */
extern void __cdecl MssMapSequenceChannel(Sequence *sequence, int sequenceChannel, int driverChannel);
/* GLOBAL: HST 0x00079310 */
extern int __cdecl MssTrueSequenceChannel(Sequence *sequence, int sequenceChannel);
/* GLOBAL: HST 0x00079330 */
extern void __cdecl MssSendChannelVoiceMessage(MdiDriver *driver, Sequence *sequence, int status, int data1, int data2);
/* GLOBAL: HST 0x000793E0 */
extern void __cdecl MssSendSysexMessage(MdiDriver *driver, void *sysexMessage);
/* GLOBAL: HST 0x00079470 */
extern void MssUnlockDriverMemory(void);
/* GLOBAL: HST 0x00079764 */
extern void MssLockSynthMemory(void);
/* GLOBAL: HST 0x00079790 */
extern void __cdecl MssStoreChannelState(int *channelTable, int status, int data1, int data2);
/* GLOBAL: HST 0x00079945 */
extern PatchEntry *MssFindPatchEntry(void *patchTable, int bank, int patch);
/* GLOBAL: HST 0x0007996E */
extern void MssUpdateVoiceVolumeAndPan(WaveSynth *synth, int voice);
/* GLOBAL: HST 0x000799DA */
extern void MssUpdateVoicePitch(WaveSynth *synth, int voice);
/* GLOBAL: HST 0x00079AE4 */
extern int __cdecl MssHasTimbre(MdiDriver *driver, int bank, int patch);
/* GLOBAL: HST 0x00079B09 */
extern int __cdecl MssHandleSynthEvent(MdiDriver *driver, Sequence *sequence, int status, int data1, int data2);
/* GLOBAL: HST 0x00079EFD */
extern WaveSynth *__cdecl MssCreateWaveSynth(DigDriver *dig, MdiDriver *mdiDriver, void *patchTable, int polyphony);
/* GLOBAL: HST 0x0007A075 */
extern void __cdecl MssDestroyWaveSynth(WaveSynth *synth);
/* GLOBAL: HST 0x0007A0C9 */
extern void MssUnlockSynthMemory(void);

/* Mixer (p7EC28 and its tables). */
/* GLOBAL: HST 0x0007EC28 */
extern void __cdecl MssMixSample(Sample *sample);
/* GLOBAL: HST 0x0007EE29 */
extern void __cdecl MssOutputBuildBuffer(DigDriver *dig, int slot);
/* GLOBAL: HST 0x0007EEBB */
extern void __cdecl MssClearBuildBuffer(DigDriver *dig);
/* GLOBAL: HST 0x0007EEE7 */
extern void __cdecl MssLockMixerMemory(void);

#endif
