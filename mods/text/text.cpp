/* The Rendering menu: the letters of the game drawn with real fonts at the resolution of the window.
 *
 * Before a picture is shown, the letters that stand in it are taken out (RunsFind), and the same letters are drawn on it with
 * Dear ImGui. A line keeps the place and the length that it had, so columns, boxes and centred lines stay right.
 */
#include "imgui.h"

#include <string.h>

#include "core/mod.h"
#include "core/settings.h"
#include "mods.h"
#include "text/hook.h"
#include "text/runs.h"

#define INK_STEPS 63.0f /* a colour of the VGA palette goes from 0 to 63 */
/* A line that is shorter in the new font gets wider letters and then gaps between them, up to these limits. */
#define WIDEST 1.15f
#define LARGEST_GAP 0.05f /* of the size of the font */

enum { LETTERING_OLD, LETTERING_PLAIN };

extern "C" const unsigned char g_oldFont[];
extern "C" const int g_oldFontSize;

static int g_on = 1;
static int g_lettering = LETTERING_OLD;
static int g_percent = 100;

static SDL_Renderer *g_renderer;
static SDL_Texture *g_cover;                    /* what lies above the letters: the pointer, and what covers a part of one */
static ImFont *g_fonts[2];                      /* by lettering */
static float g_capital[2];                      /* the height of its capital letters, for a font of size 1 */

static const Run *g_found[RUNS_KEPT];
static int g_foundCount;
static unsigned char g_before[PICTURE_SIZE];    /* the picture with its letters and the pointer */
static unsigned char g_over[PICTURE_SIZE];
static unsigned char g_pointer[PICTURE_SIZE];

static void Settings(void)
{
    SettingInt("text.on", &g_on, 0, 1);
    SettingInt("text.lettering", &g_lettering, LETTERING_OLD, LETTERING_PLAIN);
    SettingInt("text.size", &g_percent, 80, 130);
}

static void Start(SDL_Window *, SDL_Renderer *renderer)
{
    ImFontAtlas *atlas = ImGui::GetIO().Fonts;
    ImFontConfig font;

    g_renderer = renderer;
    font.FontDataOwnedByAtlas = false;
    g_fonts[LETTERING_OLD] = atlas->AddFontFromMemoryTTF((void *)g_oldFont, g_oldFontSize, 0.0f, &font);
    g_fonts[LETTERING_PLAIN] = atlas->Fonts[0]; /* the font of the bar */
    g_cover = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, PICTURE_WIDTH, PICTURE_ROWS);
    SDL_SetTextureBlendMode(g_cover, SDL_BLENDMODE_BLEND);
}

static void Picture(unsigned char *pixels, const unsigned char *)
{
    g_foundCount = 0;
    if (!g_on) {
        return;
    }
    memcpy(g_before, pixels, sizeof g_before);
    if (!PointerLift(pixels, g_pointer)) {
        memset(g_pointer, 0, sizeof g_pointer);
    }
    g_foundCount = RunsFind(pixels, g_found, g_over);
}

static float Brightness(const unsigned char *color)
{
    return 0.30f * color[0] + 0.59f * color[1] + 0.11f * color[2];
}

/* The colour of a run: of the inks of its font the one that differs most from what is below. The others are the soft edges of
 * the original letters. */
static ImU32 RunColor(const Run *run, const unsigned char *palette)
{
    float below = 0.0f;
    float most = -1.0f;
    int count = 0;
    int color = 0;

    for (int i = 0; i < run->count; i++) {
        const Letter *letter = &run->letters[i];

        for (int row = 0; letter->shown && row < run->height; row++) {
            for (int column = 0; column < letter->width; column++) {
                if (letter->ink[row][column] != 0) {
                    below += Brightness(palette + 3 * letter->below[row][column]);
                    count++;
                }
            }
        }
    }
    for (const unsigned short *ink = run->inks; *ink != 0; ink++) {
        float differs = SDL_fabsf(Brightness(palette + 3 * (*ink & 0xFF)) - below / count);

        if (differs > most) {
            most = differs;
            color = *ink & 0xFF;
        }
    }
    palette += 3 * color;
    return ImGui::ColorConvertFloat4ToU32(ImVec4(palette[0] / INK_STEPS, palette[1] / INK_STEPS, palette[2] / INK_STEPS, 1.0f));
}

static float CapitalHeight(int lettering)
{
    if (g_capital[lettering] == 0.0f) {
        const ImFontGlyph *glyph = g_fonts[lettering]->GetFontBaked(100.0f, 1.0f)->FindGlyph('H');

        g_capital[lettering] = (glyph->Y1 - glyph->Y0) / 100.0f;
    }
    return g_capital[lettering];
}

