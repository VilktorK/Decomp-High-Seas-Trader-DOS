/* Formatted output of the portable build: RtSprintf and RtItoa, with the results of the Watcom 9.5b runtime of the
 * original game. Everything here follows the original's own code, read from its disassembly:
 *
 *   sprintf 0x712B1 -> rt_prtf 0x7A0F3 (the engine: flags, width, precision, the conversions)
 *   rt_prtf -> the conversion 0x7A58D -> _efg_format 0x7F295 -> _ftos 0x829E5 -> rt_cvt 0x82FB7
 *                                      (scaling 0x82EA7, 0x82EE4; digit search 0x832B0; rounding 0x832EA;
 *                                       digit writer 0x83355; fixed-point writer 0x82919; right-justify 0x82980)
 *   itoa 0x715A0 (digit writer 0x7155A)
 *
 * The float conversion computes with the x87 that the original runs. Its startup (__init_8087, 0x7BEF0) sets the
 * control word 0x127F, whose precision control is 53 bits: every product and quotient is rounded once to a 53-bit
 * significand (round to nearest, ties to even), and a double is then stored exactly. The section "x87 arithmetic"
 * does that in integer arithmetic, so the result does not depend on the host's floating point. The host's printf is
 * never used.
 *
 * Implemented: the flags - + space # 0; width and precision, as digits or *; the length modifiers h (16 bits, for d i
 * u x X), l and w (32 bits, Watcom's long), and L, N and F, which are only skipped (the far pointers of F are not
 * implemented); the conversions d i u x X s c and f; and %%. The float conversion is the fixed form, %f and %.Nf, the
 * only one the game uses. Not implemented: e E g G o p n. For those, and for any other character after %, RtSprintf
 * writes the character and takes no argument; the original formats e and g with its own code, and its o does not read
 * its argument. An s argument may be NULL (it prints nothing), as in the original.
 */
#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "platform/runtime.h"

/* PrintSpec.flags, as the original's bits at [spec+0x14] */
#define FLAG_ALT 0x01
#define FLAG_SPACE 0x02
#define FLAG_PLUS 0x04
#define FLAG_LEFT 0x08
#define FLAG_SHORT 0x10
#define FLAG_LONG 0x20
#define FLAG_LDOUBLE 0x40
#define FLAG_FAR 0x80

/* A float in fixed form is written into this many characters, then a NUL (the original's buffer of 40 bytes). */
#define FTOS_SIZE 39

/* The powers of ten that the scaling multiplies by, as the original's table: 10^216, 10^108, 10^54, 10^27, 10^14,
 * 10^8, 10^4 and 10^1, each used at most once, except that 10 may repeat. Each entry is the correctly rounded double.
 */
static const double kPowerValue[8] = {1e216, 1e108, 1e54, 1e27, 1e14, 1e8, 1e4, 1e1};
static const int kPowerStep[8] = {216, 108, 54, 27, 14, 8, 4, 1};

/* ---- 128-bit unsigned integers, for the products and quotients of the 80-bit arithmetic */

typedef struct {
    uint64_t hi;
    uint64_t lo;
} Wide;

static int BitLength64(uint64_t value)
{
    int bits = 0;
    while (value != 0) {
        bits++;
        value >>= 1;
    }
    return bits;
}

static int WideBitLength(Wide n)
{
    return n.hi != 0 ? 64 + BitLength64(n.hi) : BitLength64(n.lo);
}

static int WideBit(Wide n, int i)
{
    if (i >= 64) {
        return (int)((n.hi >> (i - 64)) & 1);
    }
    return (int)((n.lo >> i) & 1);
}

/* Whether any bit below position i is set. */
static int WideAnyBelow(Wide n, int i)
{
    if (i <= 0) {
        return 0;
    }
    if (i < 64) {
        return (n.lo & ((UINT64_C(1) << i) - 1)) != 0;
    }
    if (i == 64) {
        return n.lo != 0;
    }
    return n.lo != 0 || (n.hi & ((UINT64_C(1) << (i - 64)) - 1)) != 0;
}

static Wide WideShiftRight(Wide n, int s)
{
    Wide r;
    if (s == 0) {
        return n;
    }
    if (s >= 64) {
        r.hi = 0;
        r.lo = n.hi >> (s - 64);
    } else {
        r.hi = n.hi >> s;
        r.lo = (n.lo >> s) | (n.hi << (64 - s));
    }
    return r;
}

