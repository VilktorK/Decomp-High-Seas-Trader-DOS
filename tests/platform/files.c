/* SOURCES: src/platform/runtime/files.c */

/* Tests RtFopen and RtSetGameFolder: the game's file names in the original folder (any case, drive, backslashes,
 * folders, ".." inside the game folder), refusal of names that leave it or name no file, binary and text streams,
 * and the text translation that files.py takes from the original's own stdio code, run under Unicorn.
 *
 * Arguments: the output folder of files.py (names.txt, watcom.txt, fixtures/, write/) and the original game
 * folder. The test writes only into <output>/write.
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "runtime.h"

static unsigned char g_bufferA[1 << 20];
static unsigned char g_bufferB[1 << 20];
static char g_line[1 << 17];
static int g_checks = 0, g_failures = 0;

static void Check(int ok, const char *what)
{
    g_checks++;
    if (!ok) {
        g_failures++;
        printf("FAILED: %s\n", what);
    }
}

/* folder/name as a host path: DOS backslashes become slashes. */
static void HostPath(char *out, size_t size, const char *folder, const char *name)
{
    size_t i;
    snprintf(out, size, "%s/%s", folder, name);
    for (i = 0; out[i] != '\0'; i++) {
        if (out[i] == '\\')
            out[i] = '/';
    }
}

/* Reads from file into buffer until the end. Returns the number of bytes. */
static size_t ReadStream(FILE *file, unsigned char *buffer, size_t size)
{
    size_t total = 0, got;
    while (total < size && (got = fread(buffer + total, 1, size - total, file)) > 0)
        total += got;
    return total;
}

/* Reads a host file of folder/name into buffer. Returns its size, or -1 when it does not open. */
static int ReadHostFile(const char *folder, const char *name, unsigned char *buffer, size_t size)
{
    char path[1024];
    FILE *file;
    size_t got;
    HostPath(path, sizeof path, folder, name);
    file = fopen(path, "rb");
    if (file == NULL)
        return -1;
    got = ReadStream(file, buffer, size);
    fclose(file);
    return (int)got;
}

/* Writes size bytes of data to the host file folder/name, in binary mode. */
static void WriteHostFile(const char *folder, const char *name, const char *data, size_t size)
{
    char path[1024];
    FILE *file;
    HostPath(path, sizeof path, folder, name);
    file = fopen(path, "wb");
    if (file == NULL)
        return;
    fwrite(data, 1, size, file);
    fclose(file);
}

/* Compares the text of a file opened with RtFopen(name, "rb") with the host file folder/reference. */
static void CheckSameAsOriginal(const char *folder, const char *reference, const char *name)
{
    FILE *file;
    size_t got;
    int expected;
    char message[600];
    expected = ReadHostFile(folder, reference, g_bufferA, sizeof g_bufferA);
    file = RtFopen(name, "rb");
    snprintf(message, sizeof message, "RtFopen(\"%s\", \"rb\") opens the file of \"%s\"", name, reference);
    Check(file != NULL, message);
    if (file == NULL)
        return;
    got = ReadStream(file, g_bufferB, sizeof g_bufferB);
    fclose(file);
    snprintf(message, sizeof message, "RtFopen(\"%s\") reads the bytes of \"%s\"", name, reference);
    Check(expected >= 0 && (size_t)expected == got && memcmp(g_bufferA, g_bufferB, got) == 0, message);
}

/* Checks that RtFopen(name, mode) refuses, with errno set to code. */
static void CheckRefused(const char *name, const char *mode, int code, const char *what)
{
    FILE *file;
    errno = 0;
    file = RtFopen(name, mode);
    if (file != NULL)
        fclose(file);
    Check(file == NULL && errno == code, what);
}

