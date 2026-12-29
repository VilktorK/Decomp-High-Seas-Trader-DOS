/* The timer and interrupt routines of the Miles library in the portable build: the functions of src/miles/dos/p730F4.asm
 * that have no C yet, written in C with the same table, states, periods, lock counts and order of calls.
 *
 * In the DOS build the PIT calls INT 08h, which runs MssTimerInterrupt, and that is installed by
 * MssInstallTimerInterrupt. Here the PIT is HstMilesTimerRun (miles_port.h), which the fill callback calls with the
 * time that passed. MssTimerInterrupt runs once for each tick of that PIT, with the same steps as the original.
 *
 * The table (g_timerCallbacks and the arrays behind it in miles.h) keeps the original's layout. A handle is 4 times its slot. The Miles calls use
 * slots 0 to 14. Slot 15 is the chain timer: its state and pending count are g_chainTimerState and g_chainTimerPending.
 * Its period is 54925 us, one tick of 18.2 a second. Each of its ticks chains to the INT 08h vector that the install
 * saved, which is the BIOS tick and calls INT 1Ch, the game's handler of the palette cycles. The headless build runs that
 * handler here (VgaTimerTick), at the times of the original. The SDL backend runs it itself, 18.2 times a second, since
 * the chain ticks on the audio thread: there the chain only takes its count.
 *
 * Interrupts and the audio lock. MssSaveEflagsAndDisable and MssRestoreEflags are the original's pushfd, cli and popfd.
 * The timer lock count (MssIncTimerLockCount and MssDecTimerLockCount) is the other kind of section. In the original a
 * tick can interrupt a timer call between two instructions, and the lock count makes the tick defer its callbacks. Here
 * the tick runs on the audio thread, so both kinds hold the audio lock (PlatformLockAudio) with one nesting count: the
 * first hold locks it and the last release unlocks it. That keeps a tick from running while the game is inside a
 * section. On the audio thread, inside HstMilesTimerRun, the platform already holds the lock, so the holds there change
 * nothing. A timer callback runs there and may take the holds it needs.
 *
 * Not modelled: the real-mode vectors are kept in a table but nothing runs from them. An IRQ handler (MssSetUse16Isr)
 * is recorded, and no IRQ comes: the sound is mixed in fill. Locked memory is answered by the platform (DPMI 0600h),
 * which keeps nothing. A timer handle that names no slot is ignored; the original writes outside the table. A rate of 0
 * in MssSetTimerFrequency is a divide error in the original and leaves the period alone here.
 *
 * Written in C99 (gnu99): the port's 64-bit arithmetic for the PIT and __thread for the audio thread.
 */
#include "compat.h"
#include "../hw.h"
#include "../platform.h"
#include "../vga.h"
#include "../../miles/miles.h"
#include "miles_port.h"

/* The timer table has 16 entries of each array: the 15 slots of the Miles calls and the chain timer (slot 15). */
#define TIMER_ENTRIES 16
/* A handle is 4 times its slot, and the chain timer's handle is the last one. */
#define TIMER_HANDLE_STEP 4
#define TIMER_CHAIN_HANDLE 0x3Cu
/* The state of a slot (g_timerState): free, registered (stopped) and started. */
#define TIMER_FREE 0
#define TIMER_REGISTERED 1
#define TIMER_STARTED 2
/* One tick of 18.2 a second, 0xD68D: the period of the chain timer, and the period of divisor 0. */
#define CHAIN_PERIOD_US 54925u
#define MICROSECONDS_PER_SECOND 1000000u
/* The PIT: 1193182 counts a second. A divisor of 0 is 65536 counts. Times are kept as counts times 1000000. */
#define PIT_HZ 1193182ULL
#define PIT_COUNTS_FOR_ZERO 65536u
#define PIT_TIME_SCALE 1000000ULL
/* MssSetPitInterval: divisor = microseconds * 10000 / 8380. MssSetTimerDivisor: microseconds = divisor * 10000 / 11932. */
#define PIT_INTERVAL_NUM 10000u
#define PIT_INTERVAL_DEN 8380u
#define PIT_DIVISOR_NUM 10000u
#define PIT_DIVISOR_DEN 11932u
/* The bits of EFLAGS that MssSaveEflagsAndDisable returns: the interrupt flag, and bit 1, which is always set. */
#define EFLAGS_IF 0x200u
#define EFLAGS_ALWAYS 0x002u
/* The ports and the registers of the retrace. The status register 0x3DA has bit 3 set during the vertical retrace. */
#define PORT_INPUT_STATUS_1 0x3DA
#define RETRACE_BIT 8
/* The real-mode vectors that the table keeps: 0 to 255. */
#define REAL_VECTORS 256

