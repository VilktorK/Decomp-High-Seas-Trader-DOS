/* The timbre cache and its heap: the instrument records of SAMPLE.OPL that the driver has loaded (0x2C37 to 0x2F72,
 * 0x2D1C, 0x2EA6, 0x3E9B, 0x2CED, 0x2C67, 0x2CAA). A timbre is loaded once; a channel binds to the slot of its program.
 * The heap holds the records one after another; eviction takes the least recently used unlocked record and moves the
 * rest down.
 */
#include <stdint.h>
#include <string.h>

#include "fm_driver.h"

/* SAMPLE.OPL: a directory of 6-byte entries (key word, which is patch | bank << 8; then the record's offset as two
 * words, low then high), ended by an entry whose bank byte is 0xFF. A record starts with its size, as a word.
 */
#define DIRECTORY_ENTRY 6
#define DIRECTORY_END_BANK 0xFF
#define RECORD_READ 0x200          /* the original reads 512 bytes of a record */
/* The driver's own bytes that the timbre install reads into: the directory entry at 0x3A (6 bytes) and the record at
 * 0x54A (512 bytes). They are in the driver image, so a short read keeps what the image had there, as the original does.
 */
#define DIRECTORY_BUFFER 0x3A
#define RECORD_BUFFER 0x54A
/* The TIMB block at the queue (0x320): "TIMB", the chunk's size (not read), the count as a word, then the pairs as
 * words, patch then bank.
 */
#define TIMB_COUNT 8
#define TIMB_PAIRS 10

/* 0x2F72 and 0x2FA0..0x2FE1: the heap is empty, the slots are free, the channels have no timbre, the notes are free,
 * the voices are free, the drum map is empty, and the round robins start before their first voice. The channels keep
 * their controllers, and the notes their other fields.
 */
void FmInitTimbreHeap(void)
{
    int i;
    g_fm.heapUsed = 0;
    g_fm.stampCounter = 0;
    for (i = 0; i < FM_TIMBRES; i++)
        g_fm.timbre[i].flags = 0;
    for (i = 0; i < FM_CHANNELS; i++) {
        g_fm.channel[i].timbre = FM_NONE;
        g_fm.channel[i].notes = 0;
        g_fm.channel[i].program = FM_NONE;
        g_fm.channel[i].nextBank = 0;
    }
    for (i = 0; i < FM_NOTES; i++)
        g_fm.note[i].active = 0;
    for (i = 0; i < FM_VOICES; i++)
        FmOwner(i) = FM_NONE;
    for (i = 0; i < FM_DRUM_KEYS; i++)
        g_fm.drumMap[i] = FM_NONE;
    g_fm.voiceRoundRobin = 0xFFFF;
    g_fm.percussionRoundRobin = 0xFFFF;
}

/* 0x2C37: the loaded slot with bank and patch, or -1 (0xFFFF in the original). */
int FmFindTimbre(int bank, int patch)
{
    int i;
    for (i = 0; i < FM_TIMBRES; i++)
        if (g_fm.timbre[i].flags & 0x80 && g_fm.timbre[i].bank == bank && g_fm.timbre[i].patch == patch)
            return i;
    return -1;
}

/* 0x2CED: the heap offset of the slot plus one (16 bits), or 0 when the timbre is not loaded. */
int FmTimbreStatus(int bank, int patch)
{
    int slot = FmFindTimbre(bank, patch);
    if (slot < 0)
        return 0;
    return (int)((g_fm.timbre[slot].heapOffset + 1) & 0xFFFF);
}

/* 0x2C67 and 0x2CAA, 0x505: sets (locked 1) or clears (locked 0) the lock bit 0x40 of the slot. The key 0xFFFF (bank
 * and patch both 0xFF) means every slot, loaded or not. The result is 0.
 */
