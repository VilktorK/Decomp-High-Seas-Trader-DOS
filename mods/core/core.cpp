/* The bar on F1, and the calls of the window (src/platform/sdl/mods.h) to each mod of the build. Dear ImGui draws the bar, and
 * what a mod draws on the picture. The game goes on while the bar is open.
 */
#include "mods.h"

#include <string.h>

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "core/core.h"
#include "core/mod.h"
#include "core/settings.h"

#define MOD(name) extern const Mod g_##name##Mod;
#include "mods_list.h"
#undef MOD

static const Mod *const g_mods[] = {
#define MOD(name) &g_##name##Mod,
#include "mods_list.h"
#undef MOD
};

extern "C" const unsigned char g_barFont[];
extern "C" const int g_barFontSize;

static SDL_Window *g_window;
SDL_Renderer *g_renderer;
static bool g_open;
static Uint32 g_gameButtons; /* the mouse buttons whose press went to the game */
static float g_lettering;    /* the size of the letters of the bar, for which the style is made */

static bool MenuOpen(void)
{
    return g_open && ImGui::GetCurrentContext()->OpenPopupStack.Size > 0;
}

/* Whether a point of the window belongs to the bar. With an open menu every point does: a click beside it closes it. */
static bool OnBar(int x, int y)
{
    ImGuiWindow *hovered = NULL;

    if (g_open) {
        ImGui::FindHoveredWindowEx(ImVec2((float)x, (float)y), false, &hovered, NULL);
    }
    return hovered != NULL || MenuOpen();
}

static void ToggleBar(void)
{
    ImGuiIO &io = ImGui::GetIO();
    int x;
    int y;

    g_open = !g_open;
    if (g_open) {
        /* ImGui saw no events while the bar was closed. */
        io.ClearEventsQueue();
        io.ClearInputKeys();
        io.ClearInputMouse();
        SDL_GetMouseState(&x, &y);
        io.AddMousePosEvent((float)x, (float)y);
        io.AddFocusEvent(true);
    } else {
        if (ImGui::GetCurrentContext()->OpenPopupStack.Size > 0) {
            ImGui::ClosePopupToLevel(0, false);
        }
        SettingsSave();
    }
}

/* The letters of the bar are a fiftieth of the window high, and at least 16 units. */
static void SizeBar(void)
{
    int height;
    float lettering;

    SDL_GetWindowSize(g_window, NULL, &height);
    lettering = (float)SDL_max(16, height / 50);
    if (lettering != g_lettering) {
        ImGuiStyle &style = ImGui::GetStyle();

        style = ImGuiStyle();
        ImGui::StyleColorsDark(&style);
        style.ScaleAllSizes(lettering / 13.0f);
        style.FontSizeBase = lettering;
        g_lettering = lettering;
    }
}

void BeginDrawing(void)
{
    SizeBar();
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
}

void EndDrawing(void)
{
    ImGui::Render();
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), g_renderer);
}

static void DrawBar(void)
{
    static const char hint[] = "Version " HST_VERSION " \xC2\xB7 F1 closes this bar";

    if (!ImGui::BeginMainMenuBar()) {
        return;
    }
    for (const Mod *mod : g_mods) {
        if (mod->menu != NULL && ImGui::BeginMenu(mod->title)) {
            mod->menu();
            ImGui::EndMenu();
        }
    }
    /* In a small window the end of the hint is cut off, not the menus. */
    ImGui::SetCursorPosX(SDL_max(ImGui::GetCursorPosX(),
                                 ImGui::GetWindowWidth() - ImGui::CalcTextSize(hint).x - ImGui::GetStyle().ItemSpacing.x));
    ImGui::TextDisabled("%s", hint);
    ImGui::EndMainMenuBar();
}

/* ---- src/platform/sdl/mods.h */

