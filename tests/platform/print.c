/* SOURCES: src/platform/runtime/print.c */
/* The tests of RtSprintf and RtItoa against the original: vectors.txt, written by tests/platform/print.py from the
 * original's sprintf (0x712B1) and itoa (0x715A0) in Unicorn. Usage: print <folder with vectors.txt> <original folder>.
 * Each F line is one call of RtSprintf; its arguments are given by the signature (i int, u unsigned, s char *, f
 * double). Each I line is one call of RtItoa. A call passes when its text, its count and the NUL after the text
 * equal the original's.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "platform/runtime.h"

#define TEXT_SIZE 65536
#define LINE_SIZE 262144
#define MAX_FIELDS 64
#define MAX_STRINGS 16
#define STRING_SIZE 4096
#define SHOWN_FAILURES 20

typedef union {
    int i;
    unsigned int u;
    const char *s;
    double f;
} Arg;

/* One call of RtSprintf with the arguments that the signature names. Returns -1 for a signature with no case here. */
static int CallSprintf(char *text, const char *format, const char *sig, const Arg *a)
{
    if (strcmp(sig, "") == 0) {
        return RtSprintf(text, format);
    }
    if (strcmp(sig, "f") == 0) {
        return RtSprintf(text, format, a[0].f);
    }
    if (strcmp(sig, "i") == 0) {
        return RtSprintf(text, format, a[0].i);
    }
    if (strcmp(sig, "s") == 0) {
        return RtSprintf(text, format, a[0].s);
    }
    if (strcmp(sig, "u") == 0) {
        return RtSprintf(text, format, a[0].u);
    }
    if (strcmp(sig, "if") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].f);
    }
    if (strcmp(sig, "ii") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].i);
    }
    if (strcmp(sig, "is") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].s);
    }
    if (strcmp(sig, "sf") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].f);
    }
    if (strcmp(sig, "si") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].i);
    }
    if (strcmp(sig, "ss") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].s);
    }
    if (strcmp(sig, "su") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].u);
    }
    if (strcmp(sig, "ui") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].i);
    }
    if (strcmp(sig, "uu") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].u);
    }
    if (strcmp(sig, "iif") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].i, a[2].f);
    }
    if (strcmp(sig, "iii") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].i, a[2].i);
    }
    if (strcmp(sig, "iss") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].s, a[2].s);
    }
    if (strcmp(sig, "iuu") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].u, a[2].u);
    }
    if (strcmp(sig, "sii") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].i, a[2].i);
    }
    if (strcmp(sig, "sis") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].i, a[2].s);
    }
    if (strcmp(sig, "ssi") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].s, a[2].i);
    }
    if (strcmp(sig, "sss") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].s, a[2].s);
    }
    if (strcmp(sig, "uii") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].i, a[2].i);
    }
    if (strcmp(sig, "uiu") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].i, a[2].u);
    }
    if (strcmp(sig, "uui") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].u, a[2].i);
    }
    if (strcmp(sig, "uuu") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].u, a[2].u);
    }
    if (strcmp(sig, "iiii") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].i, a[2].i, a[3].i);
    }
    if (strcmp(sig, "isss") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].s, a[2].s, a[3].s);
    }
    if (strcmp(sig, "sfss") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].f, a[2].s, a[3].s);
    }
    if (strcmp(sig, "sisi") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].i, a[2].s, a[3].i);
    }
    if (strcmp(sig, "siss") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].i, a[2].s, a[3].s);
    }
    if (strcmp(sig, "ssis") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].s, a[2].i, a[3].s);
    }
    if (strcmp(sig, "sssi") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].s, a[2].s, a[3].i);
    }
    if (strcmp(sig, "ssss") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].s, a[2].s, a[3].s);
    }
    if (strcmp(sig, "uuui") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].u, a[2].u, a[3].i);
    }
    if (strcmp(sig, "uuuu") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].u, a[2].u, a[3].u);
    }
    if (strcmp(sig, "isfui") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].s, a[2].f, a[3].u, a[4].i);
    }
    if (strcmp(sig, "issis") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].s, a[2].s, a[3].i, a[4].s);
    }
    if (strcmp(sig, "sfsfs") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].f, a[2].s, a[3].f, a[4].s);
    }
    if (strcmp(sig, "siiii") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].i, a[2].i, a[3].i, a[4].i);
    }
    if (strcmp(sig, "sssss") == 0) {
        return RtSprintf(text, format, a[0].s, a[1].s, a[2].s, a[3].s, a[4].s);
    }
    if (strcmp(sig, "uiiii") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].i, a[2].i, a[3].i, a[4].i);
    }
    if (strcmp(sig, "uuuuu") == 0) {
        return RtSprintf(text, format, a[0].u, a[1].u, a[2].u, a[3].u, a[4].u);
    }
    if (strcmp(sig, "iiiiii") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].i, a[2].i, a[3].i, a[4].i, a[5].i);
    }
    if (strcmp(sig, "iiiiiiiiiiiiiii") == 0) {
        return RtSprintf(text, format, a[0].i, a[1].i, a[2].i, a[3].i, a[4].i, a[5].i, a[6].i, a[7].i, a[8].i,
                         a[9].i, a[10].i, a[11].i, a[12].i, a[13].i, a[14].i);
    }
    return -1;
}