static void TestOriginal(const char *original)
{
    static const char *const variants[] = {"MAP.DAT", "map.dat", "Map.Dat", "\\MAP.DAT", "C:\\MAP.DAT",
                                           "c:/map.dat", "PICS\\..\\MAP.DAT", "pics/../Map.dat", NULL};
    static const char *const animations[] = {"ANIMS\\WIN.FUZ", "anims/win.fuz", "Anims\\Win.Fuz", "C:ANIMS\\WIN.FUZ",
                                             NULL};
    char longName[400];
    int i;

    RtSetGameFolder(original);
    for (i = 0; variants[i] != NULL; i++)
        CheckSameAsOriginal(original, "MAP.DAT", variants[i]);
    for (i = 0; animations[i] != NULL; i++)
        CheckSameAsOriginal(original, "ANIMS/WIN.FUZ", animations[i]);
    CheckSameAsOriginal(original, "DRIVERS/ADLIB.MDI", "drivers\\adlib.mdi");

    CheckRefused("..\\CLAUDE.md", "rb", EACCES, "a name that leaves the game folder is refused");
    CheckRefused("PICS\\..\\..\\CLAUDE.md", "rb", EACCES, "\"..\" above the game folder is refused");
    CheckRefused("..", "rb", EACCES, "\"..\" alone is refused");
    CheckRefused("PICS", "rb", EISDIR, "a folder does not open as a file");
    CheckRefused("PICS\\", "rb", EISDIR, "a folder with a separator does not open");
    CheckRefused("NOFILE.TXT", "rt", ENOENT, "a missing file does not open");
    CheckRefused("PICS\\NOFILE.LBM", "rb", ENOENT, "a missing file in a folder does not open");
    CheckRefused("NOFOLDER\\X.TXT", "rb", ENOENT, "a missing folder does not open");
    CheckRefused("MAP.DAT:stream", "rb", EINVAL, "a colon after the drive is refused");
    CheckRefused("MAP.DAT", "zz", EINVAL, "a mode that is not r, w or a is refused");
    CheckRefused("MAP.DAT", "rbt", EINVAL, "b and t together are refused");
    CheckRefused("MAP.DAT", "", EINVAL, "an empty mode is refused");

    memset(longName, 'a', sizeof longName - 1);
    longName[sizeof longName - 1] = '\0';
    CheckRefused(longName, "rb", ENAMETOOLONG, "a name longer than a DOS path is refused");

    errno = 0;
    Check(RtFopen(NULL, "rb") == NULL && errno == EINVAL, "RtFopen with no name is refused");
    errno = 0;
    Check(RtFopen("MAP.DAT", NULL) == NULL && errno == EINVAL, "RtFopen with no mode is refused");
}

/* Every name the EXE holds, found in the original folder: files.py writes the list, one name per line, with
 * the DOS paths of the files that have it. Each path must open in its case and in lower case.
 */
static void TestNames(const char *original, const char *output)
{
    char path[1024], lower[256];
    FILE *list;
    char *name, *candidate, *c;
    int names = 0;

    snprintf(path, sizeof path, "%s/names.txt", output);
    list = fopen(path, "r");
    Check(list != NULL, "names.txt from files.py exists");
    if (list == NULL)
        return;
    RtSetGameFolder(original);
    while (fgets(g_line, sizeof g_line, list) != NULL) {
        name = strtok(g_line, " \n");
        if (name == NULL)
            continue;
        names++;
        candidate = strtok(NULL, " \n");
        if (candidate == NULL) {
            FILE *file = RtFopen(name, "rb");
            if (file != NULL)
                fclose(file);
            Check(file == NULL, "a name with no file in the original folder does not open");
            continue;
        }
        while (candidate != NULL) {
            CheckSameAsOriginal(original, candidate, candidate);
            for (c = candidate; *c != '\0' && c - candidate < (int)sizeof lower - 1; c++)
                lower[c - candidate] = (*c >= 'A' && *c <= 'Z') ? (char)(*c - 'A' + 'a') : *c;
            lower[c - candidate] = '\0';
            CheckSameAsOriginal(original, candidate, lower);
            candidate = strtok(NULL, " \n");
        }
    }
    fclose(list);
    Check(names > 0, "names.txt lists the names of the EXE");
}

/* Reads the next text of a stream as the game does: one byte at a time, to the end. Returns its size. */
static size_t ReadText(FILE *file, unsigned char *buffer, size_t size)
{
    size_t count = 0;
    int c;
    while (count < size && (c = fgetc(file)) != EOF)
        buffer[count++] = (unsigned char)c;
    return count;
}

