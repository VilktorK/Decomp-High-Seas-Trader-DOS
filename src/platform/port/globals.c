/* Written by tools/gendata.py. Do not edit: run the generator again. */
#include "hst.h"
#include "../../miles/miles.h"
#include "image.h"

#define HST_STRING(x) #x
#define HST_PREFIXED(prefix, name) HST_STRING(prefix) name
#define HST_SYMBOL(name) HST_PREFIXED(__USER_LABEL_PREFIX__, name)
#ifdef __APPLE__
/* Apple's linker moves the parts behind each symbol on their own, except behind an alternate entry. */
#define HST_VIEW(name) ".globl " HST_SYMBOL(#name) "\n.alt_entry " HST_SYMBOL(#name) "\n"
#else
#define HST_VIEW(name) ".globl " HST_SYMBOL(#name) "\n"
#endif
#define HST_ALIAS(name, target) __asm__(HST_VIEW(name) ".set " HST_SYMBOL(#name) ", " target "\n")

extern int g_unused97209Unk;
extern int g_unused97378Unk;
extern char g_unused973F8Unk;
extern char g_unused9752EUnk[400];

__typeof__(g_mallocFunc) g_mallocFunc = malloc;
__typeof__(g_freeFunc) g_freeFunc = free;
__typeof__(g_streamSample) g_streamSample;
__typeof__(g_currentSound) g_currentSound;
__typeof__(g_shipPicture0) g_shipPicture0;
__typeof__(g_shipPicture1) g_shipPicture1;
__typeof__(g_shipPicture2) g_shipPicture2;
__typeof__(g_boardImage) g_boardImage;
__typeof__(g_animTableFile) g_animTableFile;
__typeof__(g_animDataFile) g_animDataFile;
__typeof__(g_animSequences) g_animSequences;
__typeof__(g_mouseSprites) g_mouseSprites;
__typeof__(g_timerCallbacks) g_timerCallbacks;
__typeof__(g_seaMapRows) g_seaMapRows;
__typeof__(g_streamBufferPtrs) g_streamBufferPtrs;
__typeof__(g_sampleSlots) g_sampleSlots;
__typeof__(g_soundSlotData) g_soundSlotData;
__typeof__(g_saveFile) g_saveFile;
__typeof__(g_textFont) g_textFont;
__typeof__(g_messageArea) g_messageArea;
__typeof__(g_redFont) g_redFont;
__typeof__(g_smallFont) g_smallFont;
__typeof__(g_markerSpritesUnk) g_markerSpritesUnk;
__typeof__(g_state2SpritesUnk) g_state2SpritesUnk;
__typeof__(g_state1SpritesUnk) g_state1SpritesUnk;
__typeof__(g_currentMeterSprite) g_currentMeterSprite;
__typeof__(g_artSprites) g_artSprites;
__typeof__(g_viewSprites) g_viewSprites;
__typeof__(g_shotSprites) g_shotSprites;
__typeof__(g_headingSpritesUnk) g_headingSpritesUnk;
__typeof__(g_shipSprites) g_shipSprites;
__typeof__(g_iconSprites) g_iconSprites;
__typeof__(g_chartSprites) g_chartSprites;
__typeof__(g_windSpritesUnk) g_windSpritesUnk;
__typeof__(g_panelSprites) g_panelSprites;
__typeof__(g_smallPanelSprites) g_smallPanelSprites;
__typeof__(g_meterSpritesLarge4Unk) g_meterSpritesLarge4Unk;
__typeof__(g_meterSpritesSmall4Unk) g_meterSpritesSmall4Unk;
__typeof__(g_portSprites) g_portSprites;
__typeof__(g_meterSpritesLarge3Unk) g_meterSpritesLarge3Unk;
__typeof__(g_meterSpritesSmall3Unk) g_meterSpritesSmall3Unk;
__typeof__(g_meterSpritesUnk) g_meterSpritesUnk;
__typeof__(g_meterSpritesSmall1Unk) g_meterSpritesSmall1Unk;
__typeof__(g_damageSpritesUnk) g_damageSpritesUnk;
__typeof__(g_meterSpritesSmall2Unk) g_meterSpritesSmall2Unk;
__typeof__(g_iconsImage) g_iconsImage;
__typeof__(g_personImage1Unk) g_personImage1Unk;
__typeof__(g_personImage2Unk) g_personImage2Unk;
__typeof__(g_personImage3Unk) g_personImage3Unk;
__typeof__(g_personImage4Unk) g_personImage4Unk;
__typeof__(g_terrainImage) g_terrainImage;
__typeof__(g_cannonSprites) g_cannonSprites;
__typeof__(g_drawSurface) g_drawSurface;
__typeof__(g_panelImageUnk) g_panelImageUnk;
__typeof__(g_cannonSprites0Unk) g_cannonSprites0Unk;
__typeof__(g_telescopeImage) g_telescopeImage;
__typeof__(g_cannonSprites1Unk) g_cannonSprites1Unk;
__typeof__(g_buf3ImageUnk) g_buf3ImageUnk;
__typeof__(g_cannonSprites2Unk) g_cannonSprites2Unk;
__typeof__(g_sceneImage) g_sceneImage;
__typeof__(g_seaViewImage) g_seaViewImage;
__typeof__(g_cannonImage) g_cannonImage;
__typeof__(g_musicData) g_musicData;
__typeof__(g_musicSequence) g_musicSequence;
__typeof__(g_musicDriver) g_musicDriver;
__typeof__(g_digitalDriver) g_digitalDriver;
__typeof__(g_quitStripBackup) g_quitStripBackup;
__typeof__(g_animPalettes) g_animPalettes;
__typeof__(g_anim) g_anim;
__typeof__(g_paletteFades) g_paletteFades;
__typeof__(g_paletteCycles) g_paletteCycles;
__typeof__(g_colorDstPtrUnk) g_colorDstPtrUnk;
__typeof__(g_colorUploadPtrUnk) g_colorUploadPtrUnk;
__typeof__(g_colorSrcPtrUnk) g_colorSrcPtrUnk;
__typeof__(g_frontSurface) g_frontSurface;
__typeof__(g_backSurface) g_backSurface;
__typeof__(g_oldKeyboardVector) g_oldKeyboardVector;
__typeof__(g_oldTimerVector) g_oldTimerVector;
__typeof__(g_logFile) g_logFile;
__typeof__(g_driverHandles) g_driverHandles;
__typeof__(g_digSampleCursor) g_digSampleCursor;
__typeof__(g_currentDig) g_currentDig;
__typeof__(g_sysexCursor) g_sysexCursor;
__typeof__(g_currentSequence) g_currentSequence;

/* The data object of the original. The members are the globals that start with a value. */
#pragma pack(push, 1)
typedef struct {
    char before_g_nationHostileMonthsUnk[0x971dc - 0x90000];
    __typeof__(g_nationHostileMonthsUnk) v_g_nationHostileMonthsUnk;
    char before_g_currentPort[0x971f6 - 0x971dc - sizeof(g_nationHostileMonthsUnk)];
    __typeof__(g_currentPort) v_g_currentPort;
    char before_g_eventType[0x971ff - 0x971f6 - sizeof(g_currentPort)];
    __typeof__(g_eventType) v_g_eventType;
    char before_g_departurePortUnk[0x97203 - 0x971ff - sizeof(g_eventType)];
    __typeof__(g_departurePortUnk) v_g_departurePortUnk;
    char before_g_scrollDelay[0x97205 - 0x97203 - sizeof(g_departurePortUnk)];
    __typeof__(g_scrollDelay) v_g_scrollDelay;
    char before_g_unused97209Unk[0x97209 - 0x97205 - sizeof(g_scrollDelay)];
    __typeof__(g_unused97209Unk) v_g_unused97209Unk;
    char before_g_fireSpriteUnk[0x97218 - 0x97209 - sizeof(g_unused97209Unk)];
    __typeof__(g_fireSpriteUnk) v_g_fireSpriteUnk;
    char before_g_digitalAllowedUnk[0x97231 - 0x97218 - sizeof(g_fireSpriteUnk)];
    __typeof__(g_digitalAllowedUnk) v_g_digitalAllowedUnk;
    char before_g_animationsOn[0x97232 - 0x97231 - sizeof(g_digitalAllowedUnk)];
    __typeof__(g_animationsOn) v_g_animationsOn;
    char before_g_eventKindSeenUnk[0x97233 - 0x97232 - sizeof(g_animationsOn)];
    __typeof__(g_eventKindSeenUnk) v_g_eventKindSeenUnk;
    char before_g_sizeScaleUnk[0x9723b - 0x97233 - sizeof(g_eventKindSeenUnk)];
    __typeof__(g_sizeScaleUnk) v_g_sizeScaleUnk;
    char before_g_regionPortTable[0x97263 - 0x9723b - sizeof(g_sizeScaleUnk)];
    __typeof__(g_regionPortTable) v_g_regionPortTable;
    char before_g_regionSpreadFlags[0x972d3 - 0x97263 - sizeof(g_regionPortTable)];
    __typeof__(g_regionSpreadFlags) v_g_regionSpreadFlags;
    char before_g_homeGoldTierUnk[0x9731e - 0x972d3 - sizeof(g_regionSpreadFlags)];
    __typeof__(g_homeGoldTierUnk) v_g_homeGoldTierUnk;
    char before_g_estatePriceUnk0[0x9731f - 0x9731e - sizeof(g_homeGoldTierUnk)];
    __typeof__(g_estatePriceUnk0) v_g_estatePriceUnk0;
    char before_g_estatePriceUnk1[0x97323 - 0x9731f - sizeof(g_estatePriceUnk0)];
    __typeof__(g_estatePriceUnk1) v_g_estatePriceUnk1;
    char before_g_estatePriceUnk2[0x97327 - 0x97323 - sizeof(g_estatePriceUnk1)];
    __typeof__(g_estatePriceUnk2) v_g_estatePriceUnk2;
    char before_g_seaSpriteFrameUnk[0x9732b - 0x97327 - sizeof(g_estatePriceUnk2)];
    __typeof__(g_seaSpriteFrameUnk) v_g_seaSpriteFrameUnk;
    char before_g_chartCheckInterval[0x9732c - 0x9732b - sizeof(g_seaSpriteFrameUnk)];
    __typeof__(g_chartCheckInterval) v_g_chartCheckInterval;
    char before_g_redrawPanelUnk[0x97331 - 0x9732c - sizeof(g_chartCheckInterval)];
    __typeof__(g_redrawPanelUnk) v_g_redrawPanelUnk;
    char before_g_voyageEvent[0x97338 - 0x97331 - sizeof(g_redrawPanelUnk)];
    __typeof__(g_voyageEvent) v_g_voyageEvent;
    char before_g_seaEventIndexUnk[0x9733a - 0x97338 - sizeof(g_voyageEvent)];
    __typeof__(g_seaEventIndexUnk) v_g_seaEventIndexUnk;
    char before_g_viewHeading[0x9733d - 0x9733a - sizeof(g_seaEventIndexUnk)];
    __typeof__(g_viewHeading) v_g_viewHeading;
    char before_g_seaBandRow2Unk[0x97359 - 0x9733d - sizeof(g_viewHeading)];
    __typeof__(g_seaBandRow2Unk) v_g_seaBandRow2Unk;
    char before_g_playerX[0x97366 - 0x97359 - sizeof(g_seaBandRow2Unk)];
    __typeof__(g_playerX) v_g_playerX;
    char before_g_playerY[0x9736a - 0x97366 - sizeof(g_playerX)];
    __typeof__(g_playerY) v_g_playerY;
    char before_g_playerFineX[0x9736e - 0x9736a - sizeof(g_playerY)];
    __typeof__(g_playerFineX) v_g_playerFineX;
    char before_g_playerFineY[0x97372 - 0x9736e - sizeof(g_playerFineX)];
    __typeof__(g_playerFineY) v_g_playerFineY;
    char before_g_unused97378Unk[0x97378 - 0x97372 - sizeof(g_playerFineY)];
    __typeof__(g_unused97378Unk) v_g_unused97378Unk;
    char before_g_windAngleFactor[0x9737c - 0x97378 - sizeof(g_unused97378Unk)];
    __typeof__(g_windAngleFactor) v_g_windAngleFactor;
    char before_g_tradeQuantity[0x9739b - 0x9737c - sizeof(g_windAngleFactor)];
    __typeof__(g_tradeQuantity) v_g_tradeQuantity;
    char before_g_gameYear[0x973a8 - 0x9739b - sizeof(g_tradeQuantity)];
    __typeof__(g_gameYear) v_g_gameYear;
    char before_g_priceScaleUnk[0x973ad - 0x973a8 - sizeof(g_gameYear)];
    __typeof__(g_priceScaleUnk) v_g_priceScaleUnk;
    char before_g_selectedPort[0x973b3 - 0x973ad - sizeof(g_priceScaleUnk)];
    __typeof__(g_selectedPort) v_g_selectedPort;
    char before_g_windOptionUnk[0x973b7 - 0x973b3 - sizeof(g_selectedPort)];
    __typeof__(g_windOptionUnk) v_g_windOptionUnk;
    char before_g_seaScreenDirty[0x973b8 - 0x973b7 - sizeof(g_windOptionUnk)];
    __typeof__(g_seaScreenDirty) v_g_seaScreenDirty;
    char before_g_encounterRadiusUnk[0x973b9 - 0x973b8 - sizeof(g_seaScreenDirty)];
    __typeof__(g_encounterRadiusUnk) v_g_encounterRadiusUnk;
    char before_g_chartClipRect[0x973e5 - 0x973b9 - sizeof(g_encounterRadiusUnk)];
    __typeof__(g_chartClipRect) v_g_chartClipRect;
    char before_g_tavernOption0Unk[0x973f5 - 0x973e5 - sizeof(g_chartClipRect)];
    __typeof__(g_tavernOption0Unk) v_g_tavernOption0Unk;
    char before_g_tavernOption1Unk[0x973f6 - 0x973f5 - sizeof(g_tavernOption0Unk)];
    __typeof__(g_tavernOption1Unk) v_g_tavernOption1Unk;
    char before_g_tavernOption2Unk[0x973f7 - 0x973f6 - sizeof(g_tavernOption1Unk)];
    __typeof__(g_tavernOption2Unk) v_g_tavernOption2Unk;
    char before_g_unused973F8Unk[0x973f8 - 0x973f7 - sizeof(g_tavernOption2Unk)];
    __typeof__(g_unused973F8Unk) v_g_unused973F8Unk;
    char before_g_visitClassUnk[0x973f9 - 0x973f8 - sizeof(g_unused973F8Unk)];
    __typeof__(g_visitClassUnk) v_g_visitClassUnk;
    char before_g_shipOfferCount[0x973fa - 0x973f9 - sizeof(g_visitClassUnk)];
    __typeof__(g_shipOfferCount) v_g_shipOfferCount;
    char before_g_chartCount[0x973fb - 0x973fa - sizeof(g_shipOfferCount)];
    __typeof__(g_chartCount) v_g_chartCount;
    char before_g_helmsmanCount[0x973fc - 0x973fb - sizeof(g_chartCount)];
    __typeof__(g_helmsmanCount) v_g_helmsmanCount;
    char before_g_visitPortIndex[0x97409 - 0x973fc - sizeof(g_helmsmanCount)];
    __typeof__(g_visitPortIndex) v_g_visitPortIndex;
    char before_g_seaSpriteDelayUnk[0x9741a - 0x97409 - sizeof(g_visitPortIndex)];
    __typeof__(g_seaSpriteDelayUnk) v_g_seaSpriteDelayUnk;
    char before_g_stepsSinceEventUnk[0x97429 - 0x9741a - sizeof(g_seaSpriteDelayUnk)];
    __typeof__(g_stepsSinceEventUnk) v_g_stepsSinceEventUnk;
    char before_g_lastPaletteNum[0x9745c - 0x97429 - sizeof(g_stepsSinceEventUnk)];
    __typeof__(g_lastPaletteNum) v_g_lastPaletteNum;
    char before_g_tallTextureOffsets[0x97460 - 0x9745c - sizeof(g_lastPaletteNum)];
    __typeof__(g_tallTextureOffsets) v_g_tallTextureOffsets;
    char before_g_textureOffsets[0x974a0 - 0x97460 - sizeof(g_tallTextureOffsets)];
    __typeof__(g_textureOffsets) v_g_textureOffsets;
    char before_g_defaultClipRect[0x9751c - 0x974a0 - sizeof(g_textureOffsets)];
    __typeof__(g_defaultClipRect) v_g_defaultClipRect;
    char before_g_vesaBank[0x9752c - 0x9751c - sizeof(g_defaultClipRect)];
    __typeof__(g_vesaBank) v_g_vesaBank;
    char before_g_unused9752EUnk[0x9752e - 0x9752c - sizeof(g_vesaBank)];
    __typeof__(g_unused9752EUnk) v_g_unused9752EUnk;
    char before_g_defaultPalette[0x97710 - 0x9752e - sizeof(g_unused9752EUnk)];
    __typeof__(g_defaultPalette) v_g_defaultPalette;
    char before_g_panGainTable[0x98910 - 0x97710 - sizeof(g_defaultPalette)];
    __typeof__(g_panGainTable) v_g_panGainTable;
    char before_g_gtlFilenamePrefix[0x9899c - 0x98910 - sizeof(g_panGainTable)];
    __typeof__(g_gtlFilenamePrefix) v_g_gtlFilenamePrefix;
    char before_g_timbreRequest[0x98a24 - 0x9899c - sizeof(g_gtlFilenamePrefix)];
    __typeof__(g_timbreRequest) v_g_timbreRequest;
    char rest[HST_DATA_SIZE - (0x98a24 - 0x90000) - sizeof(g_timbreRequest)];
} HstImage;
#pragma pack(pop)
typedef char CheckImage[sizeof(HstImage) == HST_DATA_SIZE ? 1 : -1];

