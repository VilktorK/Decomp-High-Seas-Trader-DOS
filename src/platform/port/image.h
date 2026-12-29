/* The data of the portable build. The block has the layout of the original's data object; the globals without pointers
 * are places in it (globals.c). Their values come from the source, src/<area>/dos/<unit>_data.c. */
#ifndef HST_PLATFORM_PORT_IMAGE_H
#define HST_PLATFORM_PORT_IMAGE_H

#include <stddef.h>
#include <stdint.h>

/* The data object, at the address that the project uses. */
#define HST_DATA_BASE 0x90000u
#define HST_DATA_SIZE 0x2DE10u

extern unsigned char g_image[HST_DATA_SIZE];

/* The same layout in the files that are compiled with Watcom's packing. */
#pragma pack(push, 8)

typedef struct {
    uint32_t address;
    const char *name;
    void *data;
    size_t size;
} HstPointerGlobal;

typedef struct {
    uint32_t address;
    int size;
    int saved;
    const char *name;
} HstMapGlobal;

/* COUNT scalars of WIDTH bytes. A list ends with width 0. */
typedef struct {
    int width;
    int count;
} HstUnits;

typedef struct {
    const char *name;
    size_t size;
    const HstUnits *units;
} HstRecordType;

typedef struct {
    uint32_t address;
    size_t size;
    size_t elementSize;
    const HstUnits *units;      /* of one element */
} HstLayout;

#pragma pack(pop)

extern const HstPointerGlobal g_pointerGlobals[];
extern const int g_pointerGlobalCount;
extern const HstMapGlobal g_mapGlobals[];
extern const int g_mapGlobalCount;
extern const HstRecordType g_recordTypes[];
extern const int g_recordTypeCount;
extern const HstLayout g_layouts[];
extern const int g_layoutCount;

/* The width of the scalar that starts at each byte of g_image: 1, 2 or 4, and 0 inside a scalar. */
const unsigned char *HstImageWidths(void);
/* The place in g_image of the byte that the original's data object has at offset AT. */
unsigned char *HstImageByte(size_t at);
/* Writes the widths of one element with UNITS, SIZE bytes long, to WIDTHS. */
void HstWidths(const HstUnits *units, unsigned char *widths, size_t size);

#endif