/* The interrupt flag, as EFLAGS shows it to MssSaveEflagsAndDisable: 1 while the game runs with interrupts on. */
static int g_interruptsOn = 1;
/* The number of holds of the audio lock that the game has taken. */
static int g_gameHolds;
/* The number of HstMilesTimerRun calls running on this thread: the platform already holds the audio lock there. */
static __thread int g_inAudioRun;
/* Set by MssInstallTimerInterrupt, cleared by MssRestoreTimerVector: while it is set, HstMilesTimerRun runs ticks. */
static int g_timerHooked;
/* The PIT time since the last tick, in counts times PIT_TIME_SCALE. */
static unsigned long long g_pitTime;
/* The user values of the timers, at the width of a pointer: the callback receives one, and a driver's record is a pointer.
 * The table's userValues (miles.h, the DOS layout, four bytes an entry) belongs to the DOS image and is not written here.
 * The chain timer (slot 15) has no entry in the table, so its value is g_chainUserValue. */
static TimerUser g_slotUserValues[MSS_TIMER_SLOTS];
static TimerUser g_chainUserValue;
/* The real-mode vectors that MssSetRealVect stored, by vector number. */
static unsigned int g_realVectors[REAL_VECTORS];

/* The audio lock. The first hold locks the audio thread off and the last release lets it run again. */
static void HoldAudio(void)
{
    if (g_inAudioRun > 0)
        return;
    if (g_gameHolds == 0)
        PlatformLockAudio();
    g_gameHolds++;
}

static void ReleaseAudio(void)
{
    if (g_inAudioRun > 0 || g_gameHolds == 0)
        return;
    g_gameHolds--;
    if (g_gameHolds == 0)
        PlatformUnlockAudio();
}

/* The slot of a handle, or -1 for a handle that names no slot (MSS_TIMER_NONE, or one that is not 4 times a slot). */
static int SlotOf(unsigned int timer)
{
    if (timer == MSS_TIMER_NONE || timer > TIMER_CHAIN_HANDLE || timer % TIMER_HANDLE_STEP != 0)
        return -1;
    return (int)(timer / TIMER_HANDLE_STEP);
}

/* The state and the pending count of a slot. Entry 15 of each is the chain timer's own global. */
static int *StateOf(int slot)
{
    return slot == MSS_TIMER_CHAIN_SLOT ? &g_chainTimerState : &g_timerState[slot];
}

static int *PendingOf(int slot)
{
    return slot == MSS_TIMER_CHAIN_SLOT ? &g_chainTimerPending : &g_timerPendingCalls[slot];
}

/* The PIT's count for one tick: its divisor, with 0 for 65536, and the time of one tick. */
static unsigned long long PitTickTime(void)
{
    unsigned int counts = g_pitDivisor & 0xFFFFu;

    if (counts == 0)
        counts = PIT_COUNTS_FOR_ZERO;
    return (unsigned long long)counts * PIT_TIME_SCALE;
}

/* ---- the lock counts and the interrupt flag */

void MssIncTimerLockCount(void)
{
    g_timerLockCount++;
    HoldAudio();
}

void MssDecTimerLockCount(void)
{
    g_timerLockCount--;
    ReleaseAudio();
}

unsigned int MssSaveEflagsAndDisable(void)
{
    unsigned int flags;

    HoldAudio();
    flags = EFLAGS_ALWAYS | (g_interruptsOn ? EFLAGS_IF : 0);
    g_interruptsOn = 0;
    return flags;
}

void MssRestoreEflags(unsigned int flags)
{
    g_interruptsOn = (flags & EFLAGS_IF) != 0;
    ReleaseAudio();
}

int MssReadInterruptDepth(void)
{
    return g_timerInterruptDepth;
}

unsigned int MssGetPitDivisor(void)
{
    return g_pitDivisor;
}

/* ---- the PIT */

/* MssSetPitDivisor: the PIT's divisor, as the original writes it with interrupts off. The count is read at each tick. */
void MssSetPitDivisor(unsigned int divisor)
{
    unsigned int flags;

    flags = MssSaveEflagsAndDisable();
    g_pitDivisor = divisor;
    MssRestoreEflags(flags);
}

