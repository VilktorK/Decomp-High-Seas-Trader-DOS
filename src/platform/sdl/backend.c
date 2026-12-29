/* SDL2 backend of the portable platform: the window, input, sound, time, and the PlatformPoll and
 * PlatformRetrace of vga.h. Nothing here is a copy of the original; it follows platform.h and vga.h.
 *
 * Picture. The 320 by 200 pixels of the game fill a 4:3 frame of 320 by 240, as the VGA picture filled
 * a 4:3 monitor (each row becomes 1.2 rows). The frame is scaled by the largest whole number that fits
 * the window, with black borders around it, and sampled nearest-neighbour, so each game pixel stays a
 * sharp block. The window starts at the largest whole scale that fits 90 % of the monitor, and it can
 * be resized. The mods (mods.h) can draw the picture in another way and take events.
 *
 * Units. A desktop with scaling measures a window in units that are more than one pixel. The picture is
 * always drawn in the pixels of the monitor; only the mouse and the size of the window are in units.
 *
 * Time. The clock and the retrace run on the real clock from PlatformStart. A frame lasts 1/70 s.
 * Its retrace starts at the 70 Hz tick and lasts 1.2 ms (vga.h). A new picture is shown at each
 * tick, from PlatformPoll, so the picture changes 70 times a second.
 *
 * Keys follow getch. A printable key is its ASCII code, from SDL's text input, so shift and the
 * keyboard layout apply. Enter, Backspace, Tab, Escape and Ctrl+letter are their control codes.
 * An extended key (arrows, function keys, Home, and so on) is two events: 0, then its PC scan code.
 *
 * Mouse. The pointer is in the 320 by 200 pixels of the picture; a point in the border is clamped
 * to the nearest picture pixel.
 *
 * Audio. PlatformStartAudio opens one stereo 16-bit device at the given rate. SDL calls fill on its
 * audio thread; PlatformLockAudio holds that thread off until PlatformUnlockAudio.
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "SDL.h"

#include "hw.h"
#include "mods.h"
#include "platform.h"
#include "vga.h"

#define PICTURE_WIDTH 320
#define PICTURE_ROWS 200
#define FRAME_WIDTH 320
#define FRAME_HEIGHT 240
#define FRAMES_PER_SECOND 70
/* Time in units of 1/70 ns: one frame of 1/70 s is UNITS_PER_FRAME units, and its retrace is the last
 * RETRACE_UNITS of it (1.2 ms of the 14.286 ms frame: 84000000 / 1000000000 of a frame).
 */
#define UNITS_PER_FRAME 1000000000ull
#define RETRACE_UNITS 84000000ull
#define NANOSECONDS_PER_MS 1000000ull
#define EVENT_QUEUE_SIZE 512
#define AUDIO_FRAMES 512
/* Nanoseconds of tick n of the 18.2 Hz timer (the PIT's 1193182 Hz divided by 65536). */
#define TICK_NANOSECONDS(n) ((n) * 65536000000000ull / 1193182u)
/* How late a pass of a paced loop may come and still be made up: 20 ms. */
#define PACE_KEPT (20 * NANOSECONDS_PER_MS)
/* A stall longer than this many ticks drops the rest, as a masked interrupt line does. */
#define TICKS_KEPT 4

/* PC scan codes that getch returns after a 0 for an extended key. */
enum {
    SCAN_BACKTAB = 0x0F,
    SCAN_F1 = 0x3B,
    SCAN_HOME = 0x47,
    SCAN_UP = 0x48,
    SCAN_PAGE_UP = 0x49,
    SCAN_LEFT = 0x4B,
    SCAN_KEYPAD_5 = 0x4C,
    SCAN_RIGHT = 0x4D,
    SCAN_END = 0x4F,
    SCAN_DOWN = 0x50,
    SCAN_PAGE_DOWN = 0x51,
    SCAN_INSERT = 0x52,
    SCAN_DELETE = 0x53,
    SCAN_F11 = 0x85,
    SCAN_F12 = 0x86
};

