/* The FM music driver of the Sound Blaster Pro 2 (original/DRIVERS/SBPRO2.MDI), translated. The routines and the
 * state keep the original's structure: docs/translation/fm-driver/TRANSLATION-MANIFEST.md gives the address of each
 * one. The chip is the OPL3 of FmWrite (sound.h); every register write of the original is one FmWrite call, in the
 * same order, so the tick of each write is the tick of the message or install that caused it.
 *
 * The functions named for the call codes (FmDriverStart 0x305, FmDriverShutdown 0x306, FmOpenTimbreFile 0x501,
 * FmProcessMessages 0x502, FmInstallTimbres 0x503, FmTimbreStatus 0x504, FmSetTimbreLock 0x505, FmDetectChip 0x304)
 * can be called again the way the game calls them: a second start, a shutdown, messages after it. FmStart is the
 * game's install of the whole driver, from a freshly loaded image.
 *
 * The state is one FmDriver record (g_fm). Its arrays index the notes, voices, channels and timbre slots of the
 * original in the same order: a note record is 0..19, a voice 0..17 (bank 0 holds 0..8, bank 1 holds 9..17), a
 * channel 0..15, a timbre slot 0..191. FM_NONE is the original's 0xFF.
 */
#ifndef HST_SOUND_FM_DRIVER_H
#define HST_SOUND_FM_DRIVER_H

#include <stddef.h>
#include <stdint.h>

#define FM_NOTES 20
#define FM_VOICES 18
#define FM_CHANNELS 16
#define FM_TIMBRES 192
#define FM_HEAP_SIZE 0x1000
/* The block of the original's data from the owner table on (FmDriver.memory), with the offsets of its parts from 0x19DA:
 * the owner of voice v is the byte at v (0x19DA + v), and the second owner of a mode 3 note is the byte at v + 3
 * (0x19DD + v). The steal key of note n is 16 bits at 0x12 + 2n (0x19EC + 2n, low byte first), and the timbre heap starts
 * at 0x3A (0x1A14). The original keeps these in one data segment, and its owner writes are not confined to the table:
 * FmStealVoice's self-release path writes owner[0xFF] and owner[0x102] (0x1AD9 and 0x1ADC), which are heap bytes 0xC5 and
 * 0xC8. Here the same bytes are the same elements of one array, so those writes are in bounds and change the heap as they
 * do in the original.
 */
#define FM_MEMORY_OWNER 0x00
#define FM_MEMORY_STEAL 0x12
#define FM_MEMORY_HEAP 0x3A
#define FM_MEMORY_SIZE (FM_MEMORY_HEAP + FM_HEAP_SIZE)
#define FM_NONE 0xFF
#define FM_DRUM_CHANNEL 9
#define FM_DRUM_BANK 0x7F
#define FM_DRUM_KEYS 128

/* The data-byte compares of the original are signed (jl, jge on the byte): this reads a byte 0..255 as -128..127. */
#define FM_SIGNED8(v) (((v) & 0x80) ? ((v) & 0xFF) - 256 : ((v) & 0xFF))

/* A note record (0x1416 + index, and the word arrays of the same index). Operator 0 is the first operator of the
 * voice, operator 1 the second. Set 0 is the primary voice of the note (FmStartSimpleNote), set 1 the secondary voice
 * of a mode 3 note (FmStartMelodicNote). The per-operator bytes are the instrument's bytes as read; the register value
 * is the byte, plus the level (tl) that FmUpdateNote scales.
 */
