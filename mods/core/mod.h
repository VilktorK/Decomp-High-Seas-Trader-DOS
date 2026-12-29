/* A mod of the window. mods/<name>/ defines one constant g_<name>Mod of this type, and mods/core calls its members. A member
 * that the mod does not need is NULL. The picture of the game has 320 by 200 pixels; areas are in the pixels of the window.
 */
#ifndef MODS_CORE_MOD_H
#define MODS_CORE_MOD_H

#include "SDL.h"

struct Mod {
    const char *title;                                                  /* its menu in the bar */
    void (*settings)(void);                                             /* names its settings with SettingInt and SettingText */
    void (*start)(SDL_Window *window, SDL_Renderer *renderer);          /* the settings are read */
    void (*picture)(unsigned char *pixels, const unsigned char *palette);       /* may change the picture */
    int (*size)(int width, int height, int *pickWidth, int *pickHeight);        /* ModsWindowSize */
    int (*area)(int width, int height, SDL_Rect *area);                 /* ModsArea */
    int (*paint)(SDL_Texture *picture, const SDL_Rect *area);           /* 1: it drew the picture into area */
    void (*over)(const SDL_Rect *area, const unsigned char *palette);   /* draws on the picture with Dear ImGui */
    void (*menu)(void);                                                 /* the entries of its menu */
    int (*drop)(const char *file);                                      /* 1: it takes a file that was dropped on the window */
};

#endif
