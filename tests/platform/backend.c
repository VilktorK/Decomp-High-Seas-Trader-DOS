/* LIBS: sdl2 */
/* The test includes the backend, so that its helpers (keys, mouse, colours, retrace) can be checked on
 * their own. The functions of vga.c that the backend calls, and g_vgaMemory, are stubs here. Runs with
 * SDL_VIDEODRIVER=dummy and SDL_AUDIODRIVER=dummy.
 */
#include <stdio.h>
#include <string.h>

#include "../../src/platform/sdl/backend.c"

/* ---- stubs of vga.c */

unsigned char g_vgaMemory[64000];

static unsigned char g_testPalette[768];
static volatile int g_paletteCalls;
static PlatformEvent g_received[64];
static int g_receivedCount;
static int g_failures;

void VgaTimerTick(void)
{
}

void VgaInputEvent(const PlatformEvent *event)
{
    if (g_receivedCount < 64) {
        g_received[g_receivedCount] = *event;
        g_receivedCount++;
    }
}

const unsigned char *VgaPalette(void)
{
    g_paletteCalls++;
    return g_testPalette;
}

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition); \
            g_failures++;                                                       \
        }                                                                       \
    } while (0)

/* ---- helpers */

static SDL_KeyboardEvent MakeKey(SDL_Scancode scan, SDL_Keycode sym, int mod)
{
    SDL_KeyboardEvent key;

    memset(&key, 0, sizeof key);
    key.type = SDL_KEYDOWN;
    key.state = SDL_PRESSED;
    key.keysym.scancode = scan;
    key.keysym.sym = sym;
    key.keysym.mod = (Uint16)mod;
    return key;
}

/* 1 when a key press gives count codes, and the first two are first and second. */
static int KeyGives(SDL_KeyboardEvent key, int count, int first, int second)
{
    int codes[2];
    int got;

    codes[0] = -1;
    codes[1] = -1;
    got = TranslateKeyDown(&key, codes);
    if (got != count) {
        return 0;
    }
    if (count >= 1 && codes[0] != first) {
        return 0;
    }
    if (count >= 2 && codes[1] != second) {
        return 0;
    }
    return 1;
}

static void ClearReceived(void)
{
    g_receivedCount = 0;
}

/* PlatformPollEvent asks SDL at most once a millisecond, so wait a little before a poll that must see
 * the events that were just pushed. */
static void SettleAndPoll(void)
{
    SDL_Delay(2);
    PlatformPoll();
}

/* Waits (at most 2 s) until the counter reaches target. */
static int WaitForCount(volatile int *counter, int target)
{
    Uint64 start = ElapsedNanoseconds();

    while (*counter < target) {
        if (ElapsedNanoseconds() - start > 2000 * NANOSECONDS_PER_MS) {
            return 0;
        }
        SDL_Delay(1);
    }
    return 1;
}

/* ---- tests */

static void TestColours(void)
{
    unsigned char rgb[3];

    CHECK(DacComponent(0) == 0);
    CHECK(DacComponent(1) == 4);
    CHECK(DacComponent(32) == 130);
    CHECK(DacComponent(63) == 255);
    CHECK(DacComponent(64) == 0); /* the DAC uses 6 bits */
    rgb[0] = 63;
    rgb[1] = 0;
    rgb[2] = 32;
    CHECK(PlatformColor(rgb) == 0xFFFF0082u);
}

static void TestRetraceUnits(void)
{
    /* The retrace is the last 1.2 ms of each 14.286 ms frame; a tick is the start of the retrace. */
    CHECK(!InRetrace(0));
    CHECK(!InRetrace(915999999ull));
    CHECK(InRetrace(916000000ull));
    CHECK(InRetrace(999999999ull));
    CHECK(!InRetrace(1000000000ull));
    CHECK(FrameNumber(915999999ull) == 0);
    CHECK(FrameNumber(916000000ull) == 1);
    CHECK(FrameNumber(1915999999ull) == 1);
    CHECK(FrameNumber(1916000000ull) == 2);
}