static int HexDigit(int c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

/* Decodes hex bytes into out, which gets a NUL after them. Returns the number of bytes, or -1 when the hex is bad or
 * does not fit.
 */
static long FromHex(const char *hex, unsigned char *out, size_t capacity)
{
    size_t length = strlen(hex);
    size_t i;
    long written = 0;
    if (length % 2 != 0 || length / 2 + 1 > capacity) {
        return -1;
    }
    for (i = 0; i < length; i += 2) {
        int high = HexDigit((unsigned char)hex[i]);
        int low = HexDigit((unsigned char)hex[i + 1]);
        if (high < 0 || low < 0) {
            return -1;
        }
        out[written++] = (unsigned char)(high * 16 + low);
    }
    out[written] = 0;
    return written;
}

/* The double whose bits are the given 64-bit pattern (IEEE 754). The bytes are put in the host's order first. */
static double DoubleFromBits(uint64_t bits)
{
    static const double one = 1.0;
    unsigned char probe[8];
    unsigned char bytes[8];
    double value;
    int big;
    int i;
    memcpy(probe, &one, sizeof probe);
    big = probe[0] == 0x3F;
    for (i = 0; i < 8; i++) {
        bytes[big ? 7 - i : i] = (unsigned char)((bits >> (8 * i)) & 0xFF);
    }
    memcpy(&value, bytes, sizeof value);
    return value;
}

static uint64_t BitsFromHex(const char *hex)
{
    uint64_t bits = 0;
    int i;
    for (i = 0; i < 16; i++) {
        bits = (bits << 4) | (uint64_t)HexDigit((unsigned char)hex[i]);
    }
    return bits;
}

static int SameText(const char *text, const unsigned char *expected, long length)
{
    return (long)strlen(text) == length && memcmp(text, expected, (size_t)length) == 0;
}

static void ShowText(const char *label, const unsigned char *bytes, long length)
{
    long i;
    printf("%s\"", label);
    for (i = 0; i < length && i < 120; i++) {
        unsigned char c = bytes[i];
        if (c >= 0x20 && c < 0x7F) {
            putchar(c);
        } else {
            printf("\\x%02x", c);
        }
    }
    printf("\"\n");
}

int main(int argc, char **argv)
{
    static char line[LINE_SIZE];
    static char text[TEXT_SIZE];
    static unsigned char format[STRING_SIZE];
    static unsigned char expected[TEXT_SIZE];
    static unsigned char strings[MAX_STRINGS][STRING_SIZE];
    char *fields[MAX_FIELDS];
    char path[1024];
    FILE *file;
    long number = 0;
    long vectors = 0;
    long failures = 0;
    if (argc < 2) {
        fprintf(stderr, "usage: print <folder with vectors.txt> <original folder>\n");
        return 2;
    }
    if (sizeof(double) != 8) {
        fprintf(stderr, "print: the double is not 8 bytes\n");
        return 2;
    }
    snprintf(path, sizeof path, "%s/vectors.txt", argv[1]);
    file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "print: cannot read %s\n", path);
        return 2;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        int count = 0;
        char *p = line;
        number++;
        {
            size_t length = strlen(line);
            while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
                line[--length] = 0;
            }
        }
        fields[count++] = p;
        while (*p != 0 && count < MAX_FIELDS) {
            if (*p == '\t') {
                *p = 0;
                fields[count++] = p + 1;
            }
            p++;
        }
        if (strcmp(fields[0], "F") == 0 && count >= 5) {
            const char *sig = fields[2];
            int arguments = (int)strlen(sig);
            int n = arguments;
            Arg args[MAX_STRINGS];
            int i;
            long expectedLength;
            long got;
            int ok = 1;
            int stringIndex = 0;
            if (count != 3 + arguments + 2 || FromHex(fields[1], format, sizeof format) < 0) {
                printf("line %ld: malformed\n", number);
                failures++;
                vectors++;
                continue;
            }
            for (i = 0; i < n && ok; i++) {
                const char *field = fields[3 + i];
                switch (sig[i]) {
                case 'i':
                    args[i].i = (int)strtol(field, NULL, 10);
                    break;
                case 'u':
                    args[i].u = (unsigned int)strtoul(field, NULL, 10);
                    break;
                case 's':
                    if (strcmp(field, "-") == 0) {
                        args[i].s = NULL;
                    } else if (stringIndex < MAX_STRINGS &&
                               FromHex(field, strings[stringIndex], STRING_SIZE) >= 0) {
                        args[i].s = (const char *)strings[stringIndex++];
                    } else {
                        ok = 0;
                    }
                    break;
                case 'f':
                    args[i].f = DoubleFromBits(BitsFromHex(field));
                    break;
                default:
                    ok = 0;
                }
            }
            if (!ok) {
                printf("line %ld: malformed arguments\n", number);
                failures++;
                vectors++;
                continue;
            }
            expectedLength = FromHex(fields[3 + arguments], expected, sizeof expected);
            if (expectedLength < 0) {
                printf("line %ld: malformed output\n", number);
                failures++;
                vectors++;
                continue;
            }
            text[TEXT_SIZE - 1] = 0;
            got = CallSprintf(text, (const char *)format, sig, args);
            vectors++;
            if (got != atol(fields[4 + arguments]) || !SameText(text, expected, expectedLength) ||
                text[expectedLength] != 0) {
                failures++;
                if (failures <= SHOWN_FAILURES) {
                    printf("line %ld: sprintf count %ld, want %s\n", number, got, fields[4 + arguments]);
                    ShowText("  format ", format, (long)strlen((const char *)format));
                    ShowText("  got    ", (const unsigned char *)text, got < 0 ? 0 : got);
                    ShowText("  want   ", expected, expectedLength);
                }
            }
        } else if (strcmp(fields[0], "I") == 0 && count == 4) {
            long value = strtol(fields[1], NULL, 10);
            int radix = (int)strtol(fields[2], NULL, 10);
            long expectedLength = FromHex(fields[3], expected, sizeof expected);
            char out[64];
            char *result;
            vectors++;
            out[sizeof out - 1] = 0;
            result = RtItoa((int)value, out, radix);
            if (result != out || !SameText(out, expected, expectedLength)) {
                failures++;
                if (failures <= SHOWN_FAILURES) {
                    printf("line %ld: itoa(%ld, radix %d)\n", number, value, radix);
                    ShowText("  got  ", (const unsigned char *)out, (long)strlen(out));
                    ShowText("  want ", expected, expectedLength);
                }
            }
        } else {
            printf("line %ld: unknown vector\n", number);
            failures++;
            vectors++;
        }
    }
    fclose(file);
    printf("%ld vectors, %ld failed\n", vectors, failures);
    return failures == 0 ? 0 : 1;
}
