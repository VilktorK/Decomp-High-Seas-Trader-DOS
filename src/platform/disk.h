/* Binary file access for the game's data files. The game reads and writes them only through
 * these macros, with the arguments of fread and fwrite: size is the size of one item in bytes and
 * count the number of items.
 *
 * Under Watcom 9.5 each macro is fread or fwrite. Elsewhere each one is a function, declared
 * below and defined by the portable platform. Those functions read or write the same bytes as
 * fread and fwrite; on a big-endian host they also reverse the bytes of every unit of the data
 * (4 bytes for DISK_*32, 2 for DISK_*16, 1 for DISK_*8, which swaps nothing), because the files
 * are little-endian. A size that is not a multiple of the unit is a caller error. A global of the game is an exception:
 * its declaration tells the width of each of its scalars, so any of these functions swaps it right, also a record.
 *
 * DISK_READ_RECORD and DISK_WRITE_RECORD are for a record that is no global: type is the name of its type.
 *
 * DISK_LE16 and DISK_LE32 are for a number inside a file that was read whole, such as a sound: they turn it from the
 * file's order into the processor's, or back. Under Watcom each one is the number itself.
 */
#ifndef HST_PLATFORM_DISK_H
#define HST_PLATFORM_DISK_H

#include <stdio.h>

#ifdef __WATCOMC__

#define DISK_READ32(p, size, count, file) fread(p, size, count, file)
#define DISK_WRITE32(p, size, count, file) fwrite(p, size, count, file)
#define DISK_READ16(p, size, count, file) fread(p, size, count, file)
#define DISK_WRITE16(p, size, count, file) fwrite(p, size, count, file)
#define DISK_READ8(p, size, count, file) fread(p, size, count, file)
#define DISK_WRITE8(p, size, count, file) fwrite(p, size, count, file)
#define DISK_READ_RECORD(p, size, count, file, type) fread(p, size, count, file)
#define DISK_WRITE_RECORD(p, size, count, file, type) fwrite(p, size, count, file)
#define DISK_LE16(number) (number)
#define DISK_LE32(number) (number)

#else

/* Reads count items of size bytes into p, returns the number of items read. */
size_t DiskRead32(void *p, size_t size, size_t count, FILE *file);
/* Writes count items of size bytes from p, returns the number of items written. */
size_t DiskWrite32(const void *p, size_t size, size_t count, FILE *file);
size_t DiskRead16(void *p, size_t size, size_t count, FILE *file);
size_t DiskWrite16(const void *p, size_t size, size_t count, FILE *file);
size_t DiskRead8(void *p, size_t size, size_t count, FILE *file);
size_t DiskWrite8(const void *p, size_t size, size_t count, FILE *file);
size_t DiskReadRecord(void *p, size_t size, size_t count, FILE *file, const char *type);
size_t DiskWriteRecord(const void *p, size_t size, size_t count, FILE *file, const char *type);

#define DISK_READ32(p, size, count, file) DiskRead32(p, size, count, file)
#define DISK_WRITE32(p, size, count, file) DiskWrite32(p, size, count, file)
#define DISK_READ16(p, size, count, file) DiskRead16(p, size, count, file)
#define DISK_WRITE16(p, size, count, file) DiskWrite16(p, size, count, file)
#define DISK_READ8(p, size, count, file) DiskRead8(p, size, count, file)
#define DISK_WRITE8(p, size, count, file) DiskWrite8(p, size, count, file)
#define DISK_READ_RECORD(p, size, count, file, type) DiskReadRecord(p, size, count, file, #type)
#define DISK_WRITE_RECORD(p, size, count, file, type) DiskWriteRecord(p, size, count, file, #type)
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define DISK_LE16(number) ((__typeof__(number))__builtin_bswap16((unsigned short)(number)))
#define DISK_LE32(number) ((__typeof__(number))__builtin_bswap32((unsigned int)(number)))
#else
#define DISK_LE16(number) (number)
#define DISK_LE32(number) (number)
#endif

#endif

#endif