/* Button bits: the two of platform.h, and the middle button as int 33h gives it (bit 2). */
#define BUTTON_MIDDLE 4

static int g_started;
static int g_inPoll;
static Uint64 g_startCounter;
static Uint64 g_lastPumpNs;
static Uint64 g_shownFrame;
static Uint64 g_ticks;
static Uint64 g_paceNs;

static SDL_Window *g_window;
static SDL_Renderer *g_renderer;
static SDL_Texture *g_texture;
static Uint32 g_colors[256];
static Uint32 g_argb[PICTURE_WIDTH * PICTURE_ROWS];
static unsigned char g_picture[PICTURE_WIDTH * PICTURE_ROWS];

/* The window at the last picture: its size in units and in pixels, and the place of the picture in pixels. */
static int g_unitsWidth;
static int g_unitsHeight;
static int g_pixelsWidth;
static int g_pixelsHeight;
static SDL_Rect g_area;
/* The size in units that FitSize gave the window, and the pixels in a unit then. */
static int g_fitWidth;
static int g_fitHeight;
static double g_fitRatio;
static int g_fitAgain;

static PlatformEvent g_queue[EVENT_QUEUE_SIZE];
static int g_queueHead;
static int g_queueCount;
static int g_pointerX;
static int g_pointerY;
static int g_buttons;

static SDL_AudioDeviceID g_audioDevice;
static void (*g_fill)(short *frames, int count);

/* ---- time */

/* Nanoseconds since PlatformStart, from the performance counter. */
static Uint64 ElapsedNanoseconds(void)
{
    Uint64 frequency = SDL_GetPerformanceFrequency();
    Uint64 ticks = SDL_GetPerformanceCounter() - g_startCounter;

    return (ticks / frequency) * 1000000000ull + (ticks % frequency) * 1000000000ull / frequency;
}

/* The frame's position, from time in units (70 for each nanosecond). It is in the retrace while the
 * position in the frame is in the last RETRACE_UNITS. */
static int InRetrace(Uint64 units)
{
    return units % UNITS_PER_FRAME >= UNITS_PER_FRAME - RETRACE_UNITS;
}

/* The frame number. It changes at the start of each retrace, which is the 70 Hz tick. */
static Uint64 FrameNumber(Uint64 units)
{
    return (units + RETRACE_UNITS) / UNITS_PER_FRAME;
}

/* ---- picture */

/* One colour component of the VGA DAC (6 bits) as 8 bits: 0 to 63 becomes 0 to 255. */
static Uint32 DacComponent(unsigned int value)
{
    value &= 63;
    return (value << 2) | (value >> 4);
}

Uint32 PlatformColor(const unsigned char *rgb)
{
    return 0xFF000000u | (DacComponent(rgb[0]) << 16) | (DacComponent(rgb[1]) << 8) | DacComponent(rgb[2]);
}

/* ---- input */

static void QueueEvent(const PlatformEvent *event)
{
    if (g_queueCount == EVENT_QUEUE_SIZE) {
        /* The game has not polled for a long time. Keep the newest quit request, drop the rest. */
        if (event->kind == PLATFORM_EVENT_QUIT) {
            g_queue[(g_queueHead + g_queueCount - 1) % EVENT_QUEUE_SIZE] = *event;
        }
        return;
    }
    g_queue[(g_queueHead + g_queueCount) % EVENT_QUEUE_SIZE] = *event;
    g_queueCount++;
}

static void QueueKindEvent(int kind, int x, int y, int buttons, int key)
{
    PlatformEvent event;

    event.kind = kind;
    event.x = x;
    event.y = y;
    event.buttons = buttons;
    event.key = key;
    QueueEvent(&event);
}

/* The place of a point among count parts of a length, clamped to the first and the last. */
static int PartAt(double point, int start, int length, int count)
{
    double part = floor((point - start) * count / length);

    return part < 0 ? 0 : part >= count ? count - 1 : (int)part;
}

