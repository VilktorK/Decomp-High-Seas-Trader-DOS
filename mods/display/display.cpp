/* The Window menu: window or full screen, the size of the window, and how the picture is scaled in it. */
#include "imgui.h"

#include "core/mod.h"
#include "core/settings.h"
#include "display/layout.h"
#include "mods.h"

static SDL_Window *g_window;
static SDL_Renderer *g_renderer;
static SDL_Texture *g_enlarged; /* the picture in whole multiples, g_enlargedWidth by g_enlargedHeight */
static int g_enlargedWidth;
static int g_enlargedHeight;
static SDL_Rect g_area;

static int g_fullScreen;
static int g_size; /* the window is this multiple of the picture; 0: the largest that fits */
static Layout g_layout = { LAYOUT_TRUE, 0, 0 };
static int g_smooth;

static void Settings(void)
{
    SettingInt("window.fullscreen", &g_fullScreen, 0, 1);
    SettingInt("window.size", &g_size, 0, LAYOUT_LARGEST_MULTIPLE);
    SettingInt("window.scaling", &g_layout.scaling, LAYOUT_TRUE, LAYOUT_STRETCH);
    SettingInt("window.multiple", &g_layout.multiple, 0, LAYOUT_LARGEST_MULTIPLE);
    SettingInt("window.square", &g_layout.square, 0, 1);
    SettingInt("window.smooth", &g_smooth, 0, 1);
}

static void SetFullScreen(void)
{
    SDL_SetWindowFullscreen(g_window, g_fullScreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
}

static void Start(SDL_Window *window, SDL_Renderer *renderer)
{
    g_window = window;
    g_renderer = renderer;
    if (g_fullScreen) {
        SetFullScreen();
    }
}

static int Size(int width, int height, int *pickWidth, int *pickHeight)
{
    Layout window = { LAYOUT_TRUE, g_size, g_layout.square };
    int x;
    int y;

    LayoutArea(&window, width, height, &x, &y, pickWidth, pickHeight);
    return 1;
}

static int Area(int width, int height, SDL_Rect *area)
{
    LayoutArea(&g_layout, width, height, &area->x, &area->y, &area->w, &area->h);
    g_area = *area;
    return 1;
}

/* At a scale that is not whole, sharp pixels would differ in size. So the picture is first enlarged to the next whole
 * multiple, and that is made smaller with smooth edges. */
static int Paint(SDL_Texture *picture, const SDL_Rect *area)
{
    int width = (area->w + PICTURE_WIDTH - 1) / PICTURE_WIDTH * PICTURE_WIDTH;
    int height = (area->h + PICTURE_ROWS - 1) / PICTURE_ROWS * PICTURE_ROWS;

    SDL_SetTextureScaleMode(picture, g_smooth ? SDL_ScaleModeLinear : SDL_ScaleModeNearest);
    if (g_smooth || (width == area->w && height == area->h)) {
        return 0;
    }
    if (g_enlarged == NULL || width != g_enlargedWidth || height != g_enlargedHeight) {
        SDL_DestroyTexture(g_enlarged);
        g_enlarged = SDL_CreateTexture(g_renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, width, height);
        g_enlargedWidth = width;
        g_enlargedHeight = height;
        SDL_SetTextureScaleMode(g_enlarged, SDL_ScaleModeLinear);
    }
    if (SDL_SetRenderTarget(g_renderer, g_enlarged) != 0) {
        return 0;
    }
    SDL_RenderCopy(g_renderer, picture, NULL, NULL);
    SDL_SetRenderTarget(g_renderer, NULL);
    SDL_RenderCopy(g_renderer, g_enlarged, NULL, area);
    return 1;
}

/* A line of choices 0, 1, 2 and so on. Returns whether one was clicked. */
static bool Choice(const char *label, int *value, const char *const *names, int count)
{
    bool clicked = false;

    ImGui::PushID(label);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    for (int i = 0; i < count; i++) {
        ImGui::SameLine(i == 0 ? ImGui::GetFontSize() * 7.0f : 0.0f);
        clicked = ImGui::RadioButton(names[i], value, i) || clicked;
    }
    ImGui::PopID();
    return clicked;
}

/* The choice of a multiple of the picture, from the largest that fits (0) up to largest. */
static bool Multiple(const char *label, int *value, int largest)
{
    char text[16];
    bool clicked = false;

    ImGui::PushID(label);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    ImGui::SameLine(ImGui::GetFontSize() * 7.0f);
    clicked = ImGui::RadioButton("Largest", value, 0);
    for (int i = 1; i <= largest; i++) {
        SDL_snprintf(text, sizeof text, "%dx", i);
        ImGui::SameLine();
        clicked = ImGui::RadioButton(text, value, i) || clicked;
    }
    ImGui::PopID();
    return clicked;
}

/* The largest multiple of the picture that has room in this many pixels. */
static int Room(int width, int height)
{
    Layout largest = { LAYOUT_TRUE, 0, g_layout.square };
    int x;
    int y;
    int w;
    int h;

    LayoutArea(&largest, width, height, &x, &y, &w, &h);
    return SDL_min(w / PICTURE_WIDTH, LAYOUT_LARGEST_MULTIPLE);
}

static void Menu(void)
{
    static const char *const screens[] = { "Window", "Full screen" };
    static const char *const scalings[] = { "True to size", "Fit", "Fill", "Stretch" };
    static const char *const scalingTexts[] = {
        "Whole multiples of the game's picture.",
        "As large as the window allows. The whole picture is visible, in its own shape.",
        "The whole window, in the shape of the picture. Two of its sides are cut off.",
        "The whole window. The picture takes the shape of the window.",
    };
    static const char *const shapes[] = { "4:3, as in 1995", "Square pixels" };
    static const char *const pixels[] = { "Sharp", "Smooth" };
    SDL_Rect usable = { 0, 0, 0, 0 };
    int unitsWidth;
    int unitsHeight;
    int width;
    int height;

    SDL_GetWindowSize(g_window, &unitsWidth, &unitsHeight);
    SDL_GetRendererOutputSize(g_renderer, &width, &height);
    SDL_GetDisplayUsableBounds(SDL_GetWindowDisplayIndex(g_window), &usable);

    if (Choice("Screen", &g_fullScreen, screens, 2)) {
        SetFullScreen();
    }
    ImGui::BeginDisabled(g_fullScreen);
    if (Multiple("Window size", &g_size, Room(usable.w * width / unitsWidth, usable.h * height / unitsHeight))) {
        PlatformFitWindow();
    }
    ImGui::EndDisabled();
    ImGui::Separator();
    Choice("Scaling", &g_layout.scaling, scalings, 4);
    ImGui::TextDisabled("%s", scalingTexts[g_layout.scaling]);
    ImGui::BeginDisabled(g_layout.scaling != LAYOUT_TRUE);
    Multiple("Multiple", &g_layout.multiple, Room(width, height));
    ImGui::EndDisabled();
    ImGui::BeginDisabled(g_layout.scaling == LAYOUT_STRETCH);
    if (Choice("Shape", &g_layout.square, shapes, 2)) {
        PlatformFitWindow();
    }
    ImGui::EndDisabled();
    Choice("Pixels", &g_smooth, pixels, 2);
    ImGui::Separator();
    ImGui::TextDisabled("Picture %d x %d, window %d x %d pixels", g_area.w, g_area.h, width, height);
}

extern const Mod g_displayMod = { "Window", Settings, Start, NULL, Size, Area, Paint, NULL, Menu };