static Wide WideShiftLeft1(Wide n)
{
    Wide r;
    r.hi = (n.hi << 1) | (n.lo >> 63);
    r.lo = n.lo << 1;
    return r;
}

/* n - d, for n >= d. */
static Wide WideSub64(Wide n, uint64_t d)
{
    Wide r;
    r.lo = n.lo - d;
    r.hi = n.hi - (n.lo < d ? 1 : 0);
    return r;
}

/* The full 128-bit product of two 64-bit numbers. */
static Wide Mul64(uint64_t a, uint64_t b)
{
    uint64_t a0 = a & UINT64_C(0xFFFFFFFF);
    uint64_t a1 = a >> 32;
    uint64_t b0 = b & UINT64_C(0xFFFFFFFF);
    uint64_t b1 = b >> 32;
    uint64_t p00 = a0 * b0;
    uint64_t p01 = a0 * b1;
    uint64_t p10 = a1 * b0;
    uint64_t p11 = a1 * b1;
    uint64_t middle = (p00 >> 32) + (p01 & UINT64_C(0xFFFFFFFF)) + (p10 & UINT64_C(0xFFFFFFFF));
    Wide r;
    r.lo = (middle << 32) | (p00 & UINT64_C(0xFFFFFFFF));
    r.hi = p11 + (p01 >> 32) + (p10 >> 32) + (middle >> 32);
    return r;
}

/* ---- x87 arithmetic: the x87 of the original with the precision of its control word, for positive numbers only */

/* value = sig * 2^exp; sig is 0 for zero, else has its top bit set. */
typedef struct {
    uint64_t sig;
    int exp;
} Ext;

/* Rounds n * 2^exp to 53 significant bits, ties to even, as the x87 does with its precision control at 53 bits. sticky
 * says that bits below n were dropped already. The result is returned with 64 bits, the last 11 of them zero. n has
 * at least 66 bits whenever sticky matters; the callers make sure of that.
 */
static Ext ExtRound(Wide n, int exp, int sticky)
{
    Ext r;
    int bits = WideBitLength(n);
    int shift;
    uint64_t sig;
    if (bits == 0) {
        r.sig = 0;
        r.exp = 0;
        return r;
    }
    if (bits <= 53) {
        r.sig = n.lo << (64 - bits);
        r.exp = exp - (64 - bits);
        return r;
    }
    shift = bits - 53;
    sig = WideShiftRight(n, shift).lo;
    if (WideBit(n, shift - 1) && (sticky || WideAnyBelow(n, shift - 1) || (sig & 1))) {
        sig++;
        if (sig == (UINT64_C(1) << 53)) {
            sig = UINT64_C(1) << 52;
            shift++;
        }
    }
    r.sig = sig << 11;
    r.exp = exp + shift - 11;
    return r;
}

/* x >= 0, exactly. */
static Ext ExtFromDouble(double x)
{
    Ext r;
    int e = 0;
    double mantissa;
    if (x == 0) {
        r.sig = 0;
        r.exp = 0;
        return r;
    }
    mantissa = frexp(x, &e);
    r.sig = (uint64_t)ldexp(mantissa, 64);
    r.exp = e - 64;
    return r;
}

static Ext ExtMul(Ext a, Ext b)
{
    Ext zero;
    zero.sig = 0;
    zero.exp = 0;
    if (a.sig == 0 || b.sig == 0) {
        return zero;
    }
    return ExtRound(Mul64(a.sig, b.sig), a.exp + b.exp, 0);
}

static Ext ExtDiv(Ext a, Ext b)
{
    Wide q;
    Wide rem;
    int i;
    Ext zero;
    zero.sig = 0;
    zero.exp = 0;
    if (a.sig == 0) {
        return zero;
    }
    /* The quotient of a.sig * 2^66 by b.sig, bit by bit, from the top: 64 bits of a.sig, then 66 zero bits. */
    q.hi = 0;
    q.lo = 0;
    rem.hi = 0;
    rem.lo = 0;
    for (i = 129; i >= 0; i--) {
        int bit = i >= 66 ? (int)((a.sig >> (i - 66)) & 1) : 0;
        rem = WideShiftLeft1(rem);
        rem.lo |= (uint64_t)bit;
        q = WideShiftLeft1(q);
        if (rem.hi != 0 || rem.lo >= b.sig) {
            rem = WideSub64(rem, b.sig);
            q.lo |= 1;
        }
    }
    return ExtRound(q, a.exp - b.exp - 66, rem.hi != 0 || rem.lo != 0);
}