/* The middle of a unit of the window, as the mouse events give it, as a point of the picture. A point outside the picture
 * gives the nearest one inside. */
static void WindowToPicture(int x, int y, int *pictureX, int *pictureY)
{
    *pictureX = PartAt((x + 0.5) * g_pixelsWidth / g_unitsWidth, g_area.x, g_area.w, PICTURE_WIDTH);
    *pictureY = PartAt((y + 0.5) * g_pixelsHeight / g_unitsHeight, g_area.y, g_area.h, PICTURE_ROWS);
}

static int ButtonBit(Uint8 button)
{
    switch (button) {
    case SDL_BUTTON_LEFT:
        return PLATFORM_BUTTON_LEFT;
    case SDL_BUTTON_RIGHT:
        return PLATFORM_BUTTON_RIGHT;
    case SDL_BUTTON_MIDDLE:
        return BUTTON_MIDDLE;
    default:
        return 0;
    }
}

/* Keypad keys that SDL reports as text: the digits when NumLock is on, and the operators always. */
static int IsKeypadNumberKey(SDL_Scancode scan)
{
    return (scan >= SDL_SCANCODE_KP_1 && scan <= SDL_SCANCODE_KP_0) || scan == SDL_SCANCODE_KP_PERIOD;
}

static int IsKeypadOperatorKey(SDL_Scancode scan)
{
    return scan == SDL_SCANCODE_KP_DIVIDE || scan == SDL_SCANCODE_KP_MULTIPLY ||
           scan == SDL_SCANCODE_KP_MINUS || scan == SDL_SCANCODE_KP_PLUS || scan == SDL_SCANCODE_KP_EQUALS;
}

/* The PC scan code of an extended key, or 0. Keypad keys give the code of their non-NumLock function;
 * TranslateKeyDown has already dropped the keypad digits that come as text. */
static int ExtendedScanCode(SDL_Scancode scan)
{
    if (scan >= SDL_SCANCODE_F1 && scan <= SDL_SCANCODE_F10) {
        return SCAN_F1 + (scan - SDL_SCANCODE_F1);
    }
    switch (scan) {
    case SDL_SCANCODE_F11:
        return SCAN_F11;
    case SDL_SCANCODE_F12:
        return SCAN_F12;
    case SDL_SCANCODE_HOME:
    case SDL_SCANCODE_KP_7:
        return SCAN_HOME;
    case SDL_SCANCODE_UP:
    case SDL_SCANCODE_KP_8:
        return SCAN_UP;
    case SDL_SCANCODE_PAGEUP:
    case SDL_SCANCODE_KP_9:
        return SCAN_PAGE_UP;
    case SDL_SCANCODE_LEFT:
    case SDL_SCANCODE_KP_4:
        return SCAN_LEFT;
    case SDL_SCANCODE_KP_5:
        return SCAN_KEYPAD_5;
    case SDL_SCANCODE_RIGHT:
    case SDL_SCANCODE_KP_6:
        return SCAN_RIGHT;
    case SDL_SCANCODE_END:
    case SDL_SCANCODE_KP_1:
        return SCAN_END;
    case SDL_SCANCODE_DOWN:
    case SDL_SCANCODE_KP_2:
        return SCAN_DOWN;
    case SDL_SCANCODE_PAGEDOWN:
    case SDL_SCANCODE_KP_3:
        return SCAN_PAGE_DOWN;
    case SDL_SCANCODE_INSERT:
    case SDL_SCANCODE_KP_0:
        return SCAN_INSERT;
    case SDL_SCANCODE_DELETE:
    case SDL_SCANCODE_KP_PERIOD:
        return SCAN_DELETE;
    default:
        return 0;
    }
}

/* Writes the getch codes of a key press into codes (at most 2) and returns how many: 0 for a key that
 * SDL's text event reports, 1 for a control code, 2 for an extended key (0 and the scan code). */
