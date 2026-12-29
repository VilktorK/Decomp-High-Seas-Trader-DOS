/* Part p10018 of the Miles library (AIL 3.01, unit m10010): the file and memory layer. It reads blocks of a file or a
 * memory image, hands out the locked memory of the library through g_mallocFunc and g_freeFunc, allocates real-mode
 * memory through DPMI, locks linear ranges, reads the LX (32-bit) executable format for the drivers, and reads and
 * writes whole files with the error code of g_fileError.
 *
 * The functions of the part use the declarations of miles.h. The register calls of DPMI go through HW_INT; the
 * linear addresses of DPMI are integers, so the functions that compute them convert a pointer with HW_LINEAR and an
 * integer back with a cast to void *.
 */
#include <io.h>
#include <string.h>

#include "platform/hw.h"
#include "miles/miles.h"

/* The LX header as the loader reads it: 0xac bytes after the LX signature. The fields named here are the ones the loader
 * reads; the rest are kept as bytes so that the record keeps its size. */
typedef struct LxHeader {
    unsigned char unk00[0x14];          /* +0x00 */
    unsigned int pageCount;                      /* +0x14 pages of the module */
    unsigned char unk18[0x10];          /* +0x18 */
    unsigned int pageSize;                       /* +0x28 */
    unsigned char pageShift;            /* +0x2C the page offset shift, read as a byte */
    unsigned char unk2d[0x13];          /* +0x2D */
    unsigned int objectTableOffset;              /* +0x40 relative to the LX header */
    unsigned int objectCount;                    /* +0x44 */
    unsigned int objectPageTableOffset;          /* +0x48 */
    unsigned char unk4c[0x1c];          /* +0x4C */
    unsigned int fixupPageTableOffset;           /* +0x68 */
    unsigned int fixupRecordTableOffset;         /* +0x6C */
    unsigned char unk70[0x10];          /* +0x70 */
    unsigned int dataPagesOffset;                /* +0x80 */
    unsigned char unk84[0x28];          /* +0x84 */
} LxHeader;

/* An object table entry, 0x18 bytes. */
typedef struct LxObject {
    unsigned int virtualSize;                    /* +0x00 */
    unsigned int baseAddress;                    /* +0x04 */
    unsigned char flags;                /* +0x08 the object flags, read as a byte */
    unsigned char unk09[3];             /* +0x09 */
    unsigned int pageMapIndex;                   /* +0x0C */
    unsigned int pageCount;                      /* +0x10 */
    int reservedUnk;                    /* +0x14 */
} LxObject;

/* FUNCTION: HST 0x00010018 */
int __cdecl MssReadBlock(int source, int offset, int flags, void *dest, int size)
{
    int end;

    end = offset + size;
    if (flags & 1) {
        memcpy(dest, (char *)source + offset, size);
        return end;
    } else {
        lseek(source, offset, 0);
        read(source, dest, size);
        return end;
    }
}

/* FUNCTION: HST 0x0001005F */
MallocFunc __cdecl MssSetMallocFunc(MallocFunc mallocFunc)
{
    MallocFunc previous;

    previous = g_mallocFunc;
    g_mallocFunc = mallocFunc;
    return previous;
}

/* FUNCTION: HST 0x0001006F */
FreeFunc __cdecl MssSetFreeFunc(FreeFunc freeFunc)
{
    FreeFunc previous;

    previous = g_freeFunc;
    g_freeFunc = freeFunc;
    return previous;
}

/* FUNCTION: HST 0x0001007F */
void *__cdecl MssAllocLockedMemory(int size)
{
    void *block;

    block = (*g_mallocFunc)(size);
    if (block != NULL)
        MssLockMemory(block, size);
    return block;
}

/* FUNCTION: HST 0x000100A0 */
void __cdecl MssFreeLockedMemory(void *block, int size)
{
    if (block != NULL) {
        MssUnlockMemory(block, size);
        (*g_freeFunc)(block);
    }
}

/* FUNCTION: HST 0x000100C1 */
int __cdecl MssAllocDosMemory(int paragraphs, void **linear, unsigned int *farPointer, unsigned int *selector)
{
    union REGS in, out;
    unsigned int base;
    int ok;

    in.x.eax = 0x100;
    in.x.ebx = paragraphs;
    HW_INT(0x31, &in, &out);
    if (out.x.cflag != 0) {
        ok = 0;
    } else {
        *farPointer = out.x.eax << 16;
        *linear = HW_DOS_MEMORY(out.x.eax & 0xffff);
        *selector = out.x.edx & 0xffff;
        ok = 1;
    }
    if (ok) {
        base = *farPointer >> 12;
        MssLockLinearRange((void *)base, (void *)(base + paragraphs * 16 - 1));
    }
    return ok;
}

/* FUNCTION: HST 0x00010146 */
void __cdecl MssFreeDosMemory(void *linear, unsigned int farPointer, int selector)
{
    union REGS in, out;

    in.x.eax = 0x101;
    in.x.edx = selector & 0xffff;
    HW_INT(0x31, &in, &out);
}