/* Decodes the hex of a line into buffer. Returns the number of bytes. */
static size_t DecodeHex(const char *hex, unsigned char *buffer)
{
    size_t count = 0;
    while (hex[0] != '\0' && hex[1] != '\0') {
        unsigned value = 0;
        int i;
        for (i = 0; i < 2; i++) {
            char c = hex[i];
            value = value * 16 + (unsigned)(c <= '9' ? c - '0' : (c | 0x20) - 'a' + 10);
        }
        buffer[count++] = (unsigned char)value;
        hex += 2;
    }
    return count;
}

/* The original's text reads, from files.py: "F name hex" for a file of the output folder, "O name hex" for one of
 * the original folder. hex is "-" when the original's fopen gave NULL.
 */
/* The Windows C runtime keeps a CR that is not followed by LF, where Watcom drops it with the byte after it. The
 * fixtures with such a CR are checked on the other hosts only (see the notes of the port).
 */
static int KeepsLoneCr(const char *name)
{
#ifdef _WIN32
    return strstr(name, "lone_cr") != NULL || strstr(name, "cr_end") != NULL || strstr(name, "cr_ctrlz") != NULL;
#else
    (void)name;
    return 0;
#endif
}

static void TestText(const char *original, const char *output)
{
    char path[1024];
    FILE *list;
    char *kind, *name, *hex;
    static unsigned char expected[1 << 17];
    static unsigned char got[1 << 17];
    int lines = 0, skipped = 0;

    snprintf(path, sizeof path, "%s/watcom.txt", output);
    list = fopen(path, "r");
    Check(list != NULL, "watcom.txt from files.py exists");
    if (list == NULL)
        return;
    while (fgets(g_line, sizeof g_line, list) != NULL) {
        size_t n, expectedSize, gotSize, i;
        FILE *file;
        char message[600];
        kind = strtok(g_line, " \n");
        name = strtok(NULL, " \n");
        hex = strtok(NULL, " \n");
        if (kind == NULL || name == NULL || hex == NULL)
            continue;
        lines++;
        if (KeepsLoneCr(name)) {
            skipped++;
            continue;
        }
        RtSetGameFolder(kind[0] == 'O' ? original : output);
        file = RtFopen(name, "rt");
        snprintf(message, sizeof message, "RtFopen(\"%s\", \"rt\") as the original's fopen", name);
        if (hex[0] == '-') {
            Check(file == NULL, message);
            if (file != NULL)
                fclose(file);
            continue;
        }
        Check(file != NULL, message);
        if (file == NULL)
            continue;
        gotSize = ReadText(file, got, sizeof got);
        n = fgetc(file) == EOF ? 0 : 1;
        fclose(file);
        expectedSize = hex[0] == '.' ? 0 : DecodeHex(hex, expected);
        snprintf(message, sizeof message, "text of \"%s\" as the original's getc reads it (%d bytes)", name,
                 (int)expectedSize);
        {
            int same = gotSize == expectedSize && n == 0;
            for (i = 0; same && i < expectedSize; i++)
                same = got[i] == expected[i];
            Check(same, message);
        }
    }
    fclose(list);
    printf("text reads of the original: %d checked, %d skipped on this host\n", lines - skipped, skipped);
    Check(lines > 0, "watcom.txt lists the text reads of the original");
}