/* MssSetPitInterval: the divisor for a period in microseconds. A period of 54925 us or more is divisor 0. */
void MssSetPitInterval(unsigned int microseconds)
{
    unsigned int divisor = 0;

    if (microseconds < CHAIN_PERIOD_US)
        divisor = (unsigned int)(((unsigned long long)microseconds * PIT_INTERVAL_NUM) / PIT_INTERVAL_DEN);
    MssSetPitDivisor(divisor);
}

/* MssUpdateTimerInterval: the interval of the PIT is the shortest period of the timers that are registered or started.
 * When it changes, the PIT is set to it and every elapsed time starts again from zero.
 */
void MssUpdateTimerInterval(void)
{
    unsigned int shortest = 0xFFFFFFFFu;
    int slot;

    MssLockTimerCallbacks();
    for (slot = 0; slot < TIMER_ENTRIES; slot++) {
        if (*StateOf(slot) != TIMER_FREE && g_timerPeriodUs[slot] < shortest)
            shortest = g_timerPeriodUs[slot];
    }
    if (shortest != g_timerIntervalUs) {
        g_timerIntervalUs = shortest;
        MssSetPitInterval(shortest);
        for (slot = 0; slot < TIMER_ENTRIES; slot++)
            g_timerElapsedUs[slot] = 0;
    }
    MssUnlockTimerCallbacks();
}

/* ---- the interrupt */

/* MssTimerInterrupt: one tick of the PIT, as the INT 08h handler of the original runs it (0x7310E). Each started timer
 * gains the interval. A timer that reaches its period queues one call, and only one, however many periods passed. The
 * queued calls run at once, unless the timer lock is held, and then at a later tick. The chain timer's queued tick
 * chains to the INT 08h vector, which the port does not run.
 */
void MssTimerInterrupt(void)
{
    unsigned int interval;
    int slot;

    /* NestedTimerInterrupt: a tick that comes while a tick runs is lost. */
    if ((unsigned int)g_timerInterruptDepth > 0)
        return;
    g_timerInterruptDepth++;
    interval = g_timerIntervalUs;
    for (slot = 0; slot < TIMER_ENTRIES; slot++) {
        if (*StateOf(slot) == TIMER_STARTED) {
            unsigned int elapsed = g_timerElapsedUs[slot] + interval;

            if (elapsed >= g_timerPeriodUs[slot]) {
                elapsed -= g_timerPeriodUs[slot];
                (*PendingOf(slot))++;
            }
            g_timerElapsedUs[slot] = elapsed;
        }
    }
    /* The callbacks run only when the timer lock is free. The calls that are not run stay pending. */
    if (g_timerLockCount <= 0) {
        for (slot = 0; slot < MSS_TIMER_SLOTS; slot++) {
            while (*PendingOf(slot) != 0) {
                TimerCallback callback = g_timerCallbacks[slot];

                (*PendingOf(slot))--;
                if (callback != NULL)
                    callback(g_slotUserValues[slot]);
            }
        }
    }
    if (g_chainTimerPending != 0) {
        /* ChainCheck: the original leaves through the INT 08h vector, which runs the BIOS tick and INT 1Ch. */
        g_chainTimerPending--;
        g_timerInterruptDepth--;
#ifdef HST_HEADLESS
        VgaTimerTick();
#endif
        return;
    }
    g_timerInterruptDepth--;
}

int HstMilesTimerHooked(void)
{
    return g_timerHooked;
}

int HstMilesInterruptsOff(void)
{
    return !g_interruptsOn;
}

unsigned int HstMilesNextTick(void)
{
    unsigned long long period = PitTickTime();

    if (!g_timerHooked)
        return HST_SOUND_NEVER;
    return g_pitTime >= period ? 0 : (unsigned int)((period - g_pitTime + PIT_HZ - 1) / PIT_HZ);
}

void HstMilesTimerRun(unsigned int microseconds)
{
    unsigned long long period;

    if (!g_timerHooked) {
        g_pitTime = 0;
        return;
    }
    g_inAudioRun++;
    g_pitTime += (unsigned long long)microseconds * PIT_HZ;
    period = PitTickTime();
    while (g_timerHooked && g_pitTime >= period) {
        g_pitTime -= period;
        MssTimerInterrupt();
        period = PitTickTime();
    }
    g_inAudioRun--;
}