static void TestPictureArea(void)
{
    SDL_Rect area;

    PictureArea(1600, 1200, &area);
    CHECK(area.x == 0 && area.y == 0 && area.w == 1600 && area.h == 1200);
    PictureArea(2560, 1440, &area);
    CHECK(area.x == 320 && area.y == 0 && area.w == 1920 && area.h == 1440);
    PictureArea(1601, 1500, &area); /* the rest is the border */
    CHECK(area.x == 0 && area.y == 150 && area.w == 1600 && area.h == 1200);
    PictureArea(200, 100, &area); /* never smaller than the picture */
    CHECK(area.x == -60 && area.y == -70 && area.w == 320 && area.h == 240);
}

/* The point of the picture below a point of a window with this many units and pixels. */
static int PointIs(int units, int pixels, int x, int y, int pictureX, int pictureY)
{
    int gotX;
    int gotY;

    g_unitsWidth = units;
    g_unitsHeight = units * 3 / 4 + 80;
    g_pixelsWidth = pixels;
    g_pixelsHeight = g_unitsHeight * pixels / units;
    PictureArea(g_pixelsWidth, g_pixelsHeight, &g_area);
    WindowToPicture(x, y, &gotX, &gotY);
    return gotX == pictureX && gotY == pictureY;
}

static void TestMousePicture(void)
{
    /* 640 by 560 pixels: the picture is 640 by 480 at 0, 40. */
    CHECK(PointIs(640, 640, 0, 40, 0, 0));
    CHECK(PointIs(640, 640, 639, 519, 319, 199));
    CHECK(PointIs(640, 640, 320, 280, 160, 100));
    CHECK(PointIs(640, 640, 5, 0, 2, 0)); /* the border gives the edge of the picture */
    CHECK(PointIs(640, 640, -9, 559, 0, 199));
    CHECK(PointIs(640, 640, 700, 100, 319, 25));
    /* 1280 by 1040 units of 1.25 pixels: the picture is 1600 by 1200 at 0, 50. */
    CHECK(PointIs(1280, 1600, 0, 40, 0, 0));
    CHECK(PointIs(1280, 1600, 1279, 999, 319, 199));
    CHECK(PointIs(1280, 1600, 640, 520, 160, 100));
    CHECK(PointIs(1280, 1600, 3, 1039, 0, 199));
    CHECK(PointIs(1280, 1600, 4, 45, 1, 1));
}

static void TestKeys(void)
{
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_RETURN, SDLK_RETURN, 0), 1, 13, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, 0), 1, 27, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_BACKSPACE, SDLK_BACKSPACE, 0), 1, 8, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_TAB, SDLK_TAB, 0), 1, 9, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_TAB, SDLK_TAB, KMOD_LSHIFT), 2, 0, 0x0F));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_UP, SDLK_UP, 0), 2, 0, 0x48));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_LEFT, SDLK_LEFT, 0), 2, 0, 0x4B));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_RIGHT, SDLK_RIGHT, 0), 2, 0, 0x4D));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_DOWN, SDLK_DOWN, 0), 2, 0, 0x50));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_HOME, SDLK_HOME, 0), 2, 0, 0x47));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_DELETE, SDLK_DELETE, 0), 2, 0, 0x53));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_F1, SDLK_F1, 0), 2, 0, 0x3B));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_F10, SDLK_F10, 0), 2, 0, 0x44));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_F12, SDLK_F12, 0), 2, 0, 0x86));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_A, SDLK_a, KMOD_LCTRL), 1, 1, 0));
    /* A letter, a digit and a space come from the text event, not from the key press. */
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_A, SDLK_a, 0), 0, 0, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_1, SDLK_1, 0), 0, 0, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_SPACE, SDLK_SPACE, 0), 0, 0, 0));
    /* Keypad: with NumLock on the digits are text; with it off they are the extended keys. */
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_KP_7, SDLK_7, KMOD_NUM), 0, 0, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_KP_7, SDLK_HOME, 0), 2, 0, 0x47));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_KP_5, SDLK_CLEAR, 0), 2, 0, 0x4C));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_KP_PLUS, SDLK_KP_PLUS, KMOD_NUM), 0, 0, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_KP_ENTER, SDLK_KP_ENTER, 0), 1, 13, 0));
    CHECK(KeyGives(MakeKey(SDL_SCANCODE_LSHIFT, SDLK_LSHIFT, KMOD_LSHIFT), 0, 0, 0));
}