/* FUNCTION: HST 0x00010172 */
int __cdecl MssLockLinearRange(void *start, void *end)
{
    union REGS in, out;
    unsigned int low, high, length;

    low = HW_LINEAR(start) < HW_LINEAR(end) ? HW_LINEAR(start) : HW_LINEAR(end);
    high = HW_LINEAR(start) < HW_LINEAR(end) ? HW_LINEAR(end) : HW_LINEAR(start);
    length = high - low + 1;
    in.x.eax = 0x600;
    in.x.ebx = low >> 16;
    in.x.ecx = low & 0xffff;
    in.x.esi = length >> 16;
    in.x.edi = length & 0xffff;
    HW_INT(0x31, &in, &out);
    return out.x.cflag == 0;
}

/* FUNCTION: HST 0x000101DB */
int __cdecl MssUnlockLinearRange(void *start, void *end)
{
    union REGS in, out;
    unsigned int low, high, length;

    low = HW_LINEAR(start) < HW_LINEAR(end) ? HW_LINEAR(start) : HW_LINEAR(end);
    high = HW_LINEAR(start) < HW_LINEAR(end) ? HW_LINEAR(end) : HW_LINEAR(start);
    length = high - low + 1;
    in.x.eax = 0x601;
    in.x.ebx = low >> 16;
    in.x.ecx = low & 0xffff;
    in.x.esi = length >> 16;
    in.x.edi = length & 0xffff;
    HW_INT(0x31, &in, &out);
    return out.x.cflag == 0;
}

/* FUNCTION: HST 0x00010200 */
void __cdecl MssLockMemory(void *block, int size)
{
    MssLockLinearRange(block, (char *)block + size);
}

/* FUNCTION: HST 0x00010217 */
void __cdecl MssUnlockMemory(void *block, int size)
{
    MssUnlockLinearRange(block, (char *)block + size);
}

/* FUNCTION: HST 0x0001022E */
int __cdecl MssGetLxImageSize(int source, int flags)
{
    char signature[4] = "  ";
    int lxOffset;
    LxObject object;
    LxHeader header;
    int fd;
    int total;
    int position;
    unsigned int i;

    total = 0;
    if ((flags & 1) != 0) {
        fd = source;
    } else {
        fd = open((char *)source, 0x200);
        if (fd == -1)
            return 0;
    }
    MssReadBlock(fd, 0x3c, flags, &lxOffset, 4);
    MssReadBlock(fd, lxOffset, flags, signature, 2);
    if (strcmp(signature, "LX") != 0) {
        close(fd);
        return 0;
    }
    MssReadBlock(fd, lxOffset, flags, &header, 0xac);
    position = lxOffset + header.objectTableOffset;
    for (i = 0; i < header.objectCount; i++) {
        position = MssReadBlock(fd, position, flags, &object, 0x18);
        total += object.virtualSize;
    }
    if ((flags & 1) == 0)
        close(fd);
    return header.objectCount * 15 + total;
}

/* An entry of the page map, 8 bytes: the index of the data page (shifted by the page shift), its size and its flags. */
typedef struct LxPageMapEntry {
    int dataIndex;                      /* +0x00 */
    unsigned short size;                /* +0x04 */
    unsigned short flagsUnk;            /* +0x06 */
} LxPageMapEntry;

