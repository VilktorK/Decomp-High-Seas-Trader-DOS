/* The time of the sound hardware in the portable build. The Miles timer is in miles_timer.c, which implements the timer
 * and interrupt routines of src/miles/dos/p730F4.asm; the card and its drivers are in miles_driver.c.
 */
#ifndef HST_PLATFORM_PORT_MILES_PORT_H
#define HST_PLATFORM_PORT_MILES_PORT_H

#define HST_SOUND_NEVER 0xFFFFFFFFu

/* Microseconds until the sound hardware does something: a tick of the PIT, or the end of a block that the card plays.
 * HST_SOUND_NEVER when nothing is due. */
unsigned int HstSoundNext(void);

/* Moves the sound hardware by microseconds, at most HstSoundNext, and runs what is due then: first the tick, then the
 * block interrupt. HstMilesFill calls it for the time of each frame, and the headless build from its virtual clock. */
void HstSoundRun(unsigned int microseconds);

/* Whether the library has the timer: then its interrupt runs the BIOS tick (INT 1Ch) too. */
int HstMilesTimerHooked(void);
/* Whether a driver call has turned interrupts off. */
int HstMilesInterruptsOff(void);
/* Microseconds until the next tick of the PIT, or HST_SOUND_NEVER while the library does not have the timer. */
unsigned int HstMilesNextTick(void);

/* Advances the Miles timers by microseconds of sound time, and runs the timer interrupt (MssTimerInterrupt) once for
 * each tick of the PIT that falls in that time. The PIT counts 1193182 times a second; the game programs its divisor
 * (MssSetPitDivisor, 0 for 65536 counts, 18.2 ticks a second), so a tick comes every divisor counts. A part of a tick
 * that is not yet due is kept for the next call.
 *
 * HstSoundRun calls it, from the fill callback of PlatformStartAudio. The platform holds the audio lock during fill, so the game cannot change the timers while the callbacks run. Does nothing before
 * MssInstallTimerInterrupt, or after MssRestoreTimerVector.
 */
void HstMilesTimerRun(unsigned int microseconds);

#endif