typedef struct FmNote {
    unsigned char active;           /* 0x1416: 1 while the note sounds */
    unsigned char mode;             /* 0x142A: 0 two operators, 3 four operators (two voices) */
    unsigned char voice;            /* 0x143E: voice, FM_NONE when none */
    unsigned char channel;          /* 0x1452 */
    unsigned char key;              /* 0x147A: the key of the note-on */
    unsigned char pitchKey;         /* 0x1466: the key of the pitch (the instrument's byte 2 for drums) */
    signed char transpose;          /* 0x148E: the instrument's byte 2 (not for drums) */
    unsigned char level;            /* 0x14A2: the velocity level, from the velocity table */
    unsigned char pendingOff;       /* 0x14B6: a note-off waited for the sustain pedal */
    unsigned char dirty;            /* 0x14CA: the register groups to write (bits 0x80, 0x40, 0x20, 0x10, 0x08, 0x01) */
    unsigned char keyByte;          /* 0x14DE: register 0xB0 without key-on */
    unsigned char bits;             /* 0x14F2: 0x20 while the key is on */
    unsigned char flags;            /* 0x1506: bit 0 from byte 8, bit 1 from byte 8 bit 7 */
    unsigned char feedback[2];      /* 0x15BA (set 0), 0x1876 (set 1): the feedback byte, bits 0 and 1 scale the levels */
    unsigned char feedbackBits[2];  /* set 0: byte 8 & 0x0F; set 1: 0 */
    unsigned char reg20[2][2];      /* [set][operator]: register 0x20 value */
    unsigned char ksl[2][2];        /* [set][operator]: register 0x40 KSL bits */
    unsigned char tl[2][2];         /* [set][operator]: attenuation, 6 bits (the inverted total level) */
    unsigned char reg60[2][2];      /* [set][operator]: register 0x60 value */
    unsigned char reg80[2][2];      /* [set][operator]: register 0x80 value */
    unsigned char regE0[2][2];      /* [set][operator]: register 0xE0 value (waveform) */
    unsigned int  instrument;       /* 0x139E: offset in the timbre heap of the note's timbre record */
    unsigned int  sustain;          /* 0x13EE: 1 after a sustained note-off in mode 2 */
    unsigned int  priority;         /* 0x166E: priority for stealing (0x7FFF at start) */
} FmNote;

/* A timbre slot (cache entry, 0x12CC + index, and the word arrays of the same index). */
typedef struct FmTimbre {
    unsigned char flags;            /* 0x12CC: 0x80 loaded, 0x40 locked (protected) */
    unsigned char bank;             /* 0x114C */
    unsigned char patch;            /* 0x120C */
    uint32_t stamp;                 /* 0xCCC (low word) and 0xE4C (high word): the stamp of the last use */
    unsigned int heapOffset;        /* 0xFCC: offset of the record in the heap */
} FmTimbre;

/* A channel (MIDI channel 0..15) as the driver keeps it. */
typedef struct FmChannel {
    unsigned char dataEntry;        /* 0x188A: controller 6 */
    unsigned char volume;           /* 0x189A: controller 7, the channel volume */
    unsigned char pan;              /* 0x18AA: controller 10 */
    unsigned char bendLow;          /* 0x18BA */
    unsigned char bendHigh;         /* 0x18CA */
    unsigned char expression;       /* 0x18DA: controller 11, 0x7F at reset */
    unsigned char modulation;       /* 0x18EA: controller 1 */
    unsigned char sustain;          /* 0x18FA: controller 64 */
    unsigned char bank;             /* 0x190A: controller 0x70 */
    unsigned char timbre;           /* 0x191A: timbre slot of the channel's program, FM_NONE when none */
    unsigned char nextBank;         /* 0x192A: controller 0x72, the bank of the next program change */
    unsigned char program;          /* 0x193A */
    unsigned char notes;            /* 0x19CA: voices in use by the channel */
} FmChannel;

typedef struct FmDriver {
    FmNote note[FM_NOTES];
    FmTimbre timbre[FM_TIMBRES];
    FmChannel channel[FM_CHANNELS];
    /* The data from the owner table (0x19DA) to the end of the timbre heap, as one block of bytes: see FM_MEMORY_OWNER.
     * The owner (channel, FM_NONE when free) of voice v is FmOwner(v); the second voice of a mode 3 note is FmSecondOwner(v).
     */
    unsigned char memory[FM_MEMORY_SIZE];
    unsigned char drumMap[FM_DRUM_KEYS];    /* 0x194A: key to timbre slot of the drum bank */
    unsigned char fourOpShadow;             /* 0x139D: the last value written to register 0x104 */
    unsigned int voiceRoundRobin;           /* 0x1399 */
    unsigned int percussionRoundRobin;      /* 0x139B */
    uint32_t stampCounter;                  /* 0xCC8 (low word), 0xCCA (high word) */
    unsigned int heapUsed;                  /* 0x1392 */
    int timer1;                             /* the chip's timer 1 (register 4): 1 after 0x21 is written, 0 after 0x80 */
    int loaded;                             /* 1 when the driver image is read: the tables are valid */
    int started;                            /* 1 after 0x305; 0x306 does not clear it (the messages go on) */
    int timbreFileOpen;                     /* 1 when 0x501 opened SAMPLE.OPL and 0x306 has not closed it */
} FmDriver;