/* Stores the value as a double: rounded to 53 bits, or to the subnormal quantum below 2^-1022. */
static double ExtToDouble(Ext x)
{
    int top;
    int quantum;
    int shift;
    uint64_t m;
    uint64_t rest;
    uint64_t half;
    if (x.sig == 0) {
        return 0.0;
    }
    top = x.exp + 63;
    if (top > 1023) {
        return HUGE_VAL;
    }
    quantum = top - 52;
    if (quantum < -1074) {
        quantum = -1074;
    }
    shift = quantum - x.exp;            /* at least 11: the bits of sig below the quantum */
    if (shift > 64) {
        return 0.0;
    }
    if (shift == 64) {
        m = 0;
        rest = x.sig;
        half = UINT64_C(1) << 63;
    } else {
        m = x.sig >> shift;
        rest = x.sig & ((UINT64_C(1) << shift) - 1);
        half = UINT64_C(1) << (shift - 1);
    }
    if (rest > half || (rest == half && (m & 1))) {
        m++;
    }
    return ldexp((double)m, quantum);
}

/* The x87 operations of the original: fld, fmul or fdiv by a double, and fstp to a double. */
static double MulD(double a, double b)
{
    return ExtToDouble(ExtMul(ExtFromDouble(a), ExtFromDouble(b)));
}

static double DivD(double a, double b)
{
    return ExtToDouble(ExtDiv(ExtFromDouble(a), ExtFromDouble(b)));
}

/* ---- scaling and rounding of rt_cvt (0x82FB7) */

/* 10^k as an integer for k in 0 to 19. Index -1 is 0 and index 20 is all ones: the original's table has them, and
 * its search reads them.
 */
static uint64_t Pow10U(int k)
{
    uint64_t r = 1;
    int i;
    if (k < 0) {
        return 0;
    }
    if (k > 19) {
        return UINT64_MAX;
    }
    for (i = 0; i < k; i++) {
        r *= 10;
    }
    return r;
}

/* The search of 0x832B0: the number of decimal digits of value minus n. The search starts at 10^n and goes up while
 * the power is not above value, then down while it is above value; so the result is j - n + 1 for the largest j with
 * 10^j <= value (j >= -1, 10^-1 being 0).
 */
static int DigitsAdjust(int n, uint64_t value)
{
    int e = 0;
    int idx;
    int r;
    while (n + e <= 20 && value >= Pow10U(n + e)) {
        e++;
    }
    idx = n + e - 1;
    r = e;
    while (value < Pow10U(idx)) {
        idx--;
        r--;
    }
    return r;
}

/* v * 10^d as 0x82EE4 rounds it: the power of ten is built from the table, each step rounded to a double. */
static double ScalePow10(double value, int d)
{
    double w = value;
    double p = 1.0;
    int a = d < 0 ? -d : d;
    int i = 0;
    if (value == HUGE_VAL) {
        w = DBL_MAX;
    } else if (value == -HUGE_VAL) {
        w = -DBL_MAX;
    }
    if (a > 308) {
        w = d < 0 ? DivD(w, kPowerValue[0]) : MulD(w, kPowerValue[0]);
        a -= 216;
    }
    for (;;) {
        if (a >= kPowerStep[i]) {
            p = MulD(p, kPowerValue[i]);
            a -= kPowerStep[i];
        }
        if (a == 0) {
            break;
        }
        if (kPowerStep[i] != 1) {
            i++;
        }
    }
    return d < 0 ? DivD(w, p) : MulD(w, p);
}

/* The rounding of 0x832EA: the integer nearest to s (ties to even), modulo 2^64. s >= 0. */
static uint64_t RoundToInt64(double s)
{
    int e = 0;
    int shift;
    uint64_t sig;
    if (s < DBL_MIN) {
        return 0;
    }
    sig = (uint64_t)ldexp(frexp(s, &e), 53);
    shift = e - 53;
    if (shift >= 0) {
        return shift >= 64 ? 0 : sig << shift;
    }
    if (-shift > 53) {
        return 0;
    }
    {
        int drop = -shift;
        uint64_t q = sig >> drop;
        uint64_t rest = sig & ((UINT64_C(1) << drop) - 1);
        uint64_t half = UINT64_C(1) << (drop - 1);
        if (rest > half || (rest == half && (q & 1))) {
            q++;
        }
        return q;
    }
}