static int TranslateKeyDown(const SDL_KeyboardEvent *key, int *codes)
{
    SDL_Scancode scan = key->keysym.scancode;
    SDL_Keycode sym = key->keysym.sym;
    int mod = key->keysym.mod;
    int scanCode;

    if (IsKeypadOperatorKey(scan) || (IsKeypadNumberKey(scan) && (mod & KMOD_NUM))) {
        return 0;
    }
    switch (sym) {
    case SDLK_RETURN:
    case SDLK_KP_ENTER:
        codes[0] = 13;
        return 1;
    case SDLK_BACKSPACE:
        codes[0] = 8;
        return 1;
    case SDLK_ESCAPE:
        codes[0] = 27;
        return 1;
    case SDLK_TAB:
        if (mod & KMOD_SHIFT) {
            codes[0] = 0;
            codes[1] = SCAN_BACKTAB;
            return 2;
        }
        codes[0] = 9;
        return 1;
    default:
        break;
    }
    if ((mod & KMOD_CTRL) && sym >= 'a' && sym <= 'z') {
        codes[0] = sym - 'a' + 1;
        return 1;
    }
    scanCode = ExtendedScanCode(scan);
    if (scanCode) {
        codes[0] = 0;
        codes[1] = scanCode;
        return 2;
    }
    return 0;
}

static void TranslateText(const SDL_TextInputEvent *text)
{
    int i;

    for (i = 0; i < SDL_TEXTINPUTEVENT_TEXT_SIZE && text->text[i] != '\0'; i++) {
        unsigned char c = (unsigned char)text->text[i];

        if (c >= 32 && c < 127) {
            QueueKindEvent(PLATFORM_EVENT_KEY, 0, 0, 0, c);
        }
    }
}

static void TranslateSdlEvent(const SDL_Event *sdl)
{
    int codes[2];
    int count;
    int i;

    if (ModsEvent(sdl)) {
        return;
    }
    switch (sdl->type) {
    case SDL_QUIT:
        QueueKindEvent(PLATFORM_EVENT_QUIT, 0, 0, 0, 0);
        break;
    case SDL_WINDOWEVENT:
        if (sdl->window.event == SDL_WINDOWEVENT_CLOSE) {
            QueueKindEvent(PLATFORM_EVENT_QUIT, 0, 0, 0, 0);
        } else if (sdl->window.event == SDL_WINDOWEVENT_FOCUS_LOST && g_buttons != 0) {
            /* A button released outside the window does not reach us: the buttons are up. */
            g_buttons = 0;
            QueueKindEvent(PLATFORM_EVENT_BUTTON, g_pointerX, g_pointerY, g_buttons, 0);
        }
        break;
    case SDL_MOUSEMOTION:
        WindowToPicture(sdl->motion.x, sdl->motion.y, &g_pointerX, &g_pointerY);
        QueueKindEvent(PLATFORM_EVENT_MOVE, g_pointerX, g_pointerY, g_buttons, 0);
        break;
    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP: {
        int bit = ButtonBit(sdl->button.button);

        if (bit == 0) {
            break;
        }
        if (sdl->type == SDL_MOUSEBUTTONDOWN) {
            g_buttons |= bit;
        } else {
            g_buttons &= ~bit;
        }
        WindowToPicture(sdl->button.x, sdl->button.y, &g_pointerX, &g_pointerY);
        QueueKindEvent(PLATFORM_EVENT_BUTTON, g_pointerX, g_pointerY, g_buttons, 0);
        break;
    }
    case SDL_KEYDOWN:
        count = TranslateKeyDown(&sdl->key, codes);
        for (i = 0; i < count; i++) {
            QueueKindEvent(PLATFORM_EVENT_KEY, 0, 0, 0, codes[i]);
        }
        break;
    case SDL_TEXTINPUT:
        TranslateText(&sdl->text);
        break;
    default:
        break;
    }
}

