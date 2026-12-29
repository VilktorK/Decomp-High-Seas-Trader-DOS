/* SOURCES: src/platform/runtime/scan.c */
/* RtFscanf against the original's fscanf. The vectors of tests/platform/scan.py come from running the game's own
 * runtime in Unicorn on the game's text files and on synthetic ones. Each step makes the same call on the same
 * file, with zeroed storage, and checks the return value, the stored values and the next byte of the stream
 * after the call (the file position).
 *
 *     scan <output folder with vectors.txt> <game folder>
 */
#define _GNU_SOURCE 1               /* fopencookie */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include "runtime.h"

/* The text stream of RtFopen (src/platform/runtime/files.c), stubbed here as a cookie over the raw file. It gives the
 * bytes as the runtime's text reads do: a CR is dropped with the byte after it, and a 0x1A reads as the end for that
 * read only. The stream is unbuffered, so each read of the stream takes one byte of the text.
 */
struct Text {
    FILE *raw;
};

static ssize_t TextRead(void *cookie, char *buffer, size_t size)
{
    struct Text *text = cookie;
    int c;
    (void)size;
    c = getc(text->raw);
    if (c == '\r')
        c = getc(text->raw);
    if (c == EOF || c == 0x1A)
        return 0;
    *(unsigned char *)buffer = (unsigned char)c;
    return 1;
}

static int TextClose(void *cookie)
{
    struct Text *text = cookie;
    int rc = fclose(text->raw);
    free(text);
    return rc;
}

static FILE *OpenText(const char *path)
{
    cookie_io_functions_t functions;
    struct Text *text;
    FILE *raw, *file;
    raw = fopen(path, "rb");
    if (raw == NULL)
        return NULL;
    text = malloc(sizeof *text);
    if (text == NULL) {
        fclose(raw);
        return NULL;
    }
    text->raw = raw;
    functions.read = TextRead;
    functions.write = NULL;
    functions.seek = NULL;
    functions.close = TextClose;
    file = fopencookie(text, "r", functions);
    if (file == NULL) {
        fclose(raw);
        free(text);
        return NULL;
    }
    setvbuf(file, NULL, _IONBF, 0);
    return file;
}

#define SLOT 8192
#define SLOTS 16
#define LINE_SIZE (1 << 20)
#define FIELDS 64
#define FORMAT_SIZE 256
#define SHOWN 20

/* The storage of one conversion: an int for %d, text for %s. */
union Slot {
    int value;
    char text[SLOT];
};

static union Slot slots[SLOTS];
static char line[LINE_SIZE];
static long expectInt[SLOTS];
static char expectText[SLOTS][SLOT];
static int mismatches, steps, scenarios, lineNumber;

static int HexDigit(int c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    return -1;
}

/* Decodes hex into out and NUL-terminates it. "-" is the empty text. Returns 0 when the hex is not well formed. */
static int Unhex(const char *hex, char *out, size_t size)
{
    size_t n = 0;
    if (strcmp(hex, "-") == 0) {
        out[0] = '\0';
        return 1;
    }
    while (hex[0] != '\0' && hex[1] != '\0') {
        int high = HexDigit((unsigned char)hex[0]);
        int low = HexDigit((unsigned char)hex[1]);
        if (high < 0 || low < 0 || n + 1 >= size)
            return 0;
        ((unsigned char *)out)[n++] = (unsigned char)(high * 16 + low);
        hex += 2;
    }
    if (hex[0] != '\0')
        return 0;
    out[n] = '\0';
    return 1;
}

/* Splits text in place at white space. Returns the number of fields, or -1 when there are more than max. */
static int Split(char *text, char **fields, int max)
{
    int n = 0;
    char *field = strtok(text, " \t\r\n");
    while (field != NULL) {
        if (n == max)
            return -1;
        fields[n++] = field;
        field = strtok(NULL, " \t\r\n");
    }
    return n;
}

/* The conversions of format, 'd' or 's' each, in kinds. Returns their count, or -1 when the test does not dispatch
 * the format: a conversion other than %d and %s, or %s after the first conversion.
 */
static int Conversions(const char *format, char *kinds)
{
    int n = 0, i;
    while (*format != '\0') {
        if (*format++ != '%')
            continue;
        if (*format == '%') {
            format++;
            continue;
        }
        if ((*format != 'd' && *format != 's') || n == SLOTS)
            return -1;
        kinds[n++] = *format++;
    }
    for (i = 1; i < n; i++)
        if (kinds[i] == 's')
            return -1;
    return n;
}

