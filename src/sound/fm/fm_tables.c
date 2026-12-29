/* The tables of the driver. The driver file holds them; the ones that follow a rule are computed here, and the rest
 * are copied from the image at install, by their offsets in the file (manifest section 6). Nothing of the driver is
 * built into the program.
 */
#include <string.h>

#include "fm_driver.h"

unsigned char g_fmResetBank0[256];
unsigned char g_fmResetBank1[256];
unsigned int g_fmFrequency[12][16];
unsigned char g_fmOperatorOp1[24];
unsigned char g_fmOperatorOp2[24];
unsigned char g_fmFourOpVoice[FM_VOICES];
unsigned char g_fmPartnerVoice[FM_VOICES];
unsigned char g_fmPartnerSlot1[FM_VOICES];
unsigned char g_fmPartnerSlot2[FM_VOICES];
unsigned char g_fmFourOpBits[FM_VOICES];
unsigned char g_fmPercussionVoice[6];
unsigned char g_fmLevelTable1[4];
unsigned char g_fmLevelTable2[4];
unsigned char g_fmVelocity[32];

/* Offsets of the tables in the driver file (manifest section 6). */
#define TABLE_FREQUENCY 0x078E      /* 12 rows of 16 words */
#define TABLE_RESET_BANK0 0x09CD    /* index: register 0 to 0xFF of bank 0 */
#define TABLE_RESET_BANK1 0x09C2    /* index: register + 0x100 of bank 1 */
#define TABLE_VELOCITY 0x0BB8       /* 32 bytes, the velocity level of velocity / 8 */
#define TABLE_OP_ONE 0x0BC8         /* 18 bytes, first operator slot of a voice (primary pass) or voice + 3 (secondary) */
#define TABLE_OP_TWO 0x0BDA         /* 18 bytes, second operator slot of a voice (primary) or voice + 3 (secondary) */
#define TABLE_FOUR_OP_VOICE 0x0C58  /* 18 bytes, 1 for the voices that can start a four-operator pair */
#define TABLE_PARTNER_VOICE 0x0C6A  /* 18 bytes, the four-operator partner voice */
#define TABLE_PARTNER_SLOT1 0x0C7C  /* 18 bytes, the partner's first operator slot */
#define TABLE_PARTNER_SLOT2 0x0C8E  /* 18 bytes, the partner's second operator slot */
#define TABLE_FOUR_OP_BITS 0x0CA0   /* 18 bytes, the register 0x104 bit of each voice */
#define TABLE_PERCUSSION 0x0CB2     /* 6 bytes, the voices of a mode 3 note */
#define TABLE_LEVEL_ONE 0x0CB8      /* 4 bytes, the feedback byte of a melodic note's flags */
#define TABLE_LEVEL_TWO 0x0CBC      /* 4 bytes, the second level byte of a melodic note's flags */

static unsigned char Image(unsigned int offset)
{
    return offset < sizeof g_fmImage ? g_fmImage[offset] : 0;
}

static unsigned int ImageWord(unsigned int offset)
{
    return (unsigned int)Image(offset) | ((unsigned int)Image(offset + 1) << 8);
}

void FmLoadTables(void)
{
    unsigned int i, k;
    for (i = 0; i < 12; i++)
        for (k = 0; k < 16; k++)
            g_fmFrequency[i][k] = ImageWord(TABLE_FREQUENCY + 2 * (i * 16 + k));
    for (i = 0; i < 256; i++) {
        g_fmResetBank0[i] = Image(TABLE_RESET_BANK0 + i);
        g_fmResetBank1[i] = Image(TABLE_RESET_BANK1 + 0x100 + i);
    }
    for (i = 0; i < 32; i++) {
        /* The velocity levels of 0 to 15 follow a rule: 0x52 + 3 * index. The rest of the table is read. */
        g_fmVelocity[i] = i < 16 ? (unsigned char)(0x52 + 3 * i) : Image(TABLE_VELOCITY + i);
    }
    /* 24 bytes: indices 18 to 23 read the bytes after each table, as the original's reads of voice + 3 do
     * (voices 15 to 17). */
    for (i = 0; i < 24; i++) {
        g_fmOperatorOp1[i] = Image(TABLE_OP_ONE + i);
        g_fmOperatorOp2[i] = Image(TABLE_OP_TWO + i);
    }
    for (i = 0; i < FM_VOICES; i++) {
        g_fmFourOpVoice[i] = Image(TABLE_FOUR_OP_VOICE + i);
        g_fmPartnerVoice[i] = Image(TABLE_PARTNER_VOICE + i);
        g_fmPartnerSlot1[i] = Image(TABLE_PARTNER_SLOT1 + i);
        g_fmPartnerSlot2[i] = Image(TABLE_PARTNER_SLOT2 + i);
        g_fmFourOpBits[i] = Image(TABLE_FOUR_OP_BITS + i);
    }
    for (i = 0; i < 6; i++)
        g_fmPercussionVoice[i] = Image(TABLE_PERCUSSION + i);
    for (i = 0; i < 4; i++) {
        g_fmLevelTable1[i] = Image(TABLE_LEVEL_ONE + i);
        g_fmLevelTable2[i] = Image(TABLE_LEVEL_TWO + i);
    }
}

/* The operator slots 0..35 are two chips of 18 operator registers: slot s sits in chip s / 18, at the register
 * offset of s % 18, which is 8 per group of six plus the position in the group (0x0BEC and 0x0C10).
 */
int FmOperatorChip(int slot)
{
    return slot / 18;
}

int FmOperatorOffset(int slot)
{
    int within = slot % 18;
    return 8 * (within / 6) + within % 6;
}

/* The voices: 0..8 are chip 0, from 9 on chip 1 (0x0C46: the four-operator secondary of voice 15 to 17 is index 18 to
 * 20, which the table also gives chip 1). The channel offset is the voice within its nine (0x0C34).
 */
int FmVoiceChip(int voice)
{
    return voice >= 9 && voice <= 20 ? 1 : 0;
}

int FmVoiceOffset(int voice)
{
    return voice < 18 ? voice % 9 : 0;
}

unsigned char FmVelocityLevel(int velocity)
{
    return g_fmVelocity[(velocity >> 3) & 0x1F];
}

/* The partner voice of table 0x0C6A read by a note index (0..19, as FmStealVoice reads it). The table has 18 entries
 * for the voices; the last two indices read the bytes after it in the driver file.
 */
unsigned char FmPartnerVoiceAt(int index)
{
    return Image(TABLE_PARTNER_VOICE + index);
}

int FmOctaveOf(int index)
{
    return index / 12;
}

int FmSemitoneOf(int index)
{
    return index % 12;
}