HstImage g_imageValues __attribute__((aligned(16))) = {
    .v_g_nationHostileMonthsUnk = { -1, -1, -1, -1, -1, -1 },
    .v_g_currentPort = -1,
    .v_g_eventType = -1,
    .v_g_departurePortUnk = -1,
    .v_g_scrollDelay = 100,
    .v_g_unused97209Unk = 5,
    .v_g_fireSpriteUnk = 64,
    .v_g_digitalAllowedUnk = 1,
    .v_g_animationsOn = 1,
    .v_g_eventKindSeenUnk = { 0, 0, 0, 0, 0, 0, 0, 1 },
    .v_g_sizeScaleUnk = { 40, 60, 80, 100, 200, 300, 400, 500, 750, 1000 },
    .v_g_regionPortTable = {
    { 0, 1, 2, 3, 4, 5, 99, 99, 99, 99, 99, 99, 99, 99 },
    { 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 },
    { 26, 28, 29, 30, 31, 32, 33, 34, 35, 99, 99, 99, 99, 99 },
    { 46, 47, 48, 49, 50, 51, 52, 53, 99, 99, 99, 99, 99, 99 },
    { 54, 55, 56, 57, 58, 59, 99, 99, 99, 99, 99, 99, 99, 99 },
    { 42, 43, 44, 45, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99 },
    { 36, 37, 38, 39, 40, 41, 99, 99, 99, 99, 99, 99, 99, 99 },
    { 20, 21, 22, 23, 24, 25, 27, 60, 61, 99, 99, 99, 99, 99 }
},
    .v_g_regionSpreadFlags = {
    { 0, 1, 0, 0, 1, 1, 0, 0 },
    { 1, 0, 1, 0, 0, 0, 0, 0 },
    { 0 },
    { 0, 0, 0, 1, 0, 0, 1, 1 },
    { 0 },
    { 0 },
    { 0, 0, 0, 1, 1, 0, 0, 0 },
    { 0, 1, 0, 0, 0, 0, 0, 0 }
},
    .v_g_homeGoldTierUnk = -1,
    .v_g_estatePriceUnk0 = 300000,
    .v_g_estatePriceUnk1 = 500000,
    .v_g_estatePriceUnk2 = 700000,
    .v_g_seaSpriteFrameUnk = 3,
    .v_g_chartCheckInterval = 300,
    .v_g_redrawPanelUnk = 1,
    .v_g_voyageEvent = -1,
    .v_g_seaEventIndexUnk = -1,
    .v_g_viewHeading = 1760,
    .v_g_seaBandRow2Unk = 75,
    .v_g_playerX = 32448,
    .v_g_playerY = 9344,
    .v_g_playerFineX = 8306688,
    .v_g_playerFineY = 2392064,
    .v_g_unused97378Unk = 50,
    .v_g_windAngleFactor = { 1.2f, 1.1f, 1.0f, 1.0f, 0.9f, 0.8f, 0.7f },
    .v_g_tradeQuantity = 1,
    .v_g_gameYear = 1650,
    .v_g_priceScaleUnk = 1.0f,
    .v_g_selectedPort = -1,
    .v_g_windOptionUnk = 1,
    .v_g_seaScreenDirty = 1,
    .v_g_encounterRadiusUnk = {
    { 5, 4, 3, 2, 3, 4 },
    { 5, 4, 3, 2, 3, 4 },
    { 7, 5, 4, 3, 4, 5 },
    { 7, 5, 4, 3, 4, 5 },
    { 8, 7, 5, 4, 5, 7 },
    { 8, 7, 5, 4, 5, 7 }
},
    .v_g_chartClipRect = { 0, 0, 195, 199 },
    .v_g_tavernOption0Unk = -1,
    .v_g_tavernOption1Unk = -1,
    .v_g_tavernOption2Unk = -1,
    .v_g_unused973F8Unk = -1,
    .v_g_visitClassUnk = -1,
    .v_g_shipOfferCount = -1,
    .v_g_chartCount = -1,
    .v_g_helmsmanCount = -1,
    .v_g_visitPortIndex = -1,
    .v_g_seaSpriteDelayUnk = 5,
    .v_g_stepsSinceEventUnk = 5,
    .v_g_lastPaletteNum = -1,
    .v_g_tallTextureOffsets = { 0, 0, 64, 128, 192, 256, 20480, 20544, 20608, 20672, 20736, 40960, 41024, 41088, 41152, 41216 },
    .v_g_textureOffsets = {
        0,     0,    64,   128,   192,   256, 10240, 10304, 10368, 10432, 10496, 20480,
    20544, 20608, 20672, 20736, 30720, 30784, 30848, 30912, 30976, 40960, 41024, 41088,
    41152, 41216, 51200, 51264, 51328, 51392, 51456
},
    .v_g_defaultClipRect = { 0, 0, 319, 199 },
    .v_g_vesaBank = -1,
    .v_g_unused9752EUnk = "message empty",
    .v_g_defaultPalette = {
     0,  0,  0,  0,  0, 42,  0, 42,  0,  0, 42, 42, 42,  0,  0, 42,
     0, 42, 42, 21,  0, 42, 42, 42, 21, 21, 21, 21, 21, 63, 21, 63,
    21, 21, 63, 63, 63, 21, 21, 63, 21, 63, 63, 63, 21, 63, 63, 63,
    59, 59, 59, 55, 55, 55, 52, 52, 52, 48, 48, 48, 45, 45, 45, 42,
    42, 42, 38, 38, 38, 35, 35, 35, 31, 31, 31, 28, 28, 28, 25, 25,
    25, 21, 21, 21, 18, 18, 18, 14, 14, 14, 11, 11, 11,  8,  8,  8,
    63,  0,  0, 59,  0,  0, 56,  0,  0, 53,  0,  0, 50,  0,  0, 47,
     0,  0, 44,  0,  0, 41,  0,  0, 38,  0,  0, 34,  0,  0, 31,  0,
     0, 28,  0,  0, 25,  0,  0, 22,  0,  0, 19,  0,  0, 16,  0,  0,
    63, 54, 54, 63, 46, 46, 63, 39, 39, 63, 31, 31, 63, 23, 23, 63,
    16, 16, 63,  8,  8, 63,  0,  0, 63, 42, 23, 63, 38, 16, 63, 34,
     8, 63, 30,  0, 57, 27,  0, 51, 24,  0, 45, 21,  0, 39, 19,  0,
    63, 63, 54, 63, 63, 46, 63, 63, 39, 63, 63, 31, 63, 62, 23, 63,
    61, 16, 63, 61,  8, 63, 61,  0, 57, 54,  0, 51, 49,  0, 45, 43,
     0, 39, 39,  0, 33, 33,  0, 28, 27,  0, 22, 21,  0, 16, 16,  0,
    52, 63, 23, 49, 63, 16, 45, 63,  8, 40, 63,  0, 36, 57,  0, 32,
    51,  0, 29, 45,  0, 24, 39,  0, 54, 63, 54, 47, 63, 46, 39, 63,
    39, 32, 63, 31, 24, 63, 23, 16, 63, 16,  8, 63,  8,  0, 63,  0,
     0, 63,  0,  0, 59,  0,  0, 56,  0,  0, 53,  0,  1, 50,  0,  1,
    47,  0,  1, 44,  0,  1, 41,  0,  1, 38,  0,  1, 34,  0,  1, 31,
     0,  1, 28,  0,  1, 25,  0,  1, 22,  0,  1, 19,  0,  1, 16,  0,
    54, 63, 63, 46, 63, 63, 39, 63, 63, 31, 63, 62, 23, 63, 63, 16,
    63, 63,  8, 63, 63,  0, 63, 63,  0, 57, 57,  0, 51, 51,  0, 45,
    45,  0, 39, 39,  0, 33, 33,  0, 28, 28,  0, 22, 22,  0, 16, 16,
    23, 47, 63, 16, 44, 63,  8, 42, 63,  0, 39, 63,  0, 35, 57,  0,
    31, 51,  0, 27, 45,  0, 23, 39, 54, 54, 63, 46, 47, 63, 39, 39,
    63, 31, 32, 63, 23, 24, 63, 16, 16, 63,  8,  9, 63,  0,  1, 63,
     0,  0, 63,  0,  0, 59,  0,  0, 56,  0,  0, 53,  0,  0, 50,  0,
     0, 47,  0,  0, 44,  0,  0, 41,  0,  0, 38,  0,  0, 34,  0,  0,
    31,  0,  0, 28,  0,  0, 25,  0,  0, 22,  0,  0, 19,  0,  0, 16,
    60, 54, 63, 57, 46, 63, 54, 39, 63, 52, 31, 63, 50, 23, 63, 47,
    16, 63, 45,  8, 63, 42,  0, 63, 38,  0, 57, 32,  0, 51, 29,  0,
    45, 24,  0, 39, 20,  0, 33, 17,  0, 28, 13,  0, 22, 10,  0, 16,
    63, 54, 63, 63, 46, 63, 63, 39, 63, 63, 31, 63, 63, 23, 63, 63,
    16, 63, 63,  8, 63, 63,  0, 63, 56,  0, 57, 50,  0, 51, 45,  0,
    45, 39,  0, 39, 33,  0, 33, 27,  0, 28, 22,  0, 22, 16,  0, 16,
    63, 58, 55, 63, 56, 52, 63, 54, 49, 63, 53, 47, 63, 51, 44, 63,
    49, 41, 63, 47, 39, 63, 46, 36, 63, 44, 32, 63, 41, 28, 63, 39,
    24, 60, 37, 23, 58, 35, 22, 55, 34, 21, 52, 32, 20, 50, 31, 19,
    47, 30, 18, 45, 28, 17, 42, 26, 16, 40, 25, 15, 39, 24, 14, 36,
    23, 13, 34, 22, 12, 32, 20, 11, 29, 19, 10, 27, 18,  9, 23, 16,
     8, 21, 15,  7, 18, 14,  6, 16, 12,  6, 14, 11,  5, 10,  8,  3,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     0,  0,  0,  0,  0,  0,  0,  0, 49, 10, 10, 49, 19, 10, 49, 29,
    10, 49, 39, 10, 49, 49, 10, 39, 49, 10, 29, 49, 10, 19, 49, 10,
    10, 49, 12, 10, 49, 23, 10, 49, 34, 10, 49, 45, 10, 42, 49, 10,
    31, 49, 10, 20, 49, 11, 10, 49, 22, 10, 49, 33, 10, 49, 44, 10,
    49, 49, 10, 43, 49, 10, 32, 49, 10, 21, 49, 10, 10, 63, 63, 63
},
    .v_g_panGainTable = {
      0,   2,   4,   6,   8,  10,  12,  14,  16,  18,  20,  22,  24,  26,  28,  30,
     32,  34,  36,  38,  40,  42,  44,  46,  48,  50,  52,  54,  56,  58,  60,  62,
     64,  66,  68,  70,  72,  74,  76,  78,  80,  82,  84,  86,  88,  90,  92,  94,
     96,  98, 100, 102, 104, 106, 108, 110, 112, 114, 116, 118, 120, 122, 124, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128
},
    .v_g_gtlFilenamePrefix = "SAMPLE",
    .v_g_timbreRequest = { { 84, 73, 77, 66, 0, 0, 0, 4, 1, 0 }, -1, -1 },
};
HST_ALIAS(g_image, HST_SYMBOL("g_imageValues"));
HST_ALIAS(g_activeEvent, HST_SYMBOL("g_imageValues") " + 0x71fc");
HST_ALIAS(g_activeShipCount, HST_SYMBOL("g_imageValues") " + 0x7398");
HST_ALIAS(g_animPaletteCount, HST_SYMBOL("g_imageValues") " + 0x744c");
HST_ALIAS(g_animSequenceCount, HST_SYMBOL("g_imageValues") " + 0x7458");
HST_ALIAS(g_animSetupFlag, HST_SYMBOL("g_imageValues") " + 0x7444");
HST_ALIAS(g_animationsOn, HST_SYMBOL("g_imageValues") " + 0x7232");
HST_ALIAS(g_artPrice, HST_SYMBOL("g_imageValues") " + 0x20770");
HST_ALIAS(g_bankAccounts, HST_SYMBOL("g_imageValues") " + 0x207c2");
HST_ALIAS(g_batterySideUnk, HST_SYMBOL("g_imageValues") " + 0x7438");
HST_ALIAS(g_blackPalette, HST_SYMBOL("g_imageValues") " + 0x28ee8");
HST_ALIAS(g_blinkPhase, HST_SYMBOL("g_imageValues") " + 0x740d");
HST_ALIAS(g_blockA39FCUnk, HST_SYMBOL("g_imageValues") " + 0x139fc");
HST_ALIAS(g_boughtUnits1, HST_SYMBOL("g_imageValues") " + 0x1f010");
HST_ALIAS(g_boughtUnits10, HST_SYMBOL("g_imageValues") " + 0x1f004");
HST_ALIAS(g_boughtUnits11, HST_SYMBOL("g_imageValues") " + 0x1eff0");
HST_ALIAS(g_boughtUnits12, HST_SYMBOL("g_imageValues") " + 0x1f008");
HST_ALIAS(g_boughtUnits13, HST_SYMBOL("g_imageValues") " + 0x1eff8");
HST_ALIAS(g_boughtUnits14, HST_SYMBOL("g_imageValues") " + 0x1efe8");
HST_ALIAS(g_boughtUnits2, HST_SYMBOL("g_imageValues") " + 0x1f02c");
HST_ALIAS(g_boughtUnits3, HST_SYMBOL("g_imageValues") " + 0x1f000");
HST_ALIAS(g_boughtUnits4, HST_SYMBOL("g_imageValues") " + 0x1efe4");
HST_ALIAS(g_boughtUnits5, HST_SYMBOL("g_imageValues") " + 0x1f018");
HST_ALIAS(g_boughtUnits6, HST_SYMBOL("g_imageValues") " + 0x1f01c");
HST_ALIAS(g_boughtUnits7, HST_SYMBOL("g_imageValues") " + 0x1eff4");
HST_ALIAS(g_boughtUnits8, HST_SYMBOL("g_imageValues") " + 0x1f030");
HST_ALIAS(g_boughtUnits9, HST_SYMBOL("g_imageValues") " + 0x1efec");
HST_ALIAS(g_buttonHeld, HST_SYMBOL("g_imageValues") " + 0x73a7");
HST_ALIAS(g_cabinActiveUnk, HST_SYMBOL("g_imageValues") " + 0x7204");
HST_ALIAS(g_cannonTypes, HST_SYMBOL("g_imageValues") " + 0x955c");
HST_ALIAS(g_chainAmmoTrade, HST_SYMBOL("g_imageValues") " + 0x1f088");
HST_ALIAS(g_chainTimerPending, HST_SYMBOL("g_imageValues") " + 0x7e94");
HST_ALIAS(g_chainTimerState, HST_SYMBOL("g_imageValues") " + 0x7dd4");
HST_ALIAS(g_chartCheckCounter, HST_SYMBOL("g_imageValues") " + 0x7420");
HST_ALIAS(g_chartCheckInterval, HST_SYMBOL("g_imageValues") " + 0x732c");
HST_ALIAS(g_chartClipRect, HST_SYMBOL("g_imageValues") " + 0x73e5");
HST_ALIAS(g_chartCount, HST_SYMBOL("g_imageValues") " + 0x73fb");
HST_ALIAS(g_chartMarkers, HST_SYMBOL("g_imageValues") " + 0x8ddc");
HST_ALIAS(g_charts, HST_SYMBOL("g_imageValues") " + 0x928c");
HST_ALIAS(g_closeEncounterUnk, HST_SYMBOL("g_imageValues") " + 0x71f4");
HST_ALIAS(g_colorLoopIndexUnk, HST_SYMBOL("g_imageValues") " + 0x2c890");
HST_ALIAS(g_combatXUnk, HST_SYMBOL("g_imageValues") " + 0x20470");
HST_ALIAS(g_combatYUnk, HST_SYMBOL("g_imageValues") " + 0x2048c");
HST_ALIAS(g_commission, HST_SYMBOL("g_imageValues") " + 0x20788");
HST_ALIAS(g_copyToScreenFlag, HST_SYMBOL("g_imageValues") " + 0x7700");
HST_ALIAS(g_courseLampUnk, HST_SYMBOL("g_imageValues") " + 0x7361");
HST_ALIAS(g_crewShortUnk, HST_SYMBOL("g_imageValues") " + 0x7202");
HST_ALIAS(g_currentPalette, HST_SYMBOL("g_imageValues") " + 0x29594");
HST_ALIAS(g_currentPort, HST_SYMBOL("g_imageValues") " + 0x71f6");
HST_ALIAS(g_currentSoundSize, HST_SYMBOL("g_imageValues") " + 0x20670");
HST_ALIAS(g_cursorBackHeight, HST_SYMBOL("g_imageValues") " + 0x76fc");
HST_ALIAS(g_cursorBackWidth, HST_SYMBOL("g_imageValues") " + 0x76f8");
HST_ALIAS(g_cursorBackX, HST_SYMBOL("g_imageValues") " + 0x76f0");
HST_ALIAS(g_cursorBackY, HST_SYMBOL("g_imageValues") " + 0x76f4");
HST_ALIAS(g_cursorBackground, HST_SYMBOL("g_imageValues") " + 0x2a164");
HST_ALIAS(g_cycleFirstIndex, HST_SYMBOL("g_imageValues") " + 0x2c87c");
HST_ALIAS(g_cycleLastIndex, HST_SYMBOL("g_imageValues") " + 0x2c88c");
HST_ALIAS(g_cycleShiftCount, HST_SYMBOL("g_imageValues") " + 0x2c884");
HST_ALIAS(g_defaultClipRect, HST_SYMBOL("g_imageValues") " + 0x751c");
HST_ALIAS(g_defaultPalette, HST_SYMBOL("g_imageValues") " + 0x7710");
HST_ALIAS(g_delayTable, HST_SYMBOL("g_imageValues") " + 0x2070c");
HST_ALIAS(g_departurePortUnk, HST_SYMBOL("g_imageValues") " + 0x7203");
HST_ALIAS(g_digCallRegsUnk, HST_SYMBOL("g_imageValues") " + 0x2cb08");
HST_ALIAS(g_digCallbackActive, HST_SYMBOL("g_imageValues") " + 0x8990");
HST_ALIAS(g_digMemoryLocked, HST_SYMBOL("g_imageValues") " + 0x8994");
HST_ALIAS(g_digPlayingCount, HST_SYMBOL("g_imageValues") " + 0x2cb28");
HST_ALIAS(g_digPositionUnk, HST_SYMBOL("g_imageValues") " + 0x2cb20");
HST_ALIAS(g_digSamplesLeft, HST_SYMBOL("g_imageValues") " + 0x2cb18");
HST_ALIAS(g_digSavedFlags, HST_SYMBOL("g_imageValues") " + 0x2cb24");
HST_ALIAS(g_digitalAllowedUnk, HST_SYMBOL("g_imageValues") " + 0x7231");
HST_ALIAS(g_digitalOff, HST_SYMBOL("g_imageValues") " + 0x720e");
HST_ALIAS(g_distanceScales, HST_SYMBOL("g_imageValues") " + 0x1279c");
HST_ALIAS(g_distanceSteps, HST_SYMBOL("g_imageValues") " + 0xb9ac");
HST_ALIAS(g_driveRootUnk, HST_SYMBOL("g_imageValues") " + 0x20774");
HST_ALIAS(g_driverIoUnk, HST_SYMBOL("g_imageValues") " + 0x2c94c");
HST_ALIAS(g_driverTimerBusy, HST_SYMBOL("g_imageValues") " + 0x8908");
HST_ALIAS(g_encounter, HST_SYMBOL("g_imageValues") " + 0x28ec0");
HST_ALIAS(g_encounterRadiusUnk, HST_SYMBOL("g_imageValues") " + 0x73b9");
HST_ALIAS(g_enemyGunportsOpened, HST_SYMBOL("g_imageValues") " + 0x7330");
HST_ALIAS(g_errorMessage, HST_SYMBOL("g_imageValues") " + 0x2c964");
HST_ALIAS(g_estatePriceUnk0, HST_SYMBOL("g_imageValues") " + 0x731f");
HST_ALIAS(g_estatePriceUnk1, HST_SYMBOL("g_imageValues") " + 0x7323");
HST_ALIAS(g_estatePriceUnk2, HST_SYMBOL("g_imageValues") " + 0x7327");
HST_ALIAS(g_eventChannel, HST_SYMBOL("g_imageValues") " + 0x2cb30");
HST_ALIAS(g_eventCount, HST_SYMBOL("g_imageValues") " + 0x7313");
HST_ALIAS(g_eventKindSeenUnk, HST_SYMBOL("g_imageValues") " + 0x7233");
HST_ALIAS(g_eventLength, HST_SYMBOL("g_imageValues") " + 0x2cb50");
HST_ALIAS(g_eventLocked, HST_SYMBOL("g_imageValues") " + 0x7201");
HST_ALIAS(g_eventSlots, HST_SYMBOL("g_imageValues") " + 0x20590");
HST_ALIAS(g_eventStatus, HST_SYMBOL("g_imageValues") " + 0x2cb48");
HST_ALIAS(g_eventTimerUnk, HST_SYMBOL("g_imageValues") " + 0x7200");
HST_ALIAS(g_eventType, HST_SYMBOL("g_imageValues") " + 0x71ff");
HST_ALIAS(g_fadeInPalette, HST_SYMBOL("g_imageValues") " + 0x29b94");
HST_ALIAS(g_fadeInRawPalette, HST_SYMBOL("g_imageValues") " + 0x29894");
HST_ALIAS(g_fileError, HST_SYMBOL("g_imageValues") " + 0x71d0");
HST_ALIAS(g_fireSpriteUnk, HST_SYMBOL("g_imageValues") " + 0x7218");
HST_ALIAS(g_freezeCheatUnk, HST_SYMBOL("g_imageValues") " + 0x7314");
HST_ALIAS(g_gameYear, HST_SYMBOL("g_imageValues") " + 0x73a8");
HST_ALIAS(g_goldBarHeight, HST_SYMBOL("g_imageValues") " + 0x2054c");
HST_ALIAS(g_goodAvgPrice, HST_SYMBOL("g_imageValues") " + 0x1f034");
HST_ALIAS(g_goodPendingUnits0, HST_SYMBOL("g_imageValues") " + 0x1f024");
HST_ALIAS(g_goodTotals, HST_SYMBOL("g_imageValues") " + 0xa924");
HST_ALIAS(g_gossipCount, HST_SYMBOL("g_imageValues") " + 0x20550");
HST_ALIAS(g_gossipMessages, HST_SYMBOL("g_imageValues") " + 0x13af4");
HST_ALIAS(g_grapeAmmoTrade, HST_SYMBOL("g_imageValues") " + 0x1f084");
HST_ALIAS(g_gtlFilenamePrefix, HST_SYMBOL("g_imageValues") " + 0x899c");
HST_ALIAS(g_hasRoute, HST_SYMBOL("g_imageValues") " + 0x73b2");
HST_ALIAS(g_helmsmanCount, HST_SYMBOL("g_imageValues") " + 0x73fc");
HST_ALIAS(g_helmsmen, HST_SYMBOL("g_imageValues") " + 0x28d30");
HST_ALIAS(g_hireSlots, HST_SYMBOL("g_imageValues") " + 0x28eae");
HST_ALIAS(g_homeGoldTierUnk, HST_SYMBOL("g_imageValues") " + 0x731e");
HST_ALIAS(g_horizWallCell, HST_SYMBOL("g_imageValues") " + 0x20540");
HST_ALIAS(g_horizWallOffset, HST_SYMBOL("g_imageValues") " + 0x20544");
HST_ALIAS(g_hudModeUnk, HST_SYMBOL("g_imageValues") " + 0x73b1");
HST_ALIAS(g_inCombat, HST_SYMBOL("g_imageValues") " + 0x7362");
HST_ALIAS(g_inPortUnk, HST_SYMBOL("g_imageValues") " + 0x28edf");
HST_ALIAS(g_inVoyageLeg, HST_SYMBOL("g_imageValues") " + 0x733b");
HST_ALIAS(g_inZoneUnk, HST_SYMBOL("g_imageValues") " + 0x28edc");
HST_ALIAS(g_installedIsrIrq, HST_SYMBOL("g_imageValues") " + 0x7ef4");
HST_ALIAS(g_ioEnvironment, HST_SYMBOL("g_imageValues") " + 0x2cab0");
HST_ALIAS(g_isSailingUnk, HST_SYMBOL("g_imageValues") " + 0x7399");
HST_ALIAS(g_isrStack, HST_SYMBOL("g_imageValues") " + 0x7f00");
HST_ALIAS(g_lastCursorHeight, HST_SYMBOL("g_imageValues") " + 0x7a24");
HST_ALIAS(g_lastCursorWidth, HST_SYMBOL("g_imageValues") " + 0x7a20");
HST_ALIAS(g_lastCursorX, HST_SYMBOL("g_imageValues") " + 0x7a18");
HST_ALIAS(g_lastCursorY, HST_SYMBOL("g_imageValues") " + 0x7a1c");
HST_ALIAS(g_lastNationRelation, HST_SYMBOL("g_imageValues") " + 0x204dc");
HST_ALIAS(g_lastNewsMonth, HST_SYMBOL("g_imageValues") " + 0x28ed9");
HST_ALIAS(g_lastNewsYear, HST_SYMBOL("g_imageValues") " + 0x204d8");
HST_ALIAS(g_lastPaletteNum, HST_SYMBOL("g_imageValues") " + 0x745c");
HST_ALIAS(g_lastSeenArtCount, HST_SYMBOL("g_imageValues") " + 0x743c");
HST_ALIAS(g_leaveOutfit, HST_SYMBOL("g_imageValues") " + 0x7364");
HST_ALIAS(g_leaveVoyageRequestUnk, HST_SYMBOL("g_imageValues") " + 0x7230");
HST_ALIAS(g_leaveVoyageUnk, HST_SYMBOL("g_imageValues") " + 0x7315");
HST_ALIAS(g_ledgers, HST_SYMBOL("g_imageValues") " + 0x95ec");
HST_ALIAS(g_leftAngleUnk, HST_SYMBOL("g_imageValues") " + 0x20524");
HST_ALIAS(g_libraryMemoryLocked, HST_SYMBOL("g_imageValues") " + 0x890c");
HST_ALIAS(g_lightningPalUnk, HST_SYMBOL("g_imageValues") " + 0x1d6d4");
HST_ALIAS(g_logCallDepth, HST_SYMBOL("g_imageValues") " + 0x2c8c8");
HST_ALIAS(g_logClockHours, HST_SYMBOL("g_imageValues") " + 0x2c8c0");
HST_ALIAS(g_logClockHundredths, HST_SYMBOL("g_imageValues") " + 0x2c8d4");
HST_ALIAS(g_logClockMinutes, HST_SYMBOL("g_imageValues") " + 0x2c8d0");
HST_ALIAS(g_logClockSeconds, HST_SYMBOL("g_imageValues") " + 0x2c8cc");
HST_ALIAS(g_logEnabled, HST_SYMBOL("g_imageValues") " + 0x2c8b8");
HST_ALIAS(g_logMemoryLocked, HST_SYMBOL("g_imageValues") " + 0x7a6c");
HST_ALIAS(g_logNestedCalls, HST_SYMBOL("g_imageValues") " + 0x2c8bc");
HST_ALIAS(g_logTimer, HST_SYMBOL("g_imageValues") " + 0x2c8c4");
HST_ALIAS(g_lostControlFlagUnk, HST_SYMBOL("g_imageValues") " + 0x71f5");
HST_ALIAS(g_metaType, HST_SYMBOL("g_imageValues") " + 0x2cb54");
HST_ALIAS(g_metaValueUnk, HST_SYMBOL("g_imageValues") " + 0x2cb44");
HST_ALIAS(g_mixFlags, HST_SYMBOL("g_imageValues") " + 0x8b30");
HST_ALIAS(g_mixFracStep, HST_SYMBOL("g_imageValues") " + 0x8b44");
HST_ALIAS(g_mixSourceStep, HST_SYMBOL("g_imageValues") " + 0x8b48");
HST_ALIAS(g_mixStateEndUnk, HST_SYMBOL("g_imageValues") " + 0x8b50");
HST_ALIAS(g_month, HST_SYMBOL("g_imageValues") " + 0x73ac");
HST_ALIAS(g_mouseDirty, HST_SYMBOL("g_imageValues") " + 0x76c0");
HST_ALIAS(g_mouseEventMask, HST_SYMBOL("g_imageValues") " + 0x76be");
HST_ALIAS(g_mouseHandlerBusy, HST_SYMBOL("g_imageValues") " + 0x7704");
HST_ALIAS(g_mouseHeight, HST_SYMBOL("g_imageValues") " + 0x76e8");
HST_ALIAS(g_mouseId, HST_SYMBOL("g_imageValues") " + 0x76e0");
HST_ALIAS(g_mouseLeftDownUnk, HST_SYMBOL("g_imageValues") " + 0x76c4");
HST_ALIAS(g_mouseLeftHeld, HST_SYMBOL("g_imageValues") " + 0x76ce");
HST_ALIAS(g_mouseLeftUpLatchUnk, HST_SYMBOL("g_imageValues") " + 0x76ca");
HST_ALIAS(g_mouseLeftUpUnk, HST_SYMBOL("g_imageValues") " + 0x76c2");
HST_ALIAS(g_mouseRightDownHeldUnk, HST_SYMBOL("g_imageValues") " + 0x76d2");
HST_ALIAS(g_mouseRightDownLatchUnk, HST_SYMBOL("g_imageValues") " + 0x76cc");
HST_ALIAS(g_mouseRightDownUnk, HST_SYMBOL("g_imageValues") " + 0x76c8");
HST_ALIAS(g_mouseRightHeld, HST_SYMBOL("g_imageValues") " + 0x76d0");
HST_ALIAS(g_mouseRightUpUnk, HST_SYMBOL("g_imageValues") " + 0x76c6");
HST_ALIAS(g_mouseScale, HST_SYMBOL("g_imageValues") " + 0x2c8ac");
HST_ALIAS(g_mouseShown, HST_SYMBOL("g_imageValues") " + 0x76ec");
HST_ALIAS(g_mouseWidth, HST_SYMBOL("g_imageValues") " + 0x76e4");
HST_ALIAS(g_mouseX, HST_SYMBOL("g_imageValues") " + 0x76d8");
HST_ALIAS(g_mouseXInt, HST_SYMBOL("g_imageValues") " + 0x20500");
HST_ALIAS(g_mouseY, HST_SYMBOL("g_imageValues") " + 0x76da");
HST_ALIAS(g_mouseYInt, HST_SYMBOL("g_imageValues") " + 0x20504");
HST_ALIAS(g_moveDue, HST_SYMBOL("g_imageValues") " + 0x7424");
HST_ALIAS(g_musicOff, HST_SYMBOL("g_imageValues") " + 0x720d");
HST_ALIAS(g_musicOn, HST_SYMBOL("g_imageValues") " + 0x28ee3");
HST_ALIAS(g_musicSequenceNum, HST_SYMBOL("g_imageValues") " + 0x20688");
HST_ALIAS(g_nationHostileMonthsUnk, HST_SYMBOL("g_imageValues") " + 0x71dc");
HST_ALIAS(g_nationRelation, HST_SYMBOL("g_imageValues") " + 0x204ac");
HST_ALIAS(g_newCargo0, HST_SYMBOL("g_imageValues") " + 0x1ef78");
HST_ALIAS(g_newCargo1, HST_SYMBOL("g_imageValues") " + 0x1ef64");
HST_ALIAS(g_newCargo10, HST_SYMBOL("g_imageValues") " + 0x1ef58");
HST_ALIAS(g_newCargo11, HST_SYMBOL("g_imageValues") " + 0x1ef40");
HST_ALIAS(g_newCargo12, HST_SYMBOL("g_imageValues") " + 0x1ef5c");
HST_ALIAS(g_newCargo13, HST_SYMBOL("g_imageValues") " + 0x1ef48");
HST_ALIAS(g_newCargo14, HST_SYMBOL("g_imageValues") " + 0x1ef34");
HST_ALIAS(g_newCargo2, HST_SYMBOL("g_imageValues") " + 0x1ef80");
HST_ALIAS(g_newCargo3, HST_SYMBOL("g_imageValues") " + 0x1ef54");
HST_ALIAS(g_newCargo4, HST_SYMBOL("g_imageValues") " + 0x1ef30");
HST_ALIAS(g_newCargo5, HST_SYMBOL("g_imageValues") " + 0x1ef68");
HST_ALIAS(g_newCargo6, HST_SYMBOL("g_imageValues") " + 0x1ef6c");
HST_ALIAS(g_newCargo7, HST_SYMBOL("g_imageValues") " + 0x1ef44");
HST_ALIAS(g_newCargo8, HST_SYMBOL("g_imageValues") " + 0x1ef84");
HST_ALIAS(g_newCargo9, HST_SYMBOL("g_imageValues") " + 0x1ef3c");
HST_ALIAS(g_noteSlot, HST_SYMBOL("g_imageValues") " + 0x2cb38");
HST_ALIAS(g_oldTimerIsrOffset, HST_SYMBOL("g_imageValues") " + 0x7ed8");
HST_ALIAS(g_oldTimerIsrSegment, HST_SYMBOL("g_imageValues") " + 0x7edc");
HST_ALIAS(g_oldTimerVectorUnk, HST_SYMBOL("g_imageValues") " + 0x7ede");
HST_ALIAS(g_outfit, HST_SYMBOL("g_imageValues") " + 0xb92c");
HST_ALIAS(g_outfitItem, HST_SYMBOL("g_imageValues") " + 0x204f4");
HST_ALIAS(g_outfitPriceUnk, HST_SYMBOL("g_imageValues") " + 0x2050c");
HST_ALIAS(g_outfitValueUnk, HST_SYMBOL("g_imageValues") " + 0x204f8");
HST_ALIAS(g_pairMatrixUnk, HST_SYMBOL("g_imageValues") " + 0x1fc74");
HST_ALIAS(g_palette, HST_SYMBOL("g_imageValues") " + 0x1d9ec");
HST_ALIAS(g_paletteDirty, HST_SYMBOL("g_imageValues") " + 0x7a14");
HST_ALIAS(g_paletteHoldUnk, HST_SYMBOL("g_imageValues") " + 0x7a10");
HST_ALIAS(g_paletteRecordIndex, HST_SYMBOL("g_imageValues") " + 0x2c874");
HST_ALIAS(g_panGainTable, HST_SYMBOL("g_imageValues") " + 0x8910");
HST_ALIAS(g_passengerOffers, HST_SYMBOL("g_imageValues") " + 0x207e0");
HST_ALIAS(g_passengerTravel, HST_SYMBOL("g_imageValues") " + 0x28ee0");
HST_ALIAS(g_passengers, HST_SYMBOL("g_imageValues") " + 0xaedc");
HST_ALIAS(g_pendingStock0Unk, HST_SYMBOL("g_imageValues") " + 0x1f020");
HST_ALIAS(g_pendingStock10Unk, HST_SYMBOL("g_imageValues") " + 0x1efb4");
HST_ALIAS(g_pendingStock11Unk, HST_SYMBOL("g_imageValues") " + 0x1efa0");
HST_ALIAS(g_pendingStock12Unk, HST_SYMBOL("g_imageValues") " + 0x1efbc");
HST_ALIAS(g_pendingStock13Unk, HST_SYMBOL("g_imageValues") " + 0x1efa8");
HST_ALIAS(g_pendingStock14Unk, HST_SYMBOL("g_imageValues") " + 0x1ef8c");
HST_ALIAS(g_pendingStock1Unk, HST_SYMBOL("g_imageValues") " + 0x1f00c");
HST_ALIAS(g_pendingStock2Unk, HST_SYMBOL("g_imageValues") " + 0x1f028");
HST_ALIAS(g_pendingStock3Unk, HST_SYMBOL("g_imageValues") " + 0x1effc");
HST_ALIAS(g_pendingStock4Unk, HST_SYMBOL("g_imageValues") " + 0x1efe0");
HST_ALIAS(g_pendingStock5Unk, HST_SYMBOL("g_imageValues") " + 0x1f014");
HST_ALIAS(g_pendingStock6Unk, HST_SYMBOL("g_imageValues") " + 0x1efcc");
HST_ALIAS(g_pendingStock7Unk, HST_SYMBOL("g_imageValues") " + 0x1efa4");
HST_ALIAS(g_pendingStock8Unk, HST_SYMBOL("g_imageValues") " + 0x1efdc");
HST_ALIAS(g_pendingStock9Unk, HST_SYMBOL("g_imageValues") " + 0x1ef94");
HST_ALIAS(g_pitDivisor, HST_SYMBOL("g_imageValues") " + 0x7ee2");
HST_ALIAS(g_player, HST_SYMBOL("g_imageValues") " + 0x289d5");
HST_ALIAS(g_playerBatteries, HST_SYMBOL("g_imageValues") " + 0x8d74");
HST_ALIAS(g_playerConditionFactorUnk, HST_SYMBOL("g_imageValues") " + 0x206f8");
HST_ALIAS(g_playerFineX, HST_SYMBOL("g_imageValues") " + 0x736e");
HST_ALIAS(g_playerFineY, HST_SYMBOL("g_imageValues") " + 0x7372");
HST_ALIAS(g_playerHeading, HST_SYMBOL("g_imageValues") " + 0x7341");
HST_ALIAS(g_playerHullFactorUnk, HST_SYMBOL("g_imageValues") " + 0x206fc");
HST_ALIAS(g_playerMaxCannonsPerBattery, HST_SYMBOL("g_imageValues") " + 0x1f090");
HST_ALIAS(g_playerMoveSpeedUnk, HST_SYMBOL("g_imageValues") " + 0x20700");
HST_ALIAS(g_playerScaledSailSpeedUnk, HST_SYMBOL("g_imageValues") " + 0x2066c");
HST_ALIAS(g_playerWindAngleSpeedUnk, HST_SYMBOL("g_imageValues") " + 0x206f0");
HST_ALIAS(g_playerWindFactorUnk, HST_SYMBOL("g_imageValues") " + 0x206f4");
HST_ALIAS(g_playerX, HST_SYMBOL("g_imageValues") " + 0x7366");
HST_ALIAS(g_playerY, HST_SYMBOL("g_imageValues") " + 0x736a");
HST_ALIAS(g_portEvents, HST_SYMBOL("g_imageValues") " + 0x1dcec");
HST_ALIAS(g_portInfos, HST_SYMBOL("g_imageValues") " + 0x1f150");
HST_ALIAS(g_portPrices, HST_SYMBOL("g_imageValues") " + 0x125ac");
HST_ALIAS(g_portRecordsUnk, HST_SYMBOL("g_imageValues") " + 0x285c8");
HST_ALIAS(g_portScreenActiveUnk, HST_SYMBOL("g_imageValues") " + 0x28ee5");
HST_ALIAS(g_portStock0, HST_SYMBOL("g_imageValues") " + 0x1efd0");
HST_ALIAS(g_portStock1, HST_SYMBOL("g_imageValues") " + 0x1efc0");
HST_ALIAS(g_portStock10, HST_SYMBOL("g_imageValues") " + 0x1efb0");
HST_ALIAS(g_portStock11, HST_SYMBOL("g_imageValues") " + 0x1ef98");
HST_ALIAS(g_portStock12, HST_SYMBOL("g_imageValues") " + 0x1efb8");
HST_ALIAS(g_portStock13, HST_SYMBOL("g_imageValues") " + 0x1ef4c");
HST_ALIAS(g_portStock14, HST_SYMBOL("g_imageValues") " + 0x1ef38");
HST_ALIAS(g_portStock2, HST_SYMBOL("g_imageValues") " + 0x1efd4");
HST_ALIAS(g_portStock3, HST_SYMBOL("g_imageValues") " + 0x1efac");
HST_ALIAS(g_portStock4, HST_SYMBOL("g_imageValues") " + 0x1ef88");
HST_ALIAS(g_portStock5, HST_SYMBOL("g_imageValues") " + 0x1efc4");
HST_ALIAS(g_portStock6, HST_SYMBOL("g_imageValues") " + 0x1efc8");
HST_ALIAS(g_portStock7, HST_SYMBOL("g_imageValues") " + 0x1ef9c");
HST_ALIAS(g_portStock8, HST_SYMBOL("g_imageValues") " + 0x1efd8");
HST_ALIAS(g_portStock9, HST_SYMBOL("g_imageValues") " + 0x1ef90");
HST_ALIAS(g_portZone0SeenUnk, HST_SYMBOL("g_imageValues") " + 0x71fa");
HST_ALIAS(g_portZone1SeenUnk, HST_SYMBOL("g_imageValues") " + 0x71fb");
HST_ALIAS(g_ports, HST_SYMBOL("g_imageValues") " + 0x20814");
HST_ALIAS(g_preferences, HST_SYMBOL("g_imageValues") " + 0x2ca64");
HST_ALIAS(g_priceScaleUnk, HST_SYMBOL("g_imageValues") " + 0x73ad");
HST_ALIAS(g_rayCol, HST_SYMBOL("g_imageValues") " + 0x20520");
HST_ALIAS(g_rayRow, HST_SYMBOL("g_imageValues") " + 0x20518");
HST_ALIAS(g_raySteps, HST_SYMBOL("g_imageValues") " + 0xcbac");
HST_ALIAS(g_redrawPanelUnk, HST_SYMBOL("g_imageValues") " + 0x7331");
HST_ALIAS(g_regionPortTable, HST_SYMBOL("g_imageValues") " + 0x7263");
HST_ALIAS(g_regionRects, HST_SYMBOL("g_imageValues") " + 0xa99c");
HST_ALIAS(g_regionSpreadFlags, HST_SYMBOL("g_imageValues") " + 0x72d3");
HST_ALIAS(g_relationTableUnk, HST_SYMBOL("g_imageValues") " + 0x20554");
HST_ALIAS(g_revealedPortCount, HST_SYMBOL("g_imageValues") " + 0x28ede");
HST_ALIAS(g_rightAngleUnk, HST_SYMBOL("g_imageValues") " + 0x20528");
HST_ALIAS(g_roundAmmoTrade, HST_SYMBOL("g_imageValues") " + 0x1f08c");
HST_ALIAS(g_routeIndexUnk, HST_SYMBOL("g_imageValues") " + 0x28eda");
HST_ALIAS(g_routeRequested, HST_SYMBOL("g_imageValues") " + 0x7332");
HST_ALIAS(g_routeStateUnk, HST_SYMBOL("g_imageValues") " + 0x28ed7");
HST_ALIAS(g_sailSettingUnk, HST_SYMBOL("g_imageValues") " + 0x7316");
HST_ALIAS(g_sampleCodeLocked, HST_SYMBOL("g_imageValues") " + 0x8998");
HST_ALIAS(g_samplePos, HST_SYMBOL("g_imageValues") " + 0x8b34");
HST_ALIAS(g_savedCargo0, HST_SYMBOL("g_imageValues") " + 0x1ef74");
HST_ALIAS(g_savedCargo1, HST_SYMBOL("g_imageValues") " + 0x1ef60");
HST_ALIAS(g_savedCargo10, HST_SYMBOL("g_imageValues") " + 0x1ef1c");
HST_ALIAS(g_savedCargo11, HST_SYMBOL("g_imageValues") " + 0x1ef10");
HST_ALIAS(g_savedCargo12, HST_SYMBOL("g_imageValues") " + 0x1ef20");
HST_ALIAS(g_savedCargo13, HST_SYMBOL("g_imageValues") " + 0x1ef18");
HST_ALIAS(g_savedCargo14, HST_SYMBOL("g_imageValues") " + 0x1ef08");
HST_ALIAS(g_savedCargo2, HST_SYMBOL("g_imageValues") " + 0x1ef7c");
HST_ALIAS(g_savedCargo3, HST_SYMBOL("g_imageValues") " + 0x1ef50");
HST_ALIAS(g_savedCargo4, HST_SYMBOL("g_imageValues") " + 0x1ef04");
HST_ALIAS(g_savedCargo5, HST_SYMBOL("g_imageValues") " + 0x1ef24");
HST_ALIAS(g_savedCargo6, HST_SYMBOL("g_imageValues") " + 0x1ef28");
HST_ALIAS(g_savedCargo7, HST_SYMBOL("g_imageValues") " + 0x1ef14");
HST_ALIAS(g_savedCargo8, HST_SYMBOL("g_imageValues") " + 0x1ef2c");
HST_ALIAS(g_savedCargo9, HST_SYMBOL("g_imageValues") " + 0x1ef0c");
HST_ALIAS(g_savedColorByte0Unk, HST_SYMBOL("g_imageValues") " + 0x2c8b2");
HST_ALIAS(g_savedColorByte1Unk, HST_SYMBOL("g_imageValues") " + 0x2c8b0");
HST_ALIAS(g_savedColorByte2Unk, HST_SYMBOL("g_imageValues") " + 0x2c8b1");
HST_ALIAS(g_savedInterruptFlags, HST_SYMBOL("g_imageValues") " + 0x2caac");
HST_ALIAS(g_savedIsrOffset, HST_SYMBOL("g_imageValues") " + 0x7efc");
HST_ALIAS(g_savedIsrSelector, HST_SYMBOL("g_imageValues") " + 0x7ef8");
HST_ALIAS(g_savedTextUnk, HST_SYMBOL("g_imageValues") " + 0x28ec9");
HST_ALIAS(g_scrollDelay, HST_SYMBOL("g_imageValues") " + 0x7205");
HST_ALIAS(g_scrollSpeed, HST_SYMBOL("g_imageValues") " + 0x739f");
HST_ALIAS(g_seaBandRow2Unk, HST_SYMBOL("g_imageValues") " + 0x7359");
HST_ALIAS(g_seaBandRowUnk, HST_SYMBOL("g_imageValues") " + 0x7355");
HST_ALIAS(g_seaColumnIndexUnk, HST_SYMBOL("g_imageValues") " + 0x20514");
HST_ALIAS(g_seaEventCountUnk, HST_SYMBOL("g_imageValues") " + 0x742f");
HST_ALIAS(g_seaEventIndexUnk, HST_SYMBOL("g_imageValues") " + 0x733a");
HST_ALIAS(g_seaFillCellUnk, HST_SYMBOL("g_imageValues") " + 0x2068c");
HST_ALIAS(g_seaMarkers, HST_SYMBOL("g_imageValues") " + 0x9664");
HST_ALIAS(g_seaScreenDirty, HST_SYMBOL("g_imageValues") " + 0x73b8");
HST_ALIAS(g_seaScrollUnk, HST_SYMBOL("g_imageValues") " + 0x734d");
HST_ALIAS(g_seaSpriteDelayUnk, HST_SYMBOL("g_imageValues") " + 0x741a");
HST_ALIAS(g_seaSpriteFrameUnk, HST_SYMBOL("g_imageValues") " + 0x732b");
HST_ALIAS(g_seaViewX, HST_SYMBOL("g_imageValues") " + 0x20508");
HST_ALIAS(g_seaViewY, HST_SYMBOL("g_imageValues") " + 0x204f0");
HST_ALIAS(g_sectionValueUnk, HST_SYMBOL("g_imageValues") " + 0x204fc");
HST_ALIAS(g_selectedGood, HST_SYMBOL("g_imageValues") " + 0x742d");
HST_ALIAS(g_selectedPort, HST_SYMBOL("g_imageValues") " + 0x73b3");
HST_ALIAS(g_sellModeUnk, HST_SYMBOL("g_imageValues") " + 0x742e");
HST_ALIAS(g_sellSumIndex, HST_SYMBOL("g_imageValues") " + 0x20680");
HST_ALIAS(g_sequenceLocked, HST_SYMBOL("g_imageValues") " + 0x8a20");
HST_ALIAS(g_sequenceServiceBusy, HST_SYMBOL("g_imageValues") " + 0x8a1c");
HST_ALIAS(g_sequenceTickPeriodUnk, HST_SYMBOL("g_imageValues") " + 0x2cb40");
HST_ALIAS(g_sequencesLeft, HST_SYMBOL("g_imageValues") " + 0x2cb3c");
HST_ALIAS(g_setupFlagUnk, HST_SYMBOL("g_imageValues") " + 0x285c6");
HST_ALIAS(g_shipClasses, HST_SYMBOL("g_imageValues") " + 0x1fc98");
HST_ALIAS(g_shipGoodBase0, HST_SYMBOL("g_imageValues") " + 0x1f09c");
HST_ALIAS(g_shipGoodBase1, HST_SYMBOL("g_imageValues") " + 0x1f0a0");
HST_ALIAS(g_shipGoodBase10, HST_SYMBOL("g_imageValues") " + 0x1f0c4");
HST_ALIAS(g_shipGoodBase11, HST_SYMBOL("g_imageValues") " + 0x1f0c8");
HST_ALIAS(g_shipGoodBase14, HST_SYMBOL("g_imageValues") " + 0x1f0d4");
HST_ALIAS(g_shipGoodBase2, HST_SYMBOL("g_imageValues") " + 0x1f0a4");
HST_ALIAS(g_shipGoodBase3, HST_SYMBOL("g_imageValues") " + 0x1f0a8");
HST_ALIAS(g_shipGoodBase5, HST_SYMBOL("g_imageValues") " + 0x1f0b0");
HST_ALIAS(g_shipGoodBase6, HST_SYMBOL("g_imageValues") " + 0x1f0b4");
HST_ALIAS(g_shipGoodBase7, HST_SYMBOL("g_imageValues") " + 0x1f0b8");
HST_ALIAS(g_shipGoodBase8, HST_SYMBOL("g_imageValues") " + 0x1f0bc");
HST_ALIAS(g_shipGoodBase9, HST_SYMBOL("g_imageValues") " + 0x1f0c0");
HST_ALIAS(g_shipGoodUnits0, HST_SYMBOL("g_imageValues") " + 0x1f0d8");
HST_ALIAS(g_shipGoodUnits1, HST_SYMBOL("g_imageValues") " + 0x1f0dc");
HST_ALIAS(g_shipGoodUnits10, HST_SYMBOL("g_imageValues") " + 0x1f100");
HST_ALIAS(g_shipGoodUnits11, HST_SYMBOL("g_imageValues") " + 0x1f104");
HST_ALIAS(g_shipGoodUnits12, HST_SYMBOL("g_imageValues") " + 0x1f108");
HST_ALIAS(g_shipGoodUnits13, HST_SYMBOL("g_imageValues") " + 0x1f10c");
HST_ALIAS(g_shipGoodUnits14, HST_SYMBOL("g_imageValues") " + 0x1f110");
HST_ALIAS(g_shipGoodUnits2, HST_SYMBOL("g_imageValues") " + 0x1f0e0");
HST_ALIAS(g_shipGoodUnits3, HST_SYMBOL("g_imageValues") " + 0x1f0e4");
HST_ALIAS(g_shipGoodUnits4, HST_SYMBOL("g_imageValues") " + 0x1f0e8");
HST_ALIAS(g_shipGoodUnits5, HST_SYMBOL("g_imageValues") " + 0x1f0ec");
HST_ALIAS(g_shipGoodUnits6, HST_SYMBOL("g_imageValues") " + 0x1f0f0");
HST_ALIAS(g_shipGoodUnits7, HST_SYMBOL("g_imageValues") " + 0x1f0f4");
HST_ALIAS(g_shipGoodUnits8, HST_SYMBOL("g_imageValues") " + 0x1f0f8");
HST_ALIAS(g_shipGoodUnits9, HST_SYMBOL("g_imageValues") " + 0x1f0fc");
HST_ALIAS(g_shipOfferCount, HST_SYMBOL("g_imageValues") " + 0x73fa");
HST_ALIAS(g_shipOffers, HST_SYMBOL("g_imageValues") " + 0xac3c");
HST_ALIAS(g_shipOnOrder, HST_SYMBOL("g_imageValues") " + 0x7363");
HST_ALIAS(g_ships, HST_SYMBOL("g_imageValues") " + 0x1fd1c");
HST_ALIAS(g_shotDistanceScales, HST_SYMBOL("g_imageValues") " + 0x1dd04");
HST_ALIAS(g_shots, HST_SYMBOL("g_imageValues") " + 0x20694");
HST_ALIAS(g_sizeScaleUnk, HST_SYMBOL("g_imageValues") " + 0x723b");
HST_ALIAS(g_skipPaletteUnk, HST_SYMBOL("g_imageValues") " + 0x71fe");
HST_ALIAS(g_slotInfos, HST_SYMBOL("g_imageValues") " + 0x28d71");
HST_ALIAS(g_soundDmaSetting, HST_SYMBOL("g_imageValues") " + 0x28ed6");
HST_ALIAS(g_soundDriver, HST_SYMBOL("g_imageValues") " + 0x28ed3");
HST_ALIAS(g_soundIo, HST_SYMBOL("g_imageValues") " + 0x1d9d4");
HST_ALIAS(g_soundIrqIndex, HST_SYMBOL("g_imageValues") " + 0x28ed5");
HST_ALIAS(g_soundPortIndex, HST_SYMBOL("g_imageValues") " + 0x28ed4");
HST_ALIAS(g_soundReady, HST_SYMBOL("g_imageValues") " + 0x28ee4");
HST_ALIAS(g_soundSlotCount, HST_SYMBOL("g_imageValues") " + 0x20684");
HST_ALIAS(g_soundSlotSize, HST_SYMBOL("g_imageValues") " + 0x1564c");
HST_ALIAS(g_spawnCountdownUnk, HST_SYMBOL("g_imageValues") " + 0x740e");
HST_ALIAS(g_spriteViewIndex, HST_SYMBOL("g_imageValues") " + 0x7434");
HST_ALIAS(g_startTime, HST_SYMBOL("g_imageValues") " + 0x2c8d8");
HST_ALIAS(g_stepIntPlusOneUnk, HST_SYMBOL("g_imageValues") " + 0x8b4c");
HST_ALIAS(g_stepsSinceEventUnk, HST_SYMBOL("g_imageValues") " + 0x7429");
HST_ALIAS(g_stopAtPortUnk, HST_SYMBOL("g_imageValues") " + 0x7360");
HST_ALIAS(g_stormActive, HST_SYMBOL("g_imageValues") " + 0x7377");
HST_ALIAS(g_stormPalUnk, HST_SYMBOL("g_imageValues") " + 0x1d3d4");
HST_ALIAS(g_stormRollCountUnk, HST_SYMBOL("g_imageValues") " + 0x7416");
HST_ALIAS(g_stormTickUnk, HST_SYMBOL("g_imageValues") " + 0x7412");
HST_ALIAS(g_streamBuffer0, HST_SYMBOL("g_imageValues") " + 0x1566c");
HST_ALIAS(g_streamBuffer1, HST_SYMBOL("g_imageValues") " + 0x194ec");
HST_ALIAS(g_streamFileHandle, HST_SYMBOL("g_imageValues") " + 0x7213");
HST_ALIAS(g_streamOpen, HST_SYMBOL("g_imageValues") " + 0x7217");
HST_ALIAS(g_suppliesFruit, HST_SYMBOL("g_imageValues") " + 0x1f080");
HST_ALIAS(g_suppliesMeat, HST_SYMBOL("g_imageValues") " + 0x1f098");
HST_ALIAS(g_suppliesPlanks, HST_SYMBOL("g_imageValues") " + 0x1f078");
HST_ALIAS(g_suppliesRum, HST_SYMBOL("g_imageValues") " + 0x1f094");
HST_ALIAS(g_suppliesSailcloth, HST_SYMBOL("g_imageValues") " + 0x1f074");
HST_ALIAS(g_suppliesSmallArms, HST_SYMBOL("g_imageValues") " + 0x1f07c");
HST_ALIAS(g_suppliesWater, HST_SYMBOL("g_imageValues") " + 0x1f070");
HST_ALIAS(g_synthMemoryLocked, HST_SYMBOL("g_imageValues") " + 0x8a30");
HST_ALIAS(g_tallTextureOffsets, HST_SYMBOL("g_imageValues") " + 0x7460");
HST_ALIAS(g_target, HST_SYMBOL("g_imageValues") " + 0xaecc");
HST_ALIAS(g_tavernApprenticeMorale, HST_SYMBOL("g_imageValues") " + 0x7405");
HST_ALIAS(g_tavernOption0Unk, HST_SYMBOL("g_imageValues") " + 0x73f5");
HST_ALIAS(g_tavernOption1Unk, HST_SYMBOL("g_imageValues") " + 0x73f6");
HST_ALIAS(g_tavernOption2Unk, HST_SYMBOL("g_imageValues") " + 0x73f7");
HST_ALIAS(g_tavernOutcomeUnk, HST_SYMBOL("g_imageValues") " + 0x28ee1");
HST_ALIAS(g_tavernPeople, HST_SYMBOL("g_imageValues") " + 0x20802");
HST_ALIAS(g_tavernSailorMorale, HST_SYMBOL("g_imageValues") " + 0x7401");
HST_ALIAS(g_tavernSoldierMorale, HST_SYMBOL("g_imageValues") " + 0x73fd");
HST_ALIAS(g_tavernStepUnk, HST_SYMBOL("g_imageValues") " + 0x28ed8");
HST_ALIAS(g_textureOffsets, HST_SYMBOL("g_imageValues") " + 0x74a0");
HST_ALIAS(g_timbreChunk, HST_SYMBOL("g_imageValues") " + 0x2cb58");
HST_ALIAS(g_timbreRequest, HST_SYMBOL("g_imageValues") " + 0x8a24");
HST_ALIAS(g_timerDataSegment, HST_SYMBOL("g_imageValues") " + 0x7ef2");
HST_ALIAS(g_timerElapsedUs, HST_SYMBOL("g_imageValues") " + 0x7dd8");
HST_ALIAS(g_timerInterruptDepth, HST_SYMBOL("g_imageValues") " + 0x7eea");
HST_ALIAS(g_timerIntervalUs, HST_SYMBOL("g_imageValues") " + 0x7ee6");
HST_ALIAS(g_timerLockCount, HST_SYMBOL("g_imageValues") " + 0x7eee");
HST_ALIAS(g_timerPendingCalls, HST_SYMBOL("g_imageValues") " + 0x7e58");
HST_ALIAS(g_timerPeriodUs, HST_SYMBOL("g_imageValues") " + 0x7e18");
HST_ALIAS(g_timerSavedSs, HST_SYMBOL("g_imageValues") " + 0x8900");
HST_ALIAS(g_timerState, HST_SYMBOL("g_imageValues") " + 0x7d98");
HST_ALIAS(g_timerTickCount, HST_SYMBOL("g_imageValues") " + 0x2c894");
HST_ALIAS(g_timerUserValues, HST_SYMBOL("g_imageValues") " + 0x7e98");
HST_ALIAS(g_trackEnded, HST_SYMBOL("g_imageValues") " + 0x2cb4c");
HST_ALIAS(g_tradeGold, HST_SYMBOL("g_imageValues") " + 0x1ef70");
HST_ALIAS(g_tradeQuantity, HST_SYMBOL("g_imageValues") " + 0x739b");
HST_ALIAS(g_turnTick, HST_SYMBOL("g_imageValues") " + 0x7333");
HST_ALIAS(g_turnTicks, HST_SYMBOL("g_imageValues") " + 0x7349");
HST_ALIAS(g_unchartedEventUnk, HST_SYMBOL("g_imageValues") " + 0x741f");
HST_ALIAS(g_unchartedWarned, HST_SYMBOL("g_imageValues") " + 0x741e");
HST_ALIAS(g_unchartedZones, HST_SYMBOL("g_imageValues") " + 0x8c84");
HST_ALIAS(g_value9733CUnk, HST_SYMBOL("g_imageValues") " + 0x733c");
HST_ALIAS(g_value9735FUnk, HST_SYMBOL("g_imageValues") " + 0x735f");
HST_ALIAS(g_value97376Unk, HST_SYMBOL("g_imageValues") " + 0x7376");
HST_ALIAS(g_value97448Unk, HST_SYMBOL("g_imageValues") " + 0x7448");
HST_ALIAS(g_vertWallCell, HST_SYMBOL("g_imageValues") " + 0x20538");
HST_ALIAS(g_vertWallOffset, HST_SYMBOL("g_imageValues") " + 0x20548");
HST_ALIAS(g_vesaBank, HST_SYMBOL("g_imageValues") " + 0x752c");
HST_ALIAS(g_viewColumns, HST_SYMBOL("g_imageValues") " + 0xaf2c");
HST_ALIAS(g_viewFrameCount, HST_SYMBOL("g_imageValues") " + 0x7345");
HST_ALIAS(g_viewHeading, HST_SYMBOL("g_imageValues") " + 0x733d");
HST_ALIAS(g_viewRightColumns, HST_SYMBOL("g_imageValues") " + 0x7351");
HST_ALIAS(g_visibleObjects, HST_SYMBOL("g_imageValues") " + 0x1399c");
HST_ALIAS(g_visitClassUnk, HST_SYMBOL("g_imageValues") " + 0x73f9");
HST_ALIAS(g_visitPortIndex, HST_SYMBOL("g_imageValues") " + 0x7409");
HST_ALIAS(g_volleyBaseHits, HST_SYMBOL("g_imageValues") " + 0x204c4");
HST_ALIAS(g_volleyHits, HST_SYMBOL("g_imageValues") " + 0x204d0");
HST_ALIAS(g_volleyRange, HST_SYMBOL("g_imageValues") " + 0x204cc");
HST_ALIAS(g_volleyUnk, HST_SYMBOL("g_imageValues") " + 0x204d4");
HST_ALIAS(g_voyageEvent, HST_SYMBOL("g_imageValues") " + 0x7338");
HST_ALIAS(g_voyageStop, HST_SYMBOL("g_imageValues") " + 0x7339");
HST_ALIAS(g_voyageViewIndex, HST_SYMBOL("g_imageValues") " + 0x735e");
HST_ALIAS(g_waveTimerUnk, HST_SYMBOL("g_imageValues") " + 0x731a");
HST_ALIAS(g_waveVariantTimerUnk, HST_SYMBOL("g_imageValues") " + 0x735d");
HST_ALIAS(g_waveVariantUnk, HST_SYMBOL("g_imageValues") " + 0x7337");
HST_ALIAS(g_windAngleFactor, HST_SYMBOL("g_imageValues") " + 0x737c");
HST_ALIAS(g_windDirection, HST_SYMBOL("g_imageValues") " + 0x2051c");
HST_ALIAS(g_windLevelUnk, HST_SYMBOL("g_imageValues") " + 0x739a");
HST_ALIAS(g_windOptionUnk, HST_SYMBOL("g_imageValues") " + 0x73b7");
HST_ALIAS(g_windSpeed, HST_SYMBOL("g_imageValues") " + 0x20510");
HST_ALIAS(g_workCargo0, HST_SYMBOL("g_imageValues") " + 0x1f114");
HST_ALIAS(g_workCargo1, HST_SYMBOL("g_imageValues") " + 0x1f118");
HST_ALIAS(g_workCargo10, HST_SYMBOL("g_imageValues") " + 0x1f13c");
HST_ALIAS(g_workCargo11, HST_SYMBOL("g_imageValues") " + 0x1f140");
HST_ALIAS(g_workCargo12, HST_SYMBOL("g_imageValues") " + 0x1f144");
HST_ALIAS(g_workCargo13, HST_SYMBOL("g_imageValues") " + 0x1f148");
HST_ALIAS(g_workCargo14, HST_SYMBOL("g_imageValues") " + 0x1f14c");
HST_ALIAS(g_workCargo2, HST_SYMBOL("g_imageValues") " + 0x1f11c");
HST_ALIAS(g_workCargo3, HST_SYMBOL("g_imageValues") " + 0x1f120");
HST_ALIAS(g_workCargo4, HST_SYMBOL("g_imageValues") " + 0x1f124");
HST_ALIAS(g_workCargo5, HST_SYMBOL("g_imageValues") " + 0x1f128");
HST_ALIAS(g_workCargo6, HST_SYMBOL("g_imageValues") " + 0x1f12c");
HST_ALIAS(g_workCargo7, HST_SYMBOL("g_imageValues") " + 0x1f130");
HST_ALIAS(g_workCargo8, HST_SYMBOL("g_imageValues") " + 0x1f134");
HST_ALIAS(g_workCargo9, HST_SYMBOL("g_imageValues") " + 0x1f138");
HST_ALIAS(g_workStartUnk12, HST_SYMBOL("g_imageValues") " + 0x1f0cc");
HST_ALIAS(g_workStartUnk13, HST_SYMBOL("g_imageValues") " + 0x1f0d0");
HST_ALIAS(g_workStartUnk4, HST_SYMBOL("g_imageValues") " + 0x1f0ac");
HST_ALIAS(g_unused97209Unk, HST_SYMBOL("g_imageValues") " + 0x7209");
HST_ALIAS(g_unused97378Unk, HST_SYMBOL("g_imageValues") " + 0x7378");
HST_ALIAS(g_unused973F8Unk, HST_SYMBOL("g_imageValues") " + 0x73f8");
HST_ALIAS(g_unused9752EUnk, HST_SYMBOL("g_imageValues") " + 0x752e");