/* The binary exponent of v > 0 as 0x8347E gives it: v = m * 2^e with 0.5 <= m < 1. Subnormal values get -1022, which
 * is what the original's bit operations give for a zero exponent field.
 */
static int BinaryExponent(double v)
{
    int e = 0;
    if (v < DBL_MIN) {
        return -1022;
    }
    frexp(v, &e);
    return e;
}

/* The decimal exponent estimate of rt_cvt: (3|e| + 5) / 10 with the sign of e. */
static int DecimalEstimate(int e)
{
    int a = e < 0 ? -e : e;
    int r = (3 * a + 5) / 10;
    return e < 0 ? -r : r;
}

/* Whether v > 0 is a whole number. */
static int IsIntegral(double v)
{
    Ext x = ExtFromDouble(v);
    if (x.exp >= 0) {
        return 1;
    }
    if (-x.exp >= 64) {
        return 0;
    }
    return (x.sig & ((UINT64_C(1) << -x.exp) - 1)) == 0;
}

/* 0x82EA7: scales v by 10^(n - k) when k differs from n, rounds it to *out, and returns the digit adjustment. */
static int ScaleRound(double v, int n, int k, uint64_t *out)
{
    double scaled = v;
    if (k != n) {
        scaled = ScalePow10(v, n - k);
    }
    *out = RoundToInt64(scaled);
    return DigitsAdjust(n, *out);
}

/* The n low decimal digits of value, NUL-terminated (0x83355). */
static void LowDigits(char *digits, uint64_t value, int n)
{
    int i;
    for (i = n - 1; i >= 0; i--) {
        digits[i] = (char)('0' + (int)(value % 10));
        value /= 10;
    }
    digits[n] = 0;
}

/* rt_cvt (0x82FB7) for a finite value and the fixed form: writes the n significant digits of |value| into digits, sets
 * *sign to -1 for a negative value (0 otherwise) and *kexp to the decimal exponent.
 */
static void CvtFixed(double value, int n, int *sign, int *kexp, char *digits)
{
    double v = value;
    uint64_t out = 0;
    int kest = 0;
    int k = 0;
    int adj;
    *sign = 0;
    if (v != 0) {
        if (v < 0) {
            *sign = -1;
            v = -v;
        }
        kest = DecimalEstimate(BinaryExponent(v));
        k = kest;
        n += kest;
        if (n >= 0) {
            if (n > 16) {
                n = 16;
            }
            if (IsIntegral(v) && n > kest) {
                n = kest;
            }
            adj = ScaleRound(v, n, k, &out);
            if (adj != 0) {
                k += adj;
                n += adj;
                if (n < 1) {
                    n = 1;
                } else if (n > 16) {
                    n = 16;
                }
                if (ScaleRound(v, n, k, &out) > 0) {
                    n++;
                    k++;
                }
            }
        }
        if (out == 0) {
            *sign = 0;
            k = 0;
            n -= kest;
        }
    }
    if (n < 1) {
        n = 1;
    } else if (n > 17) {
        n = 17;
    }
    *kexp = k;
    LowDigits(digits, out, n);
}

/* The fixed-point writer of 0x82919: k integer digits (zeros past the digits), a point, then precision digits, with
 * zeros where k is negative. Writes at most cap characters into dst and returns how many it would write.
 */
static void StoreChar(char *dst, int cap, int *count, char c)
{
    if (*count < cap) {
        dst[*count] = c;
    }
    (*count)++;
}

static int FixedWrite(char *dst, int cap, int k, int precision, const char *digits)
{
    int count = 0;
    int i = k;
    int n = precision;
    const char *d = digits;
    if (n == 0 && k <= 0) {
        StoreChar(dst, cap, &count, '0');
        StoreChar(dst, cap, &count, '.');
        return count;
    }
    while (i > 0 && *d != 0) {
        StoreChar(dst, cap, &count, *d++);
        i--;
    }
    while (i > 0) {
        StoreChar(dst, cap, &count, '0');
        i--;
    }
    StoreChar(dst, cap, &count, '.');
    while (n > 0 && i != 0) {
        n--;
        i++;
        StoreChar(dst, cap, &count, '0');
    }
    while (n > 0) {
        if (*d == 0) {
            break;
        }
        n--;
        StoreChar(dst, cap, &count, *d++);
    }
    while (n > 0) {
        n--;
        StoreChar(dst, cap, &count, '0');
    }
    return count;
}

