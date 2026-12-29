/* The cells of the sea map (HW_SEA_CELL), also outside its 996 columns of 450 cells.
 *
 * The game does not check the edges when a storm blows the ship off its course, when it places a ship or a shot, and when
 * it looks along a line. DOS lets it read and write whatever stands there, and so the game goes on:
 *
 * - Above and below the map stand the columns before and after it, because malloc gave their memory one after another.
 *   Each takes 456 bytes: 4 for its size, 450 cells and 2 without use.
 * - Left and right of the map the game takes the numbers beside g_seaMapRows for addresses. They are small, so the cell is
 *   a byte of the low DOS memory.
 */
#include <stddef.h>
#include <stdint.h>

#include "../hw.h"
#include "image.h"

#define COLUMNS 996
#define CELLS 450
#define BLOCK 456                   /* the memory of one column */
#define TABLE_ADDRESS 0x99994u      /* g_seaMapRows in the original */
#define DOS_MEMORY_END 0x110000u
#define SCREEN 0xA0000u

/* A cell where the original has no memory, or none that this build knows. Nothing keeps what the game writes there. */
static unsigned char *Nowhere(unsigned char value)
{
    static unsigned char cell;

    cell = value;
    return &cell;
}

/* The bytes between the cells of a column and those of the next: 2 without use and the size of the next block. */
static unsigned char *Between(int column, int at)
{
    static unsigned char bytes[COLUMNS][BLOCK - CELLS];
    static int ready;
    int i;

    if (!ready) {
        for (i = 0; i < COLUMNS; i++) {
            bytes[i][2] = (BLOCK | 1) & 0xFF;
            bytes[i][3] = BLOCK >> 8;
        }
        ready = 1;
    }
    return &bytes[column][at];
}

/* The 4 bytes beside the table that the original takes for the address of column X. */
static uint32_t Neighbour(int x)
{
    uint32_t address = TABLE_ADDRESS + 4u * (uint32_t)x, value = 0;
    int i;

    if (address < HST_DATA_BASE || address > HST_DATA_BASE + HST_DATA_SIZE - 4)
        return 0xFFFFFFFFu;
    for (i = 0; i < g_pointerGlobalCount; i++)      /* a real address, which has no place in g_image */
        if (address + 3 >= g_pointerGlobals[i].address && address - g_pointerGlobals[i].address < g_pointerGlobals[i].size)
            return 0xFFFFFFFFu;
    for (i = 3; i >= 0; i--)
        value = value << 8 | *HstImageByte(address - HST_DATA_BASE + (size_t)i);
    return value;
}

unsigned char *HwSeaCell(unsigned char **rows, int x, int y)
{
    uint32_t address;
    int64_t at;

    if (x >= 0 && x < COLUMNS) {
        if (y >= 0 && y < CELLS)
            return &rows[x][y];
        at = (int64_t)x * BLOCK + y;
        if (at < 0)
            return Nowhere(0xFF);
        if (at >= COLUMNS * BLOCK)
            return Nowhere(0);                      /* memory that malloc has not given out yet */
        x = (int)(at / BLOCK);
        y = (int)(at % BLOCK);
        return y < CELLS ? &rows[x][y] : Between(x, y - CELLS);
    }
    address = Neighbour(x) + (uint32_t)y;
    if (address < HW_LOW_LIMIT)
        return g_lowMemory + address;
    if (address >= SCREEN && address - SCREEN < sizeof g_vgaMemory)
        return g_vgaMemory + (address - SCREEN);
    return Nowhere(address < DOS_MEMORY_END ? 0 : 0xFF);
}