extern FmDriver g_fm;
/* The owner byte of voice (0x19DA + voice) and the second owner of a mode 3 note on voice (the byte of voice + 3). Both
 * are lvalues. The voice is 0 to 0xFF, so the index is at most 0x102, inside the block (see FM_MEMORY_OWNER).
 */
#define FmOwner(voice) g_fm.memory[FM_MEMORY_OWNER + (voice)]
#define FmSecondOwner(voice) g_fm.memory[FM_MEMORY_OWNER + (voice) + 3]
/* A pointer to the timbre heap byte at offset (from 0x1A14), for reads and copies: FmHeapAt(offset)[0] is the byte. */
#define FmHeapAt(offset) (g_fm.memory + FM_MEMORY_HEAP + (offset))
/* The files: the driver image SBPRO2.MDI (whose tables are read from it, and whose bytes at 0x3A and 0x54A are the
 * directory entry and the record buffer of the timbre load) and SAMPLE.OPL (the timbre directory and records, read by
 * 0x501). The sizes are the bytes read.
 */
extern unsigned char g_fmImage[0x4000];
extern unsigned int g_fmImageSize;
extern unsigned char g_fmTimbreFile[65536];
extern unsigned int g_fmTimbreSize;

/* The tables of the driver file and the computed ones (fm_tables.c). */
extern unsigned char g_fmResetBank0[256];
extern unsigned char g_fmResetBank1[256];
extern unsigned int g_fmFrequency[12][16];
/* The operator tables are 18 bytes in the driver (0x0BC8 and 0x0BDA). The primary pass reads them at the voice and the
 * secondary pass at voice + 3. A mode 3 note on voice 15 to 17 reads indices 18 to 20, which are the first bytes of the
 * other table in the file, as the original does; the arrays hold 24 bytes of the image for that.
 */
extern unsigned char g_fmOperatorOp1[24];
extern unsigned char g_fmOperatorOp2[24];
/* 1 for the voices that can start a four-operator pair: 0, 1, 2, 9, 10 and 11 (0x0C58). */
extern unsigned char g_fmFourOpVoice[FM_VOICES];
extern unsigned char g_fmPartnerVoice[FM_VOICES];
extern unsigned char g_fmPartnerSlot1[FM_VOICES];
extern unsigned char g_fmPartnerSlot2[FM_VOICES];
extern unsigned char g_fmFourOpBits[FM_VOICES];
extern unsigned char g_fmPercussionVoice[6];
extern unsigned char g_fmLevelTable1[4];
extern unsigned char g_fmLevelTable2[4];
extern unsigned char g_fmVelocity[32];

/* fm_files.c: the driver image, read at FmStart (1 when read). The name that 0x501 opens is written by the caller at
 * 0x02A0 (FmSetTimbreName: the install writes SAMPLE.OPL). FmOpenTimbreFile is 0x501: it opens that name (an empty name
 * is not opened), and the result is 1.
 */
int FmReadDriverImage(void);
void FmSetTimbreName(const char *name);
int FmOpenTimbreFile(void);
/* fm_tables.c: the tables that the driver file holds, read from the image; the computed tables are filled too. */
void FmLoadTables(void);
/* Operator slot of operator register (0..35) and voice (0..17) (the 0xBEC, 0xC10, 0xC34 and 0xC46 tables). */
int FmOperatorChip(int slot);
int FmOperatorOffset(int slot);
int FmVoiceChip(int voice);
int FmVoiceOffset(int voice);
/* The velocity level of a velocity 0..255 (the 0xBB8 table, indexed by velocity / 8). */
unsigned char FmVelocityLevel(int velocity);
/* The four-operator partner voice that table 0x0C6A holds at an index (a note index, see FmStealVoice). */
unsigned char FmPartnerVoiceAt(int index);
/* The octave (index / 12) and the semitone (index % 12) of a pitch index 0..95 (the 0x90E and 0x96E tables). */
int FmOctaveOf(int index);
int FmSemitoneOf(int index);

