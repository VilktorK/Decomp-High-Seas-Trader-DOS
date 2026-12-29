/* SOURCES: mods/core/core.cpp mods/core/setup.cpp mods/core/settings.c build/tests/mods/core/font.c */
/* SOURCES: third_party/imgui/imgui.cpp third_party/imgui/imgui_draw.cpp third_party/imgui/imgui_tables.cpp */
/* SOURCES: third_party/imgui/imgui_widgets.cpp third_party/imgui/backends/imgui_impl_sdl2.cpp */
/* SOURCES: third_party/imgui/backends/imgui_impl_sdlrenderer2.cpp */
/* LIBS: sdl2 */
/* FLAGS: -DHST_MODS -DHST_VERSION="0.0" -Imods -Isrc/platform/sdl -Ithird_party/imgui -Ithird_party/imgui/backends -Ibuild/tests/mods/core */
/* The events of mods/core: the answers on the screen that asks for the game's folder, and a file that is dropped later. */
#include <stdio.h>
#include <string.h>

#include "SDL.h"

#include "core/mod.h"
#include "mods.h"

static int g_failures;
static Uint32 g_windowID;
static char g_dropped[256];

static int Drop(const char *file)
{
    SDL_strlcpy(g_dropped, file, sizeof g_dropped);
    return 1;
}

extern const Mod g_testMod;
const Mod g_testMod = { "Test", NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, Drop };

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition); \
            g_failures++;                                                       \
        }                                                                       \
    } while (0)

/* In find_game.c. The test names its settings file. */
char *PlatformUserPath(const char *)
{
    return NULL;
}

static SDL_Event MakeDrop(const char *file)
{
    SDL_Event event = {};

    event.type = SDL_DROPFILE;
    event.drop.file = SDL_strdup(file);
    event.drop.windowID = g_windowID;
    return event;
}

/* Types text, when there is some, and Enter. The timer gives the screen time for a few pictures first. */
static Uint32 TypeAnswer(Uint32 interval, void *text)
{
    SDL_Event event = {};

    (void)interval;
    event.type = SDL_TEXTINPUT;
    event.text.windowID = g_windowID;
    SDL_strlcpy(event.text.text, (const char *)text, sizeof event.text.text);
    if (event.text.text[0] != '\0') {
        SDL_PushEvent(&event);
    }
    event = {};
    event.type = SDL_KEYDOWN;
    event.key.windowID = g_windowID;
    event.key.state = SDL_PRESSED;
    event.key.keysym.sym = SDLK_RETURN;
    event.key.keysym.scancode = SDL_SCANCODE_RETURN;
    SDL_PushEvent(&event);
    event.type = SDL_KEYUP;
    event.key.state = SDL_RELEASED;
    SDL_PushEvent(&event);
    return 0;
}

static void CheckAskFolder(void)
{
    static char typed[] = "/games/typed";
    static char nothing[] = "";
    char folder[256] = "";
    char small[8] = "";
    SDL_Event event = {};

    event.type = SDL_QUIT;
    SDL_PushEvent(&event);
    CHECK(ModsAskFolder(NULL, folder, sizeof folder) == 0);

    event = MakeDrop("/games/High Seas Trader");
    SDL_PushEvent(&event);
    CHECK(ModsAskFolder("a problem", folder, sizeof folder) == 1 && strcmp(folder, "/games/High Seas Trader") == 0);
    SDL_AddTimer(500, TypeAnswer, nothing); /* the field has the dropped folder */
    CHECK(ModsAskFolder("a problem", folder, sizeof folder) == 1 && strcmp(folder, "/games/High Seas Trader") == 0);

    SDL_AddTimer(500, TypeAnswer, typed); /* it replaces the last answer */
    CHECK(ModsAskFolder(NULL, folder, sizeof folder) == 1 && strcmp(folder, typed) == 0);

    event = MakeDrop("/games/High Seas Trader");
    SDL_PushEvent(&event);
    CHECK(ModsAskFolder(NULL, small, sizeof small) == 1 && strcmp(small, "/games/") == 0);
}

int main(int argc, char **argv)
{
    char file[1024];
    char option[] = "--settings";
    char *arguments[] = { argv[0], option, file, NULL };
    SDL_Event event;
    SDL_Window *window;
    SDL_Renderer *renderer;

    (void)argc;
    snprintf(file, sizeof file, "%s/settings.ini", argv[1]);
    remove(file);
    CHECK(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) == 0);
    window = SDL_CreateWindow("test", 0, 0, 640, 480, 0);
    renderer = SDL_CreateRenderer(window, -1, 0);
    CHECK(window != NULL && renderer != NULL);
    g_windowID = SDL_GetWindowID(window);
    ModsStart(window, renderer, 3, arguments);
    CheckAskFolder();
    CHECK(g_dropped[0] == '\0');
    event = MakeDrop("/music/a.sf2");
    CHECK(ModsEvent(&event) == 1 && strcmp(g_dropped, "/music/a.sf2") == 0);
    ModsStop();
    SDL_Quit();
    return g_failures != 0;
}