/* Takes every SDL event that is waiting into the queue. */
static void PumpSdl(void)
{
    SDL_Event sdl;

    while (SDL_PollEvent(&sdl)) {
        TranslateSdlEvent(&sdl);
    }
}

/* ---- window */

static void ReportFailure(const char *what)
{
    fprintf(stderr, "platform: %s failed: %s\n", what, SDL_GetError());
}

/* The largest whole scale at which the frame fits this many pixels, at least 1. */
static int LargestScale(double width, double height)
{
    int scale = (int)SDL_min(width / FRAME_WIDTH, height / FRAME_HEIGHT);

    return scale < 1 ? 1 : scale;
}

/* The place of the picture in a window of this many pixels: the largest whole scale that fits, in the middle. */
static void PictureArea(int width, int height, SDL_Rect *area)
{
    int scale = LargestScale(width, height);

    area->w = FRAME_WIDTH * scale;
    area->h = FRAME_HEIGHT * scale;
    area->x = (width - area->w) / 2;
    area->y = (height - area->h) / 2;
}

static void MeasureWindow(void)
{
    SDL_GetWindowSize(g_window, &g_unitsWidth, &g_unitsHeight);
    SDL_GetRendererOutputSize(g_renderer, &g_pixelsWidth, &g_pixelsHeight);
    if (!ModsArea(g_pixelsWidth, g_pixelsHeight, &g_area)) {
        PictureArea(g_pixelsWidth, g_pixelsHeight, &g_area);
    }
}

/* The size of the window in units, for a monitor with this many pixels in a unit: the largest whole scale of the picture that
 * fits 90 % of the monitor, or what a mod wants. It is rounded up to whole units, so that no pixel of it is missing. */
static void FitSize(int display, double ratio)
{
    SDL_Rect usable = { 0, 0, 0, 0 };
    int width;
    int height;

    SDL_GetDisplayUsableBounds(display, &usable);
    width = (int)(usable.w * ratio * 0.9);
    height = (int)(usable.h * ratio * 0.9);
    if (!ModsWindowSize(width, height, &width, &height)) {
        int scale = LargestScale(width, height);

        width = FRAME_WIDTH * scale;
        height = FRAME_HEIGHT * scale;
    }
    g_fitRatio = ratio;
    g_fitWidth = (int)ceil(width / ratio);
    g_fitHeight = (int)ceil(height / ratio);
}

void PlatformFitWindow(void)
{
    g_fitAgain = 1;
}

/* Sizes the window again when a mod asks for it, and when the pixels in a unit change while the window still has the size of
 * FitSize: it went to another monitor, or Wayland told the scaling of the desktop, which it does only after the first
 * picture. The desktop can still answer with an older size then, so the size is kept for the first second. */
static void KeepFit(void)
{
    double ratio = (double)g_pixelsWidth / g_unitsWidth;

    if (SDL_GetWindowFlags(g_window) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED)) {
        return;
    }
    if (g_fitAgain || (ratio != g_fitRatio && g_unitsWidth == g_fitWidth && g_unitsHeight == g_fitHeight)) {
        FitSize(SDL_GetWindowDisplayIndex(g_window), ratio);
        if (g_unitsWidth != g_fitWidth || g_unitsHeight != g_fitHeight) {
            SDL_SetWindowSize(g_window, g_fitWidth, g_fitHeight);
        }
    }
    g_fitAgain = g_shownFrame < FRAMES_PER_SECOND;
}

static void CloseWindow(void)
{
    if (g_texture) {
        SDL_DestroyTexture(g_texture);
        g_texture = NULL;
    }
    if (g_renderer) {
        SDL_DestroyRenderer(g_renderer);
        g_renderer = NULL;
    }
    if (g_window) {
        SDL_DestroyWindow(g_window);
        g_window = NULL;
    }
}

/* ---- audio */