/* The call of the test: RtFscanf with n conversions, the first one %s when first_is_text. */
static int CallScan(FILE *file, const char *format, int n, int first_is_text)
{
#define A(i) (&slots[i].value)
#define T(i) (slots[i].text)
    if (first_is_text) {
        switch (n) {
        case 1: return RtFscanf(file, format, T(0));
        case 2: return RtFscanf(file, format, T(0), A(1));
        case 3: return RtFscanf(file, format, T(0), A(1), A(2));
        case 4: return RtFscanf(file, format, T(0), A(1), A(2), A(3));
        case 5: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4));
        case 6: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5));
        case 7: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6));
        case 8: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7));
        case 9: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8));
        case 10: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9));
        case 11: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10));
        case 12: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11));
        case 13: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11), A(12));
        case 14: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11), A(12), A(13));
        case 15: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11), A(12), A(13), A(14));
        case 16: return RtFscanf(file, format, T(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11), A(12), A(13), A(14), A(15));
        }
    } else {
        switch (n) {
        case 0: return RtFscanf(file, format);
        case 1: return RtFscanf(file, format, A(0));
        case 2: return RtFscanf(file, format, A(0), A(1));
        case 3: return RtFscanf(file, format, A(0), A(1), A(2));
        case 4: return RtFscanf(file, format, A(0), A(1), A(2), A(3));
        case 5: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4));
        case 6: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5));
        case 7: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6));
        case 8: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7));
        case 9: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8));
        case 10: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9));
        case 11: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10));
        case 12: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11));
        case 13: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11), A(12));
        case 14: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11), A(12), A(13));
        case 15: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11), A(12), A(13), A(14));
        case 16: return RtFscanf(file, format, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), A(10),
                                 A(11), A(12), A(13), A(14), A(15));
        }
    }
    return -1000;
#undef A
#undef T
}

/* The next byte of the text stream, pushed back again. -1 at the end. The stream is already the text of the game, so
 * this is the file position as the original's probe (fgetc, then ungetc) sees it.
 */
static int NextChar(FILE *file)
{
    int c = getc(file);
    if (c != EOF)
        ungetc(c, file);
    return c;
}

static void Fail(const char *what)
{
    mismatches++;
    if (mismatches <= SHOWN)
        printf("line %d: %s\n", lineNumber, what);
}

int main(int argc, char **argv)
{
    FILE *vectors, *file = NULL;
    char path[4096], format[FORMAT_SIZE], kinds[SLOTS];
    char *fields[FIELDS];
    int count, n, i;

    if (argc != 3) {
        fprintf(stderr, "usage: scan <output folder> <game folder>\n");
        return 2;
    }
    snprintf(path, sizeof path, "%s/vectors.txt", argv[1]);
    vectors = fopen(path, "r");
    if (vectors == NULL) {
        fprintf(stderr, "scan: cannot read %s\n", path);
        return 2;
    }
    while (fgets(line, sizeof line, vectors) != NULL) {
        lineNumber++;
        count = Split(line, fields, FIELDS);
        if (count == 3 && strcmp(fields[0], "file") == 0) {
            if (file != NULL)
                fclose(file);
            snprintf(path, sizeof path, "%s/%s",
                     strcmp(fields[1], "orig") == 0 ? argv[2] : argv[1], fields[2]);
            file = OpenText(path);
            if (file == NULL) {
                fprintf(stderr, "scan: cannot open %s\n", path);
                return 2;
            }
            scenarios++;
        } else if (count >= 4 && strcmp(fields[0], "step") == 0 && file != NULL) {
            long expectRc = strtol(fields[2], NULL, 10);
            long expectNext = strtol(fields[3], NULL, 10);
            int ok = 1, rc, next;
            n = -1;
            if (Unhex(fields[1], format, sizeof format))
                n = Conversions(format, kinds);
            if (n < 0 || count != 4 + n) {
                fprintf(stderr, "scan: line %d is not a step the test replays\n", lineNumber);
                return 2;
            }
            for (i = 0; i < n; i++) {
                if (kinds[i] == 'd')
                    expectInt[i] = strtol(fields[4 + i], NULL, 10);
                else if (!Unhex(fields[4 + i], expectText[i], SLOT)) {
                    fprintf(stderr, "scan: line %d has bad text\n", lineNumber);
                    return 2;
                }
            }
            memset(slots, 0, (size_t)n * sizeof slots[0]);
            rc = CallScan(file, format, n, n > 0 && kinds[0] == 's');
            if ((long)rc != expectRc)
                ok = 0;
            for (i = 0; i < n; i++) {
                if (kinds[i] == 'd') {
                    if ((long)slots[i].value != expectInt[i])
                        ok = 0;
                } else if (strcmp(slots[i].text, expectText[i]) != 0) {
                    ok = 0;
                }
            }
            next = NextChar(file);
            if ((long)next != expectNext)
                ok = 0;
            steps++;
            if (!ok) {
                char what[512];
                snprintf(what, sizeof what, "format \"%s\": returned %d (expected %ld), next %d (expected %ld)",
                         format, rc, expectRc, next, expectNext);
                Fail(what);
            }
        } else {
            fprintf(stderr, "scan: line %d is not a vector line\n", lineNumber);
            return 2;
        }
    }
    if (file != NULL)
        fclose(file);
    fclose(vectors);
    printf("scan: %d scenarios, %d calls, %d mismatches\n", scenarios, steps, mismatches);
    return mismatches == 0 && steps > 0 ? 0 : 1;
}