/* MssInstallTimerInterrupt: clears the table, starts the chain timer with the tick period and hooks the interrupt. */
void MssInstallTimerInterrupt(void)
{
    unsigned int flags;
    int slot;

    flags = MssSaveEflagsAndDisable();
    MssLockTimerMemory();
    g_timerInterruptDepth = 0;
    g_timerLockCount = 0;
    g_timerIntervalUs = 0xFFFFFFFFu;
    g_installedIsrIrq = -1;
    for (slot = 0; slot < TIMER_ENTRIES; slot++) {
        *StateOf(slot) = TIMER_FREE;
        g_timerElapsedUs[slot] = 0;
        g_timerPeriodUs[slot] = 0;
        *PendingOf(slot) = 0;
    }
    g_timerHooked = 1;
    g_pitTime = 0;
    g_chainTimerState = TIMER_STARTED;
    AIL_set_timer_period(TIMER_CHAIN_HANDLE, CHAIN_PERIOD_US);
    MssRestoreEflags(flags);
}

/* MssRestoreTimerVector: the PIT goes back to divisor 0 and the interrupt is unhooked. */
void MssRestoreTimerVector(void)
{
    unsigned int flags;

    flags = MssSaveEflagsAndDisable();
    MssSetPitDivisor(0);
    g_timerHooked = 0;
    MssRestoreEflags(flags);
}

/* MssLockTimerMemory: locks the timer data and the timer code (DPMI 0600h). The port answers the lock and keeps nothing. */
void MssLockTimerMemory(void)
{
    MssLockLinearRange(&g_timerCallbacks, &g_driverTimerBusy);
    MssLockLinearRange((void *)MssIncTimerLockCount, (void *)MssLockTimerMemory);
}

/* ---- the real-mode vectors and the ISR of an IRQ */

unsigned int MssGetRealVect(unsigned int vect)
{
    return vect < REAL_VECTORS ? g_realVectors[vect] : 0;
}

void MssSetRealVect(unsigned int vect, unsigned int handler)
{
    if (vect < REAL_VECTORS)
        g_realVectors[vect] = handler;
}

/* MssSetUse16Isr: the ISR of an IRQ is installed when none is. The ISR is a real-mode address the port cannot call, so
 * only the IRQ is recorded.
 */
void MssSetUse16Isr(int irq, unsigned int isr, unsigned int dataSegment)
{
    (void)isr;
    (void)dataSegment;
    if (g_installedIsrIrq != -1)
        return;
    g_installedIsrIrq = irq;
}

/* MssRestoreUse16Isr: uninstalls the ISR of irq, when irq is the one that is installed. */
void MssRestoreUse16Isr(int irq)
{
    if (irq == -1 || irq != g_installedIsrIrq)
        return;
    g_installedIsrIrq = -1;
}

/* ---- waiting for the retrace */

/* MssWaitRetraces: waits for the given number of vertical retraces, each one a start and then an end of bit 3 of the
 * status port. The loop only reads the port, as the original's does; the backend moves its clock on each read.
 */
void MssWaitRetraces(int retraces)
{
    unsigned int count = (unsigned int)retraces;

    while (count != 0) {
        while ((HW_IN(PORT_INPUT_STATUS_1) & RETRACE_BIT) == 0) {
        }
        while ((HW_IN(PORT_INPUT_STATUS_1) & RETRACE_BIT) != 0) {
        }
        count--;
    }
}

/* ---- the timer table, by handle */

/* MssAllocTimer: the first free slot of 0 to 14 takes the callback and is registered. 0xFFFFFFFF when none is free. */
unsigned int MssAllocTimer(TimerCallback callback)
{
    unsigned int result = MSS_TIMER_NONE;
    int slot;

    MssLockTimerCallbacks();
    for (slot = 0; slot < MSS_TIMER_SLOTS; slot++) {
        if (*StateOf(slot) == TIMER_FREE) {
            *StateOf(slot) = TIMER_REGISTERED;
            g_timerCallbacks[slot] = callback;
            result = (unsigned int)slot * TIMER_HANDLE_STEP;
            break;
        }
    }
    MssUnlockTimerCallbacks();
    return result;
}

/* MssSetTimerUser: stores the user value that the callback receives, and gives back the one it replaces. A handle of
 * MSS_TIMER_NONE gives 0 here (the original gives what eax held).
 */
TimerUser MssSetTimerUser(unsigned int timer, TimerUser user)
{
    TimerUser previous = 0;
    int slot;

    MssLockTimerCallbacks();
    slot = SlotOf(timer);
    if (slot == MSS_TIMER_CHAIN_SLOT) {
        previous = g_chainUserValue;
        g_chainUserValue = user;
    } else if (slot >= 0) {
        previous = g_slotUserValues[slot];
        g_slotUserValues[slot] = user;
    }
    MssUnlockTimerCallbacks();
    return previous;
}