/* The scalars of each record type: width and count. */
static const HstUnits g_unitsDriverRegs[] = { { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 0, 0 } };
typedef char CheckUnitsDriverRegs[sizeof(DriverRegs) == 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 ? 1 : -1];
static const HstUnits g_unitsRect[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsRect[sizeof(Rect) == 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsViewColumn[] = { { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 0, 0 } };
typedef char CheckUnitsViewColumn[sizeof(ViewColumn) == 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 ? 1 : -1];
static const HstUnits g_unitsPort[] = { { 1, (21) }, { 4, 1 }, { 4, (7) }, { 1, (12) }, { 4, 1 }, { 4, 1 }, { 4, (3) }, { 4, 1 }, { 4, 1 }, { 4, (15) }, { 4, (15) }, { 4, (15) }, { 4, (15) }, { 1, (60) }, { 4, (15) }, { 4, (15) }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsPort[sizeof(Port) == 1 * (21) + 4 * 1 + 4 * (7) + 1 * (12) + 4 * 1 + 4 * 1 + 4 * (3) + 4 * 1 + 4 * 1 + 4 * (15) + 4 * (15) + 4 * (15) + 4 * (15) + 1 * (60) + 4 * (15) + 4 * (15) + 4 * 1 + 1 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsPortInfo[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, (20) }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsPortInfo[sizeof(PortInfo) == 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * (20) + 1 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsPortReveal[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsPortReveal[sizeof(PortReveal) == 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsPortPrice[] = { { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsPortPrice[sizeof(PortPrice) == 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsShipClass[] = { { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsShipClass[sizeof(ShipClass) == 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsCannonBattery[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsCannonBattery[sizeof(CannonBattery) == 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsShip[] = { { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, (16) }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, (12) }, { 4, (12) }, { 4, (3) }, { 4, (3) }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 1, (8) }, { 1, (8) }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, (1) }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, (6) }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsShip[sizeof(Ship) == 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * (16) + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * (12) + 4 * (12) + 4 * (3) + 4 * (3) + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 1 * (8) + 1 * (8) + 1 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * (1) + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * (6) + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsShipOffer[] = { { 1, 1 }, { 4, (12) }, { 4, (12) }, { 4, (6) }, { 1, (8) }, { 4, 1 }, { 4, 1 }, { 1, (12) }, { 1, (12) }, { 1, (3) }, { 0, 0 } };
typedef char CheckUnitsShipOffer[sizeof(ShipOffer) == 1 * 1 + 4 * (12) + 4 * (12) + 4 * (6) + 1 * (8) + 4 * 1 + 4 * 1 + 1 * (12) + 1 * (12) + 1 * (3) ? 1 : -1];
static const HstUnits g_unitsPassenger[] = { { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsPassenger[sizeof(Passenger) == 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsPassengerOffer[] = { { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsPassengerOffer[sizeof(PassengerOffer) == 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsPerson[] = { { 1, 1 }, { 1, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsPerson[sizeof(Person) == 1 * 1 + 1 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsBankAccount[] = { { 4, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsBankAccount[sizeof(BankAccount) == 4 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsLedger[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsLedger[sizeof(Ledger) == 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsUnchartedZone[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsUnchartedZone[sizeof(UnchartedZone) == 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsChartMarker[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsChartMarker[sizeof(ChartMarker) == 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsChart[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, (20) }, { 0, 0 } };
typedef char CheckUnitsChart[sizeof(Chart) == 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * (20) ? 1 : -1];
static const HstUnits g_unitsCannonType[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsCannonType[sizeof(CannonType) == 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsSeaMarker[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsSeaMarker[sizeof(SeaMarker) == 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsRoutePoint[] = { { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsRoutePoint[sizeof(RoutePoint) == 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsHelmsman[] = { { 1, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsHelmsman[sizeof(Helmsman) == 1 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsSlotInfoUnk[] = { { 1, 1 }, { 1, (44) }, { 0, 0 } };
typedef char CheckUnitsSlotInfoUnk[sizeof(SlotInfoUnk) == 1 * 1 + 1 * (44) ? 1 : -1];
static const HstUnits g_unitsHireSlot[] = { { 1, (3) }, { 1, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsHireSlot[sizeof(HireSlot) == 1 * (3) + 1 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsEventSlot[] = { { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsEventSlot[sizeof(EventSlot) == 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsPortEvent[] = { { 1, 1 }, { 1, 1 }, { 0, 0 } };
typedef char CheckUnitsPortEvent[sizeof(PortEvent) == 1 * 1 + 1 * 1 ? 1 : -1];
static const HstUnits g_unitsShot[] = { { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsShot[sizeof(Shot) == 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsVisibleObject[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsVisibleObject[sizeof(VisibleObject) == 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsRayStep[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsRayStep[sizeof(RayStep) == 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsDistanceScale[] = { { 2, 1 }, { 2, 1 }, { 0, 0 } };
typedef char CheckUnitsDistanceScale[sizeof(DistanceScale) == 2 * 1 + 2 * 1 ? 1 : -1];
static const HstUnits g_unitsDistanceStep[] = { { 2, 1 }, { 2, 1 }, { 0, 0 } };
typedef char CheckUnitsDistanceStep[sizeof(DistanceStep) == 2 * 1 + 2 * 1 ? 1 : -1];
static const HstUnits g_unitsAnimSequence[] = { { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, (4) }, { 1, 1 }, { 1, 1 }, { 1, (20) }, { 0, 0 } };
typedef char CheckUnitsAnimSequence[sizeof(AnimSequence) == 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * (4) + 1 * 1 + 1 * 1 + 1 * (20) ? 1 : -1];
static const HstUnits g_unitsGoodTotals[] = { { 4, (15) }, { 4, (15) }, { 0, 0 } };
typedef char CheckUnitsGoodTotals[sizeof(GoodTotals) == 4 * (15) + 4 * (15) ? 1 : -1];
static const HstUnits g_unitsCommission[] = { { 1, 1 }, { 4, 1 }, { 4, 1 }, { 1, (49) }, { 0, 0 } };
typedef char CheckUnitsCommission[sizeof(Commission) == 1 * 1 + 4 * 1 + 4 * 1 + 1 * (49) ? 1 : -1];
static const HstUnits g_unitsPortRecordsUnk[] = { { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, (16) }, { 0, 0 } };
typedef char CheckUnitsPortRecordsUnk[sizeof(PortRecordsUnk) == 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * (16) ? 1 : -1];
static const HstUnits g_unitsPlayer[] = { { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, (4) }, { 4, 1 }, { 1, 1 }, { 1, (6) }, { 1, 1 }, { 4, (15) }, { 4, 1 }, { 1, (20) }, { 1, (20) }, { 4, (12) }, { 4, (12) }, { 4, (3) }, { 4, (3) }, { 1, (8) }, { 1, (12) }, { 1, (12) }, { 1, (6) }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, (1) }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, (4) }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, (12) }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, (12) }, { 4, 1 }, { 1, (24) }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, (20) }, { 4, (18) }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, (62) }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, 1 }, { 1, (6) }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 1, (3) }, { 0, 0 } };
typedef char CheckUnitsPlayer[sizeof(Player) == 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * (4) + 4 * 1 + 1 * 1 + 1 * (6) + 1 * 1 + 4 * (15) + 4 * 1 + 1 * (20) + 1 * (20) + 4 * (12) + 4 * (12) + 4 * (3) + 4 * (3) + 1 * (8) + 1 * (12) + 1 * (12) + 1 * (6) + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * (1) + 1 * 1 + 1 * 1 + 1 * 1 + 1 * (4) + 4 * 1 + 4 * 1 + 4 * 1 + 1 * (12) + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * (12) + 4 * 1 + 1 * (24) + 4 * 1 + 4 * 1 + 4 * 1 + 4 * (20) + 4 * (18) + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * (62) + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * 1 + 1 * (6) + 1 * 1 + 1 * 1 + 1 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 + 1 * (3) ? 1 : -1];
static const HstUnits g_unitsEncounter[] = { { 1, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsEncounter[sizeof(Encounter) == 1 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsOutfitWork[] = { { 4, (12) }, { 4, (12) }, { 4, (3) }, { 4, (3) }, { 1, (8) }, { 0, 0 } };
typedef char CheckUnitsOutfitWork[sizeof(OutfitWork) == 4 * (12) + 4 * (12) + 4 * (3) + 4 * (3) + 1 * (8) ? 1 : -1];
static const HstUnits g_unitsSeaTarget[] = { { 4, 1 }, { 4, 1 }, { 4, 1 }, { 4, 1 }, { 0, 0 } };
typedef char CheckUnitsSeaTarget[sizeof(SeaTarget) == 4 * 1 + 4 * 1 + 4 * 1 + 4 * 1 ? 1 : -1];
static const HstUnits g_unitsSoundIo[] = { { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 4, (4) }, { 0, 0 } };
typedef char CheckUnitsSoundIo[sizeof(SoundIo) == 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 4 * (4) ? 1 : -1];
static const HstUnits g_unitsPcxHeader[] = { { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 1, (48) }, { 1, 1 }, { 1, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 1, (54) }, { 0, 0 } };
typedef char CheckUnitsPcxHeader[sizeof(PcxHeader) == 1 * 1 + 1 * 1 + 1 * 1 + 1 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 1 * (48) + 1 * 1 + 1 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 2 * 1 + 1 * (54) ? 1 : -1];
static const HstUnits g_units1[] = { { 1, 1 }, { 0, 0 } };
static const HstUnits g_units2[] = { { 2, 1 }, { 0, 0 } };
static const HstUnits g_units4[] = { { 4, 1 }, { 0, 0 } };

const HstRecordType g_recordTypes[] = {
    { "DriverRegs", sizeof(DriverRegs), g_unitsDriverRegs },
    { "Rect", sizeof(Rect), g_unitsRect },
    { "ViewColumn", sizeof(ViewColumn), g_unitsViewColumn },
    { "Port", sizeof(Port), g_unitsPort },
    { "PortInfo", sizeof(PortInfo), g_unitsPortInfo },
    { "PortReveal", sizeof(PortReveal), g_unitsPortReveal },
    { "PortPrice", sizeof(PortPrice), g_unitsPortPrice },
    { "ShipClass", sizeof(ShipClass), g_unitsShipClass },
    { "CannonBattery", sizeof(CannonBattery), g_unitsCannonBattery },
    { "Ship", sizeof(Ship), g_unitsShip },
    { "ShipOffer", sizeof(ShipOffer), g_unitsShipOffer },
    { "Passenger", sizeof(Passenger), g_unitsPassenger },
    { "PassengerOffer", sizeof(PassengerOffer), g_unitsPassengerOffer },
    { "Person", sizeof(Person), g_unitsPerson },
    { "BankAccount", sizeof(BankAccount), g_unitsBankAccount },
    { "Ledger", sizeof(Ledger), g_unitsLedger },
    { "UnchartedZone", sizeof(UnchartedZone), g_unitsUnchartedZone },
    { "ChartMarker", sizeof(ChartMarker), g_unitsChartMarker },
    { "Chart", sizeof(Chart), g_unitsChart },
    { "CannonType", sizeof(CannonType), g_unitsCannonType },
    { "SeaMarker", sizeof(SeaMarker), g_unitsSeaMarker },
    { "RoutePoint", sizeof(RoutePoint), g_unitsRoutePoint },
    { "Helmsman", sizeof(Helmsman), g_unitsHelmsman },
    { "SlotInfoUnk", sizeof(SlotInfoUnk), g_unitsSlotInfoUnk },
    { "HireSlot", sizeof(HireSlot), g_unitsHireSlot },
    { "EventSlot", sizeof(EventSlot), g_unitsEventSlot },
    { "PortEvent", sizeof(PortEvent), g_unitsPortEvent },
    { "Shot", sizeof(Shot), g_unitsShot },
    { "VisibleObject", sizeof(VisibleObject), g_unitsVisibleObject },
    { "RayStep", sizeof(RayStep), g_unitsRayStep },
    { "DistanceScale", sizeof(DistanceScale), g_unitsDistanceScale },
    { "DistanceStep", sizeof(DistanceStep), g_unitsDistanceStep },
    { "AnimSequence", sizeof(AnimSequence), g_unitsAnimSequence },
    { "GoodTotals", sizeof(GoodTotals), g_unitsGoodTotals },
    { "Commission", sizeof(Commission), g_unitsCommission },
    { "PortRecordsUnk", sizeof(PortRecordsUnk), g_unitsPortRecordsUnk },
    { "Player", sizeof(Player), g_unitsPlayer },
    { "Encounter", sizeof(Encounter), g_unitsEncounter },
    { "OutfitWork", sizeof(OutfitWork), g_unitsOutfitWork },
    { "SeaTarget", sizeof(SeaTarget), g_unitsSeaTarget },
    { "SoundIo", sizeof(SoundIo), g_unitsSoundIo },
    { "PcxHeader", sizeof(PcxHeader), g_unitsPcxHeader },
};
const int g_recordTypeCount = (int)(sizeof g_recordTypes / sizeof g_recordTypes[0]);

/* The globals of the data object: address, size, size of one element, its scalars. */
const HstLayout g_layouts[] = {
    { 0x971d0, sizeof g_fileError, 4, g_units4 },
    { 0x971dc, sizeof g_nationHostileMonthsUnk, 4, g_units4 },
    { 0x971f4, sizeof g_closeEncounterUnk, 1, g_units1 },
    { 0x971f5, sizeof g_lostControlFlagUnk, 1, g_units1 },
    { 0x971f6, sizeof g_currentPort, 4, g_units4 },
    { 0x971fa, sizeof g_portZone0SeenUnk, 1, g_units1 },
    { 0x971fb, sizeof g_portZone1SeenUnk, 1, g_units1 },
    { 0x971fc, sizeof g_activeEvent, 1, g_units1 },
    { 0x971fe, sizeof g_skipPaletteUnk, 1, g_units1 },
    { 0x971ff, sizeof g_eventType, 1, g_units1 },
    { 0x97200, sizeof g_eventTimerUnk, 1, g_units1 },
    { 0x97201, sizeof g_eventLocked, 1, g_units1 },
    { 0x97202, sizeof g_crewShortUnk, 1, g_units1 },
    { 0x97203, sizeof g_departurePortUnk, 1, g_units1 },
    { 0x97204, sizeof g_cabinActiveUnk, 1, g_units1 },
    { 0x97205, sizeof g_scrollDelay, 4, g_units4 },
    { 0x97209, sizeof g_unused97209Unk, 4, g_units4 },
    { 0x9720d, sizeof g_musicOff, 1, g_units1 },
    { 0x9720e, sizeof g_digitalOff, 1, g_units1 },
    { 0x97213, sizeof g_streamFileHandle, 4, g_units4 },
    { 0x97217, sizeof g_streamOpen, 1, g_units1 },
    { 0x97218, sizeof g_fireSpriteUnk, 4, g_units4 },
    { 0x97230, sizeof g_leaveVoyageRequestUnk, 1, g_units1 },
    { 0x97231, sizeof g_digitalAllowedUnk, 1, g_units1 },
    { 0x97232, sizeof g_animationsOn, 1, g_units1 },
    { 0x97233, sizeof g_eventKindSeenUnk, 1, g_units1 },
    { 0x9723b, sizeof g_sizeScaleUnk, 4, g_units4 },
    { 0x97263, sizeof g_regionPortTable, 1, g_units1 },
    { 0x972d3, sizeof g_regionSpreadFlags, 1, g_units1 },
    { 0x97313, sizeof g_eventCount, 1, g_units1 },
    { 0x97314, sizeof g_freezeCheatUnk, 1, g_units1 },
    { 0x97315, sizeof g_leaveVoyageUnk, 1, g_units1 },
    { 0x97316, sizeof g_sailSettingUnk, 4, g_units4 },
    { 0x9731a, sizeof g_waveTimerUnk, 4, g_units4 },
    { 0x9731e, sizeof g_homeGoldTierUnk, 1, g_units1 },
    { 0x9731f, sizeof g_estatePriceUnk0, 4, g_units4 },
    { 0x97323, sizeof g_estatePriceUnk1, 4, g_units4 },
    { 0x97327, sizeof g_estatePriceUnk2, 4, g_units4 },
    { 0x9732b, sizeof g_seaSpriteFrameUnk, 1, g_units1 },
    { 0x9732c, sizeof g_chartCheckInterval, 4, g_units4 },
    { 0x97330, sizeof g_enemyGunportsOpened, 1, g_units1 },
    { 0x97331, sizeof g_redrawPanelUnk, 1, g_units1 },
    { 0x97332, sizeof g_routeRequested, 1, g_units1 },
    { 0x97333, sizeof g_turnTick, 4, g_units4 },
    { 0x97337, sizeof g_waveVariantUnk, 1, g_units1 },
    { 0x97338, sizeof g_voyageEvent, 1, g_units1 },
    { 0x97339, sizeof g_voyageStop, 1, g_units1 },
    { 0x9733a, sizeof g_seaEventIndexUnk, 1, g_units1 },
    { 0x9733b, sizeof g_inVoyageLeg, 1, g_units1 },
    { 0x9733c, sizeof g_value9733CUnk, 1, g_units1 },
    { 0x9733d, sizeof g_viewHeading, 4, g_units4 },
    { 0x97341, sizeof g_playerHeading, 4, g_units4 },
    { 0x97345, sizeof g_viewFrameCount, 4, g_units4 },
    { 0x97349, sizeof g_turnTicks, 4, g_units4 },
    { 0x9734d, sizeof g_seaScrollUnk, 4, g_units4 },
    { 0x97351, sizeof g_viewRightColumns, 4, g_units4 },
    { 0x97355, sizeof g_seaBandRowUnk, 4, g_units4 },
    { 0x97359, sizeof g_seaBandRow2Unk, 4, g_units4 },
    { 0x9735d, sizeof g_waveVariantTimerUnk, 1, g_units1 },
    { 0x9735e, sizeof g_voyageViewIndex, 1, g_units1 },
    { 0x9735f, sizeof g_value9735FUnk, 1, g_units1 },
    { 0x97360, sizeof g_stopAtPortUnk, 1, g_units1 },
    { 0x97361, sizeof g_courseLampUnk, 1, g_units1 },
    { 0x97362, sizeof g_inCombat, 1, g_units1 },
    { 0x97363, sizeof g_shipOnOrder, 1, g_units1 },
    { 0x97364, sizeof g_leaveOutfit, 1, g_units1 },
    { 0x97366, sizeof g_playerX, 4, g_units4 },
    { 0x9736a, sizeof g_playerY, 4, g_units4 },
    { 0x9736e, sizeof g_playerFineX, 4, g_units4 },
    { 0x97372, sizeof g_playerFineY, 4, g_units4 },
    { 0x97376, sizeof g_value97376Unk, 1, g_units1 },
    { 0x97377, sizeof g_stormActive, 1, g_units1 },
    { 0x97378, sizeof g_unused97378Unk, 4, g_units4 },
    { 0x9737c, sizeof g_windAngleFactor, 4, g_units4 },
    { 0x97398, sizeof g_activeShipCount, 1, g_units1 },
    { 0x97399, sizeof g_isSailingUnk, 1, g_units1 },
    { 0x9739a, sizeof g_windLevelUnk, 1, g_units1 },
    { 0x9739b, sizeof g_tradeQuantity, 4, g_units4 },
    { 0x9739f, sizeof g_scrollSpeed, 4, g_units4 },
    { 0x973a7, sizeof g_buttonHeld, 1, g_units1 },
    { 0x973a8, sizeof g_gameYear, 4, g_units4 },
    { 0x973ac, sizeof g_month, 1, g_units1 },
    { 0x973ad, sizeof g_priceScaleUnk, 4, g_units4 },
    { 0x973b1, sizeof g_hudModeUnk, 1, g_units1 },
    { 0x973b2, sizeof g_hasRoute, 1, g_units1 },
    { 0x973b3, sizeof g_selectedPort, 4, g_units4 },
    { 0x973b7, sizeof g_windOptionUnk, 1, g_units1 },
    { 0x973b8, sizeof g_seaScreenDirty, 1, g_units1 },
    { 0x973b9, sizeof g_encounterRadiusUnk, 1, g_units1 },
    { 0x973e5, sizeof g_chartClipRect, sizeof(Rect), g_unitsRect },
    { 0x973f5, sizeof g_tavernOption0Unk, 1, g_units1 },
    { 0x973f6, sizeof g_tavernOption1Unk, 1, g_units1 },
    { 0x973f7, sizeof g_tavernOption2Unk, 1, g_units1 },
    { 0x973f8, sizeof g_unused973F8Unk, 1, g_units1 },
    { 0x973f9, sizeof g_visitClassUnk, 1, g_units1 },
    { 0x973fa, sizeof g_shipOfferCount, 1, g_units1 },
    { 0x973fb, sizeof g_chartCount, 1, g_units1 },
    { 0x973fc, sizeof g_helmsmanCount, 1, g_units1 },
    { 0x973fd, sizeof g_tavernSoldierMorale, 4, g_units4 },
    { 0x97401, sizeof g_tavernSailorMorale, 4, g_units4 },
    { 0x97405, sizeof g_tavernApprenticeMorale, 4, g_units4 },
    { 0x97409, sizeof g_visitPortIndex, 4, g_units4 },
    { 0x9740d, sizeof g_blinkPhase, 1, g_units1 },
    { 0x9740e, sizeof g_spawnCountdownUnk, 4, g_units4 },
    { 0x97412, sizeof g_stormTickUnk, 4, g_units4 },
    { 0x97416, sizeof g_stormRollCountUnk, 4, g_units4 },
    { 0x9741a, sizeof g_seaSpriteDelayUnk, 4, g_units4 },
    { 0x9741e, sizeof g_unchartedWarned, 1, g_units1 },
    { 0x9741f, sizeof g_unchartedEventUnk, 1, g_units1 },
    { 0x97420, sizeof g_chartCheckCounter, 4, g_units4 },
    { 0x97424, sizeof g_moveDue, 1, g_units1 },
    { 0x97429, sizeof g_stepsSinceEventUnk, 4, g_units4 },
    { 0x9742d, sizeof g_selectedGood, 1, g_units1 },
    { 0x9742e, sizeof g_sellModeUnk, 1, g_units1 },
    { 0x9742f, sizeof g_seaEventCountUnk, 4, g_units4 },
    { 0x97434, sizeof g_spriteViewIndex, 1, g_units1 },
    { 0x97438, sizeof g_batterySideUnk, 1, g_units1 },
    { 0x9743c, sizeof g_lastSeenArtCount, 1, g_units1 },
    { 0x97444, sizeof g_animSetupFlag, 4, g_units4 },
    { 0x97448, sizeof g_value97448Unk, 4, g_units4 },
    { 0x9744c, sizeof g_animPaletteCount, 4, g_units4 },
    { 0x97458, sizeof g_animSequenceCount, 4, g_units4 },
    { 0x9745c, sizeof g_lastPaletteNum, 4, g_units4 },
    { 0x97460, sizeof g_tallTextureOffsets, 4, g_units4 },
    { 0x974a0, sizeof g_textureOffsets, 4, g_units4 },
    { 0x9751c, sizeof g_defaultClipRect, sizeof(Rect), g_unitsRect },
    { 0x9752c, sizeof g_vesaBank, 2, g_units2 },
    { 0x9752e, sizeof g_unused9752EUnk, 1, g_units1 },
    { 0x976be, sizeof g_mouseEventMask, 2, g_units2 },
    { 0x976c0, sizeof g_mouseDirty, 2, g_units2 },
    { 0x976c2, sizeof g_mouseLeftUpUnk, 2, g_units2 },
    { 0x976c4, sizeof g_mouseLeftDownUnk, 2, g_units2 },
    { 0x976c6, sizeof g_mouseRightUpUnk, 2, g_units2 },
    { 0x976c8, sizeof g_mouseRightDownUnk, 2, g_units2 },
    { 0x976ca, sizeof g_mouseLeftUpLatchUnk, 2, g_units2 },
    { 0x976cc, sizeof g_mouseRightDownLatchUnk, 2, g_units2 },
    { 0x976ce, sizeof g_mouseLeftHeld, 2, g_units2 },
    { 0x976d0, sizeof g_mouseRightHeld, 2, g_units2 },
    { 0x976d2, sizeof g_mouseRightDownHeldUnk, 2, g_units2 },
    { 0x976d8, sizeof g_mouseX, 2, g_units2 },
    { 0x976da, sizeof g_mouseY, 2, g_units2 },
    { 0x976e0, sizeof g_mouseId, 4, g_units4 },
    { 0x976e4, sizeof g_mouseWidth, 4, g_units4 },
    { 0x976e8, sizeof g_mouseHeight, 4, g_units4 },
    { 0x976ec, sizeof g_mouseShown, 4, g_units4 },
    { 0x976f0, sizeof g_cursorBackX, 4, g_units4 },
    { 0x976f4, sizeof g_cursorBackY, 4, g_units4 },
    { 0x976f8, sizeof g_cursorBackWidth, 4, g_units4 },
    { 0x976fc, sizeof g_cursorBackHeight, 4, g_units4 },
    { 0x97700, sizeof g_copyToScreenFlag, 4, g_units4 },
    { 0x97704, sizeof g_mouseHandlerBusy, 4, g_units4 },
    { 0x97710, sizeof g_defaultPalette, 1, g_units1 },
    { 0x97a10, sizeof g_paletteHoldUnk, 4, g_units4 },
    { 0x97a14, sizeof g_paletteDirty, 4, g_units4 },
    { 0x97a18, sizeof g_lastCursorX, 4, g_units4 },
    { 0x97a1c, sizeof g_lastCursorY, 4, g_units4 },
    { 0x97a20, sizeof g_lastCursorWidth, 4, g_units4 },
    { 0x97a24, sizeof g_lastCursorHeight, 4, g_units4 },
    { 0x97a6c, sizeof g_logMemoryLocked, 4, g_units4 },
    { 0x97d98, sizeof g_timerState, 4, g_units4 },
    { 0x97dd4, sizeof g_chainTimerState, 4, g_units4 },
    { 0x97dd8, sizeof g_timerElapsedUs, 4, g_units4 },
    { 0x97e18, sizeof g_timerPeriodUs, 4, g_units4 },
    { 0x97e58, sizeof g_timerPendingCalls, 4, g_units4 },
    { 0x97e94, sizeof g_chainTimerPending, 4, g_units4 },
    { 0x97e98, sizeof g_timerUserValues, 4, g_units4 },
    { 0x97ed8, sizeof g_oldTimerIsrOffset, 4, g_units4 },
    { 0x97edc, sizeof g_oldTimerIsrSegment, 2, g_units2 },
    { 0x97ede, sizeof g_oldTimerVectorUnk, 4, g_units4 },
    { 0x97ee2, sizeof g_pitDivisor, 4, g_units4 },
    { 0x97ee6, sizeof g_timerIntervalUs, 4, g_units4 },
    { 0x97eea, sizeof g_timerInterruptDepth, 4, g_units4 },
    { 0x97eee, sizeof g_timerLockCount, 4, g_units4 },
    { 0x97ef2, sizeof g_timerDataSegment, 2, g_units2 },
    { 0x97ef4, sizeof g_installedIsrIrq, 4, g_units4 },
    { 0x97ef8, sizeof g_savedIsrSelector, 4, g_units4 },
    { 0x97efc, sizeof g_savedIsrOffset, 4, g_units4 },
    { 0x97f00, sizeof g_isrStack, 1, g_units1 },
    { 0x98900, sizeof g_timerSavedSs, 2, g_units2 },
    { 0x98908, sizeof g_driverTimerBusy, 4, g_units4 },
    { 0x9890c, sizeof g_libraryMemoryLocked, 4, g_units4 },
    { 0x98910, sizeof g_panGainTable, 1, g_units1 },
    { 0x98990, sizeof g_digCallbackActive, 4, g_units4 },
    { 0x98994, sizeof g_digMemoryLocked, 4, g_units4 },
    { 0x98998, sizeof g_sampleCodeLocked, 4, g_units4 },
    { 0x9899c, sizeof g_gtlFilenamePrefix, 1, g_units1 },
    { 0x98a1c, sizeof g_sequenceServiceBusy, 4, g_units4 },
    { 0x98a20, sizeof g_sequenceLocked, 4, g_units4 },
    { 0x98a30, sizeof g_synthMemoryLocked, 4, g_units4 },
    { 0x98b30, sizeof g_mixFlags, 4, g_units4 },
    { 0x98b34, sizeof g_samplePos, 4, g_units4 },
    { 0x98b44, sizeof g_mixFracStep, 4, g_units4 },
    { 0x98b48, sizeof g_mixSourceStep, 4, g_units4 },
    { 0x98b4c, sizeof g_stepIntPlusOneUnk, 4, g_units4 },
    { 0x98b50, sizeof g_mixStateEndUnk, 4, g_units4 },
    { 0x98c84, sizeof g_unchartedZones, sizeof(UnchartedZone), g_unitsUnchartedZone },
    { 0x98d74, sizeof g_playerBatteries, sizeof(CannonBattery), g_unitsCannonBattery },
    { 0x98ddc, sizeof g_chartMarkers, sizeof(ChartMarker), g_unitsChartMarker },
    { 0x9928c, sizeof g_charts, sizeof(Chart), g_unitsChart },
    { 0x9955c, sizeof g_cannonTypes, sizeof(CannonType), g_unitsCannonType },
    { 0x995ec, sizeof g_ledgers, sizeof(Ledger), g_unitsLedger },
    { 0x99664, sizeof g_seaMarkers, sizeof(SeaMarker), g_unitsSeaMarker },
    { 0x9a924, sizeof g_goodTotals, sizeof(GoodTotals), g_unitsGoodTotals },
    { 0x9a99c, sizeof g_regionRects, sizeof(Rect), g_unitsRect },
    { 0x9ac3c, sizeof g_shipOffers, sizeof(ShipOffer), g_unitsShipOffer },
    { 0x9aecc, sizeof g_target, sizeof(SeaTarget), g_unitsSeaTarget },
    { 0x9aedc, sizeof g_passengers, sizeof(Passenger), g_unitsPassenger },
    { 0x9af2c, sizeof g_viewColumns, sizeof(ViewColumn), g_unitsViewColumn },
    { 0x9b92c, sizeof g_outfit, sizeof(OutfitWork), g_unitsOutfitWork },
    { 0x9b9ac, sizeof g_distanceSteps, sizeof(DistanceStep), g_unitsDistanceStep },
    { 0x9cbac, sizeof g_raySteps, sizeof(RayStep), g_unitsRayStep },
    { 0xa25ac, sizeof g_portPrices, sizeof(PortPrice), g_unitsPortPrice },
    { 0xa279c, sizeof g_distanceScales, sizeof(DistanceScale), g_unitsDistanceScale },
    { 0xa399c, sizeof g_visibleObjects, sizeof(VisibleObject), g_unitsVisibleObject },
    { 0xa39fc, sizeof g_blockA39FCUnk, 1, g_units1 },
    { 0xa3af4, sizeof g_gossipMessages, 1, g_units1 },
    { 0xa564c, sizeof g_soundSlotSize, 4, g_units4 },
    { 0xa566c, sizeof g_streamBuffer0, 1, g_units1 },
    { 0xa94ec, sizeof g_streamBuffer1, 1, g_units1 },
    { 0xad3d4, sizeof g_stormPalUnk, 1, g_units1 },
    { 0xad6d4, sizeof g_lightningPalUnk, 1, g_units1 },
    { 0xad9d4, sizeof g_soundIo, sizeof(SoundIo), g_unitsSoundIo },
    { 0xad9ec, sizeof g_palette, 1, g_units1 },
    { 0xadcec, sizeof g_portEvents, sizeof(PortEvent), g_unitsPortEvent },
    { 0xadd04, sizeof g_shotDistanceScales, sizeof(DistanceScale), g_unitsDistanceScale },
    { 0xaef04, sizeof g_savedCargo4, 4, g_units4 },
    { 0xaef08, sizeof g_savedCargo14, 4, g_units4 },
    { 0xaef0c, sizeof g_savedCargo9, 4, g_units4 },
    { 0xaef10, sizeof g_savedCargo11, 4, g_units4 },
    { 0xaef14, sizeof g_savedCargo7, 4, g_units4 },
    { 0xaef18, sizeof g_savedCargo13, 4, g_units4 },
    { 0xaef1c, sizeof g_savedCargo10, 4, g_units4 },
    { 0xaef20, sizeof g_savedCargo12, 4, g_units4 },
    { 0xaef24, sizeof g_savedCargo5, 4, g_units4 },
    { 0xaef28, sizeof g_savedCargo6, 4, g_units4 },
    { 0xaef2c, sizeof g_savedCargo8, 4, g_units4 },
    { 0xaef30, sizeof g_newCargo4, 4, g_units4 },
    { 0xaef34, sizeof g_newCargo14, 4, g_units4 },
    { 0xaef38, sizeof g_portStock14, 4, g_units4 },
    { 0xaef3c, sizeof g_newCargo9, 4, g_units4 },
    { 0xaef40, sizeof g_newCargo11, 4, g_units4 },
    { 0xaef44, sizeof g_newCargo7, 4, g_units4 },
    { 0xaef48, sizeof g_newCargo13, 4, g_units4 },
    { 0xaef4c, sizeof g_portStock13, 4, g_units4 },
    { 0xaef50, sizeof g_savedCargo3, 4, g_units4 },
    { 0xaef54, sizeof g_newCargo3, 4, g_units4 },
    { 0xaef58, sizeof g_newCargo10, 4, g_units4 },
    { 0xaef5c, sizeof g_newCargo12, 4, g_units4 },
    { 0xaef60, sizeof g_savedCargo1, 4, g_units4 },
    { 0xaef64, sizeof g_newCargo1, 4, g_units4 },
    { 0xaef68, sizeof g_newCargo5, 4, g_units4 },
    { 0xaef6c, sizeof g_newCargo6, 4, g_units4 },
    { 0xaef70, sizeof g_tradeGold, 4, g_units4 },
    { 0xaef74, sizeof g_savedCargo0, 4, g_units4 },
    { 0xaef78, sizeof g_newCargo0, 4, g_units4 },
    { 0xaef7c, sizeof g_savedCargo2, 4, g_units4 },
    { 0xaef80, sizeof g_newCargo2, 4, g_units4 },
    { 0xaef84, sizeof g_newCargo8, 4, g_units4 },
    { 0xaef88, sizeof g_portStock4, 4, g_units4 },
    { 0xaef8c, sizeof g_pendingStock14Unk, 4, g_units4 },
    { 0xaef90, sizeof g_portStock9, 4, g_units4 },
    { 0xaef94, sizeof g_pendingStock9Unk, 4, g_units4 },
    { 0xaef98, sizeof g_portStock11, 4, g_units4 },
    { 0xaef9c, sizeof g_portStock7, 4, g_units4 },
    { 0xaefa0, sizeof g_pendingStock11Unk, 4, g_units4 },
    { 0xaefa4, sizeof g_pendingStock7Unk, 4, g_units4 },
    { 0xaefa8, sizeof g_pendingStock13Unk, 4, g_units4 },
    { 0xaefac, sizeof g_portStock3, 4, g_units4 },
    { 0xaefb0, sizeof g_portStock10, 4, g_units4 },
    { 0xaefb4, sizeof g_pendingStock10Unk, 4, g_units4 },
    { 0xaefb8, sizeof g_portStock12, 4, g_units4 },
    { 0xaefbc, sizeof g_pendingStock12Unk, 4, g_units4 },
    { 0xaefc0, sizeof g_portStock1, 4, g_units4 },
    { 0xaefc4, sizeof g_portStock5, 4, g_units4 },
    { 0xaefc8, sizeof g_portStock6, 4, g_units4 },
    { 0xaefcc, sizeof g_pendingStock6Unk, 4, g_units4 },
    { 0xaefd0, sizeof g_portStock0, 4, g_units4 },
    { 0xaefd4, sizeof g_portStock2, 4, g_units4 },
    { 0xaefd8, sizeof g_portStock8, 4, g_units4 },
    { 0xaefdc, sizeof g_pendingStock8Unk, 4, g_units4 },
    { 0xaefe0, sizeof g_pendingStock4Unk, 4, g_units4 },
    { 0xaefe4, sizeof g_boughtUnits4, 4, g_units4 },
    { 0xaefe8, sizeof g_boughtUnits14, 4, g_units4 },
    { 0xaefec, sizeof g_boughtUnits9, 4, g_units4 },
    { 0xaeff0, sizeof g_boughtUnits11, 4, g_units4 },
    { 0xaeff4, sizeof g_boughtUnits7, 4, g_units4 },
    { 0xaeff8, sizeof g_boughtUnits13, 4, g_units4 },
    { 0xaeffc, sizeof g_pendingStock3Unk, 4, g_units4 },
    { 0xaf000, sizeof g_boughtUnits3, 4, g_units4 },
    { 0xaf004, sizeof g_boughtUnits10, 4, g_units4 },
    { 0xaf008, sizeof g_boughtUnits12, 4, g_units4 },
    { 0xaf00c, sizeof g_pendingStock1Unk, 4, g_units4 },
    { 0xaf010, sizeof g_boughtUnits1, 4, g_units4 },
    { 0xaf014, sizeof g_pendingStock5Unk, 4, g_units4 },
    { 0xaf018, sizeof g_boughtUnits5, 4, g_units4 },
    { 0xaf01c, sizeof g_boughtUnits6, 4, g_units4 },
    { 0xaf020, sizeof g_pendingStock0Unk, 4, g_units4 },
    { 0xaf024, sizeof g_goodPendingUnits0, 4, g_units4 },
    { 0xaf028, sizeof g_pendingStock2Unk, 4, g_units4 },
    { 0xaf02c, sizeof g_boughtUnits2, 4, g_units4 },
    { 0xaf030, sizeof g_boughtUnits8, 4, g_units4 },
    { 0xaf034, sizeof g_goodAvgPrice, 4, g_units4 },
    { 0xaf070, sizeof g_suppliesWater, 4, g_units4 },
    { 0xaf074, sizeof g_suppliesSailcloth, 4, g_units4 },
    { 0xaf078, sizeof g_suppliesPlanks, 4, g_units4 },
    { 0xaf07c, sizeof g_suppliesSmallArms, 4, g_units4 },
    { 0xaf080, sizeof g_suppliesFruit, 4, g_units4 },
    { 0xaf084, sizeof g_grapeAmmoTrade, 4, g_units4 },
    { 0xaf088, sizeof g_chainAmmoTrade, 4, g_units4 },
    { 0xaf08c, sizeof g_roundAmmoTrade, 4, g_units4 },
    { 0xaf090, sizeof g_playerMaxCannonsPerBattery, 4, g_units4 },
    { 0xaf094, sizeof g_suppliesRum, 4, g_units4 },
    { 0xaf098, sizeof g_suppliesMeat, 4, g_units4 },
    { 0xaf09c, sizeof g_shipGoodBase0, 4, g_units4 },
    { 0xaf0a0, sizeof g_shipGoodBase1, 4, g_units4 },
    { 0xaf0a4, sizeof g_shipGoodBase2, 4, g_units4 },
    { 0xaf0a8, sizeof g_shipGoodBase3, 4, g_units4 },
    { 0xaf0ac, sizeof g_workStartUnk4, 4, g_units4 },
    { 0xaf0b0, sizeof g_shipGoodBase5, 4, g_units4 },
    { 0xaf0b4, sizeof g_shipGoodBase6, 4, g_units4 },
    { 0xaf0b8, sizeof g_shipGoodBase7, 4, g_units4 },
    { 0xaf0bc, sizeof g_shipGoodBase8, 4, g_units4 },
    { 0xaf0c0, sizeof g_shipGoodBase9, 4, g_units4 },
    { 0xaf0c4, sizeof g_shipGoodBase10, 4, g_units4 },
    { 0xaf0c8, sizeof g_shipGoodBase11, 4, g_units4 },
    { 0xaf0cc, sizeof g_workStartUnk12, 4, g_units4 },
    { 0xaf0d0, sizeof g_workStartUnk13, 4, g_units4 },
    { 0xaf0d4, sizeof g_shipGoodBase14, 4, g_units4 },
    { 0xaf0d8, sizeof g_shipGoodUnits0, 4, g_units4 },
    { 0xaf0dc, sizeof g_shipGoodUnits1, 4, g_units4 },
    { 0xaf0e0, sizeof g_shipGoodUnits2, 4, g_units4 },
    { 0xaf0e4, sizeof g_shipGoodUnits3, 4, g_units4 },
    { 0xaf0e8, sizeof g_shipGoodUnits4, 4, g_units4 },
    { 0xaf0ec, sizeof g_shipGoodUnits5, 4, g_units4 },
    { 0xaf0f0, sizeof g_shipGoodUnits6, 4, g_units4 },
    { 0xaf0f4, sizeof g_shipGoodUnits7, 4, g_units4 },
    { 0xaf0f8, sizeof g_shipGoodUnits8, 4, g_units4 },
    { 0xaf0fc, sizeof g_shipGoodUnits9, 4, g_units4 },
    { 0xaf100, sizeof g_shipGoodUnits10, 4, g_units4 },
    { 0xaf104, sizeof g_shipGoodUnits11, 4, g_units4 },
    { 0xaf108, sizeof g_shipGoodUnits12, 4, g_units4 },
    { 0xaf10c, sizeof g_shipGoodUnits13, 4, g_units4 },
    { 0xaf110, sizeof g_shipGoodUnits14, 4, g_units4 },
    { 0xaf114, sizeof g_workCargo0, 4, g_units4 },
    { 0xaf118, sizeof g_workCargo1, 4, g_units4 },
    { 0xaf11c, sizeof g_workCargo2, 4, g_units4 },
    { 0xaf120, sizeof g_workCargo3, 4, g_units4 },
    { 0xaf124, sizeof g_workCargo4, 4, g_units4 },
    { 0xaf128, sizeof g_workCargo5, 4, g_units4 },
    { 0xaf12c, sizeof g_workCargo6, 4, g_units4 },
    { 0xaf130, sizeof g_workCargo7, 4, g_units4 },
    { 0xaf134, sizeof g_workCargo8, 4, g_units4 },
    { 0xaf138, sizeof g_workCargo9, 4, g_units4 },
    { 0xaf13c, sizeof g_workCargo10, 4, g_units4 },
    { 0xaf140, sizeof g_workCargo11, 4, g_units4 },
    { 0xaf144, sizeof g_workCargo12, 4, g_units4 },
    { 0xaf148, sizeof g_workCargo13, 4, g_units4 },
    { 0xaf14c, sizeof g_workCargo14, 4, g_units4 },
    { 0xaf150, sizeof g_portInfos, sizeof(PortInfo), g_unitsPortInfo },
    { 0xafc74, sizeof g_pairMatrixUnk, 1, g_units1 },
    { 0xafc98, sizeof g_shipClasses, sizeof(ShipClass), g_unitsShipClass },
    { 0xafd1c, sizeof g_ships, sizeof(Ship), g_unitsShip },
    { 0xb0470, sizeof g_combatXUnk, 4, g_units4 },
    { 0xb048c, sizeof g_combatYUnk, 4, g_units4 },
    { 0xb04ac, sizeof g_nationRelation, 1, g_units1 },
    { 0xb04c4, sizeof g_volleyBaseHits, 4, g_units4 },
    { 0xb04cc, sizeof g_volleyRange, 4, g_units4 },
    { 0xb04d0, sizeof g_volleyHits, 4, g_units4 },
    { 0xb04d4, sizeof g_volleyUnk, 4, g_units4 },
    { 0xb04d8, sizeof g_lastNewsYear, 4, g_units4 },
    { 0xb04dc, sizeof g_lastNationRelation, 1, g_units1 },
    { 0xb04f0, sizeof g_seaViewY, 4, g_units4 },
    { 0xb04f4, sizeof g_outfitItem, 4, g_units4 },
    { 0xb04f8, sizeof g_outfitValueUnk, 4, g_units4 },
    { 0xb04fc, sizeof g_sectionValueUnk, 4, g_units4 },
    { 0xb0500, sizeof g_mouseXInt, 4, g_units4 },
    { 0xb0504, sizeof g_mouseYInt, 4, g_units4 },
    { 0xb0508, sizeof g_seaViewX, 4, g_units4 },
    { 0xb050c, sizeof g_outfitPriceUnk, 4, g_units4 },
    { 0xb0510, sizeof g_windSpeed, 4, g_units4 },
    { 0xb0514, sizeof g_seaColumnIndexUnk, 4, g_units4 },
    { 0xb0518, sizeof g_rayRow, 4, g_units4 },
    { 0xb051c, sizeof g_windDirection, 4, g_units4 },
    { 0xb0520, sizeof g_rayCol, 4, g_units4 },
    { 0xb0524, sizeof g_leftAngleUnk, 4, g_units4 },
    { 0xb0528, sizeof g_rightAngleUnk, 4, g_units4 },
    { 0xb0538, sizeof g_vertWallCell, 4, g_units4 },
    { 0xb0540, sizeof g_horizWallCell, 4, g_units4 },
    { 0xb0544, sizeof g_horizWallOffset, 4, g_units4 },
    { 0xb0548, sizeof g_vertWallOffset, 4, g_units4 },
    { 0xb054c, sizeof g_goldBarHeight, 4, g_units4 },
    { 0xb0550, sizeof g_gossipCount, 4, g_units4 },
    { 0xb0554, sizeof g_relationTableUnk, 1, g_units1 },
    { 0xb0590, sizeof g_eventSlots, sizeof(EventSlot), g_unitsEventSlot },
    { 0xb066c, sizeof g_playerScaledSailSpeedUnk, 4, g_units4 },
    { 0xb0670, sizeof g_currentSoundSize, 4, g_units4 },
    { 0xb0680, sizeof g_sellSumIndex, 4, g_units4 },
    { 0xb0684, sizeof g_soundSlotCount, 4, g_units4 },
    { 0xb0688, sizeof g_musicSequenceNum, 4, g_units4 },
    { 0xb068c, sizeof g_seaFillCellUnk, 4, g_units4 },
    { 0xb0694, sizeof g_shots, sizeof(Shot), g_unitsShot },
    { 0xb06f0, sizeof g_playerWindAngleSpeedUnk, 4, g_units4 },
    { 0xb06f4, sizeof g_playerWindFactorUnk, 4, g_units4 },
    { 0xb06f8, sizeof g_playerConditionFactorUnk, 4, g_units4 },
    { 0xb06fc, sizeof g_playerHullFactorUnk, 4, g_units4 },
    { 0xb0700, sizeof g_playerMoveSpeedUnk, 4, g_units4 },
    { 0xb070c, sizeof g_delayTable, 4, g_units4 },
    { 0xb0770, sizeof g_artPrice, 4, g_units4 },
    { 0xb0774, sizeof g_driveRootUnk, 1, g_units1 },
    { 0xb0788, sizeof g_commission, sizeof(Commission), g_unitsCommission },
    { 0xb07c2, sizeof g_bankAccounts, sizeof(BankAccount), g_unitsBankAccount },
    { 0xb07e0, sizeof g_passengerOffers, sizeof(PassengerOffer), g_unitsPassengerOffer },
    { 0xb0802, sizeof g_tavernPeople, sizeof(Person), g_unitsPerson },
    { 0xb0814, sizeof g_ports, sizeof(Port), g_unitsPort },
    { 0xb85c6, sizeof g_setupFlagUnk, 1, g_units1 },
    { 0xb85c8, sizeof g_portRecordsUnk, sizeof(PortRecordsUnk), g_unitsPortRecordsUnk },
    { 0xb89d5, sizeof g_player, sizeof(Player), g_unitsPlayer },
    { 0xb8d30, sizeof g_helmsmen, sizeof(Helmsman), g_unitsHelmsman },
    { 0xb8d71, sizeof g_slotInfos, sizeof(SlotInfoUnk), g_unitsSlotInfoUnk },
    { 0xb8eae, sizeof g_hireSlots, sizeof(HireSlot), g_unitsHireSlot },
    { 0xb8ec0, sizeof g_encounter, sizeof(Encounter), g_unitsEncounter },
    { 0xb8ec9, sizeof g_savedTextUnk, 1, g_units1 },
    { 0xb8ed3, sizeof g_soundDriver, 1, g_units1 },
    { 0xb8ed4, sizeof g_soundPortIndex, 1, g_units1 },
    { 0xb8ed5, sizeof g_soundIrqIndex, 1, g_units1 },
    { 0xb8ed6, sizeof g_soundDmaSetting, 1, g_units1 },
    { 0xb8ed7, sizeof g_routeStateUnk, 1, g_units1 },
    { 0xb8ed8, sizeof g_tavernStepUnk, 1, g_units1 },
    { 0xb8ed9, sizeof g_lastNewsMonth, 1, g_units1 },
    { 0xb8eda, sizeof g_routeIndexUnk, 1, g_units1 },
    { 0xb8edc, sizeof g_inZoneUnk, 1, g_units1 },
    { 0xb8ede, sizeof g_revealedPortCount, 1, g_units1 },
    { 0xb8edf, sizeof g_inPortUnk, 1, g_units1 },
    { 0xb8ee0, sizeof g_passengerTravel, 1, g_units1 },
    { 0xb8ee1, sizeof g_tavernOutcomeUnk, 1, g_units1 },
    { 0xb8ee3, sizeof g_musicOn, 1, g_units1 },
    { 0xb8ee4, sizeof g_soundReady, 1, g_units1 },
    { 0xb8ee5, sizeof g_portScreenActiveUnk, 1, g_units1 },
    { 0xb8ee8, sizeof g_blackPalette, 1, g_units1 },
    { 0xb9594, sizeof g_currentPalette, 1, g_units1 },
    { 0xb9894, sizeof g_fadeInRawPalette, 1, g_units1 },
    { 0xb9b94, sizeof g_fadeInPalette, 1, g_units1 },
    { 0xba164, sizeof g_cursorBackground, 1, g_units1 },
    { 0xbc874, sizeof g_paletteRecordIndex, 4, g_units4 },
    { 0xbc87c, sizeof g_cycleFirstIndex, 4, g_units4 },
    { 0xbc884, sizeof g_cycleShiftCount, 4, g_units4 },
    { 0xbc88c, sizeof g_cycleLastIndex, 4, g_units4 },
    { 0xbc890, sizeof g_colorLoopIndexUnk, 4, g_units4 },
    { 0xbc894, sizeof g_timerTickCount, 4, g_units4 },
    { 0xbc8ac, sizeof g_mouseScale, 2, g_units2 },
    { 0xbc8b0, sizeof g_savedColorByte1Unk, 1, g_units1 },
    { 0xbc8b1, sizeof g_savedColorByte2Unk, 1, g_units1 },
    { 0xbc8b2, sizeof g_savedColorByte0Unk, 1, g_units1 },
    { 0xbc8b8, sizeof g_logEnabled, 4, g_units4 },
    { 0xbc8bc, sizeof g_logNestedCalls, 4, g_units4 },
    { 0xbc8c0, sizeof g_logClockHours, 4, g_units4 },
    { 0xbc8c4, sizeof g_logTimer, 4, g_units4 },
    { 0xbc8c8, sizeof g_logCallDepth, 4, g_units4 },
    { 0xbc8cc, sizeof g_logClockSeconds, 4, g_units4 },
    { 0xbc8d0, sizeof g_logClockMinutes, 4, g_units4 },
    { 0xbc8d4, sizeof g_logClockHundredths, 4, g_units4 },
    { 0xbc8d8, sizeof g_startTime, 1, g_units1 },
    { 0xbc94c, sizeof g_driverIoUnk, 4, g_units4 },
    { 0xbc964, sizeof g_errorMessage, 1, g_units1 },
    { 0xbca64, sizeof g_preferences, 4, g_units4 },
    { 0xbcaac, sizeof g_savedInterruptFlags, 4, g_units4 },
    { 0xbcab0, sizeof g_ioEnvironment, 4, g_units4 },
    { 0xbcb08, sizeof g_digCallRegsUnk, sizeof(DriverRegs), g_unitsDriverRegs },
    { 0xbcb18, sizeof g_digSamplesLeft, 4, g_units4 },
    { 0xbcb20, sizeof g_digPositionUnk, 4, g_units4 },
    { 0xbcb24, sizeof g_digSavedFlags, 4, g_units4 },
    { 0xbcb28, sizeof g_digPlayingCount, 4, g_units4 },
    { 0xbcb30, sizeof g_eventChannel, 4, g_units4 },
    { 0xbcb38, sizeof g_noteSlot, 4, g_units4 },
    { 0xbcb3c, sizeof g_sequencesLeft, 4, g_units4 },
    { 0xbcb40, sizeof g_sequenceTickPeriodUnk, 4, g_units4 },
    { 0xbcb44, sizeof g_metaValueUnk, 4, g_units4 },
    { 0xbcb48, sizeof g_eventStatus, 4, g_units4 },
    { 0xbcb4c, sizeof g_trackEnded, 4, g_units4 },
    { 0xbcb50, sizeof g_eventLength, 4, g_units4 },
    { 0xbcb54, sizeof g_metaType, 4, g_units4 },
};
const int g_layoutCount = (int)(sizeof g_layouts / sizeof g_layouts[0]);

/* Globals that hold pointers, so the loader and the replays find their storage. */
const HstPointerGlobal g_pointerGlobals[] = {
    { 0x971d4, "g_mallocFunc", (void *)&g_mallocFunc, sizeof g_mallocFunc },
    { 0x971d8, "g_freeFunc", (void *)&g_freeFunc, sizeof g_freeFunc },
    { 0x9720f, "g_streamSample", (void *)&g_streamSample, sizeof g_streamSample },
    { 0x9721c, "g_currentSound", (void *)&g_currentSound, sizeof g_currentSound },
    { 0x97220, "g_shipPicture0", (void *)&g_shipPicture0, sizeof g_shipPicture0 },
    { 0x97224, "g_shipPicture1", (void *)&g_shipPicture1, sizeof g_shipPicture1 },
    { 0x97228, "g_shipPicture2", (void *)&g_shipPicture2, sizeof g_shipPicture2 },
    { 0x9722c, "g_boardImage", (void *)&g_boardImage, sizeof g_boardImage },
    { 0x973dd, "g_animTableFile", (void *)&g_animTableFile, sizeof g_animTableFile },
    { 0x973e1, "g_animDataFile", (void *)&g_animDataFile, sizeof g_animDataFile },
    { 0x97440, "g_animSequences", (void *)&g_animSequences, sizeof g_animSequences },
    { 0x976dc, "g_mouseSprites", (void *)&g_mouseSprites, sizeof g_mouseSprites },
    { 0x97d58, "g_timerCallbacks", (void *)&g_timerCallbacks, sizeof g_timerCallbacks },
    { 0x99994, "g_seaMapRows", (void *)&g_seaMapRows, sizeof g_seaMapRows },
    { 0xad36c, "g_streamBufferPtrs", (void *)&g_streamBufferPtrs, sizeof g_streamBufferPtrs },
    { 0xad374, "g_sampleSlots", (void *)&g_sampleSlots, sizeof g_sampleSlots },
    { 0xad3b4, "g_soundSlotData", (void *)&g_soundSlotData, sizeof g_soundSlotData },
    { 0xb04c0, "g_saveFile", (void *)&g_saveFile, sizeof g_saveFile },
    { 0xb057c, "g_textFont", (void *)&g_textFont, sizeof g_textFont },
    { 0xb0580, "g_messageArea", (void *)&g_messageArea, sizeof g_messageArea },
    { 0xb0584, "g_redFont", (void *)&g_redFont, sizeof g_redFont },
    { 0xb0588, "g_smallFont", (void *)&g_smallFont, sizeof g_smallFont },
    { 0xb058c, "g_markerSpritesUnk", (void *)&g_markerSpritesUnk, sizeof g_markerSpritesUnk },
    { 0xb05cc, "g_state2SpritesUnk", (void *)&g_state2SpritesUnk, sizeof g_state2SpritesUnk },
    { 0xb05d0, "g_state1SpritesUnk", (void *)&g_state1SpritesUnk, sizeof g_state1SpritesUnk },
    { 0xb05d4, "g_currentMeterSprite", (void *)&g_currentMeterSprite, sizeof g_currentMeterSprite },
    { 0xb05d8, "g_artSprites", (void *)&g_artSprites, sizeof g_artSprites },
    { 0xb05dc, "g_viewSprites", (void *)&g_viewSprites, sizeof g_viewSprites },
    { 0xb05e0, "g_shotSprites", (void *)&g_shotSprites, sizeof g_shotSprites },
    { 0xb05e4, "g_headingSpritesUnk", (void *)&g_headingSpritesUnk, sizeof g_headingSpritesUnk },
    { 0xb05e8, "g_shipSprites", (void *)&g_shipSprites, sizeof g_shipSprites },
    { 0xb05ec, "g_iconSprites", (void *)&g_iconSprites, sizeof g_iconSprites },
    { 0xb05f0, "g_chartSprites", (void *)&g_chartSprites, sizeof g_chartSprites },
    { 0xb05f4, "g_windSpritesUnk", (void *)&g_windSpritesUnk, sizeof g_windSpritesUnk },
    { 0xb05f8, "g_panelSprites", (void *)&g_panelSprites, sizeof g_panelSprites },
    { 0xb05fc, "g_smallPanelSprites", (void *)&g_smallPanelSprites, sizeof g_smallPanelSprites },
    { 0xb0600, "g_meterSpritesLarge4Unk", (void *)&g_meterSpritesLarge4Unk, sizeof g_meterSpritesLarge4Unk },
    { 0xb0604, "g_meterSpritesSmall4Unk", (void *)&g_meterSpritesSmall4Unk, sizeof g_meterSpritesSmall4Unk },
    { 0xb0608, "g_portSprites", (void *)&g_portSprites, sizeof g_portSprites },
    { 0xb060c, "g_meterSpritesLarge3Unk", (void *)&g_meterSpritesLarge3Unk, sizeof g_meterSpritesLarge3Unk },
    { 0xb0610, "g_meterSpritesSmall3Unk", (void *)&g_meterSpritesSmall3Unk, sizeof g_meterSpritesSmall3Unk },
    { 0xb0614, "g_meterSpritesUnk", (void *)&g_meterSpritesUnk, sizeof g_meterSpritesUnk },
    { 0xb0618, "g_meterSpritesSmall1Unk", (void *)&g_meterSpritesSmall1Unk, sizeof g_meterSpritesSmall1Unk },
    { 0xb061c, "g_damageSpritesUnk", (void *)&g_damageSpritesUnk, sizeof g_damageSpritesUnk },
    { 0xb0620, "g_meterSpritesSmall2Unk", (void *)&g_meterSpritesSmall2Unk, sizeof g_meterSpritesSmall2Unk },
    { 0xb0624, "g_iconsImage", (void *)&g_iconsImage, sizeof g_iconsImage },
    { 0xb0628, "g_personImage1Unk", (void *)&g_personImage1Unk, sizeof g_personImage1Unk },
    { 0xb062c, "g_personImage2Unk", (void *)&g_personImage2Unk, sizeof g_personImage2Unk },
    { 0xb0630, "g_personImage3Unk", (void *)&g_personImage3Unk, sizeof g_personImage3Unk },
    { 0xb0634, "g_personImage4Unk", (void *)&g_personImage4Unk, sizeof g_personImage4Unk },
    { 0xb0638, "g_terrainImage", (void *)&g_terrainImage, sizeof g_terrainImage },
    { 0xb063c, "g_cannonSprites", (void *)&g_cannonSprites, sizeof g_cannonSprites },
    { 0xb0644, "g_drawSurface", (void *)&g_drawSurface, sizeof g_drawSurface },
    { 0xb0648, "g_panelImageUnk", (void *)&g_panelImageUnk, sizeof g_panelImageUnk },
    { 0xb064c, "g_cannonSprites0Unk", (void *)&g_cannonSprites0Unk, sizeof g_cannonSprites0Unk },
    { 0xb0650, "g_telescopeImage", (void *)&g_telescopeImage, sizeof g_telescopeImage },
    { 0xb0654, "g_cannonSprites1Unk", (void *)&g_cannonSprites1Unk, sizeof g_cannonSprites1Unk },
    { 0xb0658, "g_buf3ImageUnk", (void *)&g_buf3ImageUnk, sizeof g_buf3ImageUnk },
    { 0xb065c, "g_cannonSprites2Unk", (void *)&g_cannonSprites2Unk, sizeof g_cannonSprites2Unk },
    { 0xb0660, "g_sceneImage", (void *)&g_sceneImage, sizeof g_sceneImage },
    { 0xb0664, "g_seaViewImage", (void *)&g_seaViewImage, sizeof g_seaViewImage },
    { 0xb0668, "g_cannonImage", (void *)&g_cannonImage, sizeof g_cannonImage },
    { 0xb0674, "g_musicData", (void *)&g_musicData, sizeof g_musicData },
    { 0xb0678, "g_musicSequence", (void *)&g_musicSequence, sizeof g_musicSequence },
    { 0xb067c, "g_musicDriver", (void *)&g_musicDriver, sizeof g_musicDriver },
    { 0xb0690, "g_digitalDriver", (void *)&g_digitalDriver, sizeof g_digitalDriver },
    { 0xb0708, "g_quitStripBackup", (void *)&g_quitStripBackup, sizeof g_quitStripBackup },
    { 0xb91e8, "g_animPalettes", (void *)&g_animPalettes, sizeof g_animPalettes },
    { 0xb9238, "g_anim", (void *)&g_anim, sizeof g_anim },
    { 0xb9e94, "g_paletteFades", (void *)&g_paletteFades, sizeof g_paletteFades },
    { 0xb9ffc, "g_paletteCycles", (void *)&g_paletteCycles, sizeof g_paletteCycles },
    { 0xbc878, "g_colorDstPtrUnk", (void *)&g_colorDstPtrUnk, sizeof g_colorDstPtrUnk },
    { 0xbc880, "g_colorUploadPtrUnk", (void *)&g_colorUploadPtrUnk, sizeof g_colorUploadPtrUnk },
    { 0xbc888, "g_colorSrcPtrUnk", (void *)&g_colorSrcPtrUnk, sizeof g_colorSrcPtrUnk },
    { 0xbc898, "g_frontSurface", (void *)&g_frontSurface, sizeof g_frontSurface },
    { 0xbc89c, "g_backSurface", (void *)&g_backSurface, sizeof g_backSurface },
    { 0xbc8a0, "g_oldKeyboardVector", (void *)&g_oldKeyboardVector, sizeof g_oldKeyboardVector },
    { 0xbc8a6, "g_oldTimerVector", (void *)&g_oldTimerVector, sizeof g_oldTimerVector },
    { 0xbc8b4, "g_logFile", (void *)&g_logFile, sizeof g_logFile },
    { 0xbc90c, "g_driverHandles", (void *)&g_driverHandles, sizeof g_driverHandles },
    { 0xbcb14, "g_digSampleCursor", (void *)&g_digSampleCursor, sizeof g_digSampleCursor },
    { 0xbcb1c, "g_currentDig", (void *)&g_currentDig, sizeof g_currentDig },
    { 0xbcb2c, "g_sysexCursor", (void *)&g_sysexCursor, sizeof g_sysexCursor },
    { 0xbcb34, "g_currentSequence", (void *)&g_currentSequence, sizeof g_currentSequence },
};
const int g_pointerGlobalCount = (int)(sizeof g_pointerGlobals / sizeof g_pointerGlobals[0]);

/* The globals of data/map/globals.csv, for the replays: address, size, saved, name. */
const HstMapGlobal g_mapGlobals[] = {
    { 0x971dc, 24, 1, "g_nationHostileMonthsUnk" },
    { 0x971f4, 1, 0, "g_closeEncounterUnk" },
    { 0x971f5, 1, 0, "g_lostControlFlagUnk" },
    { 0x971f6, 4, 1, "g_currentPort" },
    { 0x971fa, 1, 0, "g_portZone0SeenUnk" },
    { 0x971fb, 1, 0, "g_portZone1SeenUnk" },
    { 0x971fc, 2, 0, "g_activeEvent" },
    { 0x971fe, 1, 0, "g_skipPaletteUnk" },
    { 0x971ff, 1, 0, "g_eventType" },
    { 0x97200, 1, 0, "g_eventTimerUnk" },
    { 0x97201, 1, 0, "g_eventLocked" },
    { 0x97202, 1, 0, "g_crewShortUnk" },
    { 0x97203, 1, 1, "g_departurePortUnk" },
    { 0x97204, 1, 0, "g_cabinActiveUnk" },
    { 0x97205, 8, 0, "g_scrollDelay" },
    { 0x9720d, 1, 0, "g_musicOff" },
    { 0x9720e, 1, 0, "g_digitalOff" },
    { 0x9720f, 4, 0, "g_streamSample" },
    { 0x97213, 1, 0, "g_streamFileHandle" },
    { 0x97214, 3, 0, NULL },
    { 0x97217, 1, 0, "g_streamOpen" },
    { 0x97218, 4, 0, "g_fireSpriteUnk" },
    { 0x9721c, 4, 0, "g_currentSound" },
    { 0x97220, 4, 0, "g_shipPicture0" },
    { 0x97224, 4, 0, "g_shipPicture1" },
    { 0x97228, 4, 0, "g_shipPicture2" },
    { 0x9722c, 4, 0, "g_boardImage" },
    { 0x97230, 1, 0, "g_leaveVoyageRequestUnk" },
    { 0x97231, 1, 0, "g_digitalAllowedUnk" },
    { 0x97232, 1, 0, "g_animationsOn" },
    { 0x97233, 4, 1, "g_eventKindSeenUnk" },
    { 0x97237, 4, 1, NULL },
    { 0x9723b, 4, 0, "g_sizeScaleUnk" },
    { 0x9723f, 33, 0, NULL },
    { 0x97260, 3, 0, NULL },
    { 0x97263, 112, 0, "g_regionPortTable" },
    { 0x972d3, 64, 0, "g_regionSpreadFlags" },
    { 0x97313, 1, 0, "g_eventCount" },
    { 0x97314, 1, 0, "g_freezeCheatUnk" },
    { 0x97315, 1, 0, "g_leaveVoyageUnk" },
    { 0x97316, 4, 0, "g_sailSettingUnk" },
    { 0x9731a, 1, 0, "g_waveTimerUnk" },
    { 0x9731b, 3, 0, NULL },
    { 0x9731e, 1, 0, "g_homeGoldTierUnk" },
    { 0x9731f, 4, 0, "g_estatePriceUnk0" },
    { 0x97323, 4, 0, "g_estatePriceUnk1" },
    { 0x97327, 1, 0, "g_estatePriceUnk2" },
    { 0x97328, 3, 0, NULL },
    { 0x9732b, 1, 0, "g_seaSpriteFrameUnk" },
    { 0x9732c, 4, 0, "g_chartCheckInterval" },
    { 0x97330, 1, 0, "g_enemyGunportsOpened" },
    { 0x97331, 1, 0, "g_redrawPanelUnk" },
    { 0x97332, 1, 0, "g_routeRequested" },
    { 0x97333, 2, 0, "g_turnTick" },
    { 0x97335, 2, 0, NULL },
    { 0x97337, 1, 0, "g_waveVariantUnk" },
    { 0x97338, 1, 0, "g_voyageEvent" },
    { 0x97339, 1, 0, "g_voyageStop" },
    { 0x9733a, 1, 0, "g_seaEventIndexUnk" },
    { 0x9733b, 1, 0, "g_inVoyageLeg" },
    { 0x9733c, 1, 0, "g_value9733CUnk" },
    { 0x9733d, 4, 1, "g_viewHeading" },
    { 0x97341, 4, 1, "g_playerHeading" },
    { 0x97345, 4, 0, "g_viewFrameCount" },
    { 0x97349, 4, 1, "g_turnTicks" },
    { 0x9734d, 4, 0, "g_seaScrollUnk" },
    { 0x97351, 4, 0, "g_viewRightColumns" },
    { 0x97355, 4, 0, "g_seaBandRowUnk" },
    { 0x97359, 2, 0, "g_seaBandRow2Unk" },
    { 0x9735b, 2, 0, NULL },
    { 0x9735d, 1, 0, "g_waveVariantTimerUnk" },
    { 0x9735e, 1, 1, "g_voyageViewIndex" },
    { 0x9735f, 1, 0, "g_value9735FUnk" },
    { 0x97360, 1, 0, "g_stopAtPortUnk" },
    { 0x97361, 1, 0, "g_courseLampUnk" },
    { 0x97362, 1, 0, "g_inCombat" },
    { 0x97363, 1, 0, "g_shipOnOrder" },
    { 0x97364, 2, 0, "g_leaveOutfit" },
    { 0x97366, 4, 1, "g_playerX" },
    { 0x9736a, 4, 1, "g_playerY" },
    { 0x9736e, 4, 1, "g_playerFineX" },
    { 0x97372, 4, 1, "g_playerFineY" },
    { 0x97376, 1, 0, "g_value97376Unk" },
    { 0x97377, 5, 1, "g_stormActive" },
    { 0x9737c, 27, 0, "g_windAngleFactor" },
    { 0x97397, 1, 0, NULL },
    { 0x97398, 1, 1, "g_activeShipCount" },
    { 0x97399, 1, 1, "g_isSailingUnk" },
    { 0x9739a, 1, 1, "g_windLevelUnk" },
    { 0x9739b, 4, 0, "g_tradeQuantity" },
    { 0x9739f, 8, 1, "g_scrollSpeed" },
    { 0x973a7, 1, 0, "g_buttonHeld" },
    { 0x973a8, 4, 1, "g_gameYear" },
    { 0x973ac, 1, 1, "g_month" },
    { 0x973ad, 4, 1, "g_priceScaleUnk" },
    { 0x973b1, 1, 0, "g_hudModeUnk" },
    { 0x973b2, 1, 1, "g_hasRoute" },
    { 0x973b3, 3, 0, "g_selectedPort" },
    { 0x973b6, 1, 0, NULL },
    { 0x973b7, 1, 1, "g_windOptionUnk" },
    { 0x973b8, 1, 0, "g_seaScreenDirty" },
    { 0x973b9, 36, 0, "g_encounterRadiusUnk" },
    { 0x973dd, 4, 0, "g_animTableFile" },
    { 0x973e1, 4, 0, "g_animDataFile" },
    { 0x973e5, 13, 0, "g_chartClipRect" },
    { 0x973f2, 1, 0, NULL },
    { 0x973f3, 1, 0, NULL },
    { 0x973f4, 1, 0, NULL },
    { 0x973f5, 1, 0, "g_tavernOption0Unk" },
    { 0x973f6, 1, 0, "g_tavernOption1Unk" },
    { 0x973f7, 1, 0, "g_tavernOption2Unk" },
    { 0x973f8, 1, 0, NULL },
    { 0x973f9, 1, 0, "g_visitClassUnk" },
    { 0x973fa, 1, 0, "g_shipOfferCount" },
    { 0x973fb, 1, 0, "g_chartCount" },
    { 0x973fc, 1, 0, "g_helmsmanCount" },
    { 0x973fd, 4, 0, "g_tavernSoldierMorale" },
    { 0x97401, 4, 0, "g_tavernSailorMorale" },
    { 0x97405, 4, 0, "g_tavernApprenticeMorale" },
    { 0x97409, 4, 0, "g_visitPortIndex" },
    { 0x9740d, 1, 0, "g_blinkPhase" },
    { 0x9740e, 4, 0, "g_spawnCountdownUnk" },
    { 0x97412, 4, 0, "g_stormTickUnk" },
    { 0x97416, 4, 0, "g_stormRollCountUnk" },
    { 0x9741a, 4, 0, "g_seaSpriteDelayUnk" },
    { 0x9741e, 1, 0, "g_unchartedWarned" },
    { 0x9741f, 1, 0, "g_unchartedEventUnk" },
    { 0x97420, 4, 0, "g_chartCheckCounter" },
    { 0x97424, 5, 0, "g_moveDue" },
    { 0x97429, 1, 0, "g_stepsSinceEventUnk" },
    { 0x9742a, 1, 0, NULL },
    { 0x9742b, 2, 0, NULL },
    { 0x9742d, 1, 0, "g_selectedGood" },
    { 0x9742e, 1, 0, "g_sellModeUnk" },
    { 0x9742f, 2, 0, "g_seaEventCountUnk" },
    { 0x97431, 3, 0, NULL },
    { 0x97434, 4, 0, "g_spriteViewIndex" },
    { 0x97438, 4, 0, "g_batterySideUnk" },
    { 0x9743c, 4, 0, "g_lastSeenArtCount" },
    { 0x97440, 4, 0, "g_animSequences" },
    { 0x97444, 4, 0, "g_animSetupFlag" },
    { 0x97448, 4, 0, "g_value97448Unk" },
    { 0x9744c, 12, 0, "g_animPaletteCount" },
    { 0x97458, 4, 0, "g_animSequenceCount" },
    { 0x9745c, 4, 0, "g_lastPaletteNum" },
    { 0x97460, 64, 0, "g_tallTextureOffsets" },
    { 0x974a0, 124, 0, "g_textureOffsets" },
    { 0x9751c, 8, 0, "g_defaultClipRect" },
    { 0x97524, 4, 0, NULL },
    { 0x97528, 4, 0, NULL },
    { 0x9752c, 402, 0, "g_vesaBank" },
    { 0x976be, 2, 0, "g_mouseEventMask" },
    { 0x976c0, 2, 0, "g_mouseDirty" },
    { 0x976c2, 2, 0, "g_mouseLeftUpUnk" },
    { 0x976c4, 2, 0, "g_mouseLeftDownUnk" },
    { 0x976c6, 2, 0, "g_mouseRightUpUnk" },
    { 0x976c8, 2, 0, "g_mouseRightDownUnk" },
    { 0x976ca, 2, 0, "g_mouseLeftUpLatchUnk" },
    { 0x976cc, 2, 0, "g_mouseRightDownLatchUnk" },
    { 0x976ce, 2, 0, "g_mouseLeftHeld" },
    { 0x976d0, 2, 0, "g_mouseRightHeld" },
    { 0x976d2, 6, 0, "g_mouseRightDownHeldUnk" },
    { 0x976d8, 2, 0, "g_mouseX" },
    { 0x976da, 2, 0, "g_mouseY" },
    { 0x976dc, 4, 0, "g_mouseSprites" },
    { 0x976e0, 4, 0, "g_mouseId" },
    { 0x976e4, 4, 0, "g_mouseWidth" },
    { 0x976e8, 4, 0, "g_mouseHeight" },
    { 0x976ec, 4, 0, "g_mouseShown" },
    { 0x976f0, 4, 0, "g_cursorBackX" },
    { 0x976f4, 4, 0, "g_cursorBackY" },
    { 0x976f8, 4, 0, "g_cursorBackWidth" },
    { 0x976fc, 4, 0, "g_cursorBackHeight" },
    { 0x97700, 4, 0, "g_copyToScreenFlag" },
    { 0x97704, 12, 0, "g_mouseHandlerBusy" },
    { 0x97710, 768, 0, "g_defaultPalette" },
    { 0x97a10, 4, 0, "g_paletteHoldUnk" },
    { 0x97a14, 4, 0, "g_paletteDirty" },
    { 0x97a18, 4, 0, "g_lastCursorX" },
    { 0x97a1c, 4, 0, "g_lastCursorY" },
    { 0x97a20, 4, 0, "g_lastCursorWidth" },
    { 0x97a24, 4, 0, "g_lastCursorHeight" },
    { 0x97a28, 4, 0, NULL },
    { 0x97a2c, 4, 0, NULL },
    { 0x97a30, 8, 0, NULL },
    { 0x97a38, 4, 0, NULL },
    { 0x97a3c, 4, 0, NULL },
    { 0x97a40, 4, 0, NULL },
    { 0x97a44, 4, 0, NULL },
    { 0x97a48, 4, 0, NULL },
    { 0x97a4c, 4, 0, NULL },
    { 0x97a50, 8, 0, NULL },
    { 0x97a58, 2, 0, NULL },
    { 0x97a5a, 18, 0, NULL },
    { 0x97a6c, 4, 0, "g_logMemoryLocked" },
    { 0x97a70, 4, 0, NULL },
    { 0x97a74, 4, 0, NULL },
    { 0x97a78, 4, 0, NULL },
    { 0x97a7c, 4, 0, NULL },
    { 0x97a80, 4, 0, NULL },
    { 0x97a84, 2, 0, NULL },
    { 0x97a86, 2, 0, NULL },
    { 0x97a88, 1, 0, NULL },
    { 0x97a89, 3, 0, NULL },
    { 0x97a8c, 4, 0, NULL },
    { 0x97a90, 4, 0, NULL },
    { 0x97a94, 20, 0, NULL },
    { 0x97aa8, 4, 0, NULL },
    { 0x97aac, 80, 0, NULL },
    { 0x97afc, 4, 0, NULL },
    { 0x97b00, 4, 0, NULL },
    { 0x97b04, 26, 0, NULL },
    { 0x97b1e, 26, 0, NULL },
    { 0x97b38, 13, 0, NULL },
    { 0x97b45, 65, 0, NULL },
    { 0x97b86, 390, 0, NULL },
    { 0x97d0c, 1, 0, NULL },
    { 0x97d0d, 11, 0, NULL },
    { 0x97d18, 4, 0, NULL },
    { 0x97d1c, 4, 0, NULL },
    { 0x97d20, 4, 0, NULL },
    { 0x97d24, 4, 0, NULL },
    { 0x97d28, 4, 0, NULL },
    { 0x97d2c, 4, 0, NULL },
    { 0x97d30, 4, 0, NULL },
    { 0x97d34, 4, 0, NULL },
    { 0x97d38, 4, 0, NULL },
    { 0x97d3c, 12, 0, NULL },
    { 0x97d48, 2, 0, NULL },
    { 0x97d4a, 1, 0, NULL },
    { 0x97d4b, 1, 0, NULL },
    { 0x97d4c, 4, 0, NULL },
    { 0x97d50, 2, 0, NULL },
    { 0x97d52, 1, 0, NULL },
    { 0x97d53, 1, 0, NULL },
    { 0x97d54, 4, 0, NULL },
    { 0x97d58, 64, 0, "g_timerCallbacks" },
    { 0x97d98, 60, 0, "g_timerState" },
    { 0x97dd4, 4, 0, "g_chainTimerState" },
    { 0x97dd8, 64, 0, "g_timerElapsedUs" },
    { 0x97e18, 64, 0, "g_timerPeriodUs" },
    { 0x97e58, 60, 0, "g_timerPendingCalls" },
    { 0x97e94, 4, 0, "g_chainTimerPending" },
    { 0x97e98, 64, 0, "g_timerUserValues" },
    { 0x97ed8, 4, 0, "g_oldTimerIsrOffset" },
    { 0x97edc, 2, 0, "g_oldTimerIsrSegment" },
    { 0x97ede, 4, 0, "g_oldTimerVectorUnk" },
    { 0x97ee2, 4, 0, "g_pitDivisor" },
    { 0x97ee6, 4, 0, "g_timerIntervalUs" },
    { 0x97eea, 4, 0, "g_timerInterruptDepth" },
    { 0x97eee, 4, 0, "g_timerLockCount" },
    { 0x97ef2, 2, 0, "g_timerDataSegment" },
    { 0x97ef4, 4, 0, "g_installedIsrIrq" },
    { 0x97ef8, 4, 0, "g_savedIsrSelector" },
    { 0x97efc, 4, 0, "g_savedIsrOffset" },
    { 0x97f00, 2560, 0, "g_isrStack" },
    { 0x98900, 4, 0, "g_timerSavedSs" },
    { 0x98904, 4, 0, "g_timerSavedEsp" },
    { 0x98908, 4, 0, "g_driverTimerBusy" },
    { 0x9890c, 4, 0, "g_libraryMemoryLocked" },
    { 0x98910, 128, 0, "g_panGainTable" },
    { 0x98990, 4, 0, "g_digCallbackActive" },
    { 0x98994, 4, 0, "g_digMemoryLocked" },
    { 0x98998, 4, 0, "g_sampleCodeLocked" },
    { 0x9899c, 128, 0, "g_gtlFilenamePrefix" },
    { 0x98a1c, 4, 0, "g_sequenceServiceBusy" },
    { 0x98a20, 4, 0, "g_sequenceLocked" },
    { 0x98a24, 10, 0, "g_timbreRequest" },
    { 0x98a2e, 1, 0, NULL },
    { 0x98a2f, 1, 0, NULL },
    { 0x98a30, 4, 0, "g_synthMemoryLocked" },
    { 0x98a34, 64, 0, NULL },
    { 0x98a74, 4, 0, NULL },
    { 0x98a78, 2, 0, NULL },
    { 0x98a7a, 2, 0, NULL },
    { 0x98a7c, 4, 0, NULL },
    { 0x98a80, 4, 0, NULL },
    { 0x98a84, 4, 0, NULL },
    { 0x98a88, 4, 0, NULL },
    { 0x98a8c, 4, 0, NULL },
    { 0x98a90, 4, 0, NULL },
    { 0x98a94, 12, 0, NULL },
    { 0x98aa0, 4, 0, NULL },
    { 0x98aa4, 8, 0, NULL },
    { 0x98aac, 4, 0, NULL },
    { 0x98ab0, 4, 0, NULL },
    { 0x98ab4, 4, 0, NULL },
    { 0x98ab8, 12, 0, NULL },
    { 0x98ac4, 4, 0, NULL },
    { 0x98ac8, 8, 0, NULL },
    { 0x98ad0, 4, 0, NULL },
    { 0x98ad4, 4, 0, NULL },
    { 0x98ad8, 4, 0, NULL },
    { 0x98adc, 4, 0, NULL },
    { 0x98ae0, 4, 0, NULL },
    { 0x98ae4, 4, 0, NULL },
    { 0x98ae8, 31, 0, NULL },
    { 0x98b07, 41, 0, NULL },
    { 0x98b30, 4, 0, "g_mixFlags" },
    { 0x98b34, 4, 0, "g_samplePos" },
    { 0x98b38, 4, 0, "g_mixSourceEnd" },
    { 0x98b3c, 4, 0, "g_buildBufferStart" },
    { 0x98b40, 4, 0, "g_mixBufferEnd" },
    { 0x98b44, 4, 0, "g_mixFracStep" },
    { 0x98b48, 4, 0, "g_mixSourceStep" },
    { 0x98b4c, 4, 0, "g_stepIntPlusOneUnk" },
    { 0x98b50, 4, 0, "g_mixStateEndUnk" },
    { 0x98b54, 96, 0, NULL },
    { 0x98bb4, 4, 0, NULL },
    { 0x98bb8, 1, 0, NULL },
    { 0x98bb9, 3, 0, NULL },
    { 0x98bbc, 124, 0, NULL },
    { 0x98c38, 4, 0, NULL },
    { 0x98c3c, 4, 0, NULL },
    { 0x98c40, 4, 0, NULL },
    { 0x98c44, 4, 0, NULL },
    { 0x98c48, 48, 0, NULL },
    { 0x98c78, 12, 0, NULL },
    { 0x98c84, 4, 1, "g_unchartedZones" },
    { 0x98c88, 4, 1, NULL },
    { 0x98c8c, 232, 1, NULL },
    { 0x98d74, 4, 1, "g_playerBatteries" },
    { 0x98d78, 4, 1, NULL },
    { 0x98d7c, 4, 1, NULL },
    { 0x98d80, 1, 1, NULL },
    { 0x98d81, 8, 1, NULL },
    { 0x98d89, 4, 1, NULL },
    { 0x98d8d, 1, 1, "g_panelRight1Unk" },
    { 0x98d8e, 8, 1, NULL },
    { 0x98d96, 4, 1, NULL },
    { 0x98d9a, 1, 1, "g_panelRight2Unk" },
    { 0x98d9b, 8, 1, NULL },
    { 0x98da3, 4, 1, NULL },
    { 0x98da7, 1, 1, "g_panelRight3Unk" },
    { 0x98da8, 8, 1, NULL },
    { 0x98db0, 4, 1, NULL },
    { 0x98db4, 1, 1, "g_panelLeft0Unk" },
    { 0x98db5, 8, 1, NULL },
    { 0x98dbd, 4, 1, NULL },
    { 0x98dc1, 1, 1, "g_panelLeft1Unk" },
    { 0x98dc2, 8, 1, NULL },
    { 0x98dca, 4, 1, NULL },
    { 0x98dce, 1, 1, "g_panelLeft2Unk" },
    { 0x98dcf, 8, 1, NULL },
    { 0x98dd7, 4, 1, NULL },
    { 0x98ddb, 1, 1, "g_panelLeft3Unk" },
    { 0x98ddc, 4, 1, "g_chartMarkers" },
    { 0x98de0, 4, 1, NULL },
    { 0x98de4, 1192, 1, NULL },
    { 0x9928c, 4, 1, "g_charts" },
    { 0x99290, 4, 1, NULL },
    { 0x99294, 4, 1, NULL },
    { 0x99298, 4, 1, NULL },
    { 0x9929c, 704, 1, NULL },
    { 0x9955c, 4, 0, "g_cannonTypes" },
    { 0x99560, 4, 0, NULL },
    { 0x99564, 4, 0, NULL },
    { 0x99568, 1, 0, NULL },
    { 0x99569, 1, 0, NULL },
    { 0x9956a, 1, 0, NULL },
    { 0x9956b, 1, 0, NULL },
    { 0x9956c, 1, 0, NULL },
    { 0x9956d, 1, 0, NULL },
    { 0x9956e, 1, 0, NULL },
    { 0x9956f, 1, 0, NULL },
    { 0x99570, 4, 0, NULL },
    { 0x99574, 4, 0, "g_shipClass1MaxTonsUnk" },
    { 0x99578, 4, 0, "g_shipClass1HullMaxUnk" },
    { 0x9957c, 4, 0, "g_shipClass1CrewUnk" },
    { 0x99580, 4, 0, "g_shipClass1LevelUnk" },
    { 0x99584, 1, 0, "g_shipClass1CannonsUnk" },
    { 0x99585, 1, 0, "g_shipClass1Byte17Unk" },
    { 0x99586, 1, 0, "g_shipClass1Byte18Unk" },
    { 0x99587, 1, 0, "g_shipClass1Byte19Unk" },
    { 0x99588, 4, 0, "g_shipClass1FactorUnk" },
    { 0x9958c, 4, 0, "g_shipClass2MaxTonsUnk" },
    { 0x99590, 4, 0, "g_shipClass2HullMaxUnk" },
    { 0x99594, 4, 0, "g_shipClass2CrewUnk" },
    { 0x99598, 4, 0, "g_shipClass2LevelUnk" },
    { 0x9959c, 1, 0, "g_shipClass2CannonsUnk" },
    { 0x9959d, 1, 0, "g_shipClass2Byte17Unk" },
    { 0x9959e, 1, 0, "g_shipClass2Byte18Unk" },
    { 0x9959f, 1, 0, "g_shipClass2Byte19Unk" },
    { 0x995a0, 4, 0, "g_shipClass2FactorUnk" },
    { 0x995a4, 4, 0, "g_shipClass3MaxTonsUnk" },
    { 0x995a8, 4, 0, "g_shipClass3HullMaxUnk" },
    { 0x995ac, 4, 0, "g_shipClass3CrewUnk" },
    { 0x995b0, 4, 0, "g_shipClass3LevelUnk" },
    { 0x995b4, 1, 0, "g_shipClass3CannonsUnk" },
    { 0x995b5, 1, 0, "g_shipClass3Byte17Unk" },
    { 0x995b6, 1, 0, "g_shipClass3Byte18Unk" },
    { 0x995b7, 1, 0, "g_shipClass3Byte19Unk" },
    { 0x995b8, 4, 0, "g_shipClass3FactorUnk" },
    { 0x995bc, 4, 0, "g_shipClass4MaxTonsUnk" },
    { 0x995c0, 4, 0, "g_shipClass4HullMaxUnk" },
    { 0x995c4, 4, 0, "g_shipClass4CrewUnk" },
    { 0x995c8, 4, 0, "g_shipClass4LevelUnk" },
    { 0x995cc, 1, 0, "g_shipClass4CannonsUnk" },
    { 0x995cd, 1, 0, "g_shipClass4Byte17Unk" },
    { 0x995ce, 1, 0, "g_shipClass4Byte18Unk" },
    { 0x995cf, 1, 0, "g_shipClass4Byte19Unk" },
    { 0x995d0, 4, 0, "g_shipClass4FactorUnk" },
    { 0x995d4, 4, 0, "g_shipClass5MaxTonsUnk" },
    { 0x995d8, 4, 0, "g_shipClass5HullMaxUnk" },
    { 0x995dc, 4, 0, "g_shipClass5CrewUnk" },
    { 0x995e0, 4, 0, "g_shipClass5LevelUnk" },
    { 0x995e4, 1, 0, "g_shipClass5CannonsUnk" },
    { 0x995e5, 1, 0, "g_shipClass5Byte17Unk" },
    { 0x995e6, 1, 0, "g_shipClass5Byte18Unk" },
    { 0x995e7, 1, 0, "g_shipClass5Byte19Unk" },
    { 0x995e8, 4, 0, "g_shipClass5FactorUnk" },
    { 0x995ec, 4, 1, "g_ledgers" },
    { 0x995f0, 4, 1, NULL },
    { 0x995f4, 4, 1, NULL },
    { 0x995f8, 4, 1, NULL },
    { 0x995fc, 4, 1, NULL },
    { 0x99600, 4, 1, NULL },
    { 0x99604, 4, 1, NULL },
    { 0x99608, 4, 1, NULL },
    { 0x9960c, 4, 1, NULL },
    { 0x99610, 4, 1, NULL },
    { 0x99614, 4, 1, NULL },
    { 0x99618, 4, 1, NULL },
    { 0x9961c, 4, 1, NULL },
    { 0x99620, 4, 1, NULL },
    { 0x99624, 4, 1, NULL },
    { 0x99628, 4, 1, NULL },
    { 0x9962c, 4, 1, NULL },
    { 0x99630, 4, 1, NULL },
    { 0x99634, 4, 1, NULL },
    { 0x99638, 4, 1, NULL },
    { 0x9963c, 4, 1, NULL },
    { 0x99640, 4, 1, NULL },
    { 0x99644, 4, 1, NULL },
    { 0x99648, 4, 1, NULL },
    { 0x9964c, 4, 1, NULL },
    { 0x99650, 4, 1, NULL },
    { 0x99654, 4, 1, NULL },
    { 0x99658, 4, 1, NULL },
    { 0x9965c, 4, 1, NULL },
    { 0x99660, 4, 1, NULL },
    { 0x99664, 4, 0, "g_seaMarkers" },
    { 0x99668, 4, 0, NULL },
    { 0x9966c, 808, 0, NULL },
    { 0x99994, 3984, 0, "g_seaMapRows" },
    { 0x9a924, 4, 1, "g_goodTotals.supply[0]" },
    { 0x9a928, 4, 1, "g_goodTotals.supply[1]" },
    { 0x9a92c, 4, 1, "g_goodTotals.supply[2]" },
    { 0x9a930, 4, 1, "g_goodTotals.supply[3]" },
    { 0x9a934, 4, 1, "g_goodTotals.supply[4]" },
    { 0x9a938, 4, 1, "g_goodTotals.supply[5]" },
    { 0x9a93c, 4, 1, "g_goodTotals.supply[6]" },
    { 0x9a940, 4, 1, "g_goodTotals.supply[7]" },
    { 0x9a944, 4, 1, "g_goodTotals.supply[8]" },
    { 0x9a948, 4, 1, "g_goodTotals.supply[9]" },
    { 0x9a94c, 4, 1, "g_goodTotals.supply[10]" },
    { 0x9a950, 4, 1, "g_goodTotals.supply[11]" },
    { 0x9a954, 4, 1, "g_goodTotals.supply[12]" },
    { 0x9a958, 4, 1, "g_goodTotals.supply[13]" },
    { 0x9a95c, 4, 1, "g_goodTotals.supply[14]" },
    { 0x9a960, 4, 1, "g_goodTotals.demand[0]" },
    { 0x9a964, 4, 1, "g_goodTotals.demand[1]" },
    { 0x9a968, 4, 1, "g_goodTotals.demand[2]" },
    { 0x9a96c, 4, 1, "g_goodTotals.demand[3]" },
    { 0x9a970, 4, 1, "g_goodTotals.demand[4]" },
    { 0x9a974, 4, 1, "g_goodTotals.demand[5]" },
    { 0x9a978, 4, 1, "g_goodTotals.demand[6]" },
    { 0x9a97c, 4, 1, "g_goodTotals.demand[7]" },
    { 0x9a980, 4, 1, "g_goodTotals.demand[8]" },
    { 0x9a984, 4, 1, "g_goodTotals.demand[9]" },
    { 0x9a988, 4, 1, "g_goodTotals.demand[10]" },
    { 0x9a98c, 4, 1, "g_goodTotals.demand[11]" },
    { 0x9a990, 4, 1, "g_goodTotals.demand[12]" },
    { 0x9a994, 4, 1, "g_goodTotals.demand[13]" },
    { 0x9a998, 4, 1, "g_goodTotals.demand[14]" },
    { 0x9a99c, 4, 0, "g_region0Rects" },
    { 0x9a9a0, 4, 0, "g_regionTable0Entry1Unk" },
    { 0x9a9a4, 4, 0, "g_regionTable0Entry2Unk" },
    { 0x9a9a8, 4, 0, "g_regionTable0Entry3Unk" },
    { 0x9a9ac, 4, 0, "g_regionTable0Entry4Unk" },
    { 0x9a9b0, 4, 0, "g_regionTable0Entry5Unk" },
    { 0x9a9b4, 4, 0, "g_regionTable0Entry6Unk" },
    { 0x9a9b8, 4, 0, "g_regionTable0Entry7Unk" },
    { 0x9a9bc, 4, 0, "g_regionTable0Entry8Unk" },
    { 0x9a9c0, 4, 0, "g_regionTable0Entry9Unk" },
    { 0x9a9c4, 4, 0, "g_regionTable0Entry10Unk" },
    { 0x9a9c8, 4, 0, "g_regionTable0Entry11Unk" },
    { 0x9a9cc, 4, 0, "g_regionTable0Entry12Unk" },
    { 0x9a9d0, 4, 0, "g_regionTable0Entry13Unk" },
    { 0x9a9d4, 4, 0, "g_regionTable0Entry14Unk" },
    { 0x9a9d8, 4, 0, "g_regionTable0Entry15Unk" },
    { 0x9a9dc, 4, 0, "g_regionTable0Entry16Unk" },
    { 0x9a9e0, 4, 0, "g_regionTable0Entry17Unk" },
    { 0x9a9e4, 4, 0, "g_regionTable0Entry18Unk" },
    { 0x9a9e8, 4, 0, "g_regionTable0Entry19Unk" },
    { 0x9a9ec, 4, 0, "g_regionTable0Entry20Unk" },
    { 0x9a9f0, 4, 0, "g_regionTable0Entry21Unk" },
    { 0x9a9f4, 4, 0, "g_regionTable0Entry22Unk" },
    { 0x9a9f8, 4, 0, "g_regionTable0Entry23Unk" },
    { 0x9a9fc, 4, 0, "g_region1Rects" },
    { 0x9aa00, 4, 0, "g_regionTable1Entry1Unk" },
    { 0x9aa04, 4, 0, "g_regionTable1Entry2Unk" },
    { 0x9aa08, 4, 0, "g_regionTable1Entry3Unk" },
    { 0x9aa0c, 4, 0, "g_regionTable1Entry4Unk" },
    { 0x9aa10, 4, 0, "g_regionTable1Entry5Unk" },
    { 0x9aa14, 4, 0, "g_regionTable1Entry6Unk" },
    { 0x9aa18, 4, 0, "g_regionTable1Entry7Unk" },
    { 0x9aa1c, 4, 0, "g_regionTable1Entry8Unk" },
    { 0x9aa20, 4, 0, "g_regionTable1Entry9Unk" },
    { 0x9aa24, 4, 0, "g_regionTable1Entry10Unk" },
    { 0x9aa28, 4, 0, "g_regionTable1Entry11Unk" },
    { 0x9aa2c, 4, 0, "g_regionTable1Entry12Unk" },
    { 0x9aa30, 4, 0, "g_regionTable1Entry13Unk" },
    { 0x9aa34, 4, 0, "g_regionTable1Entry14Unk" },
    { 0x9aa38, 4, 0, "g_regionTable1Entry15Unk" },
    { 0x9aa3c, 4, 0, "g_regionTable1Entry16Unk" },
    { 0x9aa40, 4, 0, "g_regionTable1Entry17Unk" },
    { 0x9aa44, 4, 0, "g_regionTable1Entry18Unk" },
    { 0x9aa48, 4, 0, "g_regionTable1Entry19Unk" },
    { 0x9aa4c, 4, 0, "g_regionTable1Entry20Unk" },
    { 0x9aa50, 4, 0, "g_regionTable1Entry21Unk" },
    { 0x9aa54, 4, 0, "g_regionTable1Entry22Unk" },
    { 0x9aa58, 4, 0, "g_regionTable1Entry23Unk" },
    { 0x9aa5c, 4, 0, "g_region2Rects" },
    { 0x9aa60, 4, 0, "g_regionTable2Entry1Unk" },
    { 0x9aa64, 4, 0, "g_regionTable2Entry2Unk" },
    { 0x9aa68, 4, 0, "g_regionTable2Entry3Unk" },
    { 0x9aa6c, 4, 0, "g_regionTable2Entry4Unk" },
    { 0x9aa70, 4, 0, "g_regionTable2Entry5Unk" },
    { 0x9aa74, 4, 0, "g_regionTable2Entry6Unk" },
    { 0x9aa78, 4, 0, "g_regionTable2Entry7Unk" },
    { 0x9aa7c, 4, 0, "g_regionTable2Entry8Unk" },
    { 0x9aa80, 4, 0, "g_regionTable2Entry9Unk" },
    { 0x9aa84, 4, 0, "g_regionTable2Entry10Unk" },
    { 0x9aa88, 4, 0, "g_regionTable2Entry11Unk" },
    { 0x9aa8c, 4, 0, "g_regionTable2Entry12Unk" },
    { 0x9aa90, 4, 0, "g_regionTable2Entry13Unk" },
    { 0x9aa94, 4, 0, "g_regionTable2Entry14Unk" },
    { 0x9aa98, 4, 0, "g_regionTable2Entry15Unk" },
    { 0x9aa9c, 4, 0, "g_regionTable2Entry16Unk" },
    { 0x9aaa0, 4, 0, "g_regionTable2Entry17Unk" },
    { 0x9aaa4, 4, 0, "g_regionTable2Entry18Unk" },
    { 0x9aaa8, 4, 0, "g_regionTable2Entry19Unk" },
    { 0x9aaac, 4, 0, "g_regionTable2Entry20Unk" },
    { 0x9aab0, 4, 0, "g_regionTable2Entry21Unk" },
    { 0x9aab4, 4, 0, "g_regionTable2Entry22Unk" },
    { 0x9aab8, 4, 0, "g_regionTable2Entry23Unk" },
    { 0x9aabc, 4, 0, "g_region3Rects" },
    { 0x9aac0, 4, 0, "g_regionTable3Entry1Unk" },
    { 0x9aac4, 4, 0, "g_regionTable3Entry2Unk" },
    { 0x9aac8, 4, 0, "g_regionTable3Entry3Unk" },
    { 0x9aacc, 4, 0, "g_regionTable3Entry4Unk" },
    { 0x9aad0, 4, 0, "g_regionTable3Entry5Unk" },
    { 0x9aad4, 4, 0, "g_regionTable3Entry6Unk" },
    { 0x9aad8, 4, 0, "g_regionTable3Entry7Unk" },
    { 0x9aadc, 4, 0, "g_regionTable3Entry8Unk" },
    { 0x9aae0, 4, 0, "g_regionTable3Entry9Unk" },
    { 0x9aae4, 4, 0, "g_regionTable3Entry10Unk" },
    { 0x9aae8, 4, 0, "g_regionTable3Entry11Unk" },
    { 0x9aaec, 4, 0, "g_regionTable3Entry12Unk" },
    { 0x9aaf0, 4, 0, "g_regionTable3Entry13Unk" },
    { 0x9aaf4, 4, 0, "g_regionTable3Entry14Unk" },
    { 0x9aaf8, 4, 0, "g_regionTable3Entry15Unk" },
    { 0x9aafc, 4, 0, "g_regionTable3Entry16Unk" },
    { 0x9ab00, 4, 0, "g_regionTable3Entry17Unk" },
    { 0x9ab04, 4, 0, "g_regionTable3Entry18Unk" },
    { 0x9ab08, 4, 0, "g_regionTable3Entry19Unk" },
    { 0x9ab0c, 4, 0, "g_regionTable3Entry20Unk" },
    { 0x9ab10, 4, 0, "g_regionTable3Entry21Unk" },
    { 0x9ab14, 4, 0, "g_regionTable3Entry22Unk" },
    { 0x9ab18, 4, 0, "g_regionTable3Entry23Unk" },
    { 0x9ab1c, 4, 0, "g_region4Rects" },
    { 0x9ab20, 4, 0, "g_regionTable4Entry1Unk" },
    { 0x9ab24, 4, 0, "g_regionTable4Entry2Unk" },
    { 0x9ab28, 4, 0, "g_regionTable4Entry3Unk" },
    { 0x9ab2c, 4, 0, "g_regionTable4Entry4Unk" },
    { 0x9ab30, 4, 0, "g_regionTable4Entry5Unk" },
    { 0x9ab34, 4, 0, "g_regionTable4Entry6Unk" },
    { 0x9ab38, 4, 0, "g_regionTable4Entry7Unk" },
    { 0x9ab3c, 4, 0, "g_regionTable4Entry8Unk" },
    { 0x9ab40, 4, 0, "g_regionTable4Entry9Unk" },
    { 0x9ab44, 4, 0, "g_regionTable4Entry10Unk" },
    { 0x9ab48, 4, 0, "g_regionTable4Entry11Unk" },
    { 0x9ab4c, 4, 0, "g_regionTable4Entry12Unk" },
    { 0x9ab50, 4, 0, "g_regionTable4Entry13Unk" },
    { 0x9ab54, 4, 0, "g_regionTable4Entry14Unk" },
    { 0x9ab58, 4, 0, "g_regionTable4Entry15Unk" },
    { 0x9ab5c, 4, 0, "g_regionTable4Entry16Unk" },
    { 0x9ab60, 4, 0, "g_regionTable4Entry17Unk" },
    { 0x9ab64, 4, 0, "g_regionTable4Entry18Unk" },
    { 0x9ab68, 4, 0, "g_regionTable4Entry19Unk" },
    { 0x9ab6c, 4, 0, "g_regionTable4Entry20Unk" },
    { 0x9ab70, 4, 0, "g_regionTable4Entry21Unk" },
    { 0x9ab74, 4, 0, "g_regionTable4Entry22Unk" },
    { 0x9ab78, 4, 0, "g_regionTable4Entry23Unk" },
    { 0x9ab7c, 4, 0, "g_region5Rects" },
    { 0x9ab80, 4, 0, "g_regionTable5Entry1Unk" },
    { 0x9ab84, 4, 0, "g_regionTable5Entry2Unk" },
    { 0x9ab88, 4, 0, "g_regionTable5Entry3Unk" },
    { 0x9ab8c, 4, 0, "g_regionTable5Entry4Unk" },
    { 0x9ab90, 4, 0, "g_regionTable5Entry5Unk" },
    { 0x9ab94, 4, 0, "g_regionTable5Entry6Unk" },
    { 0x9ab98, 4, 0, "g_regionTable5Entry7Unk" },
    { 0x9ab9c, 4, 0, "g_regionTable5Entry8Unk" },
    { 0x9aba0, 4, 0, "g_regionTable5Entry9Unk" },
    { 0x9aba4, 4, 0, "g_regionTable5Entry10Unk" },
    { 0x9aba8, 4, 0, "g_regionTable5Entry11Unk" },
    { 0x9abac, 4, 0, "g_regionTable5Entry12Unk" },
    { 0x9abb0, 4, 0, "g_regionTable5Entry13Unk" },
    { 0x9abb4, 4, 0, "g_regionTable5Entry14Unk" },
    { 0x9abb8, 4, 0, "g_regionTable5Entry15Unk" },
    { 0x9abbc, 4, 0, "g_regionTable5Entry16Unk" },
    { 0x9abc0, 4, 0, "g_regionTable5Entry17Unk" },
    { 0x9abc4, 4, 0, "g_regionTable5Entry18Unk" },
    { 0x9abc8, 4, 0, "g_regionTable5Entry19Unk" },
    { 0x9abcc, 4, 0, "g_regionTable5Entry20Unk" },
    { 0x9abd0, 4, 0, "g_regionTable5Entry21Unk" },
    { 0x9abd4, 4, 0, "g_regionTable5Entry22Unk" },
    { 0x9abd8, 4, 0, "g_regionTable5Entry23Unk" },
    { 0x9abdc, 4, 0, "g_region6Rects" },
    { 0x9abe0, 4, 0, "g_regionTable6Entry1Unk" },
    { 0x9abe4, 4, 0, "g_regionTable6Entry2Unk" },
    { 0x9abe8, 4, 0, "g_regionTable6Entry3Unk" },
    { 0x9abec, 4, 0, "g_regionTable6Entry4Unk" },
    { 0x9abf0, 4, 0, "g_regionTable6Entry5Unk" },
    { 0x9abf4, 4, 0, "g_regionTable6Entry6Unk" },
    { 0x9abf8, 4, 0, "g_regionTable6Entry7Unk" },
    { 0x9abfc, 4, 0, "g_regionTable6Entry8Unk" },
    { 0x9ac00, 4, 0, "g_regionTable6Entry9Unk" },
    { 0x9ac04, 4, 0, "g_regionTable6Entry10Unk" },
    { 0x9ac08, 4, 0, "g_regionTable6Entry11Unk" },
    { 0x9ac0c, 4, 0, "g_regionTable6Entry12Unk" },
    { 0x9ac10, 4, 0, "g_regionTable6Entry13Unk" },
    { 0x9ac14, 4, 0, "g_regionTable6Entry14Unk" },
    { 0x9ac18, 4, 0, "g_regionTable6Entry15Unk" },
    { 0x9ac1c, 4, 0, "g_regionTable6Entry16Unk" },
    { 0x9ac20, 4, 0, "g_regionTable6Entry17Unk" },
    { 0x9ac24, 4, 0, "g_regionTable6Entry18Unk" },
    { 0x9ac28, 4, 0, "g_regionTable6Entry19Unk" },
    { 0x9ac2c, 4, 0, "g_regionTable6Entry20Unk" },
    { 0x9ac30, 4, 0, "g_regionTable6Entry21Unk" },
    { 0x9ac34, 4, 0, "g_regionTable6Entry22Unk" },
    { 0x9ac38, 1, 0, "g_regionTable6Entry23Unk" },
    { 0x9ac39, 3, 0, NULL },
    { 0x9ac3c, 1, 1, "g_shipOffers" },
    { 0x9ac3d, 48, 1, NULL },
    { 0x9ac6d, 48, 1, NULL },
    { 0x9ac9d, 12, 1, NULL },
    { 0x9aca9, 12, 1, NULL },
    { 0x9acb5, 8, 1, NULL },
    { 0x9acbd, 4, 1, NULL },
    { 0x9acc1, 4, 1, NULL },
    { 0x9acc5, 12, 1, NULL },
    { 0x9acd1, 12, 1, NULL },
    { 0x9acdd, 495, 1, NULL },
    { 0x9aecc, 4, 0, "g_targetDistance" },
    { 0x9aed0, 4, 0, "g_targetCode" },
    { 0x9aed4, 4, 0, "g_seaHitRow" },
    { 0x9aed8, 4, 0, "g_seaHitCol" },
    { 0x9aedc, 4, 1, "g_passengers" },
    { 0x9aee0, 2, 1, NULL },
    { 0x9aee2, 2, 1, NULL },
    { 0x9aee4, 1, 1, NULL },
    { 0x9aee5, 1, 1, NULL },
    { 0x9aee6, 4, 1, NULL },
    { 0x9aeea, 1, 1, NULL },
    { 0x9aeeb, 3, 1, NULL },
    { 0x9aeee, 1, 1, NULL },
    { 0x9aeef, 41, 1, NULL },
    { 0x9af18, 4, 1, NULL },
    { 0x9af1c, 4, 1, NULL },
    { 0x9af20, 1, 1, NULL },
    { 0x9af21, 1, 1, NULL },
    { 0x9af22, 4, 1, NULL },
    { 0x9af26, 4, 1, NULL },
    { 0x9af2a, 1, 1, NULL },
    { 0x9af2b, 1, 1, NULL },
    { 0x9af2c, 2, 0, "g_viewColumns" },
    { 0x9af2e, 2, 0, NULL },
    { 0x9af30, 2, 0, NULL },
    { 0x9af32, 2518, 0, NULL },
    { 0x9b908, 32, 0, NULL },
    { 0x9b928, 4, 0, NULL },
    { 0x9b92c, 48, 0, "g_outfitUpperHullUnk" },
    { 0x9b95c, 44, 0, "g_outfitLowerHullUnk" },
    { 0x9b988, 3, 0, NULL },
    { 0x9b98b, 1, 0, NULL },
    { 0x9b98c, 12, 0, "g_outfitSailUnk" },
    { 0x9b998, 12, 0, "g_outfitMastUnk" },
    { 0x9b9a4, 8, 0, "g_outfitCannonUnk" },
    { 0x9b9ac, 2, 0, "g_distanceSteps" },
    { 0x9b9ae, 4606, 0, NULL },
    { 0x9cbac, 4, 0, "g_raySteps" },
    { 0x9cbb0, 4, 0, NULL },
    { 0x9cbb4, 23032, 0, NULL },
    { 0xa25ac, 4, 0, "g_portPrices" },
    { 0xa25b0, 490, 0, NULL },
    { 0xa279a, 2, 0, "g_shipXShiftUnk" },
    { 0xa279c, 2, 0, "g_distanceScales" },
    { 0xa279e, 4606, 0, NULL },
    { 0xa399c, 4, 1, "g_visibleObjects" },
    { 0xa39a0, 4, 1, NULL },
    { 0xa39a4, 88, 1, NULL },
    { 0xa39fc, 248, 1, "g_blockA39FCUnk" },
    { 0xa3af4, 7000, 1, "g_gossipMessages" },
    { 0xa564c, 32, 0, "g_soundSlotSize" },
    { 0xa566c, 16000, 0, "g_streamBuffer0" },
    { 0xa94ec, 16000, 0, "g_streamBuffer1" },
    { 0xad36c, 4, 0, "g_streamBufferPtrs" },
    { 0xad370, 4, 0, NULL },
    { 0xad374, 16, 0, "g_sampleSlots" },
    { 0xad384, 48, 0, "g_currentSample" },
    { 0xad3b4, 32, 0, "g_soundSlotData" },
    { 0xad3d4, 768, 0, "g_stormPalUnk" },
    { 0xad6d4, 768, 0, "g_lightningPalUnk" },
    { 0xad9d4, 2, 0, "g_soundPort" },
    { 0xad9d6, 2, 0, "g_soundIrq" },
    { 0xad9d8, 2, 0, "g_soundDmaUnk" },
    { 0xad9da, 18, 0, "g_soundDma16Unk" },
    { 0xad9ec, 765, 0, "g_palette" },
    { 0xadce9, 3, 0, NULL },
    { 0xadcec, 1, 1, "g_portEvents" },
    { 0xadced, 21, 1, NULL },
    { 0xadd02, 2, 1, NULL },
    { 0xadd04, 2, 0, "g_shotDistanceScales" },
    { 0xadd06, 4606, 0, NULL },
    { 0xaef04, 4, 0, "g_savedCargo4" },
    { 0xaef08, 4, 0, "g_savedCargo14" },
    { 0xaef0c, 4, 0, "g_savedCargo9" },
    { 0xaef10, 4, 0, "g_savedCargo11" },
    { 0xaef14, 4, 0, "g_savedCargo7" },
    { 0xaef18, 4, 0, "g_savedCargo13" },
    { 0xaef1c, 4, 0, "g_savedCargo10" },
    { 0xaef20, 4, 0, "g_savedCargo12" },
    { 0xaef24, 4, 0, "g_savedCargo5" },
    { 0xaef28, 4, 0, "g_savedCargo6" },
    { 0xaef2c, 4, 0, "g_savedCargo8" },
    { 0xaef30, 4, 0, "g_newCargo4" },
    { 0xaef34, 4, 0, "g_newCargo14" },
    { 0xaef38, 4, 0, "g_portStock14" },
    { 0xaef3c, 4, 0, "g_newCargo9" },
    { 0xaef40, 4, 0, "g_newCargo11" },
    { 0xaef44, 4, 0, "g_newCargo7" },
    { 0xaef48, 4, 0, "g_newCargo13" },
    { 0xaef4c, 4, 0, "g_portStock13" },
    { 0xaef50, 4, 0, "g_savedCargo3" },
    { 0xaef54, 4, 0, "g_newCargo3" },
    { 0xaef58, 4, 0, "g_newCargo10" },
    { 0xaef5c, 4, 0, "g_newCargo12" },
    { 0xaef60, 4, 0, "g_savedCargo1" },
    { 0xaef64, 4, 0, "g_newCargo1" },
    { 0xaef68, 4, 0, "g_newCargo5" },
    { 0xaef6c, 4, 0, "g_newCargo6" },
    { 0xaef70, 4, 0, "g_tradeGold" },
    { 0xaef74, 4, 0, "g_savedCargo0" },
    { 0xaef78, 4, 0, "g_newCargo0" },
    { 0xaef7c, 4, 0, "g_savedCargo2" },
    { 0xaef80, 4, 0, "g_newCargo2" },
    { 0xaef84, 4, 0, "g_newCargo8" },
    { 0xaef88, 4, 0, "g_portStock4" },
    { 0xaef8c, 4, 0, "g_pendingStock14Unk" },
    { 0xaef90, 4, 0, "g_portStock9" },
    { 0xaef94, 4, 0, "g_pendingStock9Unk" },
    { 0xaef98, 4, 0, "g_portStock11" },
    { 0xaef9c, 4, 0, "g_portStock7" },
    { 0xaefa0, 4, 0, "g_pendingStock11Unk" },
    { 0xaefa4, 4, 0, "g_pendingStock7Unk" },
    { 0xaefa8, 4, 0, "g_pendingStock13Unk" },
    { 0xaefac, 4, 0, "g_portStock3" },
    { 0xaefb0, 4, 0, "g_portStock10" },
    { 0xaefb4, 4, 0, "g_pendingStock10Unk" },
    { 0xaefb8, 4, 0, "g_portStock12" },
    { 0xaefbc, 4, 0, "g_pendingStock12Unk" },
    { 0xaefc0, 4, 0, "g_portStock1" },
    { 0xaefc4, 4, 0, "g_portStock5" },
    { 0xaefc8, 4, 0, "g_portStock6" },
    { 0xaefcc, 4, 0, "g_pendingStock6Unk" },
    { 0xaefd0, 4, 0, "g_portStock0" },
    { 0xaefd4, 4, 0, "g_portStock2" },
    { 0xaefd8, 4, 0, "g_portStock8" },
    { 0xaefdc, 4, 0, "g_pendingStock8Unk" },
    { 0xaefe0, 4, 0, "g_pendingStock4Unk" },
    { 0xaefe4, 4, 0, "g_boughtUnits4" },
    { 0xaefe8, 4, 0, "g_boughtUnits14" },
    { 0xaefec, 4, 0, "g_boughtUnits9" },
    { 0xaeff0, 4, 0, "g_boughtUnits11" },
    { 0xaeff4, 4, 0, "g_boughtUnits7" },
    { 0xaeff8, 4, 0, "g_boughtUnits13" },
    { 0xaeffc, 4, 0, "g_pendingStock3Unk" },
    { 0xaf000, 4, 0, "g_boughtUnits3" },
    { 0xaf004, 4, 0, "g_boughtUnits10" },
    { 0xaf008, 4, 0, "g_boughtUnits12" },
    { 0xaf00c, 4, 0, "g_pendingStock1Unk" },
    { 0xaf010, 4, 0, "g_boughtUnits1" },
    { 0xaf014, 4, 0, "g_pendingStock5Unk" },
    { 0xaf018, 4, 0, "g_boughtUnits5" },
    { 0xaf01c, 4, 0, "g_boughtUnits6" },
    { 0xaf020, 4, 0, "g_pendingStock0Unk" },
    { 0xaf024, 4, 0, "g_goodPendingUnits0" },
    { 0xaf028, 4, 0, "g_pendingStock2Unk" },
    { 0xaf02c, 4, 0, "g_boughtUnits2" },
    { 0xaf030, 4, 0, "g_boughtUnits8" },
    { 0xaf034, 4, 1, "g_goodAvgPrice[0]" },
    { 0xaf038, 4, 1, "g_goodAvgPrice[1]" },
    { 0xaf03c, 4, 1, "g_goodAvgPrice[2]" },
    { 0xaf040, 4, 1, "g_goodAvgPrice[3]" },
    { 0xaf044, 4, 1, "g_goodAvgPrice[4]" },
    { 0xaf048, 4, 1, "g_goodAvgPrice[5]" },
    { 0xaf04c, 4, 1, "g_goodAvgPrice[6]" },
    { 0xaf050, 4, 1, "g_goodAvgPrice[7]" },
    { 0xaf054, 4, 1, "g_goodAvgPrice[8]" },
    { 0xaf058, 4, 1, "g_goodAvgPrice[9]" },
    { 0xaf05c, 4, 1, "g_goodAvgPrice[10]" },
    { 0xaf060, 4, 1, "g_goodAvgPrice[11]" },
    { 0xaf064, 4, 1, "g_goodAvgPrice[12]" },
    { 0xaf068, 4, 1, "g_goodAvgPrice[13]" },
    { 0xaf06c, 4, 1, "g_goodAvgPrice[14]" },
    { 0xaf070, 4, 0, "g_suppliesWater" },
    { 0xaf074, 4, 0, "g_suppliesSailcloth" },
    { 0xaf078, 4, 0, "g_suppliesPlanks" },
    { 0xaf07c, 4, 0, "g_suppliesSmallArms" },
    { 0xaf080, 4, 0, "g_suppliesFruit" },
    { 0xaf084, 4, 0, "g_grapeAmmoTrade" },
    { 0xaf088, 4, 0, "g_chainAmmoTrade" },
    { 0xaf08c, 4, 0, "g_roundAmmoTrade" },
    { 0xaf090, 4, 0, "g_playerMaxCannonsPerBattery" },
    { 0xaf094, 4, 0, "g_suppliesRum" },
    { 0xaf098, 4, 0, "g_suppliesMeat" },
    { 0xaf09c, 4, 0, "g_shipGoodBase0" },
    { 0xaf0a0, 4, 0, "g_shipGoodBase1" },
    { 0xaf0a4, 4, 0, "g_shipGoodBase2" },
    { 0xaf0a8, 4, 0, "g_shipGoodBase3" },
    { 0xaf0ac, 4, 0, "g_workStartUnk4" },
    { 0xaf0b0, 4, 0, "g_shipGoodBase5" },
    { 0xaf0b4, 4, 0, "g_shipGoodBase6" },
    { 0xaf0b8, 4, 0, "g_shipGoodBase7" },
    { 0xaf0bc, 4, 0, "g_shipGoodBase8" },
    { 0xaf0c0, 4, 0, "g_shipGoodBase9" },
    { 0xaf0c4, 4, 0, "g_shipGoodBase10" },
    { 0xaf0c8, 4, 0, "g_shipGoodBase11" },
    { 0xaf0cc, 4, 0, "g_workStartUnk12" },
    { 0xaf0d0, 4, 0, "g_workStartUnk13" },
    { 0xaf0d4, 4, 0, "g_shipGoodBase14" },
    { 0xaf0d8, 4, 0, "g_shipGoodUnits0" },
    { 0xaf0dc, 4, 0, "g_shipGoodUnits1" },
    { 0xaf0e0, 4, 0, "g_shipGoodUnits2" },
    { 0xaf0e4, 4, 0, "g_shipGoodUnits3" },
    { 0xaf0e8, 4, 0, "g_shipGoodUnits4" },
    { 0xaf0ec, 4, 0, "g_shipGoodUnits5" },
    { 0xaf0f0, 4, 0, "g_shipGoodUnits6" },
    { 0xaf0f4, 4, 0, "g_shipGoodUnits7" },
    { 0xaf0f8, 4, 0, "g_shipGoodUnits8" },
    { 0xaf0fc, 4, 0, "g_shipGoodUnits9" },
    { 0xaf100, 4, 0, "g_shipGoodUnits10" },
    { 0xaf104, 4, 0, "g_shipGoodUnits11" },
    { 0xaf108, 4, 0, "g_shipGoodUnits12" },
    { 0xaf10c, 4, 0, "g_shipGoodUnits13" },
    { 0xaf110, 4, 0, "g_shipGoodUnits14" },
    { 0xaf114, 4, 0, "g_workCargo0" },
    { 0xaf118, 4, 0, "g_workCargo1" },
    { 0xaf11c, 4, 0, "g_workCargo2" },
    { 0xaf120, 4, 0, "g_workCargo3" },
    { 0xaf124, 4, 0, "g_workCargo4" },
    { 0xaf128, 4, 0, "g_workCargo5" },
    { 0xaf12c, 4, 0, "g_workCargo6" },
    { 0xaf130, 4, 0, "g_workCargo7" },
    { 0xaf134, 4, 0, "g_workCargo8" },
    { 0xaf138, 4, 0, "g_workCargo9" },
    { 0xaf13c, 4, 0, "g_workCargo10" },
    { 0xaf140, 4, 0, "g_workCargo11" },
    { 0xaf144, 4, 0, "g_workCargo12" },
    { 0xaf148, 4, 0, "g_workCargo13" },
    { 0xaf14c, 4, 0, "g_workCargo14" },
    { 0xaf150, 4, 1, "g_portInfos" },
    { 0xaf154, 4, 1, NULL },
    { 0xaf158, 4, 1, NULL },
    { 0xaf15c, 4, 1, NULL },
    { 0xaf160, 18, 1, NULL },
    { 0xaf172, 3, 1, NULL },
    { 0xaf175, 1, 1, NULL },
    { 0xaf176, 4, 1, NULL },
    { 0xaf17a, 2810, 1, NULL },
    { 0xafc74, 3, 1, "g_pairMatrixUnk" },
    { 0xafc77, 1, 1, "g_pairTable0_3Unk" },
    { 0xafc78, 1, 1, "g_pairTable0_4Unk" },
    { 0xafc79, 1, 1, "g_pairTable0_5Unk" },
    { 0xafc7a, 4, 1, "g_pairTable1_0Unk" },
    { 0xafc7e, 1, 1, "g_pairTable1_4Unk" },
    { 0xafc7f, 1, 1, "g_pairTable1_5Unk" },
    { 0xafc80, 1, 1, "g_pairTable2_0Unk" },
    { 0xafc81, 1, 1, "g_pairTable2_1Unk" },
    { 0xafc82, 3, 1, "g_pairTable2_2Unk" },
    { 0xafc85, 1, 1, "g_pairTable2_5Unk" },
    { 0xafc86, 1, 1, "g_pairTable3_0Unk" },
    { 0xafc87, 1, 1, "g_pairTable3_1Unk" },
    { 0xafc88, 3, 1, "g_pairTable3_2Unk" },
    { 0xafc8b, 1, 1, "g_pairTable3_5Unk" },
    { 0xafc8c, 1, 1, "g_pairTable4_0Unk" },
    { 0xafc8d, 1, 1, "g_pairTable4_1Unk" },
    { 0xafc8e, 1, 1, "g_pairTable4_2Unk" },
    { 0xafc8f, 1, 1, "g_pairTable4_3Unk" },
    { 0xafc90, 2, 1, "g_pairTable4_4Unk" },
    { 0xafc92, 1, 1, "g_pairTable5_0Unk" },
    { 0xafc93, 1, 1, "g_pairTable5_1Unk" },
    { 0xafc94, 1, 1, "g_pairTable5_2Unk" },
    { 0xafc95, 1, 1, "g_pairTable5_3Unk" },
    { 0xafc96, 2, 1, "g_pairTable5_4Unk" },
    { 0xafc98, 2, 0, "g_shipClasses" },
    { 0xafc9a, 1, 0, NULL },
    { 0xafc9b, 1, 0, NULL },
    { 0xafc9c, 1, 0, NULL },
    { 0xafc9d, 1, 0, NULL },
    { 0xafc9e, 1, 0, NULL },
    { 0xafc9f, 4, 0, NULL },
    { 0xafca3, 1, 0, NULL },
    { 0xafca4, 3, 0, NULL },
    { 0xafca7, 1, 0, NULL },
    { 0xafca8, 1, 0, NULL },
    { 0xafca9, 1, 0, NULL },
    { 0xafcaa, 3, 0, NULL },
    { 0xafcad, 1, 0, NULL },
    { 0xafcae, 4, 0, NULL },
    { 0xafcb2, 1, 0, NULL },
    { 0xafcb3, 1, 0, NULL },
    { 0xafcb4, 1, 0, NULL },
    { 0xafcb5, 4, 0, NULL },
    { 0xafcb9, 4, 0, NULL },
    { 0xafcbd, 1, 0, NULL },
    { 0xafcbe, 1, 0, NULL },
    { 0xafcbf, 4, 0, NULL },
    { 0xafcc3, 1, 0, NULL },
    { 0xafcc4, 2, 0, NULL },
    { 0xafcc6, 1, 0, NULL },
    { 0xafcc7, 1, 0, NULL },
    { 0xafcc8, 1, 0, NULL },
    { 0xafcc9, 1, 0, NULL },
    { 0xafcca, 1, 0, NULL },
    { 0xafccb, 4, 0, NULL },
    { 0xafccf, 4, 0, NULL },
    { 0xafcd3, 1, 0, NULL },
    { 0xafcd4, 1, 0, NULL },
    { 0xafcd5, 4, 0, NULL },
    { 0xafcd9, 1, 0, NULL },
    { 0xafcda, 4, 0, NULL },
    { 0xafcde, 1, 0, NULL },
    { 0xafcdf, 1, 0, NULL },
    { 0xafce0, 1, 0, NULL },
    { 0xafce1, 4, 0, NULL },
    { 0xafce5, 4, 0, NULL },
    { 0xafce9, 1, 0, NULL },
    { 0xafcea, 1, 0, NULL },
    { 0xafceb, 4, 0, NULL },
    { 0xafcef, 1, 0, NULL },
    { 0xafcf0, 4, 0, NULL },
    { 0xafcf4, 1, 0, NULL },
    { 0xafcf5, 1, 0, NULL },
    { 0xafcf6, 1, 0, NULL },
    { 0xafcf7, 4, 0, NULL },
    { 0xafcfb, 4, 0, NULL },
    { 0xafcff, 1, 0, NULL },
    { 0xafd00, 1, 0, NULL },
    { 0xafd01, 4, 0, NULL },
    { 0xafd05, 1, 0, NULL },
    { 0xafd06, 4, 0, NULL },
    { 0xafd0a, 1, 0, NULL },
    { 0xafd0b, 1, 0, NULL },
    { 0xafd0c, 1, 0, NULL },
    { 0xafd0d, 4, 0, NULL },
    { 0xafd11, 4, 0, NULL },
    { 0xafd15, 1, 0, NULL },
    { 0xafd16, 1, 0, NULL },
    { 0xafd17, 2, 0, NULL },
    { 0xafd19, 2, 0, NULL },
    { 0xafd1b, 1, 0, NULL },
    { 0xafd1c, 1, 1, "g_ships" },
    { 0xafd1d, 1, 1, NULL },
    { 0xafd1e, 1, 1, NULL },
    { 0xafd1f, 4, 1, NULL },
    { 0xafd23, 4, 1, NULL },
    { 0xafd27, 4, 1, NULL },
    { 0xafd2b, 4, 1, NULL },
    { 0xafd2f, 4, 1, NULL },
    { 0xafd33, 4, 1, NULL },
    { 0xafd37, 20, 1, NULL },
    { 0xafd4b, 4, 1, NULL },
    { 0xafd4f, 4, 1, NULL },
    { 0xafd53, 1, 1, NULL },
    { 0xafd54, 4, 1, NULL },
    { 0xafd58, 4, 1, NULL },
    { 0xafd5c, 4, 1, NULL },
    { 0xafd60, 3, 1, NULL },
    { 0xafd63, 1, 1, NULL },
    { 0xafd64, 1, 1, NULL },
    { 0xafd65, 1, 1, NULL },
    { 0xafd66, 1, 1, NULL },
    { 0xafd67, 4, 1, NULL },
    { 0xafd6b, 4, 1, NULL },
    { 0xafd6f, 4, 1, NULL },
    { 0xafd73, 4, 1, NULL },
    { 0xafd77, 4, 1, NULL },
    { 0xafd7b, 4, 1, NULL },
    { 0xafd7f, 4, 1, NULL },
    { 0xafd83, 4, 1, NULL },
    { 0xafd87, 4, 1, NULL },
    { 0xafd8b, 4, 1, NULL },
    { 0xafd8f, 4, 1, NULL },
    { 0xafd93, 4, 1, NULL },
    { 0xafd97, 4, 1, NULL },
    { 0xafd9b, 4, 1, NULL },
    { 0xafd9f, 4, 1, NULL },
    { 0xafda3, 4, 1, NULL },
    { 0xafda7, 4, 1, NULL },
    { 0xafdab, 4, 1, NULL },
    { 0xafdaf, 4, 1, NULL },
    { 0xafdb3, 4, 1, NULL },
    { 0xafdb7, 4, 1, NULL },
    { 0xafdbb, 4, 1, NULL },
    { 0xafdbf, 4, 1, NULL },
    { 0xafdc3, 4, 1, NULL },
    { 0xafdc7, 4, 1, NULL },
    { 0xafdcb, 4, 1, NULL },
    { 0xafdcf, 4, 1, NULL },
    { 0xafdd3, 12, 1, NULL },
    { 0xafddf, 4, 1, NULL },
    { 0xafde3, 4, 1, NULL },
    { 0xafde7, 4, 1, NULL },
    { 0xafdeb, 89, 1, NULL },
    { 0xafe44, 3, 1, NULL },
    { 0xafe47, 1, 1, NULL },
    { 0xafe48, 1, 1, NULL },
    { 0xafe49, 4, 1, NULL },
    { 0xafe4d, 4, 1, NULL },
    { 0xafe51, 4, 1, NULL },
    { 0xafe55, 4, 1, NULL },
    { 0xafe59, 4, 1, NULL },
    { 0xafe5d, 4, 1, NULL },
    { 0xafe61, 1, 1, NULL },
    { 0xafe62, 4, 1, NULL },
    { 0xafe66, 4, 1, NULL },
    { 0xafe6a, 1, 1, NULL },
    { 0xafe6b, 1, 1, NULL },
    { 0xafe6c, 1, 1, NULL },
    { 0xafe6d, 1, 1, NULL },
    { 0xafe6e, 1, 1, NULL },
    { 0xafe6f, 1, 1, NULL },
    { 0xafe70, 1, 1, NULL },
    { 0xafe71, 1, 1, NULL },
    { 0xafe72, 1, 1, NULL },
    { 0xafe73, 1, 1, NULL },
    { 0xafe74, 1, 1, NULL },
    { 0xafe75, 1, 1, NULL },
    { 0xafe76, 1, 1, NULL },
    { 0xafe77, 3, 1, NULL },
    { 0xafe7a, 8, 1, NULL },
    { 0xafe82, 5, 1, NULL },
    { 0xafe87, 3, 1, NULL },
    { 0xafe8a, 1, 1, NULL },
    { 0xafe8b, 4, 1, NULL },
    { 0xafe8f, 1, 1, NULL },
    { 0xafe90, 3, 1, NULL },
    { 0xafe93, 1, 1, NULL },
    { 0xafe94, 4, 1, NULL },
    { 0xafe98, 4, 1, NULL },
    { 0xafe9c, 4, 1, NULL },
    { 0xafea0, 4, 1, NULL },
    { 0xafea4, 5, 1, NULL },
    { 0xafea9, 4, 1, NULL },
    { 0xafead, 1, 1, NULL },
    { 0xafeae, 1, 1, NULL },
    { 0xafeaf, 1, 1, NULL },
    { 0xafeb0, 4, 1, NULL },
    { 0xafeb4, 4, 1, NULL },
    { 0xafeb8, 4, 1, NULL },
    { 0xafebc, 2, 1, NULL },
    { 0xafebe, 2, 1, NULL },
    { 0xafec0, 1, 1, NULL },
    { 0xafec1, 1, 1, NULL },
    { 0xafec2, 1, 1, NULL },
    { 0xafec3, 4, 1, NULL },
    { 0xafec7, 4, 1, NULL },
    { 0xafecb, 4, 1, NULL },
    { 0xafecf, 4, 1, NULL },
    { 0xafed3, 4, 1, NULL },
    { 0xafed7, 4, 1, NULL },
    { 0xafedb, 4, 1, NULL },
    { 0xafedf, 4, 1, NULL },
    { 0xafee3, 1, 1, NULL },
    { 0xafee4, 1, 1, NULL },
    { 0xafee5, 4, 1, NULL },
    { 0xafee9, 1, 1, NULL },
    { 0xafeea, 1, 1, NULL },
    { 0xafeeb, 1, 1, NULL },
    { 0xafeec, 1, 1, NULL },
    { 0xafeed, 1411, 1, NULL },
    { 0xb0470, 24, 0, "g_combatXUnk" },
    { 0xb0488, 4, 0, "g_savedPlayerXUnk" },
    { 0xb048c, 24, 0, "g_combatYUnk" },
    { 0xb04a4, 5, 0, "g_savedPlayerYUnk" },
    { 0xb04a9, 3, 0, NULL },
    { 0xb04ac, 5, 1, "g_nationRelation" },
    { 0xb04b1, 1, 1, "g_routeTable1_0Unk" },
    { 0xb04b2, 4, 1, "g_routeTable1_1Unk" },
    { 0xb04b6, 1, 1, "g_routeTable2_0Unk" },
    { 0xb04b7, 1, 1, "g_routeTable2_1Unk" },
    { 0xb04b8, 3, 1, "g_routeTable2_2Unk" },
    { 0xb04bb, 1, 1, "g_routeTable3_0Unk" },
    { 0xb04bc, 1, 1, "g_routeTable3_1Unk" },
    { 0xb04bd, 1, 1, "g_routeTable3_2Unk" },
    { 0xb04be, 2, 1, "g_routeTable3_3Unk" },
    { 0xb04c0, 4, 0, "g_saveFile" },
    { 0xb04c4, 8, 0, "g_volleyBaseHits" },
    { 0xb04cc, 4, 0, "g_volleyRange" },
    { 0xb04d0, 4, 0, "g_volleyHits" },
    { 0xb04d4, 4, 0, "g_volleyUnk" },
    { 0xb04d8, 4, 1, "g_lastNewsYear" },
    { 0xb04dc, 20, 1, "g_lastNationRelation" },
    { 0xb04f0, 4, 0, "g_seaViewY" },
    { 0xb04f4, 4, 0, "g_outfitItem" },
    { 0xb04f8, 4, 0, "g_outfitValueUnk" },
    { 0xb04fc, 4, 0, "g_sectionValueUnk" },
    { 0xb0500, 4, 0, "g_mouseXInt" },
    { 0xb0504, 4, 0, "g_mouseYInt" },
    { 0xb0508, 4, 0, "g_seaViewX" },
    { 0xb050c, 4, 1, "g_outfitPriceUnk" },
    { 0xb0510, 4, 1, "g_windSpeed" },
    { 0xb0514, 4, 0, "g_seaColumnIndexUnk" },
    { 0xb0518, 4, 0, "g_rayRow" },
    { 0xb051c, 4, 1, "g_windDirection" },
    { 0xb0520, 4, 0, "g_rayCol" },
    { 0xb0524, 4, 0, "g_leftAngleUnk" },
    { 0xb0528, 16, 0, "g_rightAngleUnk" },
    { 0xb0538, 8, 0, "g_vertWallCell" },
    { 0xb0540, 4, 0, "g_horizWallCell" },
    { 0xb0544, 4, 0, "g_horizWallOffset" },
    { 0xb0548, 4, 0, "g_vertWallOffset" },
    { 0xb054c, 4, 1, "g_goldBarHeight" },
    { 0xb0550, 4, 0, "g_gossipCount" },
    { 0xb0554, 40, 1, "g_relationTableUnk" },
    { 0xb057c, 4, 0, "g_textFont" },
    { 0xb0580, 4, 0, "g_messageArea" },
    { 0xb0584, 4, 0, "g_redFont" },
    { 0xb0588, 4, 0, "g_smallFont" },
    { 0xb058c, 1, 0, "g_markerSpritesUnk" },
    { 0xb058d, 1, 0, NULL },
    { 0xb058e, 1, 0, NULL },
    { 0xb058f, 1, 0, NULL },
    { 0xb0590, 1, 1, "g_eventSlots" },
    { 0xb0591, 1, 1, NULL },
    { 0xb0592, 1, 1, NULL },
    { 0xb0593, 1, 1, NULL },
    { 0xb0594, 56, 1, NULL },
    { 0xb05cc, 4, 0, "g_state2SpritesUnk" },
    { 0xb05d0, 4, 0, "g_state1SpritesUnk" },
    { 0xb05d4, 4, 0, "g_currentMeterSprite" },
    { 0xb05d8, 4, 0, "g_artSprites" },
    { 0xb05dc, 4, 0, "g_viewSprites" },
    { 0xb05e0, 4, 0, "g_shotSprites" },
    { 0xb05e4, 4, 0, "g_headingSpritesUnk" },
    { 0xb05e8, 4, 0, "g_shipSprites" },
    { 0xb05ec, 4, 0, "g_iconSprites" },
    { 0xb05f0, 4, 0, "g_chartSprites" },
    { 0xb05f4, 4, 0, "g_windSpritesUnk" },
    { 0xb05f8, 4, 0, "g_panelSprites" },
    { 0xb05fc, 4, 0, "g_smallPanelSprites" },
    { 0xb0600, 4, 0, "g_meterSpritesLarge4Unk" },
    { 0xb0604, 4, 0, "g_meterSpritesSmall4Unk" },
    { 0xb0608, 4, 0, "g_portSprites" },
    { 0xb060c, 4, 0, "g_meterSpritesLarge3Unk" },
    { 0xb0610, 4, 0, "g_meterSpritesSmall3Unk" },
    { 0xb0614, 4, 0, "g_meterSpritesUnk" },
    { 0xb0618, 4, 0, "g_meterSpritesSmall1Unk" },
    { 0xb061c, 4, 0, "g_damageSpritesUnk" },
    { 0xb0620, 4, 0, "g_meterSpritesSmall2Unk" },
    { 0xb0624, 4, 0, "g_iconsImage" },
    { 0xb0628, 4, 0, "g_personImage1Unk" },
    { 0xb062c, 4, 0, "g_personImage2Unk" },
    { 0xb0630, 4, 0, "g_personImage3Unk" },
    { 0xb0634, 4, 0, "g_personImage4Unk" },
    { 0xb0638, 4, 0, "g_terrainImage" },
    { 0xb063c, 8, 0, "g_cannonSprites" },
    { 0xb0644, 4, 0, "g_drawSurface" },
    { 0xb0648, 4, 0, "g_panelImageUnk" },
    { 0xb064c, 4, 0, "g_cannonSprites0Unk" },
    { 0xb0650, 4, 0, "g_telescopeImage" },
    { 0xb0654, 4, 0, "g_cannonSprites1Unk" },
    { 0xb0658, 4, 0, "g_buf3ImageUnk" },
    { 0xb065c, 4, 0, "g_cannonSprites2Unk" },
    { 0xb0660, 4, 0, "g_sceneImage" },
    { 0xb0664, 4, 0, "g_seaViewImage" },
    { 0xb0668, 4, 0, "g_cannonImage" },
    { 0xb066c, 4, 0, "g_playerScaledSailSpeedUnk" },
    { 0xb0670, 4, 0, "g_currentSoundSize" },
    { 0xb0674, 4, 0, "g_musicData" },
    { 0xb0678, 4, 0, "g_musicSequence" },
    { 0xb067c, 4, 0, "g_musicDriver" },
    { 0xb0680, 4, 0, "g_sellSumIndex" },
    { 0xb0684, 4, 0, "g_soundSlotCount" },
    { 0xb0688, 4, 0, "g_musicSequenceNum" },
    { 0xb068c, 4, 0, "g_seaFillCellUnk" },
    { 0xb0690, 2, 0, "g_digitalDriver" },
    { 0xb0692, 2, 0, NULL },
    { 0xb0694, 1, 0, "g_shots" },
    { 0xb0695, 1, 0, NULL },
    { 0xb0696, 1, 0, NULL },
    { 0xb0697, 4, 0, NULL },
    { 0xb069b, 4, 0, NULL },
    { 0xb069f, 4, 0, NULL },
    { 0xb06a3, 4, 0, NULL },
    { 0xb06a7, 73, 0, NULL },
    { 0xb06f0, 4, 0, "g_playerWindAngleSpeedUnk" },
    { 0xb06f4, 4, 0, "g_playerWindFactorUnk" },
    { 0xb06f8, 4, 0, "g_playerConditionFactorUnk" },
    { 0xb06fc, 4, 0, "g_playerHullFactorUnk" },
    { 0xb0700, 8, 0, "g_playerMoveSpeedUnk" },
    { 0xb0708, 4, 0, "g_quitStripBackup" },
    { 0xb070c, 4, 0, "g_delayTable" },
    { 0xb0710, 4, 0, "g_hireStepDelayUnk" },
    { 0xb0714, 4, 0, "g_bankDelayUnk" },
    { 0xb0718, 8, 0, "g_buttonDelayUnk" },
    { 0xb0720, 4, 0, "g_repairDelayUnk" },
    { 0xb0724, 4, 0, "g_outfitDelayUnk" },
    { 0xb0728, 8, 0, "g_animFrameDelayUnk" },
    { 0xb0730, 4, 0, "g_animCycleExtraUnk" },
    { 0xb0734, 16, 0, "g_frameDelayUnk" },
    { 0xb0744, 8, 0, "g_boardingDelayUnk" },
    { 0xb074c, 8, 0, "g_combatDelayUnk" },
    { 0xb0754, 28, 0, "g_voyageDelay" },
    { 0xb0770, 4, 0, "g_artPrice" },
    { 0xb0774, 1, 0, "g_driveRootUnk" },
    { 0xb0775, 16, 0, "g_driveColonUnk" },
    { 0xb0785, 3, 0, "g_commissionHeadUnk" },
    { 0xb0788, 1, 1, "g_commission.shipType" },
    { 0xb0789, 4, 1, "g_commission.port" },
    { 0xb078d, 53, 1, "g_commissionMonthsLeft" },
    { 0xb07c2, 1, 1, "g_bankAccounts" },
    { 0xb07c3, 3, 1, NULL },
    { 0xb07c6, 26, 1, NULL },
    { 0xb07e0, 4, 1, "g_passengerOffers" },
    { 0xb07e4, 2, 1, NULL },
    { 0xb07e6, 2, 1, NULL },
    { 0xb07e8, 1, 1, NULL },
    { 0xb07e9, 1, 1, NULL },
    { 0xb07ea, 1, 1, NULL },
    { 0xb07eb, 3, 1, NULL },
    { 0xb07ee, 1, 1, NULL },
    { 0xb07ef, 1, 1, NULL },
    { 0xb07f0, 15, 1, NULL },
    { 0xb07ff, 1, 1, "g_personHeadUnk" },
    { 0xb0800, 1, 1, NULL },
    { 0xb0801, 1, 1, "g_personHeadEndUnk" },
    { 0xb0802, 1, 1, "g_tavernPeople" },
    { 0xb0803, 1, 1, NULL },
    { 0xb0804, 1, 1, NULL },
    { 0xb0805, 1, 1, "g_person1PortIndex" },
    { 0xb0806, 1, 1, "g_person1VariantUnk" },
    { 0xb0807, 1, 1, "g_person1Kind" },
    { 0xb0808, 1, 1, "g_person2PortIndex" },
    { 0xb0809, 1, 1, "g_person2VariantUnk" },
    { 0xb080a, 1, 1, "g_person2Kind" },
    { 0xb080b, 1, 1, "g_person3PortIndex" },
    { 0xb080c, 1, 1, "g_person3VariantUnk" },
    { 0xb080d, 1, 1, "g_person3Kind" },
    { 0xb080e, 1, 1, "g_person4PortIndex" },
    { 0xb080f, 1, 1, "g_person4VariantUnk" },
    { 0xb0810, 1, 1, "g_person4Kind" },
    { 0xb0811, 1, 1, "g_person5PortIndex" },
    { 0xb0812, 1, 1, "g_person5VariantUnk" },
    { 0xb0813, 1, 1, "g_person5Kind" },
    { 0xb0814, 21, 1, "g_ports" },
    { 0xb0829, 4, 1, NULL },
    { 0xb082d, 4, 1, NULL },
    { 0xb0831, 33, 1, NULL },
    { 0xb0852, 3, 1, NULL },
    { 0xb0855, 4, 1, NULL },
    { 0xb0859, 4, 1, NULL },
    { 0xb085d, 4, 1, NULL },
    { 0xb0861, 4, 1, NULL },
    { 0xb0865, 4, 1, NULL },
    { 0xb0869, 4, 1, NULL },
    { 0xb086d, 4, 1, NULL },
    { 0xb0871, 4, 1, NULL },
    { 0xb0875, 4, 1, NULL },
    { 0xb0879, 4, 1, NULL },
    { 0xb087d, 4, 1, NULL },
    { 0xb0881, 4, 1, NULL },
    { 0xb0885, 4, 1, NULL },
    { 0xb0889, 4, 1, NULL },
    { 0xb088d, 4, 1, NULL },
    { 0xb0891, 4, 1, NULL },
    { 0xb0895, 4, 1, NULL },
    { 0xb0899, 4, 1, NULL },
    { 0xb089d, 4, 1, NULL },
    { 0xb08a1, 4, 1, NULL },
    { 0xb08a5, 4, 1, NULL },
    { 0xb08a9, 4, 1, NULL },
    { 0xb08ad, 4, 1, NULL },
    { 0xb08b1, 4, 1, NULL },
    { 0xb08b5, 4, 1, NULL },
    { 0xb08b9, 4, 1, NULL },
    { 0xb08bd, 4, 1, NULL },
    { 0xb08c1, 4, 1, NULL },
    { 0xb08c5, 4, 1, NULL },
    { 0xb08c9, 4, 1, NULL },
    { 0xb08cd, 4, 1, NULL },
    { 0xb08d1, 4, 1, NULL },
    { 0xb08d5, 4, 1, NULL },
    { 0xb08d9, 4, 1, NULL },
    { 0xb08dd, 4, 1, NULL },
    { 0xb08e1, 4, 1, NULL },
    { 0xb08e5, 4, 1, NULL },
    { 0xb08e9, 4, 1, NULL },
    { 0xb08ed, 4, 1, NULL },
    { 0xb08f1, 4, 1, NULL },
    { 0xb08f5, 4, 1, NULL },
    { 0xb08f9, 4, 1, NULL },
    { 0xb08fd, 4, 1, NULL },
    { 0xb0901, 4, 1, NULL },
    { 0xb0905, 4, 1, NULL },
    { 0xb0909, 4, 1, NULL },
    { 0xb090d, 4, 1, NULL },
    { 0xb0911, 4, 1, NULL },
    { 0xb0915, 4, 1, NULL },
    { 0xb0919, 4, 1, NULL },
    { 0xb091d, 4, 1, NULL },
    { 0xb0921, 4, 1, NULL },
    { 0xb0925, 4, 1, NULL },
    { 0xb0929, 4, 1, NULL },
    { 0xb092d, 4, 1, NULL },
    { 0xb0931, 4, 1, NULL },
    { 0xb0935, 4, 1, NULL },
    { 0xb0939, 4, 1, NULL },
    { 0xb093d, 4, 1, NULL },
    { 0xb0941, 4, 1, NULL },
    { 0xb0945, 4, 1, NULL },
    { 0xb0949, 4, 1, NULL },
    { 0xb094d, 4, 1, NULL },
    { 0xb0951, 4, 1, NULL },
    { 0xb0955, 4, 1, NULL },
    { 0xb0959, 4, 1, NULL },
    { 0xb095d, 64, 1, NULL },
    { 0xb099d, 4, 1, NULL },
    { 0xb09a1, 4, 1, NULL },
    { 0xb09a5, 4, 1, NULL },
    { 0xb09a9, 4, 1, NULL },
    { 0xb09ad, 4, 1, NULL },
    { 0xb09b1, 4, 1, NULL },
    { 0xb09b5, 4, 1, NULL },
    { 0xb09b9, 4, 1, NULL },
    { 0xb09bd, 4, 1, NULL },
    { 0xb09c1, 4, 1, NULL },
    { 0xb09c5, 4, 1, NULL },
    { 0xb09c9, 4, 1, NULL },
    { 0xb09cd, 4, 1, NULL },
    { 0xb09d1, 4, 1, NULL },
    { 0xb09d5, 4, 1, NULL },
    { 0xb09d9, 4, 1, NULL },
    { 0xb09dd, 4, 1, NULL },
    { 0xb09e1, 4, 1, NULL },
    { 0xb09e5, 4, 1, NULL },
    { 0xb09e9, 4, 1, NULL },
    { 0xb09ed, 4, 1, NULL },
    { 0xb09f1, 4, 1, NULL },
    { 0xb09f5, 4, 1, NULL },
    { 0xb09f9, 4, 1, NULL },
    { 0xb09fd, 4, 1, NULL },
    { 0xb0a01, 4, 1, NULL },
    { 0xb0a05, 4, 1, NULL },
    { 0xb0a09, 4, 1, NULL },
    { 0xb0a0d, 4, 1, NULL },
    { 0xb0a11, 4, 1, NULL },
    { 0xb0a15, 1, 1, NULL },
    { 0xb0a16, 1, 1, NULL },
    { 0xb0a17, 2, 1, NULL },
    { 0xb0a19, 1, 1, NULL },
    { 0xb0a1a, 31660, 1, NULL },
    { 0xb85c6, 1, 0, "g_setupFlagUnk" },
    { 0xb85c7, 1, 0, NULL },
    { 0xb85c8, 1, 1, "g_portRecordsUnk.valueUnk" },
    { 0xb85c9, 4, 1, NULL },
    { 0xb85cd, 4, 1, NULL },
    { 0xb85d1, 4, 1, NULL },
    { 0xb85d5, 1024, 1, NULL },
    { 0xb89d5, 4, 1, "g_player.lastCellX" },
    { 0xb89d9, 1, 1, "g_player.lastCellY" },
    { 0xb89da, 3, 1, NULL },
    { 0xb89dd, 1, 1, "g_player.shipType" },
    { 0xb89de, 1, 1, "g_player.moveCountdown" },
    { 0xb89df, 4, 1, "g_player.cargoLoad" },
    { 0xb89e3, 4, 1, "g_player.cargoCapacity" },
    { 0xb89e7, 4, 1, "g_player.sailSpeed" },
    { 0xb89eb, 5, 1, "g_player.sailSpeedUnk" },
    { 0xb89f0, 1, 1, "g_player.moveDelay" },
    { 0xb89f1, 3, 1, NULL },
    { 0xb89f4, 1, 1, "g_player.nation" },
    { 0xb89f5, 3, 1, "g_player.slotFlagsUnk" },
    { 0xb89f8, 3, 1, NULL },
    { 0xb89fb, 1, 1, "g_player.ammoType" },
    { 0xb89fc, 4, 1, "g_player.cargo[0]" },
    { 0xb8a00, 4, 1, "g_player.cargo[1]" },
    { 0xb8a04, 4, 1, "g_player.cargo[2]" },
    { 0xb8a08, 4, 1, "g_player.cargo[3]" },
    { 0xb8a0c, 4, 1, "g_player.cargo[4]" },
    { 0xb8a10, 4, 1, "g_player.cargo[5]" },
    { 0xb8a14, 4, 1, "g_player.cargo[6]" },
    { 0xb8a18, 4, 1, "g_player.cargo[7]" },
    { 0xb8a1c, 4, 1, "g_player.cargo[8]" },
    { 0xb8a20, 4, 1, "g_player.cargo[9]" },
    { 0xb8a24, 4, 1, "g_player.cargo[10]" },
    { 0xb8a28, 4, 1, "g_player.cargo[11]" },
    { 0xb8a2c, 4, 1, "g_player.cargo[12]" },
    { 0xb8a30, 4, 1, "g_player.cargo[13]" },
    { 0xb8a34, 4, 1, "g_player.cargo[14]" },
    { 0xb8a38, 4, 1, "g_player.gold" },
    { 0xb8a3c, 4, 1, "g_player.captainName" },
    { 0xb8a40, 16, 1, NULL },
    { 0xb8a50, 20, 1, "g_player.shipName" },
    { 0xb8a64, 4, 1, "g_player.upperHullDamage" },
    { 0xb8a68, 40, 1, "g_player.upperHullDamage[1]" },
    { 0xb8a90, 4, 1, "g_player.upperHullDamage[11]" },
    { 0xb8a94, 4, 1, "g_player.lowerHullDamage" },
    { 0xb8a98, 40, 1, "g_player.lowerHullDamage[1]" },
    { 0xb8ac0, 4, 1, "g_player.lowerHullDamage[11]" },
    { 0xb8ac4, 4, 1, "g_player.stormDamage" },
    { 0xb8ac8, 4, 1, NULL },
    { 0xb8acc, 4, 1, NULL },
    { 0xb8ad0, 4, 1, "g_player.mastDamage" },
    { 0xb8ad4, 1, 1, "g_player.mastDamage[1]" },
    { 0xb8ad5, 3, 1, NULL },
    { 0xb8ad8, 1, 1, NULL },
    { 0xb8ad9, 3, 1, NULL },
    { 0xb8adc, 4, 1, "g_player.cannonOrdersUnk" },
    { 0xb8ae0, 1, 1, NULL },
    { 0xb8ae1, 2, 1, "g_player.cannonOrdersUnk[5]" },
    { 0xb8ae3, 1, 1, "g_player.cannonOrdersUnk[7]" },
    { 0xb8ae4, 9, 1, "g_player.upperHullQualityUnk" },
    { 0xb8aed, 3, 1, "g_player.upperHullQualityUnk[9]" },
    { 0xb8af0, 9, 1, "g_player.lowerHullQualityUnk" },
    { 0xb8af9, 3, 1, "g_player.lowerHullQualityUnk[9]" },
    { 0xb8afc, 6, 1, "g_player.componentQualityUnk" },
    { 0xb8b02, 4, 1, "g_player.apprenticeCount" },
    { 0xb8b06, 4, 1, "g_player.soldierCount" },
    { 0xb8b0a, 4, 1, "g_player.sailorCount" },
    { 0xb8b0e, 4, 1, "g_player.boardingApprenticeCount" },
    { 0xb8b12, 4, 1, "g_player.boardingSailorCount" },
    { 0xb8b16, 1, 1, "g_player.boardingSoldierCount" },
    { 0xb8b17, 3, 1, NULL },
    { 0xb8b1a, 1, 1, "g_player.helmsmanSkill" },
    { 0xb8b1b, 1, 1, "g_player.hasHelmsman" },
    { 0xb8b1c, 4, 1, "g_player.crewHealth" },
    { 0xb8b20, 4, 1, "g_player.morale" },
    { 0xb8b24, 4, 1, "g_player.apprenticeWageRate" },
    { 0xb8b28, 4, 1, "g_player.soldierWageRate" },
    { 0xb8b2c, 4, 1, "g_player.sailorWageRate" },
    { 0xb8b30, 4, 1, "g_player.helmsmanWage" },
    { 0xb8b34, 1, 1, NULL },
    { 0xb8b35, 1, 1, "g_player.valueB8B35Unk" },
    { 0xb8b36, 1, 1, "g_player.valueB8B36Unk" },
    { 0xb8b37, 5, 1, "g_player.passengerCount" },
    { 0xb8b3c, 4, 1, "g_player.planks" },
    { 0xb8b40, 4, 1, "g_player.sailcloth" },
    { 0xb8b44, 16, 1, "g_player.smallArms" },
    { 0xb8b54, 4, 1, "g_player.meat" },
    { 0xb8b58, 4, 1, "g_player.fruitStock" },
    { 0xb8b5c, 1, 1, "g_player.water" },
    { 0xb8b5d, 1, 1, NULL },
    { 0xb8b5e, 1, 1, NULL },
    { 0xb8b5f, 1, 1, NULL },
    { 0xb8b60, 1, 1, "g_player.waterRation" },
    { 0xb8b61, 1, 1, "g_player.meatRation" },
    { 0xb8b62, 1, 1, "g_player.rumRation" },
    { 0xb8b63, 1, 1, "g_player.fruitRation" },
    { 0xb8b64, 1, 1, "g_player.waterRationSetting" },
    { 0xb8b65, 1, 1, "g_player.meatRationSetting" },
    { 0xb8b66, 1, 1, "g_player.rumRationSetting" },
    { 0xb8b67, 1, 1, "g_player.fruitRationSetting" },
    { 0xb8b68, 4, 1, "g_player.hudNumberUnk" },
    { 0xb8b6c, 4, 1, "g_player.hudNumber1Unk" },
    { 0xb8b70, 4, 1, "g_player.hudNumber2Unk" },
    { 0xb8b74, 4, 1, "g_player.hudNumber3Unk" },
    { 0xb8b78, 16, 1, "g_player.wagesOwed" },
    { 0xb8b88, 28, 1, "g_player.rum" },
    { 0xb8ba4, 4, 1, "g_player.roundAmmo" },
    { 0xb8ba8, 4, 1, "g_player.chainAmmo" },
    { 0xb8bac, 4, 1, "g_player.grapeAmmo" },
    { 0xb8bb0, 80, 1, "g_player.chartLevel" },
    { 0xb8c00, 72, 1, "g_player.chartAge" },
    { 0xb8c48, 4, 1, NULL },
    { 0xb8c4c, 4, 1, NULL },
    { 0xb8c50, 4, 1, "g_routePoint1MapX" },
    { 0xb8c54, 4, 1, "g_routePoint1MapY" },
    { 0xb8c58, 85, 1, NULL },
    { 0xb8cad, 3, 1, NULL },
    { 0xb8cb0, 59, 1, "g_player.visitedPorts" },
    { 0xb8ceb, 3, 1, NULL },
    { 0xb8cee, 1, 1, "g_player.visitedPortCount" },
    { 0xb8cef, 4, 1, "g_player.ratingUnk" },
    { 0xb8cf3, 4, 1, "g_player.holdWater" },
    { 0xb8cf7, 4, 1, "g_player.valueB8CF7Unk" },
    { 0xb8cfb, 4, 1, "g_player.crew" },
    { 0xb8cff, 4, 1, "g_player.gunCrew" },
    { 0xb8d03, 4, 1, "g_player.spareCrewUnk" },
    { 0xb8d07, 4, 1, "g_player.taxRate" },
    { 0xb8d0b, 4, 1, "g_player.taxOwed" },
    { 0xb8d0f, 1, 1, "g_monthsSinceResetUnk" },
    { 0xb8d10, 1, 1, NULL },
    { 0xb8d11, 2, 1, NULL },
    { 0xb8d13, 1, 1, "g_player.homePort" },
    { 0xb8d14, 3, 1, "g_player.ownedArt" },
    { 0xb8d17, 2, 1, NULL },
    { 0xb8d19, 1, 1, NULL },
    { 0xb8d1a, 1, 1, "g_player.ownedArtCount" },
    { 0xb8d1b, 1, 1, "g_player.estateLevelUnk" },
    { 0xb8d1c, 1, 1, "g_player.rank" },
    { 0xb8d1d, 4, 1, "g_player.honor" },
    { 0xb8d21, 4, 1, "g_player.scoreUnk" },
    { 0xb8d25, 4, 1, "g_player.nobility" },
    { 0xb8d29, 4, 1, "g_player.daring" },
    { 0xb8d2d, 1, 1, "g_player.estateTierBlockedUnk" },
    { 0xb8d2e, 1, 1, "g_player.estateTierBlockedUnk[1]" },
    { 0xb8d2f, 1, 1, "g_player.estateTierBlockedUnk[2]" },
    { 0xb8d30, 1, 1, "g_helmsmen" },
    { 0xb8d31, 64, 1, NULL },
    { 0xb8d71, 317, 0, "g_slotInfos" },
    { 0xb8eae, 3, 0, "g_hireSlots" },
    { 0xb8eb1, 15, 0, NULL },
    { 0xb8ec0, 1, 1, "g_encounter.active" },
    { 0xb8ec1, 4, 1, "g_encounter.x" },
    { 0xb8ec5, 4, 1, "g_encounter.y" },
    { 0xb8ec9, 10, 1, "g_savedTextUnk[10]" },
    { 0xb8ed3, 1, 0, "g_soundDriver" },
    { 0xb8ed4, 1, 0, "g_soundPortIndex" },
    { 0xb8ed5, 1, 0, "g_soundIrqIndex" },
    { 0xb8ed6, 1, 0, "g_soundDmaSetting" },
    { 0xb8ed7, 1, 0, "g_routeStateUnk" },
    { 0xb8ed8, 1, 0, "g_tavernStepUnk" },
    { 0xb8ed9, 1, 1, "g_lastNewsMonth" },
    { 0xb8eda, 1, 1, "g_routeIndexUnk" },
    { 0xb8edb, 1, 0, NULL },
    { 0xb8edc, 2, 0, "g_inZoneUnk" },
    { 0xb8ede, 1, 0, "g_revealedPortCount" },
    { 0xb8edf, 1, 0, "g_inPortUnk" },
    { 0xb8ee0, 1, 0, "g_passengerTravel" },
    { 0xb8ee1, 2, 0, "g_tavernOutcomeUnk" },
    { 0xb8ee3, 1, 0, "g_musicOn" },
    { 0xb8ee4, 1, 0, "g_soundReady" },
    { 0xb8ee5, 3, 0, "g_portScreenActiveUnk" },
    { 0xb8ee8, 768, 0, "g_blackPalette" },
    { 0xb91e8, 80, 0, "g_animPalettes" },
    { 0xb9238, 13, 0, "g_animFileName" },
    { 0xb9245, 4, 0, "g_animInputBuf" },
    { 0xb9249, 4, 0, "g_animFrameBuf" },
    { 0xb924d, 4, 0, "g_animFrameIndex" },
    { 0xb9251, 772, 0, "g_animFrameCount" },
    { 0xb9555, 8, 0, "g_animTableOffset" },
    { 0xb955d, 4, 0, "g_animFrameRecord" },
    { 0xb9561, 51, 0, NULL },
    { 0xb9594, 768, 0, "g_currentPalette" },
    { 0xb9894, 768, 0, "g_fadeInRawPalette" },
    { 0xb9b94, 768, 0, "g_fadeInPalette" },
    { 0xb9e94, 4, 0, "g_paletteFades" },
    { 0xb9e98, 8, 0, NULL },
    { 0xb9ea0, 4, 0, NULL },
    { 0xb9ea4, 4, 0, NULL },
    { 0xb9ea8, 4, 0, NULL },
    { 0xb9eac, 4, 0, NULL },
    { 0xb9eb0, 4, 0, NULL },
    { 0xb9eb4, 328, 0, NULL },
    { 0xb9ffc, 4, 0, "g_paletteCycles" },
    { 0xba000, 4, 0, NULL },
    { 0xba004, 4, 0, NULL },
    { 0xba008, 4, 0, NULL },
    { 0xba00c, 4, 0, NULL },
    { 0xba010, 4, 0, NULL },
    { 0xba014, 4, 0, NULL },
    { 0xba018, 4, 0, NULL },
    { 0xba01c, 328, 0, NULL },
    { 0xba164, 10000, 0, "g_cursorBackground" },
    { 0xbc874, 4, 0, "g_paletteRecordIndex" },
    { 0xbc878, 4, 0, "g_colorDstPtrUnk" },
    { 0xbc87c, 4, 0, "g_cycleFirstIndex" },
    { 0xbc880, 4, 0, "g_colorUploadPtrUnk" },
    { 0xbc884, 4, 0, "g_cycleShiftCount" },
    { 0xbc888, 4, 0, "g_colorSrcPtrUnk" },
    { 0xbc88c, 4, 0, "g_cycleLastIndex" },
    { 0xbc890, 4, 0, "g_colorLoopIndexUnk" },
    { 0xbc894, 4, 0, "g_timerTickCount" },
    { 0xbc898, 4, 0, "g_frontSurface" },
    { 0xbc89c, 4, 0, "g_backSurface" },
    { 0xbc8a0, 4, 0, "g_oldKeyboardVector" },
    { 0xbc8a4, 2, 0, NULL },
    { 0xbc8a6, 4, 0, "g_oldTimerVector" },
    { 0xbc8aa, 2, 0, NULL },
    { 0xbc8ac, 4, 0, "g_mouseScale" },
    { 0xbc8b0, 1, 0, "g_savedColorByte1Unk" },
    { 0xbc8b1, 1, 0, "g_savedColorByte2Unk" },
    { 0xbc8b2, 2, 0, "g_savedColorByte0Unk" },
    { 0xbc8b4, 4, 0, "g_logFile" },
    { 0xbc8b8, 4, 0, "g_logEnabled" },
    { 0xbc8bc, 4, 0, "g_logNestedCalls" },
    { 0xbc8c0, 4, 0, "g_logClockHours" },
    { 0xbc8c4, 4, 0, "g_logTimer" },
    { 0xbc8c8, 4, 0, "g_logCallDepth" },
    { 0xbc8cc, 4, 0, "g_logClockSeconds" },
    { 0xbc8d0, 4, 0, "g_logClockMinutes" },
    { 0xbc8d4, 4, 0, "g_logClockHundredths" },
    { 0xbc8d8, 24, 0, "g_startTime" },
    { 0xbc8f0, 8, 0, NULL },
    { 0xbc8f8, 4, 0, NULL },
    { 0xbc8fc, 4, 0, NULL },
    { 0xbc900, 4, 0, NULL },
    { 0xbc904, 4, 0, NULL },
    { 0xbc908, 4, 0, NULL },
    { 0xbc90c, 64, 0, "g_driverHandles" },
    { 0xbc94c, 24, 0, "g_driverIoUnk" },
    { 0xbc964, 256, 0, "g_errorMessage" },
    { 0xbca64, 4, 0, "g_preferences" },
    { 0xbca68, 4, 0, "g_digRateSettingUnk" },
    { 0xbca6c, 4, 0, "g_dmaBufferSize" },
    { 0xbca70, 4, 0, "g_dmaBlockMs" },
    { 0xbca74, 4, 0, "g_mixerChannelCount" },
    { 0xbca78, 4, 0, "g_defaultSampleVolume" },
    { 0xbca7c, 4, 0, "g_rateTolerance" },
    { 0xbca80, 4, 0, "g_digPrefer16Bit" },
    { 0xbca84, 4, 0, "g_digPreferStereo" },
    { 0xbca88, 4, 0, "g_digSetupModeUnk" },
    { 0xbca8c, 4, 0, "g_timerHertz" },
    { 0xbca90, 4, 0, "g_sequenceCount" },
    { 0xbca94, 4, 0, "g_defaultVolume" },
    { 0xbca98, 4, 0, "g_positionTicksUnk" },
    { 0xbca9c, 4, 0, "g_branchStateFlagUnk" },
    { 0xbcaa0, 4, 0, "g_pitchBendRange" },
    { 0xbcaa4, 4, 0, "g_digUseRegionsUnk" },
    { 0xbcaa8, 4, 0, "g_usesVdm" },
    { 0xbcaac, 4, 0, "g_savedInterruptFlags" },
    { 0xbcab0, 24, 0, "g_ioEnvironment" },
    { 0xbcac8, 36, 0, NULL },
    { 0xbcaec, 28, 0, NULL },
    { 0xbcb08, 4, 0, "g_digCallRegsUnk" },
    { 0xbcb0c, 2, 0, "g_digCallCxUnk" },
    { 0xbcb0e, 6, 0, "g_digFillBlockUnk" },
    { 0xbcb14, 4, 0, "g_digSampleCursor" },
    { 0xbcb18, 4, 0, "g_digSamplesLeft" },
    { 0xbcb1c, 4, 0, "g_currentDig" },
    { 0xbcb20, 4, 0, "g_digPositionUnk" },
    { 0xbcb24, 4, 0, "g_digSavedFlags" },
    { 0xbcb28, 4, 0, "g_digPlayingCount" },
    { 0xbcb2c, 4, 0, "g_sysexCursor" },
    { 0xbcb30, 4, 0, "g_eventChannel" },
    { 0xbcb34, 4, 0, "g_currentSequence" },
    { 0xbcb38, 4, 0, "g_noteSlot" },
    { 0xbcb3c, 4, 0, "g_sequencesLeft" },
    { 0xbcb40, 4, 0, "g_sequenceTickPeriodUnk" },
    { 0xbcb44, 4, 0, "g_metaValueUnk" },
    { 0xbcb48, 4, 0, "g_eventStatus" },
    { 0xbcb4c, 4, 0, "g_trackEnded" },
    { 0xbcb50, 4, 0, "g_eventLength" },
    { 0xbcb54, 4, 0, "g_metaType" },
    { 0xbcb58, 512, 0, "g_timbreChunk" },
    { 0xbcd58, 4, 0, NULL },
    { 0xbcd5c, 4, 0, NULL },
    { 0xbcd60, 2, 0, NULL },
    { 0xbcd62, 2, 0, NULL },
    { 0xbcd64, 36, 0, NULL },
    { 0xbcd88, 4, 0, NULL },
    { 0xbcd8c, 4, 0, NULL },
    { 0xbcd90, 128, 0, NULL },
    { 0xbce10, 4096, 0, NULL },
};
const int g_mapGlobalCount = (int)(sizeof g_mapGlobals / sizeof g_mapGlobals[0]);