int FmSetTimbreLock(int bank, int patch, int locked)
{
    int i, slot;
    if (bank == 0xFF && patch == 0xFF) {
        for (i = 0; i < FM_TIMBRES; i++) {
            if (locked)
                g_fm.timbre[i].flags |= 0x40;
            else
                g_fm.timbre[i].flags &= 0xBF;
        }
        return 0;
    }
    slot = FmFindTimbre(bank, patch);
    if (slot < 0)
        return 0;
    if (locked)
        g_fm.timbre[slot].flags |= 0x40;
    else
        g_fm.timbre[slot].flags &= 0xBF;
    return 0;
}

/* 0x2D74: frees the least recently used slot that is loaded and not locked. The record leaves the heap (the records
 * after it move down by its size), the channels and the drum map lose the slot, the other slots and the notes that
 * used the record move with it, and a note that used it is released.
 */
int FmEvictLeastRecent(void)
{
    int victim = -1, i, k;
    uint32_t best = 0, stamp;
    unsigned int offset, size, end, moved;
    for (i = 0; i < FM_TIMBRES; i++) {
        if (!(g_fm.timbre[i].flags & 0x80) || g_fm.timbre[i].flags & 0x40)
            continue;
        stamp = g_fm.timbre[i].stamp;
        if (victim < 0 || stamp <= best) {
            best = stamp;
            victim = i;
        }
    }
    if (victim < 0)
        return 0;
    offset = g_fm.timbre[victim].heapOffset;
    size = FmHeapAt(offset)[0] | (FmHeapAt(offset)[1] << 8);
    end = offset + size;
    moved = g_fm.heapUsed - end;
    memmove(FmHeapAt(offset), FmHeapAt(end), moved);
    g_fm.heapUsed -= size;
    g_fm.timbre[victim].flags = 0;
    for (i = 0; i < FM_CHANNELS; i++)
        if (g_fm.channel[i].timbre == victim)
            g_fm.channel[i].timbre = FM_NONE;
    for (i = 0; i < FM_DRUM_KEYS; i++)
        if (g_fm.drumMap[i] == victim)
            g_fm.drumMap[i] = FM_NONE;
    for (i = 0; i < FM_TIMBRES; i++)
        if (g_fm.timbre[i].flags & 0x80 && g_fm.timbre[i].heapOffset > offset)
            g_fm.timbre[i].heapOffset -= size;
    for (k = 0; k < FM_NOTES; k++) {
        FmNote *note = &g_fm.note[k];
        if (!note->active)
            continue;
        if (note->instrument < offset)
            continue;
        if (note->instrument > offset) {
            note->instrument -= size;
            continue;
        }
        FmReleaseVoice(k);
        note->active = 0;
    }
    return 1;
}

/* 0x2EA6: loads the record of bank and patch into a free slot, unless it is loaded already, and binds the channels
 * that asked for it (program and bank). Returns 1, or 0 when there is no record or no room for it (the original
 * retries forever then; see the manifest).
 */
int FmLoadTimbre(int bank, int patch, const unsigned char *record)
{
    int slot = FmFindTimbre(bank, patch);
    int freeSlot = FM_TIMBRES, ch;
    unsigned int size, offset;
    if (slot < 0) {
        if (record == NULL)
            return 0;
        size = record[0] | (record[1] << 8);
        for (;;) {
            for (freeSlot = 0; freeSlot < FM_TIMBRES; freeSlot++)
                if (!(g_fm.timbre[freeSlot].flags & 0x80))
                    break;
            if (freeSlot < FM_TIMBRES && g_fm.heapUsed + size <= FM_HEAP_SIZE)
                break;
            /* The original retries forever when nothing can be evicted; here that is a failure. */
            if (!FmEvictLeastRecent())
                return 0;
        }
        offset = g_fm.heapUsed;
        g_fm.heapUsed += size;
        g_fm.timbre[freeSlot].patch = (unsigned char)patch;
        g_fm.timbre[freeSlot].bank = (unsigned char)bank;
        g_fm.timbre[freeSlot].flags = 0x80;
        g_fm.timbre[freeSlot].stamp = g_fm.stampCounter;
        g_fm.stampCounter++;
        g_fm.timbre[freeSlot].heapOffset = offset;
        memcpy(FmHeapAt(offset), record, size);
        slot = freeSlot;
    }
    for (ch = 0; ch < FM_CHANNELS; ch++) {
        if (g_fm.channel[ch].program == (unsigned char)patch && g_fm.channel[ch].nextBank == (unsigned char)bank)
            g_fm.channel[ch].timbre = (unsigned char)slot;
    }
    return 1;
}

