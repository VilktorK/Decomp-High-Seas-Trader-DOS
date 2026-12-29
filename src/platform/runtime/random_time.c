/* The random sequence, the truncation of a double, the wait and the clock of the runtime library, as the
 * Watcom 9.5 runtime of the original gives them.
 *
 * rand and srand are the original's code at 0x71FB0 and 0x71FD4. Their state is one 32-bit word, which
 * starts at 1: rand steps it with state = state * 1103515245 + 12345 (mod 2^32) and returns bits 16 to 30
 * of the new state. srand stores its argument as the state.
 *
 * RtTruncate is __chp at 0x71394 (fchop): it truncates ST(0) toward zero. The callers of the original store
 * its result with fistp dword, which gives 0x80000000 when the value does not fit the int or is a NaN, so
 * RtTruncate gives INT_MIN in those cases.
 *
 * RtDelay and RtClock replace the original's delay (0x71530) and its clock reads with the platform's wait and
 * clock. RtClock polls first: the platform advances its time at each poll (vga.h).
 */
#include <limits.h>

#include "platform.h"
#include "runtime.h"
#include "vga.h"

/* The sequence needs at least 32 bits in unsigned int, which every host the port targets has. */
typedef char RtUnsignedHas32Bits[(UINT_MAX >= 0xFFFFFFFFu) ? 1 : -1];

/* The state of rand. The original keeps it in its data at 0x97A7C, where it starts at 1. */
static unsigned int g_randSeed = 1;

int RtRand(void)
{
    g_randSeed = (g_randSeed * 1103515245u + 12345u) & 0xFFFFFFFFu;
    return (int)((g_randSeed >> 16) & 0x7FFFu);
}

void RtSrand(unsigned seed)
{
    g_randSeed = seed & 0xFFFFFFFFu;
}

unsigned RtSeed(void)
{
    return g_randSeed;
}

int RtTruncate(double value)
{
    /* Every value in (INT_MIN - 1, INT_MAX + 1) truncates to an int. The comparisons are false for a NaN. */
    if (!(value > (double)INT_MIN - 1.0 && value < (double)INT_MAX + 1.0))
        return INT_MIN;
    return (int)value;
}

void RtDelay(unsigned milliseconds)
{
    PlatformWait(milliseconds);
}

long RtClock(void)
{
    /* The ticks are milliseconds. The mask keeps the value positive, so that a difference of two reads is
     * right until the clock wraps after 2^31 ms. */
    PlatformPoll();
    return (long)(PlatformMilliseconds() & 0x7FFFFFFFu);
}
