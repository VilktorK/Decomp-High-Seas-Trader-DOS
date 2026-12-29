/* RtFopen and RtSetGameFolder: the game's DOS file names in the game folder, and text mode.
 *
 * A DOS name may have a drive letter and backslashes, in any case. The drive is dropped, the names are
 * taken relative to the game folder, "." is skipped and ".." steps up but never above the game folder.
 * Each name is matched to the entry of the folder that has it in any case, so MAP.DAT, map.dat and Map.Dat
 * are one file. A write creates the last name as the game gave it; the folders in front must exist.
 *
 * Binary streams are the host's own FILE streams. Text streams translate as the stdio layer of Watcom 9.5
 * does (rt_fgetc, rt_fread and rt_fputc of the original): on read a CR is dropped together with the byte
 * after it, which stands for it, and a Ctrl-Z ends the file; on write every LF becomes CR LF. C99 has no
 * stream that translates, so each host supplies one: the Windows C runtime's text mode (which does the
 * same, except for a CR that is not followed by LF), fopencookie on Linux, funopen on BSD and macOS.
 */

/* The feature macros come before any system header. */
#if defined(__linux__)
#define _GNU_SOURCE 1
#elif defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#endif

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifndef _WIN32
#include <dirent.h>
#endif

#include "runtime.h"
#ifdef HST_HEADLESS
#include "../headless/state.h"
#endif

#ifdef _WIN32
#define IS_DIRECTORY(mode) (((mode) & _S_IFMT) == _S_IFDIR)
#else
#define IS_DIRECTORY(mode) S_ISDIR(mode)
#endif

#if !defined(_WIN32) && !defined(__linux__) && !defined(__APPLE__) && !defined(__FreeBSD__) && \
    !defined(__NetBSD__) && !defined(__OpenBSD__) && !defined(__DragonFly__)
#error "files.c: text mode needs fopencookie (Linux), funopen (BSD, macOS) or the Windows C runtime"
#endif

/* The longest name of one step of a path, with its end. */
#define NAME_SIZE 256

/* The game folder as RtSetGameFolder gave it, without trailing separators. NULL means the current folder. */
static char *g_gameFolder = NULL;

static char *CopyText(const char *text)
{
    char *copy = malloc(strlen(text) + 1);
    if (copy != NULL)
        strcpy(copy, text);
    return copy;
}

void RtSetGameFolder(const char *path)
{
    char *copy;
    size_t length;
    if (path == NULL || path[0] == '\0')
        path = ".";
    copy = CopyText(path);
    if (copy == NULL)
        return;
    length = strlen(copy);
    while (length > 1 && (copy[length - 1] == '/' || copy[length - 1] == '\\'))
        copy[--length] = '\0';
    free(g_gameFolder);
    g_gameFolder = copy;
}

/* Reads a mode the way Watcom 9.5 does: r, w or a, then + once, then b or t once, in either order. A mode
 * with neither b nor t is text. Returns 0 for a mode that is not one of those.
 */
static int ParseMode(const char *mode, int *base, int *plus, int *text)
{
    int kind = 0;               /* 'b' or 't' once read */
    const char *p;
    *base = mode[0];
    if (*base != 'r' && *base != 'w' && *base != 'a')
        return 0;
    *plus = 0;
    for (p = mode + 1; *p != '\0'; p++) {
        if (*p == '+' && !*plus)
            *plus = 1;
        else if ((*p == 'b' || *p == 't') && kind == 0)
            kind = *p;
        else
            return 0;
    }
    *text = kind != 'b';
    return 1;
}

/* Builds a mode for fopen from base and plus, with kind (b or t) at the end. */
static void MakeMode(char *mode, int base, int plus, int kind)
{
    mode[0] = (char)base;
    if (plus) {
        mode[1] = '+';
        mode[2] = (char)kind;
        mode[3] = '\0';
    } else {
        mode[1] = (char)kind;
        mode[2] = '\0';
    }
}

