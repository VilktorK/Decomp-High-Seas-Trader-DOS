/* What the two sides of the text mod share beside runs.h: hook.c and painted.c see the game, text.cpp sees the window. */
#ifndef MODS_TEXT_HOOK_H
#define MODS_TEXT_HOOK_H

#ifdef __cplusplus
extern "C" {
#endif

/* Takes the game's pointer out of a picture of the screen, and gives its pixels in pointer, 0 where it has none. Returns 0 and
 * changes nothing when it does not stand there. pointer has the size of the picture. */
int PointerLift(unsigned char *picture, unsigned char *pointer);

#ifdef __cplusplus
}
#endif

#endif
