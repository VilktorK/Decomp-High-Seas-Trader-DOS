/* The FM synthesizer of sound.h: the chip (Nuked OPL3, in third_party/nuked-opl3), the driver's install and its messages
 * on top of it.
 *
 * FmLoad reads the driver's image and tables. FmStart runs the game's install of the driver too: the chip is detected (0x304), the driver starts, which resets the chip
 * and empties the timbre heap (0x305), the timbre file is opened (0x501), and the chip is detected again (0x304). Every
 * register write of the driver is one FmWrite; FmTick counts the ticks, which are the times that the writes are logged
 * with.
 */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "opl3.h"
#include "sound/sound.h"
#include "fm_driver.h"

FmDriver g_fm;

static opl3_chip g_chip;
static int g_tick;
static FmWriteObserver g_observer;
static void *g_observerContext;

void FmSetWriteObserver(FmWriteObserver observer, void *context)
{
    g_observer = observer;
    g_observerContext = context;
}

void FmLoad(int rate)
{
    /* The driver starts from zeroed memory, as the image does when the game loads it. */
    memset(&g_fm, 0, sizeof g_fm);
    g_tick = 0;
    OPL3_Reset(&g_chip, (uint32_t)rate);
    if (!FmReadDriverImage())
        return;
    g_fm.loaded = 1;
    FmLoadTables();
}

/* The game's install (0x300 aside, which only copies the io block): from a freshly loaded driver image. The install
 * writes the name of the timbre file at 0x02A0 (SAMPLE.OPL, as the oracle's install does) and opens it (0x501).
 */
void FmStart(int rate)
{
    FmLoad(rate);
    if (!g_fm.loaded)
        return;
    FmDetectChip();
    FmDriverStart();
    FmSetTimbreName("SAMPLE.OPL");
    FmOpenTimbreFile();
    FmDetectChip();
}

/* 0x305: the chip is reset and the timbre heap is emptied. The channels, notes and controllers keep their values from
 * an earlier start (only the heap and the chip are reset). Returns 1.
 */
int FmDriverStart(void)
{
    if (!g_fm.loaded)
        return 1;
    FmResetChip();
    FmInitTimbreHeap();
    g_fm.started = 1;
    return 1;
}

/* 0x306: the chip is reset and OPL3 mode turned off, and the timbre file is closed. The original keeps the handle
 * (0x548 is not set to -1), so a later 0x503 for a timbre that is not loaded does DOS calls on a closed handle; here that
 * is handled in FmInstallTimbres. The messages are still processed afterwards. Returns 1.
 */
int FmDriverShutdown(void)
{
    if (g_fm.loaded) {
        FmResetChip();
        FmDisableOpl3();
    }
    g_fm.timbreFileOpen = 0;
    return 1;
}

void FmWrite(int reg, int value)
{
    if (g_observer != NULL)
        g_observer(g_observerContext, g_tick, reg, value);
    OPL3_WriteReg(&g_chip, (uint16_t)(reg & 0x1FF), (uint8_t)(value & 0xFF));
}

void FmTick(void)
{
    g_tick++;
}

/* One channel message as the dispatch (0x3AE5) gets it from the queue: the system statuses (F1..FF) do nothing, and
 * the program change and channel pressure have no second data byte.
 */
static void Deliver(int status, int data1, int data2)
{
    if (status >= 0xF0)
        return;
    if ((status & 0xF0) == 0xC0 || (status & 0xF0) == 0xD0)
        data2 = 0;
    FmChannelMessage(status, data1, data2);
}

/* One channel message (sound.h): a status byte and its data bytes. Ignored until the driver has started. */
void FmMessage(int status, int data1, int data2)
{
    if (!g_fm.started)
        return;
    Deliver(status, data1, data2);
}

/* Reads one byte of the queue at *position. Returns 0 at the end of the queue, which stops the messages. */
static int NextByte(const unsigned char *queue, unsigned int length, unsigned int *position, int *byte)
{
    if (*position >= length)
        return 0;
    *byte = queue[(*position)++];
    return 1;
}

/* 0x502: reads count messages from the queue, from its first byte (0x320 in the original), and sends each one to the
 * dispatch (0x3AE5). A message is a status byte and its data bytes: one for 0xC0 and 0xD0, two for the rest, including
 * the statuses F1..FF and the bytes below 0x80 (there is no running status: each message has a status byte). Sysex
 * (0xF0 or 0xF7) is a variable length, then that many bytes, which are skipped. The queue ends the messages early when
 * its bytes run out. Returns 1.
 */
int FmProcessMessages(const unsigned char *queue, unsigned int length, int count)
{
    unsigned int position = 0;
    if (!g_fm.started)                  /* before the first start the state is not set up: nothing is processed */
        return 1;
    while (count > 0) {
        int status, data1 = 0, data2 = 0, byte;
        if (!NextByte(queue, length, &position, &status))
            break;
        if (status == 0xF0 || status == 0xF7) {
            unsigned int value = 0;
            int ok = 1;
            do {
                if (!NextByte(queue, length, &position, &byte)) {
                    ok = 0;
                    break;
                }
                value = (value << 7) | (unsigned int)(byte & 0x7F);
            } while (byte & 0x80);
            if (!ok)
                break;
            /* The original adds the low 16 bits of the length to the queue pointer. */
            position += value & 0xFFFF;
        } else {
            int kind = status & 0xF0;
            if (!NextByte(queue, length, &position, &data1))
                break;
            if (kind != 0xC0 && kind != 0xD0) {
                if (!NextByte(queue, length, &position, &data2))
                    break;
            }
            Deliver(status, data1, data2);
        }
        count--;
    }
    return 1;
}

void FmFill(short *frames, int count)
{
    OPL3_GenerateStream(&g_chip, frames, (uint32_t)count);
}
