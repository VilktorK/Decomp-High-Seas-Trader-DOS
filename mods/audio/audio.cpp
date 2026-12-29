/* The Audio menu: who plays the music, the SoundFont, and the volumes. */
#include "imgui.h"

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include "audio/synth.h"
#include "core/mod.h"
#include "core/settings.h"
#include "mods.h"
extern "C" {
#include "platform.h"
#include "sound/sound.h"
}

enum { MUSIC_CARD, MUSIC_SOUNDFONT };

static int g_music = MUSIC_CARD;
static char g_file[1024];           /* the path of the SoundFont, empty when none was chosen */
static SoundFont *g_font;           /* of g_file, once it was read */
static std::string g_problem;

static std::string g_folder;        /* the folder that the menu lists */
static std::vector<std::string> g_list;

static std::string FileName(const std::string &path)
{
    return std::filesystem::u8path(path).filename().u8string();
}

/* The .sf2 files of the folder, in the order of their names. */
static void ReadFolder(void)
{
    std::error_code error;

    g_list.clear();
    for (const auto &entry : std::filesystem::directory_iterator(std::filesystem::u8path(g_folder), error)) {
        if (SDL_strcasecmp(entry.path().extension().u8string().c_str(), ".sf2") == 0) {
            g_list.push_back(entry.path().u8string());
        }
    }
    std::sort(g_list.begin(), g_list.end());
}

/* Gives the music to the card or to the SoundFont. The game goes on meanwhile. */
static void ChoosePlayer(void)
{
    PlatformLockAudio();
    SynthUse(g_music == MUSIC_SOUNDFONT ? g_font : NULL);
    PlatformUnlockAudio();
}

/* Reads a SoundFont and plays with it. When that fails, everything stays as it was. */
static bool Load(const std::string &file)
{
    size_t size = 0;
    void *data = SDL_LoadFile(file.c_str(), &size);
    SoundFont *font = data != NULL && size <= SDL_MAX_SINT32 ? SynthRead(data, (int)size) : NULL;
    SoundFont *old = g_font;

    if (data == NULL) {
        g_problem = "Cannot read " + file + ".";
    } else if (font == NULL || file.size() >= sizeof g_file) {
        g_problem = FileName(file) + " is not a SoundFont 2 file (.sf2).";
        SynthFree(font);
        font = NULL;
    }
    SDL_free(data);
    if (font == NULL) {
        return false;
    }
    g_problem.clear();
    g_font = font;
    g_music = MUSIC_SOUNDFONT;
    SDL_strlcpy(g_file, file.c_str(), sizeof g_file);
    ChoosePlayer();
    SynthFree(old);
    return true;
}

static void Settings(void)
{
    SettingInt("audio.music", &g_music, MUSIC_CARD, MUSIC_SOUNDFONT);
    SettingText("audio.soundfont", g_file, sizeof g_file);
    SettingInt("audio.musicvolume", &g_musicVolume, 0, 200);
    SettingInt("audio.effectsvolume", &g_effectsVolume, 0, 200);
}

static void Start(SDL_Window *, SDL_Renderer *)
{
    char *folder = PlatformUserPath("soundfonts");
    std::error_code error;

    g_folder = folder;
    SDL_free(folder);
    std::filesystem::create_directory(std::filesystem::u8path(g_folder), error);
    if (g_music == MUSIC_SOUNDFONT && !Load(g_file)) {
        g_problem += " The Sound Blaster plays.";
    }
}

static int Drop(const char *file)
{
    Load(file);
    return 1;
}

/* The folder in the file manager of the desktop. */
static void OpenFolder(void)
{
    std::string address = "file://";

    if (g_folder[0] != '/') {
        address += '/';             /* before the drive of Windows */
    }
    for (unsigned char c : g_folder) {
        char code[4];

        if (SDL_isalnum(c) || SDL_strchr("/:-_.~", c) != NULL) {
            address += (char)c;
        } else if (c == '\\') {
            address += '/';
        } else {
            SDL_snprintf(code, sizeof code, "%%%02X", c);
            address += code;
        }
    }
    if (SDL_OpenURL(address.c_str()) != 0) {
        g_problem = "Cannot open " + g_folder + ".";
    }
}

static void VolumeSlider(const char *label, int *volume)
{
    ImGui::PushID(label);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    ImGui::SameLine(ImGui::GetFontSize() * 7.0f);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
    ImGui::SliderInt("##volume", volume, 0, 200, "%d %%", ImGuiSliderFlags_AlwaysClamp);
    ImGui::PopID();
}

static void Menu(void)
{
    if (ImGui::IsWindowAppearing()) {
        ReadFolder();
    }
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Music");
    ImGui::SameLine(ImGui::GetFontSize() * 7.0f);
    if (ImGui::RadioButton("Sound Blaster", &g_music, MUSIC_CARD)) {
        g_problem.clear();
        ChoosePlayer();
    }
    ImGui::SameLine();
    if (ImGui::RadioButton("SoundFont", g_music == MUSIC_SOUNDFONT)) {
        if (g_font != NULL) {
            g_music = MUSIC_SOUNDFONT;
            ChoosePlayer();
        } else if (g_file[0] != '\0' || !g_list.empty()) {
            Load(g_file[0] != '\0' ? g_file : g_list[0]);
        } else {
            g_problem = "There is no SoundFont yet. Put an .sf2 file into the folder, or drop one on this window.";
        }
    }

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("SoundFont");
    ImGui::SameLine(ImGui::GetFontSize() * 7.0f);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
    if (ImGui::BeginCombo("##soundfont", g_file[0] != '\0' ? FileName(g_file).c_str() : "none")) {
        for (const std::string &file : g_list) {
            if (ImGui::Selectable(FileName(file).c_str(), file == g_file)) {
                Load(file);
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    if (ImGui::Button("Open folder")) {
        OpenFolder();
    }
    ImGui::TextDisabled("You can also drop an .sf2 file on this window at any time.");
    if (!g_problem.empty()) {
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * 30.0f);
        ImGui::TextUnformatted(g_problem.c_str());
        ImGui::PopTextWrapPos();
    }
    VolumeSlider("Music volume", &g_musicVolume);
    VolumeSlider("Effects volume", &g_effectsVolume);
}

extern const Mod g_audioMod = { "Audio", Settings, Start, NULL, NULL, NULL, NULL, NULL, Menu, Drop };
