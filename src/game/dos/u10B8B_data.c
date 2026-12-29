/* The variables of the original file u10B8B. The DOS build compiles this file; the standalone game takes the start values
 * from it (tools/gendata.py). A variable marked here and not in a header is one that no code reads. */
#include <stdio.h>

#include "hst.h"

int g_nationHostileMonthsUnk[6] = { -1, -1, -1, -1, -1, -1 };
char g_closeEncounterUnk = 0;
char g_lostControlFlagUnk = 0;
int g_currentPort = -1;
char g_portZone0SeenUnk = 0;
char g_portZone1SeenUnk = 0;
char g_activeEvent = 0;
/* GLOBAL: HST 0x000971FD */
char g_unused971FDUnk = 0;
char g_skipPaletteUnk = 0;
char g_eventType = -1;
char g_eventTimerUnk = 0;
char g_eventLocked = 0;
char g_crewShortUnk = 0;
char g_departurePortUnk = -1;
char g_cabinActiveUnk = 0;
int g_scrollDelay = 100;
/* GLOBAL: HST 0x00097209 */
int g_unused97209Unk = 5;
char g_musicOff = 0;
char g_digitalOff = 0;
Sample *g_streamSample = NULL;
int g_streamFileHandle = 0;
char g_streamOpen = 0;
int g_fireSpriteUnk = 64;
char *g_currentSound = NULL;
char *g_shipPicture0 = NULL;
char *g_shipPicture1 = NULL;
char *g_shipPicture2 = NULL;
char *g_boardImage = NULL;
char g_leaveVoyageRequestUnk = 0;
char g_digitalAllowedUnk = 1;
char g_animationsOn = 1;
char g_eventKindSeenUnk[8] = { 0, 0, 0, 0, 0, 0, 0, 1 };
int g_sizeScaleUnk[10] = { 40, 60, 80, 100, 200, 300, 400, 500, 750, 1000 };
char g_regionPortTable[8][14] = {
    { 0, 1, 2, 3, 4, 5, 99, 99, 99, 99, 99, 99, 99, 99 },
    { 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 },
    { 26, 28, 29, 30, 31, 32, 33, 34, 35, 99, 99, 99, 99, 99 },
    { 46, 47, 48, 49, 50, 51, 52, 53, 99, 99, 99, 99, 99, 99 },
    { 54, 55, 56, 57, 58, 59, 99, 99, 99, 99, 99, 99, 99, 99 },
    { 42, 43, 44, 45, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99 },
    { 36, 37, 38, 39, 40, 41, 99, 99, 99, 99, 99, 99, 99, 99 },
    { 20, 21, 22, 23, 24, 25, 27, 60, 61, 99, 99, 99, 99, 99 }
};
char g_regionSpreadFlags[8][8] = {
    { 0, 1, 0, 0, 1, 1, 0, 0 },
    { 1, 0, 1, 0, 0, 0, 0, 0 },
    { 0 },
    { 0, 0, 0, 1, 0, 0, 1, 1 },
    { 0 },
    { 0 },
    { 0, 0, 0, 1, 1, 0, 0, 0 },
    { 0, 1, 0, 0, 0, 0, 0, 0 }
};
char g_eventCount = 0;
char g_freezeCheatUnk = 0;
char g_leaveVoyageUnk = 0;
int g_sailSettingUnk = 0;
int g_waveTimerUnk = 0;
char g_homeGoldTierUnk = -1;
int g_estatePriceUnk0 = 300000;
int g_estatePriceUnk1 = 500000;
int g_estatePriceUnk2 = 700000;
char g_seaSpriteFrameUnk = 3;
int g_chartCheckInterval = 300;
char g_enemyGunportsOpened = 0;
char g_redrawPanelUnk = 1;
char g_routeRequested = 0;
int g_turnTick = 0;
unsigned char g_waveVariantUnk = 0;
char g_voyageEvent = -1;
char g_voyageStop = 0;
char g_seaEventIndexUnk = -1;
char g_inVoyageLeg = 0;
char g_value9733CUnk = 0;
int g_viewHeading = 1760;
int g_playerHeading = 0;
int g_viewFrameCount = 0;
int g_turnTicks = 0;
int g_seaScrollUnk = 0;
int g_viewRightColumns = 0;
int g_seaBandRowUnk = 0;
int g_seaBandRow2Unk = 75;
char g_waveVariantTimerUnk = 0;
char g_voyageViewIndex = 0;
char g_value9735FUnk = 0;
char g_stopAtPortUnk = 0;
char g_courseLampUnk = 0;
char g_inCombat = 0;
char g_shipOnOrder = 0;
char g_leaveOutfit = 0;
/* GLOBAL: HST 0x00097365 */
char g_unused97365Unk = 0;
int g_playerX = 32448;
int g_playerY = 9344;
int g_playerFineX = 8306688;
int g_playerFineY = 2392064;
char g_value97376Unk = 0;
char g_stormActive = 0;
/* GLOBAL: HST 0x00097378 */
int g_unused97378Unk = 50;
float g_windAngleFactor[7] = { 1.2f, 1.1f, 1.0f, 1.0f, 0.9f, 0.8f, 0.7f };
char g_activeShipCount = 0;
char g_isSailingUnk = 0;
char g_windLevelUnk = 0;
int g_tradeQuantity = 1;
int g_scrollSpeed = 0;
/* GLOBAL: HST 0x000973A3 */
int g_unused973A3Unk = 0;
char g_buttonHeld = 0;
int g_gameYear = 1650;
unsigned char g_month = 0;
float g_priceScaleUnk = 1.0f;
char g_hudModeUnk = 0;
char g_hasRoute = 0;
int g_selectedPort = -1;
char g_windOptionUnk = 1;
char g_seaScreenDirty = 1;
char g_encounterRadiusUnk[6][6] = {
    { 5, 4, 3, 2, 3, 4 },
    { 5, 4, 3, 2, 3, 4 },
    { 7, 5, 4, 3, 4, 5 },
    { 7, 5, 4, 3, 4, 5 },
    { 8, 7, 5, 4, 5, 7 },
    { 8, 7, 5, 4, 5, 7 }
};
FILE *g_animTableFile = NULL;
FILE *g_animDataFile = NULL;
Rect g_chartClipRect = { 0, 0, 195, 199 };
char g_tavernOption0Unk = -1;
char g_tavernOption1Unk = -1;
char g_tavernOption2Unk = -1;
/* GLOBAL: HST 0x000973F8 */
char g_unused973F8Unk = -1;
char g_visitClassUnk = -1;
char g_shipOfferCount = -1;
char g_chartCount = -1;
char g_helmsmanCount = -1;
int g_tavernSoldierMorale = 0;
int g_tavernSailorMorale = 0;
int g_tavernApprenticeMorale = 0;
int g_visitPortIndex = -1;
char g_blinkPhase = 0;
int g_spawnCountdownUnk = 0;
int g_stormTickUnk = 0;
int g_stormRollCountUnk = 0;
int g_seaSpriteDelayUnk = 5;
char g_unchartedWarned = 0;
char g_unchartedEventUnk = 0;
int g_chartCheckCounter = 0;
char g_moveDue = 0;
/* GLOBAL: HST 0x00097425 */
int g_unused97425Unk = 0;
int g_stepsSinceEventUnk = 5;
char g_selectedGood = 0;
char g_sellModeUnk = 0;
int g_seaEventCountUnk = 0;