/* FUNCTION: HST 0x0001035D */
void *__cdecl MssLoadLxImage(int source, int flags, void *image)
{
    char *pageDst[100];
    unsigned char srcFlags;
    struct LxObject object;
    unsigned short targetOffset;
    char *dst;
    char *objectBase[10];
    int counter;
    struct LxPageMapEntry page;
    int nextObject;
    int nextEntry;
    int lxOffset;
    unsigned char srcType;
    int size;
    char signature[4] = "  ";
    int prevFileEnd;
    int fileEnd;
    unsigned char objectNumber;
    int pageTable;
    int nextPage;
    int fd;
    unsigned int i;
    unsigned int copyLen;
    int pos;
    unsigned int j;
    struct LxHeader header;
    unsigned short srcOffset;

    counter = 0;
    if ((flags & 1) != 0) {
        fd = source;
    } else {
        fd = open((char *)source, 0x200);
        if (fd == -1)
            return NULL;
    }
    size = MssGetLxImageSize(source, flags);
    if ((flags & 4) != 0) {
        image = (*g_mallocFunc)(size);
        if (image == NULL) {
            if ((flags & 1) == 0)
                close(fd);
            return NULL;
        }
    }
    memset(image, 0, size);
    dst = (char *)image;
    MssReadBlock(fd, 0x3c, flags, &lxOffset, 4);
    MssReadBlock(fd, lxOffset, flags, signature, 2);
    if (strcmp(signature, "LX") != 0) {
        if ((flags & 1) == 0)
            close(fd);
        return NULL;
    }
    MssReadBlock(fd, lxOffset, flags, &header, 0xac);
    pos = lxOffset + header.objectTableOffset;
    for (i = 0; i < header.objectCount; i++) {
        nextObject = MssReadBlock(fd, pos, flags, &object, 0x18);
        pageTable = lxOffset + header.objectPageTableOffset;
        pos = pageTable;
        for (j = 0; j < object.pageCount; j++) {
            pos = MssReadBlock(fd, pos, flags, &page, 8);
            if (j == 0) {
                if ((object.flags & 2) != 0 && (object.flags & 1) != 0 && (HW_LINEAR(dst) & 0xf) != 0 && i != 0)
                    dst += 0x10 - (HW_LINEAR(image) & 0xf);
                objectBase[i + 1] = dst;
            }
            pageDst[counter] = dst;
            nextEntry = pos;
            counter++;
            copyLen = object.virtualSize - (dst - objectBase[i + 1]) < page.size
                          ? object.virtualSize - (dst - objectBase[i + 1]) : page.size;
            pos = (page.dataIndex << header.pageShift) + header.dataPagesOffset;
            MssReadBlock(fd, pos, flags, dst, copyLen);
            dst += copyLen;
            pos = nextEntry;
        }
        pos = nextObject;
    }
    pos = lxOffset + header.fixupPageTableOffset;
    pos = MssReadBlock(fd, pos, flags, &prevFileEnd, 4);
    for (i = 0; i < header.pageCount; i++) {
        pos = MssReadBlock(fd, pos, flags, &fileEnd, 4);
        if (prevFileEnd != fileEnd) {
            nextPage = pos;
            pos = prevFileEnd + lxOffset + header.fixupRecordTableOffset;
            do {
                pos = MssReadBlock(fd, pos, flags, &srcType, 1);
                pos = MssReadBlock(fd, pos, flags, &srcFlags, 1);
                if ((srcType & 7) == 0 || ((srcFlags & 4) != 0 && (srcFlags & 0x20) == 0) || (srcType & 0x20) != 0) {
                    if ((flags & 1) == 0)
                        close(fd);
                    return NULL;
                }
                pos = MssReadBlock(fd, pos, flags, &srcOffset, 2);
                pos = MssReadBlock(fd, pos, flags, &objectNumber, 1);
                pos = MssReadBlock(fd, pos, flags, &targetOffset, 2);
                if (srcOffset <= header.pageSize) {
                    unsigned int *patch;

                    patch = (unsigned int *)(pageDst[i] + srcOffset);
                    *patch = HW_LINEAR(objectBase[objectNumber]) + targetOffset;
                }
            } while (pos < fileEnd + lxOffset + header.fixupRecordTableOffset);
            pos = nextPage;
        }
        prevFileEnd = fileEnd;
    }
    if ((flags & 1) == 0)
        close(fd);
    return image;
}

/* FUNCTION: HST 0x000107D2 */
int __cdecl MssGetFileError(void)
{
    return g_fileError;
}

/* FUNCTION: HST 0x000107D8 */
int __cdecl MssGetFileLength(char *filename)
{
    int length;
    int handle;

    g_fileError = 0;
    handle = open(filename, 0x200);
    if (handle == -1) {
        g_fileError = 3;
        return -1;
    }
    length = filelength(handle);
    if (length == -1)
        g_fileError = 5;
    close(handle);
    return length;
}

/* FUNCTION: HST 0x00010824 */
void *__cdecl MssLoadFile(char *filename, void *buffer)
{
    int length;
    int handle;

    g_fileError = 0;
    length = MssGetFileLength(filename);
    if (length == -1) {
        g_fileError = 3;
        return NULL;
    }
    buffer = buffer != NULL ? buffer : (*g_mallocFunc)(length);
    if (buffer == NULL) {
        g_fileError = 2;
        return NULL;
    }
    handle = open(filename, 0x200);
    if (handle == -1) {
        (*g_freeFunc)(buffer);
        g_fileError = 3;
        return NULL;
    }
    if (read(handle, buffer, length) != length) {
        (*g_freeFunc)(buffer);
        g_fileError = 5;
        return NULL;
    }
    close(handle);
    return buffer;
}

/* FUNCTION: HST 0x000108C1 */
int __cdecl MssWriteFile(char *filename, void *data, int size)
{
    int handle;
    int count;

    g_fileError = 0;
    handle = open(filename, 0x262, 0x180);
    if (handle == -1) {
        g_fileError = 4;
        return 0;
    }
    count = write(handle, data, size);
    if (count == -1) {
        g_fileError = 4;
        return 0;
    }
    if (count != size) {
        g_fileError = 6;
        return 0;
    }
    close(handle);
    return 1;
}

/* FUNCTION: HST 0x00010926 */
int __cdecl MssRewriteFile(char *filename, void *data, int size)
{
    int handle;
    int count;

    g_fileError = 0;
    handle = open(filename, 0x212);
    if (handle == -1) {
        g_fileError = 3;
        return 0;
    }
    count = write(handle, data, size);
    if (count == -1) {
        g_fileError = 4;
        return 0;
    }
    if (count != size) {
        g_fileError = 6;
        return 0;
    }
    close(handle);
    return 1;
}
