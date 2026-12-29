/* The parts of the portable platform that talk to each other. vga.c emulates the PC hardware that the game
 * uses; a backend (sdl/ or headless/) implements platform.h and the two functions below that vga.c calls.
 */
#ifndef HST_PLATFORM_VGA_H
#define HST_PLATFORM_VGA_H

#include "platform.h"

/* ---- implemented by vga.c */

/* A backend hands each input event here: it updates the mouse state, queues keys (the getch code), and calls
 * the mouse handler that the game installed, as the DPMI host does. PLATFORM_EVENT_QUIT ends the program.
 */
void VgaInputEvent(const PlatformEvent *event);
/* The current palette: 768 bytes of 6-bit red, green, blue. The picture is g_vgaMemory. */
const unsigned char *VgaPalette(void);
/* kbhit and getch of the game: both call PlatformPoll first. VgaReadKey waits for a key. */
int VgaKeyPending(void);
int VgaReadKey(void);

/* ---- implemented by each backend */

/* The game polls its input, or idles. The headless backend advances its virtual clock by 1 ms and records the
 * picture; both backends deliver due events through VgaInputEvent. The SDL backend also shows the picture.
 */
void PlatformPoll(void);
/* The game reads the VGA status port: 1 during the vertical retrace of 70 pictures a second (the last 1.2 ms of
 * each 14.286 ms). The headless backend advances its virtual clock by 0.1 ms first.
 */
int PlatformRetrace(void);

/* One tick of the 18.2 Hz timer. Each backend calls it on its clock, and delivers no tick and no input while a
 * tick runs: the original's handler runs with interrupts off and waits for the retrace inside. */
void VgaTimerTick(void);

/* Holds one pass of a loop to this much time (HW_PACE); the waits inside the pass come on top. The headless clock has
 * already moved 1 ms for each of the pass's keyboard polls, so that backend adds only the rest. */
void PlatformPace(unsigned int microseconds, int polls);

#endif