void ModsStart(SDL_Window *window, SDL_Renderer *renderer, int argc, char **argv)
{
    const char *file = NULL;
    ImFontConfig font;

    g_window = window;
    g_renderer = renderer;
    for (const Mod *mod : g_mods) {
        if (mod->settings != NULL) {
            mod->settings();
        }
    }
    for (int i = 1; i + 1 < argc; i++) {
        if (strcmp(argv[i], "--settings") == 0) {
            file = argv[i + 1];
        }
    }
    if (file != NULL) {
        SettingsLoad(file);
    } else {
        char *path = PlatformUserPath("settings.ini");

        SettingsLoad(path);
        SDL_free(path);
    }

    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = NULL;
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; /* Escape closes a menu */
    font.FontDataOwnedByAtlas = false;
    ImGui::GetIO().Fonts->AddFontFromMemoryTTF((void *)g_barFont, g_barFontSize, 0.0f, &font);
    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);
    /* The backend sets these for its own windows. The game keeps SDL's own behaviour. */
    SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, "0");
    SDL_SetHint(SDL_HINT_MOUSE_AUTO_CAPTURE, "1");
    SDL_ShowCursor(SDL_DISABLE);

    for (const Mod *mod : g_mods) {
        if (mod->start != NULL) {
            mod->start(window, renderer);
        }
    }
}

void ModsStop(void)
{
    SettingsSave();
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
}

int ModsEvent(const SDL_Event *event)
{
    bool menu = MenuOpen();

    if ((event->type == SDL_KEYDOWN || event->type == SDL_KEYUP) && event->key.keysym.sym == SDLK_F1) {
        if (event->type == SDL_KEYDOWN && !event->key.repeat) {
            ToggleBar();
        }
        return 1;
    }
    if (event->type == SDL_DROPFILE) {
        for (const Mod *mod : g_mods) {
            if (mod->drop != NULL && mod->drop(event->drop.file)) {
                break;
            }
        }
        SDL_free(event->drop.file);
        return 1;
    }
    if (event->type == SDL_KEYDOWN && !menu) {
        return 0;
    }
    if (g_open) {
        ImGui_ImplSDL2_ProcessEvent(event);
    }
    switch (event->type) {
    case SDL_KEYDOWN:
    case SDL_TEXTINPUT:
        return menu;
    case SDL_MOUSEMOTION:
        return g_gameButtons == 0 && OnBar(event->motion.x, event->motion.y);
    case SDL_MOUSEBUTTONDOWN:
        if (OnBar(event->button.x, event->button.y)) {
            return 1;
        }
        g_gameButtons |= SDL_BUTTON(event->button.button);
        return 0;
    case SDL_MOUSEBUTTONUP:
        if (!(g_gameButtons & SDL_BUTTON(event->button.button))) {
            return 1;
        }
        g_gameButtons &= ~SDL_BUTTON(event->button.button);
        return 0;
    default:
        return 0;
    }
}

void ModsPicture(unsigned char *pixels, const unsigned char *palette)
{
    for (const Mod *mod : g_mods) {
        if (mod->picture != NULL) {
            mod->picture(pixels, palette);
        }
    }
}

int ModsWindowSize(int width, int height, int *pickWidth, int *pickHeight)
{
    for (const Mod *mod : g_mods) {
        if (mod->size != NULL && mod->size(width, height, pickWidth, pickHeight)) {
            return 1;
        }
    }
    return 0;
}

int ModsArea(int width, int height, SDL_Rect *area)
{
    for (const Mod *mod : g_mods) {
        if (mod->area != NULL && mod->area(width, height, area)) {
            return 1;
        }
    }
    return 0;
}

int ModsPaint(SDL_Texture *picture, const SDL_Rect *area, const unsigned char *palette)
{
    bool painted = false;
    bool over = false;

    for (const Mod *mod : g_mods) {
        painted = painted || (mod->paint != NULL && mod->paint(picture, area));
        over = over || mod->over != NULL;
    }
    if (!painted) {
        SDL_RenderCopy(g_renderer, picture, NULL, area);
    }
    if (!g_open && !over) {
        SDL_ShowCursor(SDL_DISABLE);
        return 1;
    }
    BeginDrawing();
    for (const Mod *mod : g_mods) {
        if (mod->over != NULL) {
            mod->over(area, palette);
        }
    }
    if (g_open) {
        DrawBar();
    }
    if (!g_open || !ImGui::GetIO().WantCaptureMouse) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_None); /* the game draws its own pointer */
    }
    EndDrawing();
    return 1;
}