static void TestEventsThroughWindow(void)
{
    SDL_Event event;
    int width;
    int height;
    int centerX;
    int centerY;

    MeasureWindow();
    width = g_unitsWidth;
    height = g_unitsHeight;
    centerX = width / 2;
    centerY = height / 2;
    ClearReceived();

    memset(&event, 0, sizeof event);
    event.type = SDL_TEXTINPUT;
    strcpy(event.text.text, "Hi");
    SDL_PushEvent(&event);

    memset(&event, 0, sizeof event);
    event.type = SDL_KEYDOWN;
    event.key.state = SDL_PRESSED;
    event.key.keysym.scancode = SDL_SCANCODE_UP;
    event.key.keysym.sym = SDLK_UP;
    SDL_PushEvent(&event);

    memset(&event, 0, sizeof event);
    event.type = SDL_MOUSEMOTION;
    event.motion.windowID = SDL_GetWindowID(g_window);
    event.motion.x = centerX;
    event.motion.y = centerY;
    SDL_PushEvent(&event);

    memset(&event, 0, sizeof event);
    event.type = SDL_MOUSEBUTTONDOWN;
    event.button.windowID = SDL_GetWindowID(g_window);
    event.button.button = SDL_BUTTON_LEFT;
    event.button.state = SDL_PRESSED;
    event.button.x = centerX;
    event.button.y = centerY;
    SDL_PushEvent(&event);

    memset(&event, 0, sizeof event);
    event.type = SDL_MOUSEBUTTONUP;
    event.button.windowID = SDL_GetWindowID(g_window);
    event.button.button = SDL_BUTTON_LEFT;
    event.button.state = SDL_RELEASED;
    event.button.x = centerX;
    event.button.y = centerY;
    SDL_PushEvent(&event);

    memset(&event, 0, sizeof event);
    event.type = SDL_MOUSEBUTTONDOWN;
    event.button.windowID = SDL_GetWindowID(g_window);
    event.button.button = SDL_BUTTON_RIGHT;
    event.button.state = SDL_PRESSED;
    event.button.x = centerX;
    event.button.y = centerY;
    SDL_PushEvent(&event);

    memset(&event, 0, sizeof event);
    event.type = SDL_MOUSEMOTION;
    event.motion.windowID = SDL_GetWindowID(g_window);
    event.motion.x = 0;
    event.motion.y = 0;
    SDL_PushEvent(&event);

    memset(&event, 0, sizeof event);
    event.type = SDL_MOUSEMOTION;
    event.motion.windowID = SDL_GetWindowID(g_window);
    event.motion.x = width - 1;
    event.motion.y = height - 1;
    SDL_PushEvent(&event);

    SettleAndPoll();

    CHECK(g_receivedCount == 10);
    if (g_receivedCount == 10) {
        CHECK(g_received[0].kind == PLATFORM_EVENT_KEY && g_received[0].key == 'H');
        CHECK(g_received[1].kind == PLATFORM_EVENT_KEY && g_received[1].key == 'i');
        CHECK(g_received[2].kind == PLATFORM_EVENT_KEY && g_received[2].key == 0);
        CHECK(g_received[3].kind == PLATFORM_EVENT_KEY && g_received[3].key == 0x48);
        CHECK(g_received[4].kind == PLATFORM_EVENT_MOVE && g_received[4].x == 160 && g_received[4].y == 100);
        CHECK(g_received[5].kind == PLATFORM_EVENT_BUTTON && g_received[5].x == 160 && g_received[5].y == 100 &&
              g_received[5].buttons == PLATFORM_BUTTON_LEFT);
        CHECK(g_received[6].kind == PLATFORM_EVENT_BUTTON && g_received[6].buttons == 0);
        CHECK(g_received[7].kind == PLATFORM_EVENT_BUTTON && g_received[7].buttons == PLATFORM_BUTTON_RIGHT);
        CHECK(g_received[8].kind == PLATFORM_EVENT_MOVE && g_received[8].x == 0 && g_received[8].y == 0);
        CHECK(g_received[9].kind == PLATFORM_EVENT_MOVE && g_received[9].x == 319 && g_received[9].y == 199);
    }
}

