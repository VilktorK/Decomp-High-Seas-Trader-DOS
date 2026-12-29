/* The platform interface of the portable build: window, input, time and sound. Implemented by
 * src/platform/sdl (SDL2) and src/platform/headless (no window, for tests). The DOS build does not
 * use it.
 *
 * Results: the functions that return int give 1 for yes or success and 0 for no or failure.
 * PlatformPollEvent gives 1 when it has stored an event in event, 0 when no event is waiting.
 *
 * Picture: pixels holds 320 by 200 bytes of palette indices, one row after another, as VGA_MEMORY
 * does. palette holds 256 entries of red, green and blue, one byte each, with 6-bit values as the
 * VGA DAC takes them (SetVgaPalette writes the same values).
 *
 * Sound: PlatformStartAudio calls fill from the audio thread. fill writes count stereo frames into
 * frames (2 shorts per frame, left then right). fill does not run between PlatformLockAudio and
 * PlatformUnlockAudio, so the game may change the sound state that fill reads in that time.
 */
#ifndef HST_PLATFORM_PLATFORM_H
#define HST_PLATFORM_PLATFORM_H

/* One input event. x and y are the pointer in the game's 320 by 200 pixels. key is the code that
 * getch gives for a key press; a key that getch gives as 0 and a scan code is two events.
 */
typedef struct {
    int kind;
    int x;
    int y;
    int buttons;
    int key;
} PlatformEvent;

/* PlatformEvent.kind */
#define PLATFORM_EVENT_MOVE 1       /* x, y */
#define PLATFORM_EVENT_BUTTON 2     /* x, y, buttons: the buttons that are down now */
#define PLATFORM_EVENT_KEY 3        /* key */
#define PLATFORM_EVENT_QUIT 4       /* the window was closed */
/* Bits of PlatformEvent.buttons, as int 33h gives them. */
#define PLATFORM_BUTTON_LEFT 1
#define PLATFORM_BUTTON_RIGHT 2

/* Opens the window and the devices. argc and argv are the command line. */
int      PlatformStart(int argc, char **argv);
/* Sets the folder of the original game's files with RtSetGameFolder. folder is the one of --game, or NULL. It says on stderr why
 * there is no game. Runs after PlatformStart. */
int      PlatformFindGame(const char *folder);
/* Closes the window and the devices. */
void     PlatformStop(void);
/* Shows one frame: the picture and palette described above. */
void     PlatformShow(const unsigned char *pixels, const unsigned char *palette);
/* Stores the next waiting event in event. */
int      PlatformPollEvent(PlatformEvent *event);
/* Milliseconds since the platform started. */
unsigned PlatformMilliseconds(void);
/* Waits for the given number of milliseconds. */
void     PlatformWait(unsigned milliseconds);
/* Starts the audio device at rate frames per second and calls fill to get the sound. */
int      PlatformStartAudio(int rate, void (*fill)(short *frames, int count));
/* Stops fill from running until PlatformUnlockAudio. Each unlock follows a lock. */
void     PlatformLockAudio(void);
/* Lets fill run again after PlatformLockAudio. */
void     PlatformUnlockAudio(void);

#endif