/* A DOS read of count bytes at position of a file of fileSize bytes: the bytes the file has there are copied into
 * buffer, and the rest of buffer keeps its bytes. Returns the number of bytes read.
 */
static unsigned int ReadAt(const unsigned char *file, unsigned int fileSize, unsigned int position,
                            unsigned char *buffer, unsigned int count)
{
    unsigned int available = position < fileSize ? fileSize - position : 0;
    if (available > count)
        available = count;
    if (available > 0)
        memcpy(buffer, file + position, (size_t)available);
    return available;
}

/* 0x2D1C: the first pair of the TIMB block that is not loaded, as its index in the block, or -1 when all are loaded or
 * the block is not a TIMB block. The count is read as the original reads it; a count of 0 is not a block (the original
 * reads on past the pairs there), and a pair that the block does not hold ends the list.
 */
static int NextUnloadedTimbre(const unsigned char *block, unsigned int length)
{
    unsigned int count, i;
    if (length < TIMB_PAIRS || memcmp(block, "TIMB", 4) != 0)
        return -1;
    count = block[TIMB_COUNT] | (block[TIMB_COUNT + 1] << 8);
    for (i = 0; i < count; i++) {
        unsigned int at = TIMB_PAIRS + 2 * i;
        if (at + 2 > length)
            break;
        if (FmFindTimbre(block[at + 1], block[at]) < 0)
            return (int)i;
    }
    return -1;
}

/* 0x3E9B (with 0x2D1C and 0x2EA6): the TIMB block at the queue. For each pair that is not loaded, in block order: the
 * file's directory is searched from its start (0x3EDE..0x3F06), the record is read at its offset (0x3F08..0x3F1B), and
 * FmLoadTimbre loads it. The routine returns 1 when every pair is loaded, and 0 when a pair is not in the file, when the
 * file is not open, or when the record cannot be loaded (the original never returns then: see the manifest).
 */
int FmInstallTimbres(const unsigned char *block, unsigned int length)
{
    for (;;) {
        int index = NextUnloadedTimbre(block, length);
        unsigned char *entry = g_fmImage + DIRECTORY_BUFFER;
        unsigned char *record = g_fmImage + RECORD_BUFFER;
        unsigned int position = 0, got, where;
        int key, patch, bank;
        if (index < 0)
            return 1;
        patch = block[TIMB_PAIRS + 2 * index];
        bank = block[TIMB_PAIRS + 2 * index + 1];
        if (!g_fm.timbreFileOpen)
            return 0;
        key = patch | (bank << 8);
        for (;;) {
            got = ReadAt(g_fmTimbreFile, g_fmTimbreSize, position, entry, DIRECTORY_ENTRY);
            position += got;
            if (entry[1] == DIRECTORY_END_BANK)
                return 0;
            if ((entry[0] | (entry[1] << 8)) == key)
                break;
            /* At the end of the file the same entry comes back again and the original never ends: here, 0. */
            if (got == 0)
                return 0;
        }
        where = entry[2] | (entry[3] << 8) | ((unsigned int)(entry[4] | (entry[5] << 8)) << 16);
        ReadAt(g_fmTimbreFile, g_fmTimbreSize, where, record, RECORD_READ);
        if (!FmLoadTimbre(bank, patch, record))
            return 0;
    }
}