static void TestQuit(void)
{
    SDL_Event event;

    memset(&event, 0, sizeof event);
    event.type = SDL_QUIT;
    SDL_PushEvent(&event);
    ClearReceived();
    SettleAndPoll();
    CHECK(g_receivedCount >= 1);
    CHECK(g_receivedCount >= 1 && g_received[0].kind == PLATFORM_EVENT_QUIT);
}

static void TestPictureRate(void)
{
    int most = 0;
    int i;

    /* A picture is shown once per tick: in 200 ms there are 14 or 15 ticks. A busy computer misses some, so the best of ten
     * tries counts. */
    for (i = 0; i < 10 && most < 13; i++) {
        Uint64 start = ElapsedNanoseconds();
        int before = g_paletteCalls;
        int shown;

        while (ElapsedNanoseconds() - start < 200 * NANOSECONDS_PER_MS) {
            PlatformPoll();
            SDL_Delay(1);
        }
        shown = g_paletteCalls - before;
        CHECK(shown <= 16);
        if (shown > most) {
            most = shown;
        }
    }
    CHECK(most >= 13);
}

/* Spins on PlatformRetrace for 700 ms and counts the retrace starts that the caller sees, and where in the
 * frame each start was seen. Loaded machines stall a thread for longer than a frame, so the checks allow a
 * few starts to be missed, and use the median phase, not the largest one.
 */
static void TestRetrace(void)
{
    Uint64 begin = ElapsedNanoseconds();
    Uint64 beginFrame = FrameNumber(begin * FRAMES_PER_SECOND);
    Uint64 end;
    Uint64 phases[64];
    int seen = 0;
    int previous = 0;
    int i;
    int j;

    while (ElapsedNanoseconds() - begin < 700 * NANOSECONDS_PER_MS) {
        int inRetrace = PlatformRetrace();

        if (inRetrace && !previous && seen < 64) {
            Uint64 units = ElapsedNanoseconds() * FRAMES_PER_SECOND;

            /* Nanoseconds since the tick that starts this retrace. */
            phases[seen] = ((units + RETRACE_UNITS) % UNITS_PER_FRAME) / FRAMES_PER_SECOND;
            seen++;
        }
        previous = inRetrace;
    }
    end = ElapsedNanoseconds();
    CHECK(seen >= 40 && seen <= 51); /* 49 or 50 frames in 700 ms at 70 Hz */
    CHECK(FrameNumber(end * FRAMES_PER_SECOND) - beginFrame >= 48);
    CHECK(FrameNumber(end * FRAMES_PER_SECOND) - beginFrame <= 51);
    for (i = 1; i < seen; i++) {
        Uint64 value = phases[i];

        for (j = i; j > 0 && phases[j - 1] > value; j--) {
            phases[j] = phases[j - 1];
        }
        phases[j] = value;
    }
    if (seen > 0) {
        /* The retrace is seen within the first milliseconds of its frame, not later in the frame. */
        CHECK(phases[seen / 2] < 3 * NANOSECONDS_PER_MS);
    }
}

