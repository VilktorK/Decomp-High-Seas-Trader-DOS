/* What core.cpp gives the other files of mods/core. */
#ifndef MODS_CORE_CORE_H
#define MODS_CORE_CORE_H

#include "SDL.h"

extern SDL_Renderer *g_renderer;

/* A frame of Dear ImGui, with letters that suit the size of the window. */
void BeginDrawing(void);
void EndDrawing(void);

#endif