/* The text of len characters at buf, moved to the right end of a field of width characters, with the space in front.
 * A leading point gets a 0 before it, and a sign followed by a point gets the 0 after the sign (0x82980).
 */
static void RightJustify(char *buf, int len, int width)
{
    char first;
    char second;
    int i;
    int pad;
    if (len == width) {
        return;
    }
    second = buf[1];
    for (i = len; i > 0; i--) {
        buf[width - len + i - 1] = buf[i - 1];
    }
    pad = width - len;
    first = buf[0];
    if (first == '.') {
        pad--;
        buf[pad] = '0';
    } else if ((first == '+' || first == '-') && second == '.') {
        buf[pad] = '0';
        pad--;
        buf[pad] = first;
    }
    if (pad > 0) {
        memset(buf, ' ', (size_t)pad);
    }
}

/* The text of a NaN or infinity, with its sign: "inf", "-inf", "nan" or "-nan". */
static int NanWord(char *word, double value)
{
    int n = 0;
    if (signbit(value)) {
        word[n++] = '-';
    }
    if (isnan(value)) {
        word[n++] = 'n';
        word[n++] = 'a';
        word[n++] = 'n';
    } else {
        word[n++] = 'i';
        word[n++] = 'n';
        word[n++] = 'f';
    }
    word[n] = 0;
    return n;
}

/* _ftos for the fixed form (0x829E5): writes the value into buf in FTOS_SIZE characters, right-justified; a text that
 * does not fit is FTOS_SIZE asterisks.
 */
static void FixedText(char *buf, double value, int precision)
{
    char digits[32];
    char word[8];
    int sign = 0;
    int k = 0;
    int pre;
    int needed;
    int count;
    char *p;
    if (isnan(value) || isinf(value)) {
        int len = NanWord(word, value);
        int i;
        for (i = 0; i < len && i < FTOS_SIZE; i++) {
            buf[i] = word[i];
        }
        if (len > FTOS_SIZE) {
            memset(buf, '*', FTOS_SIZE);
        } else {
            RightJustify(buf, len, FTOS_SIZE);
        }
        return;
    }
    CvtFixed(value, precision, &sign, &k, digits);
    p = buf;
    if (sign != 0) {
        *p++ = '-';
    }
    pre = (int)(p - buf);
    needed = pre + k + 1 + precision;
    if (needed > FTOS_SIZE) {
        memset(buf, '*', FTOS_SIZE);
        return;
    }
    count = FixedWrite(p, FTOS_SIZE - pre, k, precision, digits);
    if (pre + count > FTOS_SIZE) {
        memset(buf, '*', FTOS_SIZE);
        return;
    }
    RightJustify(buf, pre + count, FTOS_SIZE);
}

/* _efg_format for %f (0x7F295): the text of value with the precision (6 when none), spaces skipped, and a trailing point
 * removed unless '#' is given. buf has FTOS_SIZE + 1 characters.
 */
static char *FloatText(char *buf, double value, int precision, int flags)
{
    char *text;
    int len;
    int i;
    if (precision < 0) {
        precision = 6;
    }
    for (i = 0; i < FTOS_SIZE; i++) {
        buf[i] = ' ';
    }
    buf[FTOS_SIZE] = 0;
    FixedText(buf, value, precision);
    buf[FTOS_SIZE] = 0;
    text = buf;
    while (*text == ' ') {
        text++;
    }
    if ((flags & FLAG_ALT) == 0) {
        len = (int)strlen(text);
        if (len > 0 && text[len - 1] == '.') {
            text[len - 1] = 0;
        }
    }
    return text;
}

/* ---- integers (itoa 0x715A0, ultoa 0x7EF70) */

static void WriteDigits(char *text, unsigned int value, unsigned int radix)
{
    static const char kDigits[] = "0123456789abcdef";
    char reversed[34];
    int n = 0;
    do {
        reversed[n++] = kDigits[value % radix];
        value /= radix;
    } while (value != 0);
    while (n > 0) {
        *text++ = reversed[--n];
    }
    *text = 0;
}