/* The two timer calls with a pointer as the user value: their callers in the Miles library pass records (miles.h). */
unsigned int AIL_register_timer_ptr(void (*callback)(void *user))
{
    return AIL_register_timer((TimerCallback)callback);
}

TimerUser AIL_set_timer_user_ptr(unsigned int timer, void *user)
{
    return AIL_set_timer_user(timer, (TimerUser)user);
}

/* MssReleaseTimer: the slot is free again. Its queued calls still run, as in the original. */
void MssReleaseTimer(unsigned int timer)
{
    int slot;

    MssLockTimerCallbacks();
    slot = SlotOf(timer);
    if (slot >= 0)
        *StateOf(slot) = TIMER_FREE;
    MssUnlockTimerCallbacks();
}

/* MssReleaseAllTimers: releases the handles 14 down to 0, one by one, through AIL_release_timer_handle. */
void MssReleaseAllTimers(void)
{
    int slot;

    MssLockTimerCallbacks();
    for (slot = MSS_TIMER_SLOTS - 1; slot >= 0; slot--)
        AIL_release_timer_handle((unsigned int)slot * TIMER_HANDLE_STEP);
    MssUnlockTimerCallbacks();
}

/* MssStartTimer: a registered timer starts. A free or a started one is left as it is. */
void MssStartTimer(unsigned int timer)
{
    int slot;

    MssLockTimerCallbacks();
    slot = SlotOf(timer);
    if (slot >= 0 && *StateOf(slot) == TIMER_REGISTERED)
        *StateOf(slot) = TIMER_STARTED;
    MssUnlockTimerCallbacks();
}

/* MssStartAllTimers: starts the handles 14 down to 0, one by one, through AIL_start_timer. */
void MssStartAllTimers(void)
{
    int slot;

    MssLockTimerCallbacks();
    for (slot = MSS_TIMER_SLOTS - 1; slot >= 0; slot--)
        AIL_start_timer((unsigned int)slot * TIMER_HANDLE_STEP);
    MssUnlockTimerCallbacks();
}

/* MssStopTimer: a started timer stops, and is registered again. */
void MssStopTimer(unsigned int timer)
{
    int slot;

    MssLockTimerCallbacks();
    slot = SlotOf(timer);
    if (slot >= 0 && *StateOf(slot) == TIMER_STARTED)
        *StateOf(slot) = TIMER_REGISTERED;
    MssUnlockTimerCallbacks();
}

/* MssStopAllTimers: stops the handles 14 down to 0, one by one, through AIL_stop_timer. */
void MssStopAllTimers(void)
{
    int slot;

    MssLockTimerCallbacks();
    for (slot = MSS_TIMER_SLOTS - 1; slot >= 0; slot--)
        AIL_stop_timer((unsigned int)slot * TIMER_HANDLE_STEP);
    MssUnlockTimerCallbacks();
}

/* MssSetTimerPeriod: the period of a timer in microseconds. Its elapsed time starts again, and the PIT is set again
 * when the shortest period changes. A handle of MSS_TIMER_NONE stores nothing here (the original writes outside the
 * table) and still updates the interval.
 */
void MssSetTimerPeriod(unsigned int timer, unsigned int microseconds)
{
    int slot;

    MssLockTimerCallbacks();
    slot = SlotOf(timer);
    if (slot >= 0) {
        g_timerPeriodUs[slot] = microseconds;
        g_timerElapsedUs[slot] = 0;
    }
    MssUpdateTimerInterval();
    MssUnlockTimerCallbacks();
}

/* MssSetTimerFrequency: the period of a timer is 1000000 / hertz, set through AIL_set_timer_period. */
void MssSetTimerFrequency(unsigned int timer, unsigned int hertz)
{
    MssLockTimerCallbacks();
    if (hertz != 0)
        AIL_set_timer_period(timer, MICROSECONDS_PER_SECOND / hertz);
    MssUnlockTimerCallbacks();
}

/* MssSetTimerDivisor: the period of a timer from a PIT divisor, set through AIL_set_timer_period. A divisor of 0 is
 * the period of 65536 counts.
 */
void MssSetTimerDivisor(unsigned int timer, unsigned int divisor)
{
    unsigned int microseconds = CHAIN_PERIOD_US;

    MssLockTimerCallbacks();
    if (divisor != 0)
        microseconds = (unsigned int)(((unsigned long long)divisor * PIT_DIVISOR_NUM) / PIT_DIVISOR_DEN);
    AIL_set_timer_period(timer, microseconds);
    MssUnlockTimerCallbacks();
}