/* Takes the next step of a DOS path from *path: the characters up to a separator. Empty steps and "." are
 * skipped. Returns 1 with the step in name, 0 at the end, or -1 when the step is too long.
 */
static int NextName(const char **path, char *name)
{
    const char *p = *path;
    size_t length;
    for (;;) {
        while (*p == '\\' || *p == '/')
            p++;
        if (*p == '\0') {
            *path = p;
            return 0;
        }
        length = 0;
        while (*p != '\0' && *p != '\\' && *p != '/') {
            if (length + 1 >= NAME_SIZE) {
                *path = p;
                return -1;
            }
            name[length++] = *p++;
        }
        name[length] = '\0';
        if (strcmp(name, ".") != 0) {
            *path = p;
            return 1;
        }
    }
}

static int HasName(const char *path)
{
    char name[NAME_SIZE];
    return NextName(&path, name) == 1;
}

#ifndef _WIN32
/* DOS names do not depend on case, so the comparison is in ASCII capitals and nothing else. */
static int UpperAscii(int c)
{
    return c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c;
}

static int SameName(const char *a, const char *b)
{
    for (; *a != '\0' && *b != '\0'; a++, b++) {
        if (UpperAscii((unsigned char)*a) != UpperAscii((unsigned char)*b))
            return 0;
    }
    return *a == *b;
}
#endif

/* Finds the entry of folder that has name, in any case, and copies its real name to actual. */
static int FindEntry(const char *folder, const char *name, char *actual)
{
#ifdef _WIN32
    /* Windows matches the case of a name itself, so the name stands for the entry. */
    (void)folder;
    strcpy(actual, name);
    return 1;
#else
    DIR *dir;
    struct dirent *entry;
    int found = 0;               /* 2 for the same case, 1 for another case */
    dir = opendir(folder);
    if (dir == NULL)
        return 0;
    while ((entry = readdir(dir)) != NULL) {
        if (strlen(entry->d_name) >= NAME_SIZE)
            continue;
        if (strcmp(entry->d_name, name) == 0) {
            strcpy(actual, entry->d_name);
            found = 2;
            break;
        }
        if (found == 0 && SameName(entry->d_name, name)) {
            strcpy(actual, entry->d_name);
            found = 1;
        }
    }
    closedir(dir);
    return found != 0;
#endif
}

/* Turns folder into folder/name and frees folder. Returns NULL when there is no memory. */
static char *JoinName(char *folder, const char *name)
{
    size_t length = strlen(folder);
    char *joined = malloc(length + strlen(name) + 2);
    if (joined == NULL) {
        free(folder);
        return NULL;
    }
    strcpy(joined, folder);
    if (length == 0 || joined[length - 1] != '/')
        strcat(joined, "/");
    strcat(joined, name);
    free(folder);
    return joined;
}

/* Turns folder into its parent. The last separator of the folder is one of ours, since no step has one. */
static void ToParent(char *folder)
{
    char *slash = strrchr(folder, '/');
    if (slash == NULL)
        return;
    if (slash == folder)
        folder[1] = '\0';
    else
        *slash = '\0';
}