static void AudioCallback(void *userData, Uint8 *stream, int length)
{
    (void)userData;
    if (g_fill) {
        g_fill((short *)(void *)stream, length / 4);
    } else {
        memset(stream, 0, (size_t)length);
    }
}

static void CloseAudio(void)
{
    if (g_audioDevice) {
        SDL_CloseAudioDevice(g_audioDevice);
        g_audioDevice = 0;
    }
    g_fill = NULL;
}

/* ---- platform.h */

int PlatformStart(int argc, char **argv)
{
    if (g_started) {
        return 1;
    }
    g_startCounter = SDL_GetPerformanceCounter();
    /* Windows then gives the pixels of the monitor, and units as the other systems have them. */
    SDL_SetHint(SDL_HINT_WINDOWS_DPI_SCALING, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        ReportFailure("SDL_Init");
        return 0;
    }
    /* The hint must be set before the texture is made. */
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
    FitSize(0, 1.0);
    g_window = SDL_CreateWindow("High Seas Trader", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                g_fitWidth, g_fitHeight, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (g_window) {
        g_renderer = SDL_CreateRenderer(g_window, -1, 0);
    }
    if (g_renderer) {
        SDL_SetRenderDrawColor(g_renderer, 0, 0, 0, 255); /* the border around the picture */
        g_texture = SDL_CreateTexture(g_renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                      PICTURE_WIDTH, PICTURE_ROWS);
    }
    if (!g_texture) {
        ReportFailure("window");
        CloseWindow();
        SDL_Quit();
        return 0;
    }
    ModsStart(g_window, g_renderer, argc, argv);
    MeasureWindow();
    SDL_StartTextInput();
    g_queueHead = 0;
    g_queueCount = 0;
    g_pointerX = 0;
    g_pointerY = 0;
    g_buttons = 0;
    g_lastPumpNs = 0;
    g_ticks = 0;
    g_paceNs = 0;
    g_shownFrame = ~(Uint64)0;
    g_fitAgain = 1;
    g_started = 1;
    return 1;
}

void PlatformStop(void)
{
    if (!g_started) {
        return;
    }
    ModsStop();
    CloseAudio();
    CloseWindow();
    SDL_Quit();
    g_started = 0;
    g_queueCount = 0;
}

void PlatformShow(const unsigned char *pixels, const unsigned char *palette)
{
    int i;

    if (!g_renderer) {
        return;
    }
    memcpy(g_picture, pixels, sizeof g_picture);
    ModsPicture(g_picture, palette);
    for (i = 0; i < 256; i++) {
        g_colors[i] = PlatformColor(palette + 3 * i);
    }
    for (i = 0; i < PICTURE_WIDTH * PICTURE_ROWS; i++) {
        g_argb[i] = g_colors[g_picture[i]];
    }
    SDL_UpdateTexture(g_texture, NULL, g_argb, PICTURE_WIDTH * (int)sizeof(Uint32));
    MeasureWindow();
    KeepFit();
    SDL_RenderClear(g_renderer);
    if (!ModsPaint(g_texture, &g_area, palette)) {
        SDL_RenderCopy(g_renderer, g_texture, NULL, &g_area);
    }
    SDL_RenderPresent(g_renderer);
}

int PlatformPollEvent(PlatformEvent *event)
{
    Uint64 now;

    if (!g_started) {
        return 0;
    }
    if (g_queueCount == 0) {
        /* SDL is asked at most once a millisecond: a game that polls in a tight loop stays cheap. */
        now = ElapsedNanoseconds();
        if (now - g_lastPumpNs < NANOSECONDS_PER_MS) {
            return 0;
        }
        g_lastPumpNs = now;
        PumpSdl();
        if (g_queueCount == 0) {
            return 0;
        }
    }
    *event = g_queue[g_queueHead];
    g_queueHead = (g_queueHead + 1) % EVENT_QUEUE_SIZE;
    g_queueCount--;
    return 1;
}

unsigned PlatformMilliseconds(void)
{
    return (unsigned)(ElapsedNanoseconds() / NANOSECONDS_PER_MS);
}

void PlatformWait(unsigned milliseconds)
{
    Uint64 until = ElapsedNanoseconds() + (Uint64)milliseconds * NANOSECONDS_PER_MS;

    for (;;) {
        PlatformPoll();
        if (ElapsedNanoseconds() >= until) {
            break;
        }
        SDL_Delay(1);
    }
    g_paceNs += (Uint64)milliseconds * NANOSECONDS_PER_MS; /* the pass of PlatformPace is this much longer */
}

/* The pass ends this long after the last one should have ended, so that the time that SDL_Delay sleeps too long is made
 * up by the next passes. A pass that comes later than PACE_KEPT took longer itself, and that is not made up. */
void PlatformPace(unsigned int microseconds, int polls)
{
    Uint64 until = g_paceNs + (Uint64)microseconds * 1000ull;
    Uint64 now;

    (void)polls; /* they take no time of their own here */
    PlatformPoll();
    while ((now = ElapsedNanoseconds()) < until) {
        SDL_Delay(1);
        PlatformPoll();
    }
    g_paceNs = now - until < PACE_KEPT ? until : now;
}

int PlatformStartAudio(int rate, void (*fill)(short *frames, int count))
{
    SDL_AudioSpec want;
    SDL_AudioSpec have;

    if (rate <= 0 || fill == NULL) {
        return 0;
    }
    CloseAudio();
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        ReportFailure("SDL_InitSubSystem(audio)");
        return 0;
    }
    memset(&want, 0, sizeof want);
    want.freq = rate;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = AUDIO_FRAMES;
    want.callback = AudioCallback;
    g_fill = fill;
    /* allowed_changes 0: the device takes the format asked for, SDL converts to what it has. */
    g_audioDevice = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (g_audioDevice == 0) {
        ReportFailure("SDL_OpenAudioDevice");
        g_fill = NULL;
        return 0;
    }
    SDL_PauseAudioDevice(g_audioDevice, 0);
    return 1;
}

