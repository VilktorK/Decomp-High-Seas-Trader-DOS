/* The disk.h functions. The files are little-endian, so a big-endian host reverses the bytes of every scalar. Its width
 * comes from the declaration for a global and for a record type (globals.c), and from the function's name for the rest. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../disk.h"
#include "image.h"

static int HostIsBigEndian(void)
{
    const uint16_t probe = 0x0102;

    return *(const unsigned char *)&probe == 1;
}

void HstWidths(const HstUnits *units, unsigned char *widths, size_t size)
{
    size_t at = 0;
    int i;

    memset(widths, 0, size);
    for (; units->width != 0; units++)
        for (i = 0; i < units->count && at < size; i++, at += (size_t)units->width)
            widths[at] = (unsigned char)units->width;
}

const unsigned char *HstImageWidths(void)
{
    static unsigned char widths[HST_DATA_SIZE];
    static int ready;
    int i;
    size_t at;

    if (ready)
        return widths;
    memset(widths, 1, sizeof widths);                   /* what no declaration covers */
    for (i = 0; i < g_layoutCount; i++)
        for (at = 0; at < g_layouts[i].size; at += g_layouts[i].elementSize)
            HstWidths(g_layouts[i].units, widths + (g_layouts[i].address - HST_DATA_BASE) + at, g_layouts[i].elementSize);
    ready = 1;
    return widths;
}

unsigned char *HstImageByte(size_t at)
{
    const unsigned char *widths = HstImageWidths();
    size_t start = at;

    if (!HostIsBigEndian())
        return g_image + at;
    while (start > 0 && widths[start] == 0)
        start--;
    if (at - start >= widths[start])
        return g_image + at;
    return g_image + start + widths[start] - 1 - (at - start);
}

/* Reverses the scalars of BYTES. WIDTHS has the width of the scalar at each byte, for PERIOD bytes and then again; without
 * it, each scalar has UNIT bytes. */
static void Swap(unsigned char *bytes, size_t length, const unsigned char *widths, size_t period, size_t unit)
{
    size_t at, i, width;

    for (at = 0; at < length; at += width) {
        width = widths == NULL ? unit : widths[at % period];
        if (width == 0)
            width = 1;                                  /* the piece starts inside a scalar */
        if (at + width > length)
            return;
        for (i = 0; i < width / 2; i++) {
            unsigned char byte = bytes[at + i];

            bytes[at + i] = bytes[at + width - 1 - i];
            bytes[at + width - 1 - i] = byte;
        }
    }
}

/* Swaps BYTES, which stand or will stand at PLACE. */
static void SwapAt(unsigned char *bytes, const void *place, size_t length, size_t unit, const char *type)
{
    static unsigned char record[4096];
    size_t at = (size_t)((uintptr_t)place - (uintptr_t)g_image);
    int i;

    if (at < HST_DATA_SIZE && length <= HST_DATA_SIZE - at) {
        Swap(bytes, length, HstImageWidths() + at, HST_DATA_SIZE, 0);
        return;
    }
    for (i = 0; type != NULL && i < g_recordTypeCount; i++)
        if (strcmp(g_recordTypes[i].name, type) == 0) {
            HstWidths(g_recordTypes[i].units, record, g_recordTypes[i].size);
            Swap(bytes, length, record, g_recordTypes[i].size, 0);
            return;
        }
    if (type != NULL) {
        fprintf(stderr, "disk.c: no layout of the record type %s\n", type);
        abort();
    }
    Swap(bytes, length, NULL, 0, unit);
}

static size_t Read(void *p, size_t size, size_t count, FILE *file, size_t unit, const char *type)
{
    size_t got = fread(p, size, count, file);

    if (HostIsBigEndian())
        SwapAt(p, p, got * size, unit, type);
    return got;
}

static size_t Write(const void *p, size_t size, size_t count, FILE *file, size_t unit, const char *type)
{
    unsigned char *copy;
    size_t done;

    if (!HostIsBigEndian())
        return fwrite(p, size, count, file);
    copy = malloc(size * count + 1);
    if (copy == NULL)
        return 0;
    memcpy(copy, p, size * count);
    SwapAt(copy, p, size * count, unit, type);
    done = fwrite(copy, size, count, file);
    free(copy);
    return done;
}

size_t DiskRead32(void *p, size_t size, size_t count, FILE *file) { return Read(p, size, count, file, 4, NULL); }
size_t DiskRead16(void *p, size_t size, size_t count, FILE *file) { return Read(p, size, count, file, 2, NULL); }
size_t DiskRead8(void *p, size_t size, size_t count, FILE *file) { return Read(p, size, count, file, 1, NULL); }
size_t DiskWrite32(const void *p, size_t size, size_t count, FILE *file) { return Write(p, size, count, file, 4, NULL); }
size_t DiskWrite16(const void *p, size_t size, size_t count, FILE *file) { return Write(p, size, count, file, 2, NULL); }
size_t DiskWrite8(const void *p, size_t size, size_t count, FILE *file) { return Write(p, size, count, file, 1, NULL); }

size_t DiskReadRecord(void *p, size_t size, size_t count, FILE *file, const char *type)
{
    return Read(p, size, count, file, 1, type);
}

size_t DiskWriteRecord(const void *p, size_t size, size_t count, FILE *file, const char *type)
{
    return Write(p, size, count, file, 1, type);
}