char *RtItoa(int value, char *text, int radix)
{
    unsigned int magnitude;
    char *p = text;
    if (radix < 2 || radix > 16) {
        /* The original divides by the radix and reads its digit table past sixteen entries, which has no result to
         * match. The port gives an empty text. */
        text[0] = 0;
        return text;
    }
    if (radix == 10 && value < 0) {
        *p++ = '-';
        magnitude = 0u - (unsigned int)value;
    } else {
        magnitude = (unsigned int)value;
    }
    WriteDigits(p, magnitude, (unsigned int)radix);
    return text;
}

/* ---- the engine (rt_prtf 0x7A0F3) */

typedef struct {
    int flags;          /* [spec+0x14] */
    int width;          /* [spec+4]: the width still to fill, once the text is measured */
    int precision;      /* [spec+8]: -1 when none */
    int zeros;          /* [spec+0xC]: zeros in front of the digits */
    char conv;          /* [spec+0x15] */
    char pad;           /* [spec+0x16]: the fill character, a space unless 0 or * was given */
    char prefix[4];     /* [spec+0x17]: a sign or 0x, NUL-terminated */
} Spec;

typedef struct {
    char *text;
    int count;
} Output;

static void Put(Output *out, char c)
{
    *out->text++ = c;
    out->count++;
}

/* The flags, width, precision and length of one conversion, from the character after the %. Returns the conversion
 * character. Width and precision * are taken from the arguments, as the original does.
 */
static const char *ParseSpec(Spec *s, const char *p, va_list *ap)
{
    s->flags = 0;
    s->pad = ' ';
    s->prefix[0] = 0;
    s->width = 0;
    s->precision = -1;
    s->zeros = 0;
    for (;; p++) {
        if (*p == '-') {
            s->flags |= FLAG_LEFT;
        } else if (*p == '#') {
            s->flags |= FLAG_ALT;
        } else if (*p == '+') {
            s->flags |= FLAG_PLUS;
            s->flags &= ~FLAG_SPACE;
        } else if (*p == ' ') {
            if ((s->flags & FLAG_PLUS) == 0) {
                s->flags |= FLAG_SPACE;
            }
        } else if (*p == '0') {
            s->pad = '0';
        } else {
            break;
        }
    }
    if (*p == '*') {
        s->width = va_arg(*ap, int);
        if (s->width < 0) {
            s->flags |= FLAG_LEFT;
            s->width = -s->width;
        }
        p++;
    } else {
        while (*p >= '0' && *p <= '9') {
            s->width = s->width * 10 + (*p - '0');
            p++;
        }
    }
    if (*p == '.') {
        p++;
        s->precision = 0;
        if (*p == '*') {
            s->precision = va_arg(*ap, int);
            if (s->precision < 0) {
                s->precision = -1;
            }
            p++;
        } else {
            while (*p >= '0' && *p <= '9') {
                s->precision = s->precision * 10 + (*p - '0');
                p++;
            }
        }
    }
    if (*p == 'h') {
        s->flags |= FLAG_SHORT;
        p++;
    } else if (*p == 'l' || *p == 'w') {
        s->flags |= FLAG_LONG;
        p++;
    } else if (*p == 'L' || *p == 'N') {
        s->flags |= FLAG_LDOUBLE;
        p++;
    } else if (*p == 'F') {
        s->flags |= FLAG_FAR;
        p++;
    }
    return p;
}