/* fm_chip.c: the chip writes of the original's OPL routines (0x2A14..0x2BD8) and the detection (0x2A95, 0x2B0C). */
void FmWriteBank(int bank, int reg, int value);           /* 0x2A68, the bank and register of the write */
void FmWriteOperator(int slot, int regBase, int value);   /* 0x2A35 */
void FmWriteVoice(int voice, int regBase, int value);     /* 0x2A4F */
/* The status register of the chip, read by the detection. Without a reader set, the synthesizer answers: 0xC0 while
 * timer 1 runs. A reader replaces it (a test sets one to model a chip that does not answer).
 */
typedef int (*FmStatusReader)(void *context);
void FmSetStatusReader(FmStatusReader reader, void *context);
int FmDetectChip(void);                                   /* 0x304: 1 when the chip answers as an OPL */
void FmResetChip(void);                                   /* 0x2BD8 */
void FmDisableOpl3(void);                                 /* 0x2C1F */

/* fm_timbre.c: the timbre cache and the heap (0x2C37..0x2F72), and the install of the TIMB block (0x2D1C, 0x3E9B). */
void FmInitTimbreHeap(void);                              /* 0x2F72, with 0x2FA0..0x2FE1 */
int FmFindTimbre(int bank, int patch);                    /* 0x2C37: slot or -1 */
int FmTimbreStatus(int bank, int patch);                  /* 0x2CED, 0x504: heap offset + 1, or 0 */
int FmSetTimbreLock(int bank, int patch, int locked);     /* 0x2C67 and 0x2CAA, 0x505: returns 0; patch 0xFF bank 0xFF = all */
int FmEvictLeastRecent(void);                             /* 0x2D74: 1 when a record was freed */
int FmLoadTimbre(int bank, int patch, const unsigned char *record); /* 0x2EA6: the size is the record's first word */
/* 0x503: the TIMB block of the queue (the chunk, from "TIMB"): the pairs that are not loaded are loaded in block order.
 * Returns 1 when none is left. Returns 0 when the file is not open or a pair is not in it (the rest of the block is not
 * loaded), and when a record cannot be loaded (the original never returns then: see the manifest).
 */
int FmInstallTimbres(const unsigned char *block, unsigned int length);

/* fm_note.c: the notes and the voices (0x3016..0x30B8, 0x37AE..0x3AAF, 0x3115). */
void FmAllocateVoice(int note);                           /* 0x3016 */
void FmStealVoice(void);                                  /* 0x3687 */
void FmReleaseVoice(int note);                            /* 0x30B8 */
void FmStartSimpleNote(int note, const unsigned char *record);   /* 0x3882 */
void FmStartMelodicNote(int note, const unsigned char *record);  /* 0x37AE */
void FmNoteOn(int channel, int key, int velocity);        /* 0x39C0 */
void FmNoteOff(int channel, int key);                     /* 0x395D */
void FmReleaseSustained(int channel);                     /* 0x3AAF */
void FmUpdateNote(int note);                              /* 0x3115 */

/* fm_channel.c: the channel messages (0x3AE5). */
void FmChannelMessage(int status, int data1, int data2);  /* 0x3AE5 */

/* fm_synth.c: the register writes are logged through this observer when one is set (the tests use it). tick is the
 * tick of FmTick at the time of the write, reg 0 to 0x1FF, as FmWrite receives them.
 */
typedef void (*FmWriteObserver)(void *context, int tick, int reg, int value);
void FmSetWriteObserver(FmWriteObserver observer, void *context);
/* fm_synth.c: 0x305, the driver's start (the chip is reset, the timbre heap is emptied; the channels, notes and
 * controllers keep their values). Returns 1.
 */
int FmDriverStart(void);
/* fm_synth.c: 0x306, the driver's shutdown: the chip is reset, OPL3 mode turned off, and the timbre file closed. The
 * messages are still processed afterwards. Returns 1.
 */
int FmDriverShutdown(void);
/* fm_synth.c: 0x502, count messages read from the queue (the first byte of queue is the first byte of the queue at
 * 0x320) of length bytes. Returns 1.
 */
int FmProcessMessages(const unsigned char *queue, unsigned int length, int count);

#endif