static int IsLetter(int c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/* The host path of a DOS name inside the game folder, or NULL with errno set. A name that leaves the game
 * folder, has a colon after the drive, names a folder or names nothing is refused. The last step may name
 * no file yet: fopen then fails for a read and creates the file for a write.
 */
static char *ResolveName(const char *name)
{
    const char *path = name;
    const char *root = g_gameFolder != NULL ? g_gameFolder : ".";
    char part[NAME_SIZE], actual[NAME_SIZE];
    char *folder;
    int depth = 0, status;

    if (path[0] != '\0' && path[1] == ':' && IsLetter((unsigned char)path[0]))
        path += 2;
    folder = CopyText(root);
    if (folder == NULL) {
        errno = ENOMEM;
        return NULL;
    }
    while ((status = NextName(&path, part)) == 1) {
        int last = !HasName(path);
        if (strcmp(part, "..") == 0) {
            if (depth == 0) {
                free(folder);
                errno = EACCES;
                return NULL;
            }
            ToParent(folder);
            depth--;
            continue;
        }
        if (strchr(part, ':') != NULL) {
            free(folder);
            errno = EINVAL;
            return NULL;
        }
        if (!FindEntry(folder, part, actual)) {
            if (!last) {
                free(folder);
                errno = ENOENT;
                return NULL;
            }
            /* No such file: a read fails in fopen, a write creates the name as the game gave it. */
            strcpy(actual, part);
        }
        folder = JoinName(folder, actual);
        if (folder == NULL) {
            errno = ENOMEM;
            return NULL;
        }
        depth++;
    }
    if (status < 0 || depth == 0) {
        free(folder);
        errno = status < 0 ? ENAMETOOLONG : EISDIR;
        return NULL;
    }
    {
        /* The C runtime of Windows opens a folder without an error, so the folder is checked here. */
        struct stat info;
        if (stat(folder, &info) == 0 && IS_DIRECTORY(info.st_mode)) {
            free(folder);
            errno = EISDIR;
            return NULL;
        }
    }
    return folder;
}

#ifndef _WIN32
/* The translating stream of a text file, with its state. ended is set once a Ctrl-Z has been read. */
typedef struct TextStream {
    FILE *raw;
    int ended;
} TextStream;

/* The next byte of the text as the stdio layer of Watcom 9.5 gives it, or EOF. */
static int TextGet(TextStream *stream)
{
    int c;
    if (stream->ended)
        return EOF;
    c = getc(stream->raw);
    if (c == '\r')
        c = getc(stream->raw);      /* the CR goes, and the byte after it stands for it */
    if (c == 0x1A) {
        stream->ended = 1;
        return EOF;
    }
    return c;
}

/* Reads up to size bytes of text. Returns the number read, 0 at the end, -1 on a read error. */
static int TextFill(TextStream *stream, char *buffer, int size)
{
    int count = 0, c;
    while (count < size) {
        c = TextGet(stream);
        if (c == EOF)
            break;
        buffer[count++] = (char)c;
    }
    if (count == 0 && ferror(stream->raw))
        return -1;
    return count;
}

/* Writes size bytes of text with every LF as CR LF. Returns 0, or -1 on a write error. */
static int TextPut(TextStream *stream, const char *buffer, int size)
{
    int i;
    for (i = 0; i < size; i++) {
        if (buffer[i] == '\n' && fputc('\r', stream->raw) == EOF)
            return -1;
        if (fputc(buffer[i], stream->raw) == EOF)
            return -1;
    }
    return 0;
}

static int TextClose(TextStream *stream)
{
    int result = fclose(stream->raw);
    free(stream);
    return result;
}
#endif

#if defined(_WIN32)

/* The Windows C runtime's text mode: CR LF becomes LF and Ctrl-Z ends a file on read, LF becomes CR LF
 * on write. */
static FILE *OpenText(const char *path, int base, int plus)
{
    char mode[4];
    MakeMode(mode, base, plus, 't');
    return fopen(path, mode);
}

#elif defined(__linux__)

static ssize_t GlibcRead(void *cookie, char *buffer, size_t size)
{
    int wanted = size > 0x7FFFFFFFu ? 0x7FFFFFFF : (int)size;
    return TextFill(cookie, buffer, wanted);
}

static ssize_t GlibcWrite(void *cookie, const char *buffer, size_t size)
{
    int wanted = size > 0x7FFFFFFFu ? 0x7FFFFFFF : (int)size;
    return TextPut(cookie, buffer, wanted) == 0 ? (ssize_t)wanted : -1;
}

static int GlibcClose(void *cookie)
{
    return TextClose(cookie);
}

/* A translating stream over the open raw file, with the stdio of glibc. */
static FILE *MakeTextFile(TextStream *stream, int base, int plus, int reading, int writing)
{
    cookie_io_functions_t functions;
    char mode[3];
    mode[0] = (char)base;
    mode[1] = plus ? '+' : '\0';
    mode[2] = '\0';
    functions.read = reading ? GlibcRead : NULL;
    functions.write = writing ? GlibcWrite : NULL;
    functions.seek = NULL;      /* the position of a translated stream is not a position of the raw file */
    functions.close = GlibcClose;
    return fopencookie(stream, mode, functions);
}

#else

static int BsdRead(void *cookie, char *buffer, int size)
{
    return TextFill(cookie, buffer, size);
}

static int BsdWrite(void *cookie, const char *buffer, int size)
{
    return TextPut(cookie, buffer, size) == 0 ? size : -1;
}

static int BsdClose(void *cookie)
{
    return TextClose(cookie);
}

/* A translating stream over the open raw file, with funopen of BSD and macOS. */
static FILE *MakeTextFile(TextStream *stream, int base, int plus, int reading, int writing)
{
    (void)base;
    (void)plus;
    return funopen(stream, reading ? BsdRead : NULL, writing ? BsdWrite : NULL, NULL, BsdClose);
}

#endif

#ifndef _WIN32
/* Opens path as a text file of the game: the raw file in binary mode, under a translating stream. */
static FILE *OpenText(const char *path, int base, int plus)
{
    char mode[4];
    TextStream *stream;
    FILE *file;
    int reading = base == 'r' || plus;
    int writing = base != 'r' || plus;
    MakeMode(mode, base, plus, 'b');
    stream = malloc(sizeof *stream);
    if (stream == NULL) {
        errno = ENOMEM;
        return NULL;
    }
    stream->ended = 0;
    stream->raw = fopen(path, mode);
    if (stream->raw == NULL) {
        free(stream);
        return NULL;
    }
    file = MakeTextFile(stream, base, plus, reading, writing);
    if (file == NULL) {
        fclose(stream->raw);
        free(stream);
    }
    return file;
}
#endif

/* Opens the binary file at path: the host's own stream, with no translation. */
static FILE *OpenBinary(const char *path, int base, int plus)
{
    char mode[4];
    MakeMode(mode, base, plus, 'b');
    return fopen(path, mode);
}

#ifdef HST_HEADLESS
/* The files that a replay stands in for, as tools/oracle does: its `file` lines, and a sound.cfg that names no driver, or
 * a Sound Blaster Pro 2 with --sound. */
static FILE *ReplayFile(const char *name)
{
    const unsigned char setting[5] = { HeadlessSound() ? 4 : 0x0F, 1, 4, 1, 'C' };
    static const char wanted[] = "SOUND.CFG";
    const char *other = HeadlessReplayFile(name);
    FILE *file;
    size_t i;

    if (other != NULL)
        return fopen(other, "rb");
    for (i = 0; name[i] != '\0' && i < sizeof wanted - 1; i++)
        if ((name[i] | 0x20) != (wanted[i] | 0x20))
            return NULL;
    if (i != sizeof wanted - 1 || name[i] != '\0')
        return NULL;
    file = tmpfile();
    if (file != NULL) {
        fwrite(setting, 1, sizeof setting, file);
        rewind(file);
    }
    return file;
}
#endif

FILE *RtFopen(const char *name, const char *mode)
{
    int base, plus, text;
    char *path;
    FILE *file;
    if (name == NULL || mode == NULL) {
        errno = EINVAL;
        return NULL;
    }
    if (!ParseMode(mode, &base, &plus, &text)) {
        errno = EINVAL;
        return NULL;
    }
#ifdef HST_HEADLESS
    if (mode[0] == 'r' && (file = ReplayFile(name)) != NULL)
        return file;
#endif
    path = ResolveName(name);
    if (path == NULL)
        return NULL;
    file = text ? OpenText(path, base, plus) : OpenBinary(path, base, plus);
    free(path);
    return file;
}
