/* The places where the window (backend.c) calls the mods of the folder mods/, which mods/core implements. In a build without
 * mods every call is nothing, or 0 for "not done".
 */
#ifndef HST_PLATFORM_SDL_MODS_H
#define HST_PLATFORM_SDL_MODS_H

#include "SDL.h"

#ifdef __cplusplus
extern "C" {
#endif

/* In backend.c: a mod calls it when ModsWindowSize has a new answer. The window gets that size at the next picture. */
void PlatformFitWindow(void);
/* In backend.c: a palette entry (red, green, blue, 6 bits each) as an ARGB pixel. */
Uint32 PlatformColor(const unsigned char *rgb);
/* In find_game.c: the path of a file in the folder where SDL lets this program keep the player's settings. SDL_free frees it. */
char *PlatformUserPath(const char *name);

#ifdef HST_MODS

void ModsStart(SDL_Window *window, SDL_Renderer *renderer, int argc, char **argv);
void ModsStop(void);
/* Asks the player on the window for the folder of the game, before the first picture. problem tells what was wrong with the last
 * answer, or is NULL. folder starts as its text and takes the answer. 0: the player closed the window. */
int ModsAskFolder(const char *problem, char *folder, int size);
/* 1: the game does not get this event. */
int ModsEvent(const SDL_Event *event);
/* May change the 320 by 200 pixels of the picture before they are shown. The palette is that of the VGA, 6 bits a colour. */
void ModsPicture(unsigned char *pixels, const unsigned char *palette);
/* 1: the window should have the size in pickWidth and pickHeight, not the largest whole scale of the picture that fits. The
 * monitor has room for width by height. All are pixels. */
int ModsWindowSize(int width, int height, int *pickWidth, int *pickHeight);
/* 1: area is the place of the picture in a window of this many pixels. */
int ModsArea(int width, int height, SDL_Rect *area);
/* 1: it drew the picture into area, and everything above it. */
int ModsPaint(SDL_Texture *picture, const SDL_Rect *area, const unsigned char *palette);

#else

#define ModsStart(window, renderer, argc, argv) ((void)(argc), (void)(argv))
#define ModsStop() ((void)0)
#define ModsAskFolder(problem, folder, size) ((void)(problem), 0)
#define ModsEvent(event) 0
#define ModsPicture(pixels, palette) ((void)0)
#define ModsWindowSize(width, height, pickWidth, pickHeight) 0
#define ModsArea(width, height, area) 0
#define ModsPaint(picture, area, palette) 0

#endif

#ifdef __cplusplus
}
#endif

#endif