void PlatformLockAudio(void)
{
    if (g_audioDevice) {
        SDL_LockAudioDevice(g_audioDevice);
    }
}

void PlatformUnlockAudio(void)
{
    if (g_audioDevice) {
        SDL_UnlockAudioDevice(g_audioDevice);
    }
}

/* ---- vga.h */

void PlatformPoll(void)
{
    PlatformEvent event;
    Uint64 frame;

    if (!g_started || g_inPoll) {
        return;
    }
    g_inPoll = 1;
    /* The handler reads the retrace port; g_inPoll keeps the polls it makes from nesting. */
    while (TICK_NANOSECONDS(g_ticks + 1) <= ElapsedNanoseconds()) {
        g_ticks++;
        if (ElapsedNanoseconds() < TICK_NANOSECONDS(g_ticks + TICKS_KEPT))
            VgaTimerTick();
    }
    while (PlatformPollEvent(&event)) {
        VgaInputEvent(&event);
    }
    frame = FrameNumber(ElapsedNanoseconds() * FRAMES_PER_SECOND);
    if (frame != g_shownFrame) {
        g_shownFrame = frame;
        PlatformShow(VGA_MEMORY, VgaPalette());
    }
    g_inPoll = 0;
}

int PlatformRetrace(void)
{
    Uint64 entry = ElapsedNanoseconds() * FRAMES_PER_SECOND;
    int inRetrace = InRetrace(entry);
    Uint64 exit;

    PlatformPoll();
    exit = ElapsedNanoseconds() * FRAMES_PER_SECOND;
    /* A tick that came during this call counts as well: the event and picture work of PlatformPoll can
     * take longer than the 1.2 ms of the retrace, and a wait loop calls again only after it. Every tick
     * falls inside one call of a loop that waits, so no retrace is missed. */
    return inRetrace || FrameNumber(exit) != FrameNumber(entry);
}
