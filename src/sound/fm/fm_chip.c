/* The chip writes of the driver: the operator and channel register writes (0x2A35, 0x2A4F), the bank write (0x2A68),
 * the detection (0x2A95, 0x2B0C, with the status reads of 0x2A8D), the reset (0x2BD8) and the OPL3 mode switch (0x2C1F).
 * The original's port writes and delays are not part of the register list; each register write is one FmWrite.
 */
#include "fm_driver.h"
#include "sound/sound.h"

#define STATUS_MASK 0xE0            /* the flags of the status register that the detection tests */
#define STATUS_TIMER1 0xC0          /* IRQ and timer 1 expired */
#define DETECT_STATUS_READS 200     /* 0x2B7C: the wait of the detection, 0xC8 status reads */

static FmStatusReader g_statusReader;
static void *g_statusContext;

void FmSetStatusReader(FmStatusReader reader, void *context)
{
    g_statusReader = reader;
    g_statusContext = context;
}

/* 0x2A8D: reads the status register. The synthesizer has no timers of its own, so it models the chip: timer 1 shows as
 * expired (0xC0) while the driver has it started with register 4 (0x21), and not after 0x80 is written to register 4.
 */
static int ReadStatus(void)
{
    if (g_statusReader != NULL)
        return g_statusReader(g_statusContext) & 0xFF;
    return g_fm.timer1 ? STATUS_TIMER1 : 0;
}

/* 0x2A68: one register write in bank (0 or 1). Register 4 of bank 0 is the timer control: 0x80 resets the flags and
 * 0x01 starts timer 1, as the model of ReadStatus needs.
 */
void FmWriteBank(int bank, int reg, int value)
{
    int r = reg & 0xFF;
    int v = value & 0xFF;
    if (bank == 0 && r == 0x04) {
        if (v & 0x80)
            g_fm.timer1 = 0;
        else if (v & 0x01)
            g_fm.timer1 = 1;
    }
    FmWrite((bank << 8) | r, v);
}

/* 0x2A35: the operator register regBase + offset of slot, in the chip of slot. The sum is a byte. */
void FmWriteOperator(int slot, int regBase, int value)
{
    FmWriteBank(FmOperatorChip(slot), FmOperatorOffset(slot) + regBase, value);
}

/* 0x2A4F: the channel register regBase + offset of voice, in the chip of voice. */
void FmWriteVoice(int voice, int regBase, int value)
{
    FmWriteBank(FmVoiceChip(voice), FmVoiceOffset(voice) + regBase, value);
}

/* 0x2A95 and 0x2B0C: the detection of the chip. It writes timer registers 4 and 2 in this order: 0x60 and 0x80 to
 * register 4 (reset), then reads the status; 0xFF to register 2, 0x21 to register 4 (start timer 1); it reads the status
 * 200 times (the wait); then 0x60 and 0x80 to register 4 again. The result is 1 when the first status shows no flags
 * (0xE0 clear) and the last one shows timer 1 expired (0xC0 under 0xE0).
 */
int FmDetectChip(void)
{
    int first, last = 0, reads;
    FmWriteBank(0, 0x04, 0x60);
    FmWriteBank(0, 0x04, 0x80);
    first = ReadStatus();
    FmWriteBank(0, 0x02, 0xFF);
    FmWriteBank(0, 0x04, 0x21);
    for (reads = DETECT_STATUS_READS; reads > 0; reads--)
        last = ReadStatus();
    FmWriteBank(0, 0x04, 0x60);
    FmWriteBank(0, 0x04, 0x80);
    return (first & STATUS_MASK) == 0 && (last & STATUS_MASK) == STATUS_TIMER1;
}

/* 0x2BD8: turns on the OPL3 mode (0x105 = 1), turns off 4-operator mode (0x104 = 0), then writes the reset values of
 * registers 1 to 0xF5 of bank 0 and of bank 1, from the driver's tables.
 */
void FmResetChip(void)
{
    int reg;
    FmWriteBank(1, 0x05, 1);
    FmWriteBank(1, 0x04, 0);
    g_fm.fourOpShadow = 0;
    for (reg = 1; reg <= 0xF5; reg++)
        FmWriteBank(0, reg, g_fmResetBank0[reg]);
    for (reg = 1; reg <= 0xF5; reg++)
        FmWriteBank(1, reg, g_fmResetBank1[reg]);
}

/* 0x2C1F: OPL3 mode off (register 0x105 = 0 in bank 1). */
void FmDisableOpl3(void)
{
    FmWriteBank(1, 0x05, 0);
}