/* Without a value. build.py puts them into the original's order (docs/relink.md). */
UnchartedZone g_unchartedZones[20];
CannonBattery g_playerBatteries[8];
ChartMarker g_chartMarkers[100];
Chart g_charts[20];
CannonType g_cannonTypes[6];
Ledger g_ledgers[2];
SeaMarker g_seaMarkers[68];
unsigned char *g_seaMapRows[996];
GoodTotals g_goodTotals;
Rect g_regionRects[42];
ShipOffer g_shipOffers[4];
SeaTarget g_target;
Passenger g_passengers[4];
ViewColumn g_viewColumns[320];
OutfitWork g_outfit;
DistanceStep g_distanceSteps[1152];
RayStep g_raySteps[1920];
PortPrice g_portPrices[62];
DistanceScale g_distanceScales[1152];
VisibleObject g_visibleObjects[8];
char g_blockA39FCUnk[248];
char g_gossipMessages[100][70];
int g_soundSlotSize[8];
char g_streamBuffer0[16000];
char g_streamBuffer1[16000];
char *g_streamBufferPtrs[2];
Sample *g_sampleSlots[16];
char *g_soundSlotData[8];
char g_stormPalUnk[768];
char g_lightningPalUnk[768];
SoundIo g_soundIo;
char g_palette[768];
PortEvent g_portEvents[12];
DistanceScale g_shotDistanceScales[1152];
int g_savedCargo4;
int g_savedCargo14;
int g_savedCargo9;
int g_savedCargo11;
int g_savedCargo7;
int g_savedCargo13;
int g_savedCargo10;
int g_savedCargo12;
int g_savedCargo5;
int g_savedCargo6;
int g_savedCargo8;
int g_newCargo4;
int g_newCargo14;
int g_portStock14;
int g_newCargo9;
int g_newCargo11;
int g_newCargo7;
int g_newCargo13;
int g_portStock13;
int g_savedCargo3;
int g_newCargo3;
int g_newCargo10;
int g_newCargo12;
int g_savedCargo1;
int g_newCargo1;
int g_newCargo5;
int g_newCargo6;
int g_tradeGold;
int g_savedCargo0;
int g_newCargo0;
int g_savedCargo2;
int g_newCargo2;
int g_newCargo8;
int g_portStock4;
int g_pendingStock14Unk;
int g_portStock9;
int g_pendingStock9Unk;
int g_portStock11;
int g_portStock7;
int g_pendingStock11Unk;
int g_pendingStock7Unk;
int g_pendingStock13Unk;
int g_portStock3;
int g_portStock10;
int g_pendingStock10Unk;
int g_portStock12;
int g_pendingStock12Unk;
int g_portStock1;
int g_portStock5;
int g_portStock6;
int g_pendingStock6Unk;
int g_portStock0;
int g_portStock2;
int g_portStock8;
int g_pendingStock8Unk;
int g_pendingStock4Unk;
int g_boughtUnits4;
int g_boughtUnits14;
int g_boughtUnits9;
int g_boughtUnits11;
int g_boughtUnits7;
int g_boughtUnits13;
int g_pendingStock3Unk;
int g_boughtUnits3;
int g_boughtUnits10;
int g_boughtUnits12;
int g_pendingStock1Unk;
int g_boughtUnits1;
int g_pendingStock5Unk;
int g_boughtUnits5;
int g_boughtUnits6;
int g_pendingStock0Unk;
int g_goodPendingUnits0;
int g_pendingStock2Unk;
int g_boughtUnits2;
int g_boughtUnits8;
int g_goodAvgPrice[15];
int g_suppliesWater;
int g_suppliesSailcloth;
int g_suppliesPlanks;
int g_suppliesSmallArms;
int g_suppliesFruit;
int g_grapeAmmoTrade;
int g_chainAmmoTrade;
int g_roundAmmoTrade;
int g_playerMaxCannonsPerBattery;
int g_suppliesRum;
int g_suppliesMeat;
int g_shipGoodBase0;
int g_shipGoodBase1;
int g_shipGoodBase2;
int g_shipGoodBase3;
int g_workStartUnk4;
int g_shipGoodBase5;
int g_shipGoodBase6;
int g_shipGoodBase7;
int g_shipGoodBase8;
int g_shipGoodBase9;
int g_shipGoodBase10;
int g_shipGoodBase11;
int g_workStartUnk12;
int g_workStartUnk13;
int g_shipGoodBase14;
int g_shipGoodUnits0;
int g_shipGoodUnits1;
int g_shipGoodUnits2;
int g_shipGoodUnits3;
int g_shipGoodUnits4;
int g_shipGoodUnits5;
int g_shipGoodUnits6;
int g_shipGoodUnits7;
int g_shipGoodUnits8;
int g_shipGoodUnits9;
int g_shipGoodUnits10;
int g_shipGoodUnits11;
int g_shipGoodUnits12;
int g_shipGoodUnits13;
int g_shipGoodUnits14;
int g_workCargo0;
int g_workCargo1;
int g_workCargo2;
int g_workCargo3;
int g_workCargo4;
int g_workCargo5;
int g_workCargo6;
int g_workCargo7;
int g_workCargo8;
int g_workCargo9;
int g_workCargo10;
int g_workCargo11;
int g_workCargo12;
int g_workCargo13;
int g_workCargo14;
PortInfo g_portInfos[62];
char g_pairMatrixUnk[6][6];
ShipClass g_shipClasses[6];
Ship g_ships[4];
int g_combatXUnk[7];
int g_combatYUnk[7];
/* GLOBAL: HST 0x000B04A8 */
int g_unusedB04A8Unk;
char g_nationRelation[4][5];
FILE *g_saveFile;
int g_volleyBaseHits;
/* GLOBAL: HST 0x000B04C8 */
int g_unusedB04C8Unk;
int g_volleyRange;
int g_volleyHits;
int g_volleyUnk;
int g_lastNewsYear;
char g_lastNationRelation[4][5];
int g_seaViewY;
int g_outfitItem;
int g_outfitValueUnk;
int g_sectionValueUnk;
int g_mouseXInt;
int g_mouseYInt;
int g_seaViewX;
int g_outfitPriceUnk;
int g_windSpeed;
int g_seaColumnIndexUnk;
int g_rayRow;
int g_windDirection;
int g_rayCol;
int g_leftAngleUnk;
int g_rightAngleUnk;
/* GLOBAL: HST 0x000B052C */
int g_unusedB052CUnk[3];
int g_vertWallCell;
/* GLOBAL: HST 0x000B053C */
int g_unusedB053CUnk;
int g_horizWallCell;
int g_horizWallOffset;
int g_vertWallOffset;
int g_goldBarHeight;
int g_gossipCount;
char g_relationTableUnk[6][6];
/* GLOBAL: HST 0x000B0578 */
int g_unusedB0578Unk;
int *g_textFont;
int *g_messageArea;
int *g_redFont;
int *g_smallFont;
Sprite *g_markerSpritesUnk;
EventSlot g_eventSlots[12];
Sprite *g_state2SpritesUnk;
Sprite *g_state1SpritesUnk;
Sprite *g_currentMeterSprite;
Sprite *g_artSprites;
Sprite *g_viewSprites;
Sprite *g_shotSprites;
Sprite *g_headingSpritesUnk;
Sprite *g_shipSprites;
Sprite *g_iconSprites;
Sprite *g_chartSprites;
Sprite *g_windSpritesUnk;
Sprite *g_panelSprites;
Sprite *g_smallPanelSprites;
Sprite *g_meterSpritesLarge4Unk;
Sprite *g_meterSpritesSmall4Unk;
Sprite *g_portSprites;
Sprite *g_meterSpritesLarge3Unk;
Sprite *g_meterSpritesSmall3Unk;
Sprite *g_meterSpritesUnk;
Sprite *g_meterSpritesSmall1Unk;
Sprite *g_damageSpritesUnk;
Sprite *g_meterSpritesSmall2Unk;
char *g_iconsImage;
char *g_personImage1Unk;
char *g_personImage2Unk;
char *g_personImage3Unk;
char *g_personImage4Unk;
char *g_terrainImage;
Sprite *g_cannonSprites;
/* GLOBAL: HST 0x000B0640 */
int g_unusedB0640Unk;
char *g_drawSurface;
char *g_panelImageUnk;
Sprite *g_cannonSprites0Unk;
char *g_telescopeImage;
Sprite *g_cannonSprites1Unk;
char *g_buf3ImageUnk;
Sprite *g_cannonSprites2Unk;
char *g_sceneImage;
char *g_seaViewImage;
char *g_cannonImage;
float g_playerScaledSailSpeedUnk;
int g_currentSoundSize;
char *g_musicData;
Sequence *g_musicSequence;
MdiDriver *g_musicDriver;
int g_sellSumIndex;
int g_soundSlotCount;
int g_musicSequenceNum;
int g_seaFillCellUnk;
DigDriver *g_digitalDriver;
Shot g_shots[4];
float g_playerWindAngleSpeedUnk;
float g_playerWindFactorUnk;
float g_playerConditionFactorUnk;
float g_playerHullFactorUnk;
int g_playerMoveSpeedUnk;
/* GLOBAL: HST 0x000B0704 */
int g_unusedB0704Unk;
char *g_quitStripBackup;
int g_delayTable[25];
int g_artPrice;
char g_driveRootUnk[20];
Commission g_commission;
BankAccount g_bankAccounts[6];
PassengerOffer g_passengerOffers[2];
Person g_tavernPeople[6];
Port g_ports[62];
char g_setupFlagUnk[2];
PortRecordsUnk g_portRecordsUnk;
Player g_player;
Helmsman g_helmsmen[13];
SlotInfoUnk g_slotInfos[3];
/* GLOBAL: HST 0x000B8DF8 */
char g_unusedB8DF8Unk[182];
HireSlot g_hireSlots[3];
/* GLOBAL: HST 0x000B8EBD */
char g_unusedB8EBDUnk[3];
Encounter g_encounter;
char g_savedTextUnk[5];
/* GLOBAL: HST 0x000B8ECE */
char g_unusedB8ECEUnk[5];
unsigned char g_soundDriver;
unsigned char g_soundPortIndex;
unsigned char g_soundIrqIndex;
char g_soundDmaSetting;
char g_routeStateUnk;
char g_tavernStepUnk;
unsigned char g_lastNewsMonth;
char g_routeIndexUnk;
/* GLOBAL: HST 0x000B8EDB */
char g_unusedB8EDBUnk;
char g_inZoneUnk;
/* GLOBAL: HST 0x000B8EDD */
char g_unusedB8EDDUnk;
char g_revealedPortCount;
char g_inPortUnk;
char g_passengerTravel;
char g_tavernOutcomeUnk;
/* GLOBAL: HST 0x000B8EE2 */
char g_unusedB8EE2Unk;
char g_musicOn;
char g_soundReady;
char g_portScreenActiveUnk;
