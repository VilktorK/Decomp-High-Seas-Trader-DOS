/* RtFscanf: fscanf with the results and the file position of the Watcom 9.5 runtime that the game uses.
 *
 * The game reads its text files, opened "rt", with fscanf of that runtime. The original scanner (__scnf_ with
 * its integer and string scanners) defines the results, so this file takes the same steps on the same bytes:
 *   - the stream is the text stream of RtFopen, which gives the bytes as the runtime's text reads do (a CR is
 *     dropped, a 0x1A ends the input for that read); this file reads it with getc and ungetc and does not
 *     translate again;
 *   - a CR that is pushed back is read again by the runtime's CR rule, so the CR goes and the byte after it is the
 *     next one (see ScanUnget);
 *   - white space is " \t\n\v\f\r";
 *   - a white-space character in the format skips any white space of the input, and a literal character
 *     must match the next byte; a mismatch or the end of the input ends the call;
 *   - %d skips white space, takes one '+' or '-', then decimal digits. The value wraps modulo 2^32 and is
 *     stored as the int with the same bits, so overflow gives the same int as the original;
 *   - %s skips white space, then takes the bytes up to the next white space, and stores a NUL after them;
 *   - the byte that ends a conversion or a mismatch is pushed back, unless it is the end of the input;
 *   - the result is the number of conversions stored; when none was stored, EOF if the input ended in this
 *     call, else 0.
 * Not implemented: %n, '*', field widths and the other conversions. A format that has one ends the call at
 * that point; the game's formats do not have any of them.
 * The stream must be the text stream of RtFopen ("rt"): on a raw stream the CR and 0x1A rules are not applied.
 */
#include <stdarg.h>
#include <stdio.h>
#include "runtime.h"

/* The state of one call. SCAN_END is set when a read found the end of the input; the directive that did so ends
 * the call, as the original's flag does.
 */
#define SCAN_END 1
#define SCAN_MASK 0xFFFFFFFFu
#define SCAN_MAX 0x7FFFFFFFu

typedef struct {
    FILE *file;
    int flags;
} ScanState;

/* isspace of the original's table: space, and tab, LF, VT, FF, CR. */
static int ScanIsSpace(int c)
{
    return c == ' ' || (c >= '\t' && c <= '\r');
}

static int ScanGet(ScanState *state)
{
    int c = getc(state->file);
    if (c == EOF)
        state->flags |= SCAN_END;
    return c;
}

/* Pushes back a byte that ScanGet returned; the end of the input is not pushed back. The runtime reads a pushed-back
 * CR through its CR rule again: the CR goes, and the byte after it is the next read. The stream has dropped its CRs
 * already, so the byte after the CR is read here and pushed back in the CR's place, and the next read returns it.
 */
static void ScanUnget(ScanState *state, int c)
{
    int next;
    if (c == EOF)
        return;
    if (c == '\r') {
        next = getc(state->file);
        if (next != EOF)
            ungetc(next, state->file);
        return;
    }
    ungetc(c, state->file);
}

/* A white-space directive: reads past the white space and pushes back the first other byte. */
static void ScanSkipSpace(ScanState *state)
{
    int c;
    do {
        c = ScanGet(state);
    } while (ScanIsSpace(c));
    ScanUnget(state, c);
}

/* The int with the two's complement bits of number. */
static int ScanToInt(unsigned int number)
{
    if (number <= SCAN_MAX)
        return (int)number;
    return -(int)(~number & SCAN_MASK) - 1;
}

/* %d. Returns the number of bytes taken, or 0 when the input has no number (value is then not written). */
static int ScanInt(ScanState *state, int *value)
{
    int c = ScanGet(state);
    int taken = 0, digits = 0, negative = 0;
    unsigned int number = 0;

    while (ScanIsSpace(c)) {
        taken++;
        c = ScanGet(state);
    }
    if (state->flags & SCAN_END)
        return 0;
    if (c == '+' || c == '-') {
        negative = c == '-';
        taken++;
        c = ScanGet(state);
        if (state->flags & SCAN_END)
            return 0;
    }
    while (c >= '0' && c <= '9') {
        number = (number * 10u + (unsigned int)(c - '0')) & SCAN_MASK;
        digits++;
        c = ScanGet(state);
    }
    ScanUnget(state, c);
    if (digits == 0)
        return 0;
    if (negative)
        number = (0u - number) & SCAN_MASK;
    *value = ScanToInt(number);
    return taken + digits;
}

/* %s. Returns the number of bytes taken, or 0 when the input ended before a word. */
static int ScanString(ScanState *state, char *text)
{
    int c = ScanGet(state);
    int taken = 0, length = 0;

    while (ScanIsSpace(c)) {
        taken++;
        c = ScanGet(state);
    }
    if (state->flags & SCAN_END)
        return 0;
    do {
        ((unsigned char *)text)[length++] = (unsigned char)c;
        taken++;
        c = ScanGet(state);
    } while (c != EOF && !ScanIsSpace(c));
    ScanUnget(state, c);
    text[length] = '\0';
    return taken;
}

int RtFscanf(FILE *file, const char *format, ...)
{
    ScanState state;
    va_list args;
    int assigned = 0;

    state.file = file;
    state.flags = 0;
    va_start(args, format);
    while (*format != '\0') {
        int c = (unsigned char)*format++;
        if (ScanIsSpace(c)) {
            ScanSkipSpace(&state);
        } else if (c != '%') {
            int got = ScanGet(&state);
            if (got != c) {
                ScanUnget(&state, got);
                break;
            }
        } else {
            int conversion = (unsigned char)*format;
            if (conversion == '\0')
                break;
            format++;
            if (conversion == '%') {
                int got = ScanGet(&state);
                if (got != '%') {
                    ScanUnget(&state, got);
                    break;
                }
            } else if (conversion == 'd') {
                int *value = va_arg(args, int *);
                if (ScanInt(&state, value) <= 0)
                    break;
                assigned++;
            } else if (conversion == 's') {
                char *text = va_arg(args, char *);
                if (ScanString(&state, text) <= 0)
                    break;
                assigned++;
            } else {
                break;
            }
        }
        if (state.flags & SCAN_END)
            break;
    }
    va_end(args);
    if (assigned != 0)
        return assigned;
    if (state.flags & SCAN_END)
        return EOF;
    return 0;
}