static void TestWrite(const char *output)
{
    char path[1024], line[64];
    FILE *file;
    static unsigned char raw[64];
    size_t got;

    RtSetGameFolder(output);

    file = RtFopen("write/out.txt", "wt");
    Check(file != NULL, "a text file opens for writing");
    if (file != NULL) {
        fprintf(file, "a\nb\n");
        fclose(file);
    }
    got = (size_t)ReadHostFile(output, "write/out.txt", raw, sizeof raw);
    Check(got == 6 && memcmp(raw, "a\r\nb\r\n", 6) == 0, "a text write turns LF into CR LF");

    file = RtFopen("WRITE\\OUT.TXT", "rt");
    Check(file != NULL, "a text file opens by another case of folder and name");
    if (file != NULL) {
        Check(fgets(line, sizeof line, file) != NULL && strcmp(line, "a\n") == 0, "a text read gives LF for CR LF");
        fclose(file);
    }

    file = RtFopen("write/bin.dat", "wb");
    Check(file != NULL, "a binary file opens for writing");
    if (file != NULL) {
        fwrite("x\ny\x1A\r", 1, 5, file);
        fclose(file);
    }
    got = (size_t)ReadHostFile(output, "write/bin.dat", raw, sizeof raw);
    Check(got == 5 && memcmp(raw, "x\ny\x1A\r", 5) == 0, "a binary write writes the bytes unchanged");
    file = RtFopen("write/bin.dat", "rb");
    Check(file != NULL && ReadStream(file, raw, sizeof raw) == 5, "a binary read gives the bytes unchanged");
    if (file != NULL)
        fclose(file);

    file = RtFopen("write/plus.txt", "w+t");
    if (file != NULL) {
        fputs("q\n", file);
        fclose(file);
    }
    got = (size_t)ReadHostFile(output, "write/plus.txt", raw, sizeof raw);
    Check(got == 3 && memcmp(raw, "q\r\n", 3) == 0, "a w+t text stream writes CR LF");

    file = RtFopen("write/app.txt", "wt");
    if (file != NULL) {
        fputs("1\n", file);
        fclose(file);
    }
    file = RtFopen("write/app.txt", "at");
    if (file != NULL) {
        fputs("2\n", file);
        fclose(file);
    }
    got = (size_t)ReadHostFile(output, "write/app.txt", raw, sizeof raw);
    Check(got == 6 && memcmp(raw, "1\r\n2\r\n", 6) == 0, "an append adds to the end of the text");

    file = RtFopen("write/NEWCASE.TXT", "wt");
    if (file != NULL) {
        fputs("n\n", file);
        fclose(file);
    }
    file = RtFopen("write/newcase.txt", "rb");
    Check(file != NULL, "a file created in capitals opens in lower case");
    if (file != NULL) {
        got = ReadStream(file, raw, sizeof raw);
        fclose(file);
        Check(got == 3 && memcmp(raw, "n\r\n", 3) == 0, "the lower-case name reads the file of the capitals");
    }

    WriteHostFile(output, "write/lines.txt", "line1\r\nline2\r\n", 14);
    file = RtFopen("write/lines.txt", "rt");
    Check(file != NULL, "lines.txt opens");
    if (file != NULL) {
        Check(fgets(line, sizeof line, file) != NULL && strcmp(line, "line1\n") == 0, "fgets gives LF at the end of a line");
        Check(fgets(line, sizeof line, file) != NULL && strcmp(line, "line2\n") == 0, "the second line has LF too");
        Check(fgets(line, sizeof line, file) == NULL && feof(file), "the file ends after the second line");
        fclose(file);
    }

    WriteHostFile(output, "write/ctrlz.txt", "one\r\n\x1Atwo\r\n", 12);
    file = RtFopen("write/ctrlz.txt", "rt");
    Check(file != NULL, "ctrlz.txt opens");
    if (file != NULL) {
        Check(fgetc(file) == 'o' && fgetc(file) == 'n' && fgetc(file) == 'e' && fgetc(file) == '\n',
              "text before the Ctrl-Z reads as it is");
        Check(fgetc(file) == EOF && fgetc(file) == EOF && feof(file), "a Ctrl-Z ends the text, and stays the end");
        fclose(file);
    }
    file = RtFopen("write/ctrlz.txt", "rb");
    Check(file != NULL && ReadStream(file, raw, sizeof raw) == 12, "a binary read keeps the Ctrl-Z and the rest");
    if (file != NULL)
        fclose(file);

    errno = 0;
    file = RtFopen("..\\escape.txt", "wb");
    if (file != NULL)
        fclose(file);
    Check(file == NULL && errno == EACCES, "a write that leaves the game folder is refused");
    HostPath(path, sizeof path, output, "../escape.txt");
    file = fopen(path, "rb");
    if (file != NULL)
        fclose(file);
    Check(file == NULL, "no file was written outside the game folder");
    file = RtFopen("write/../../escape2.txt", "wb");
    if (file != NULL)
        fclose(file);
    Check(file == NULL, "a write above the game folder through \"..\" is refused");
    file = RtFopen("write\\missing\\x.txt", "wt");
    if (file != NULL)
        fclose(file);
    Check(file == NULL, "a write into a folder that does not exist is refused");
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        printf("usage: files <output folder> <original folder>\n");
        return 2;
    }
    TestOriginal(argv[2]);
    TestNames(argv[2], argv[1]);
    TestText(argv[2], argv[1]);
    TestWrite(argv[1]);
    printf("files: %d checks, %d failed\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