/* Draws the letters of a run that stand in the picture. left and top are the place of the picture, and across and down the size
 * of one of its pixels, all in units of the window. */
static void DrawRun(ImDrawList *list, const Run *run, float left, float top, float across, float down, ImU32 color)
{
    int lettering = run->small ? LETTERING_PLAIN : g_lettering;
    float density = ImGui::GetIO().DisplayFramebufferScale.x;
    float size = (run->base - run->top + 1) * down * g_percent / 100.0f / CapitalHeight(lettering);
    ImFontBaked *font = g_fonts[lettering]->GetFontBaked(size, density);
    float line = SDL_floorf((top + (run->y + run->base + 1) * down) * density + 0.5f) / density - SDL_roundf(font->Ascent);
    const Letter *first = NULL;
    const Letter *last = NULL;
    float length = 0.0f;                        /* of the line in this font */
    float place;                                /* the line in the window, from the first letter to the last */
    float room;
    float stretch;
    float gap = 0.0f;

    for (int i = 0; i < run->count; i++) {
        if (run->letters[i].inkCount > 0) {
            first = first != NULL ? first : &run->letters[i];
            last = &run->letters[i];
        }
    }
    if (first == NULL) {
        return;
    }
    for (const Letter *letter = first; letter <= last; letter++) {
        const ImFontGlyph *glyph = font->FindGlyph(letter->code);

        length += letter == last ? glyph->X1 : glyph->AdvanceX;
        length -= letter == first ? glyph->X0 : 0.0f;
    }
    place = left + first->x * across;
    room = (last->x + last->width - 1 - first->x) * across;
    stretch = SDL_min(room / length, WIDEST);
    if (last > first) {
        gap = SDL_min((room - length * stretch) / (float)(last - first), LARGEST_GAP * size);
    }
    place -= font->FindGlyph(first->code)->X0 * stretch;

    for (const Letter *letter = first; letter <= last; letter++) {
        const ImFontGlyph *glyph = font->FindGlyph(letter->code);

        if (letter->shown && glyph->Visible) {
            list->PrimReserve(6, 4);
            list->PrimRectUV(ImVec2(place + glyph->X0 * stretch, line + glyph->Y0), ImVec2(place + glyph->X1 * stretch, line + glyph->Y1),
                             ImVec2(glyph->U0, glyph->V0), ImVec2(glyph->U1, glyph->V1), color);
        }
        place += glyph->AdvanceX * stretch + gap;
    }
}

static void Over(const SDL_Rect *area, const unsigned char *palette)
{
    static Uint32 cover[PICTURE_SIZE];
    ImDrawList *list = ImGui::GetBackgroundDrawList();
    ImVec2 density = ImGui::GetIO().DisplayFramebufferScale;
    ImVec2 corner(area->x / density.x, area->y / density.y);
    ImVec2 size(area->w / density.x, area->h / density.y);

    for (int i = 0; i < g_foundCount; i++) {
        DrawRun(list, g_found[i], corner.x, corner.y, size.x / PICTURE_WIDTH, size.y / PICTURE_ROWS, RunColor(g_found[i], palette));
    }
    if (!g_on) {
        return;
    }
    for (int i = 0; i < PICTURE_SIZE; i++) {
        cover[i] = g_over[i] || g_pointer[i] ? PlatformColor(palette + 3 * g_before[i]) : 0;
    }
    SDL_UpdateTexture(g_cover, NULL, cover, PICTURE_WIDTH * (int)sizeof cover[0]);
    list->AddImage((ImTextureID)(intptr_t)g_cover, corner, ImVec2(corner.x + size.x, corner.y + size.y));
}

static void Menu(void)
{
    bool on = g_on != 0;

    if (ImGui::Checkbox("Text at the screen's resolution", &on)) {
        g_on = on;
    }
    ImGui::BeginDisabled(!g_on);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Lettering");
    ImGui::SameLine(ImGui::GetFontSize() * 7.0f);
    ImGui::RadioButton("Old style", &g_lettering, LETTERING_OLD);
    ImGui::SameLine();
    ImGui::RadioButton("Plain", &g_lettering, LETTERING_PLAIN);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Text size");
    ImGui::SameLine(ImGui::GetFontSize() * 7.0f);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
    ImGui::SliderInt("##size", &g_percent, 80, 130, "%d %%", ImGuiSliderFlags_AlwaysClamp);
    ImGui::EndDisabled();
}

extern const Mod g_textMod = { "Rendering", Settings, Start, Picture, NULL, NULL, NULL, Over, Menu };