static void TestWait(void)
{
    Uint64 start = ElapsedNanoseconds();
    unsigned before = PlatformMilliseconds();
    Uint64 elapsed;

    PlatformWait(30);
    elapsed = (ElapsedNanoseconds() - start) / NANOSECONDS_PER_MS;
    CHECK(elapsed >= 30 && elapsed < 100);
    CHECK(PlatformMilliseconds() - before >= 30);
}

/* Milliseconds of passes at this pace, each with a wait inside. It starts without a late pass to make up. */
static Uint64 PacedTime(int passes, unsigned microseconds, unsigned wait)
{
    Uint64 start;

    SDL_Delay((Uint32)(PACE_KEPT / NANOSECONDS_PER_MS) + 1);
    PlatformPace(0, 0);
    start = g_paceNs;
    while (passes-- > 0) {
        if (wait > 0) {
            PlatformWait(wait);
        }
        PlatformPace(microseconds, 0);
    }
    return (ElapsedNanoseconds() - start) / NANOSECONDS_PER_MS;
}

static void TestPace(void)
{
    Uint64 best = 1000;
    Uint64 elapsed;
    int i;

    /* SDL_Delay sleeps at least a whole millisecond, so a pass of 1.5 ms alone takes more than 2 ms. The passes after it
     * make that up. The shortest of ten tries counts, because the computer may be busy. */
    for (i = 0; i < 10; i++) {
        elapsed = PacedTime(40, 1500, 0);
        CHECK(elapsed >= 60);
        if (elapsed < best) {
            best = elapsed;
        }
    }
    CHECK(best < 75);
    CHECK(PacedTime(4, 5000, 10) >= 60); /* a wait inside a pass comes on top */
    SDL_Delay(60);
    PlatformPace(20000, 0); /* far too late: not made up, so the next pass is held in full */
    elapsed = PlatformMilliseconds();
    PlatformPace(20000, 0);
    CHECK(PlatformMilliseconds() - elapsed >= 19);
}

static volatile int g_fillCalls;
static volatile int g_fillFrames;
static volatile int g_fillBad;

static void CountFill(short *frames, int count)
{
    if (frames == NULL || count <= 0) {
        g_fillBad++;
        return;
    }
    memset(frames, 0, (size_t)count * 2 * sizeof(short));
    g_fillFrames += count;
    g_fillCalls++;
}

static void TestAudio(void)
{
    int before;
    int after;

    CHECK(PlatformStartAudio(44100, CountFill));
    CHECK(WaitForCount(&g_fillCalls, 3));
    PlatformLockAudio();
    before = g_fillCalls;
    SDL_Delay(60);
    after = g_fillCalls;
    PlatformUnlockAudio();
    CHECK(after == before); /* the callback does not run while the audio is locked */
    CHECK(WaitForCount(&g_fillCalls, before + 2));
    CHECK(g_fillBad == 0);
    CHECK(g_fillFrames > 0);
}

int main(void)
{
    if (!PlatformStart(0, NULL)) {
        fprintf(stderr, "backend: PlatformStart failed\n");
        return 1;
    }
    TestColours();
    TestRetraceUnits();
    TestPictureArea();
    TestMousePicture();
    TestKeys();
    TestEventsThroughWindow();
    TestQuit();
    TestPictureRate();
    TestRetrace();
    TestWait();
    TestPace();
    TestAudio();
    PlatformStop();
    CHECK(PlatformPollEvent(&g_received[0]) == 0); /* stopped: no events */

    /* Starting again after a stop works. */
    CHECK(PlatformStart(0, NULL));
    PlatformStop();

    if (g_failures) {
        fprintf(stderr, "backend: %d checks failed\n", g_failures);
        return 1;
    }
    printf("backend: all checks passed\n");
    return 0;
}
