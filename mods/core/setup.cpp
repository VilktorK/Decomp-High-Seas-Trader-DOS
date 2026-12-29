/* ModsAskFolder: the first start, when the game does not know where the files of the original are. */
#include "mods.h"

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_sdl2.h"

#include "core/core.h"

static const char g_title[] = "Where is your copy of High Seas Trader?";
static const char g_text[] = "This program needs the files of the original game. Drop the folder of your installed copy on this "
                             "window, or enter its path. Saved games go into that folder too.";
static const ImVec4 g_problemColor(1.0f, 0.6f, 0.3f, 1.0f);

/* Draws the screen, with the keys in the field at first. True when the player wants to play from the folder. */
static bool DrawScreen(bool first, const char *problem, char *folder, int size)
{
    const ImGuiViewport *window = ImGui::GetMainViewport();
    const float width = SDL_min(window->Size.x * 0.9f, ImGui::GetFontSize() * 36.0f);
    bool play;

    ImGui::SetNextWindowPos(window->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(width, 0.0f));
    ImGui::Begin(g_title, NULL, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
    ImGui::TextWrapped("%s", g_text);
    ImGui::Spacing();
    if (first) {
        ImGui::SetKeyboardFocusHere();
    }
    ImGui::SetNextItemWidth(-ImGui::GetFontSize() * 5.0f);
    play = ImGui::InputText("##folder", folder, (size_t)size, ImGuiInputTextFlags_EnterReturnsTrue |
                            ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_ElideLeft);
    ImGui::SameLine();
    play = ImGui::Button("Play", ImVec2(-1.0f, 0.0f)) || play;
    if (problem != NULL) {
        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Text, g_problemColor);
        ImGui::TextWrapped("%s", problem);
        ImGui::PopStyleColor();
    }
    ImGui::End();
    return play && folder[0] != '\0';
}

int ModsAskFolder(const char *problem, char *folder, int size)
{
    SDL_Event event;
    bool first = true;
    bool play = false;

    ImGui::ClearActiveID(); /* the field takes the text of folder, which it does not while it has the keys */
    while (!play) {
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) {
                return 0;
            }
            if (event.type == SDL_DROPFILE) {
                SDL_strlcpy(folder, event.drop.file, (size_t)size);
                SDL_free(event.drop.file);
                return 1;
            }
        }
        SDL_RenderClear(g_renderer);
        BeginDrawing();
        play = DrawScreen(first, problem, folder, size);
        first = false;
        EndDrawing();
        SDL_RenderPresent(g_renderer);
        SDL_Delay(10);
    }
    return 1;
}