/* One conversion and the common end of rt_prtf (0x7A91A to 0x7A2A3). The conversion character is in s->conv. */
static void Convert(Output *out, Spec *s, va_list *ap)
{
    char digits[64];
    char floats[FTOS_SIZE + 1];
    const char *text = digits;
    const char *c;
    int len = 0;
    int sign = 0;
    int widthLeft;
    int i;
    switch (s->conv) {
    case 'd':
    case 'i': {
        int value;
        if (s->flags & FLAG_SHORT) {
            value = (short)va_arg(*ap, int);
        } else {
            value = va_arg(*ap, int);
        }
        RtItoa(value, digits, 10);
        sign = 1;
        break;
    }
    case 'u':
    case 'x':
    case 'X': {
        unsigned int value;
        unsigned int radix = s->conv == 'u' ? 10u : 16u;
        if (s->flags & FLAG_SHORT) {
            value = (unsigned short)va_arg(*ap, unsigned int);
        } else {
            value = va_arg(*ap, unsigned int);
        }
        s->flags &= ~(FLAG_SPACE | FLAG_PLUS);
        WriteDigits(digits, value, radix);
        if (s->conv == 'X') {
            for (i = 0; digits[i] != 0; i++) {
                if (digits[i] >= 'a' && digits[i] <= 'f') {
                    digits[i] = (char)(digits[i] - 'a' + 'A');
                }
            }
        }
        if (radix == 16 && (s->flags & FLAG_ALT) && value != 0) {
            s->prefix[0] = '0';
            s->prefix[1] = s->conv;
            s->prefix[2] = 0;
        }
        sign = 1;
        break;
    }
    case 'c':
        digits[0] = (char)va_arg(*ap, int);
        digits[1] = 0;
        len = 1;
        s->flags &= ~(FLAG_SPACE | FLAG_PLUS);
        s->precision = 1;
        break;
    case 's': {
        const char *str = va_arg(*ap, const char *);
        text = str != NULL ? str : "";
        s->flags &= ~(FLAG_SPACE | FLAG_PLUS);
        len = 0;
        while (text[len] != 0 && (s->precision < 0 || len < s->precision)) {
            len++;
        }
        break;
    }
    case 'f': {
        double value = va_arg(*ap, double);
        text = FloatText(floats, value, s->precision, s->flags);
        if (floats[0] == '*') {
            s->pad = '*';
        }
        s->precision = -1;
        sign = 1;
        break;
    }
    default:
        /* An unknown conversion, and %%: the character itself, with no width. */
        digits[0] = s->conv;
        digits[1] = 0;
        len = 1;
        s->width = 0;
        s->precision = 1;
        s->flags &= ~(FLAG_SPACE | FLAG_PLUS);
        break;
    }
    if (sign != 0) {
        len = (int)strlen(text);
        if ((s->conv == 'd' || s->conv == 'i' || s->conv == 'u' || s->conv == 'x' || s->conv == 'X') &&
            s->precision == 0 && digits[0] == '0') {
            digits[0] = 0;
            text = digits;
            len = 0;
        }
        if (text[0] == '-') {
            text++;
            len--;
            s->prefix[0] = '-';
            s->prefix[1] = 0;
        } else if (s->flags & FLAG_SPACE) {
            s->prefix[0] = ' ';
            s->prefix[1] = 0;
        } else if (s->flags & FLAG_PLUS) {
            s->prefix[0] = '+';
            s->prefix[1] = 0;
        }
        if (len > s->precision) {
            s->precision = len;
        } else {
            s->zeros = s->precision - len;
        }
    }
    if (s->pad == '*') {
        s->prefix[0] = 0;
        s->flags &= ~(FLAG_SPACE | FLAG_PLUS);
    }
    if (s->precision == -1 || len < s->precision) {
        if (s->conv != 'c') {
            s->precision = len;
        }
    }
    c = s->prefix;
    widthLeft = s->width - ((int)strlen(c) + s->precision + s->zeros);
    if ((s->flags & FLAG_LEFT) == 0 && s->pad == ' ') {
        for (i = 0; i < widthLeft; i++) {
            Put(out, ' ');
        }
    }
    for (; *c != 0; c++) {
        Put(out, *c);
    }
    for (i = 0; i < s->zeros; i++) {
        Put(out, '0');
    }
    if ((s->flags & FLAG_LEFT) == 0 && s->pad != ' ') {
        for (i = 0; i < widthLeft; i++) {
            Put(out, s->pad);
        }
    }
    for (i = 0; i < s->precision; i++) {
        Put(out, text[i]);
    }
    if (s->flags & FLAG_LEFT) {
        for (i = 0; i < widthLeft; i++) {
            Put(out, ' ');
        }
    }
}

/* The whole of sprintf (0x712B1): the format, with the arguments, into text; returns the count. */
static int Print(char *text, const char *format, va_list *ap)
{
    Output out;
    const char *f = format;
    out.text = text;
    out.count = 0;
    while (*f != 0) {
        Spec s;
        if (*f != '%') {
            Put(&out, *f);
            f++;
            continue;
        }
        f = ParseSpec(&s, f + 1, ap);
        if (*f == 0) {
            break;
        }
        s.conv = *f;
        f++;
        Convert(&out, &s, ap);
    }
    *out.text = 0;
    return out.count;
}

int RtSprintf(char *text, const char *format, ...)
{
    va_list ap;
    int count;
    va_start(ap, format);
    count = Print(text, format, &ap);
    va_end(ap);
    return count;
}
