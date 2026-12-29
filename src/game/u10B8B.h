#ifndef HST_U10B8B_H
#define HST_U10B8B_H

#include "types.h"
#include "ail.h"

/* GLOBAL: HST 0x0009A924 */
extern GoodTotals g_goodTotals;
/* GLOBAL: HST 0x0009AECC */
extern SeaTarget g_target;
/* GLOBAL: HST 0x0009B92C */
extern OutfitWork g_outfit;
/* GLOBAL: HST 0x000AD9D4 */
extern SoundIo g_soundIo;
/* GLOBAL: HST 0x000AF034 */
extern int g_goodAvgPrice[15];
/* GLOBAL: HST 0x000B0788 */
extern Commission g_commission;
/* GLOBAL: HST 0x000B85C8 */
extern PortRecordsUnk g_portRecordsUnk;
/* GLOBAL: HST 0x000B89D5 */
extern Player g_player;
/* GLOBAL: HST 0x000B8EC0 */
extern Encounter g_encounter;
/* GLOBAL: HST 0x000971F4 */
extern char g_closeEncounterUnk;
/* GLOBAL: HST 0x000971F5 */
extern char g_lostControlFlagUnk;
/* GLOBAL: HST 0x000971F6 */
extern int g_currentPort;
/* GLOBAL: HST 0x000971FA */
extern char g_portZone0SeenUnk;
/* GLOBAL: HST 0x000971FB */
extern char g_portZone1SeenUnk;
/* GLOBAL: HST 0x000971FC */
extern char g_activeEvent;
/* GLOBAL: HST 0x000971FE */
extern char g_skipPaletteUnk;
/* GLOBAL: HST 0x000971FF */
extern char g_eventType;
/* GLOBAL: HST 0x00097200 */
extern char g_eventTimerUnk;
/* GLOBAL: HST 0x00097201 */
extern char g_eventLocked;
/* GLOBAL: HST 0x00097202 */
extern char g_crewShortUnk;
/* GLOBAL: HST 0x00097203 */
extern char g_departurePortUnk;
/* GLOBAL: HST 0x00097204 */
extern char g_cabinActiveUnk;
/* GLOBAL: HST 0x00097205 */
extern int g_scrollDelay;
/* GLOBAL: HST 0x0009720D */
extern char g_musicOff;
/* GLOBAL: HST 0x0009720E */
extern char g_digitalOff;
/* GLOBAL: HST 0x0009720F */
extern Sample *g_streamSample;
/* GLOBAL: HST 0x00097213 */
extern int g_streamFileHandle;
/* GLOBAL: HST 0x00097217 */
extern char g_streamOpen;
/* GLOBAL: HST 0x00097218 */
extern int g_fireSpriteUnk;
/* GLOBAL: HST 0x0009721C */
extern char *g_currentSound;
/* GLOBAL: HST 0x00097230 */
extern char g_leaveVoyageRequestUnk;
/* GLOBAL: HST 0x00097232 */
extern char g_animationsOn;
/* GLOBAL: HST 0x00097233 */
extern char g_eventKindSeenUnk[8];
/* GLOBAL: HST 0x0009723B */
extern int g_sizeScaleUnk[10];
/* GLOBAL: HST 0x00097263 */
extern char g_regionPortTable[8][14];
/* GLOBAL: HST 0x000972D3 */
extern char g_regionSpreadFlags[8][8];
/* GLOBAL: HST 0x00097314 */
extern char g_freezeCheatUnk;
/* GLOBAL: HST 0x00097315 */
extern char g_leaveVoyageUnk;
/* GLOBAL: HST 0x00097316 */
extern int g_sailSettingUnk;
/* GLOBAL: HST 0x0009731A */
extern int g_waveTimerUnk;
/* GLOBAL: HST 0x0009731E */
extern char g_homeGoldTierUnk;
/* GLOBAL: HST 0x0009731F */
extern int g_estatePriceUnk0;
/* GLOBAL: HST 0x00097323 */
extern int g_estatePriceUnk1;
/* GLOBAL: HST 0x00097327 */
extern int g_estatePriceUnk2;
/* GLOBAL: HST 0x0009732B */
extern char g_seaSpriteFrameUnk;
/* GLOBAL: HST 0x0009732C */
extern int g_chartCheckInterval;
/* GLOBAL: HST 0x00097330 */
extern char g_enemyGunportsOpened;
/* GLOBAL: HST 0x00097331 */
extern char g_redrawPanelUnk;
/* GLOBAL: HST 0x00097332 */
extern char g_routeRequested;
/* GLOBAL: HST 0x00097333 */
extern int g_turnTick;
/* GLOBAL: HST 0x00097337 */
extern unsigned char g_waveVariantUnk;
/* GLOBAL: HST 0x00097338 */
extern char g_voyageEvent;
/* GLOBAL: HST 0x00097339 */
extern char g_voyageStop;
/* GLOBAL: HST 0x0009733A */
extern char g_seaEventIndexUnk;
/* GLOBAL: HST 0x0009733D */
extern int g_viewHeading;
/* GLOBAL: HST 0x00097341 */
extern int g_playerHeading;
/* GLOBAL: HST 0x00097345 */
extern int g_viewFrameCount;
/* GLOBAL: HST 0x00097349 */
extern int g_turnTicks;
/* GLOBAL: HST 0x0009734D */
extern int g_seaScrollUnk;
/* GLOBAL: HST 0x00097351 */
extern int g_viewRightColumns;
/* GLOBAL: HST 0x00097355 */
extern int g_seaBandRowUnk;
/* GLOBAL: HST 0x00097359 */
extern int g_seaBandRow2Unk;
/* GLOBAL: HST 0x0009735D */
extern char g_waveVariantTimerUnk;
/* GLOBAL: HST 0x0009735E */
extern char g_voyageViewIndex;
/* GLOBAL: HST 0x00097360 */
extern char g_stopAtPortUnk;
/* GLOBAL: HST 0x00097361 */
extern char g_courseLampUnk;
/* GLOBAL: HST 0x00097362 */
extern char g_inCombat;
/* GLOBAL: HST 0x00097363 */
extern char g_shipOnOrder;
/* GLOBAL: HST 0x00097364 */
extern char g_leaveOutfit;
/* GLOBAL: HST 0x00097366 */
extern int g_playerX;
/* GLOBAL: HST 0x0009736A */
extern int g_playerY;
/* GLOBAL: HST 0x0009736E */
extern int g_playerFineX;
/* GLOBAL: HST 0x00097372 */
extern int g_playerFineY;
/* GLOBAL: HST 0x00097377 */
extern char g_stormActive;
/* GLOBAL: HST 0x0009737C */
extern float g_windAngleFactor[7];
/* GLOBAL: HST 0x00097398 */
extern char g_activeShipCount;
/* GLOBAL: HST 0x0009739A */
extern char g_windLevelUnk;
/* GLOBAL: HST 0x0009739B */
extern int g_tradeQuantity;
/* GLOBAL: HST 0x0009739F */
extern int g_scrollSpeed;
/* GLOBAL: HST 0x000973A7 */
extern char g_buttonHeld;
/* GLOBAL: HST 0x000973AD */
extern float g_priceScaleUnk;
/* GLOBAL: HST 0x000973B1 */
extern char g_hudModeUnk;
/* GLOBAL: HST 0x000973B2 */
extern char g_hasRoute;
/* GLOBAL: HST 0x000973B3 */
extern int g_selectedPort;
/* GLOBAL: HST 0x000973B7 */
extern char g_windOptionUnk;
/* GLOBAL: HST 0x000973B8 */
extern char g_seaScreenDirty;
/* GLOBAL: HST 0x000973B9 */
extern char g_encounterRadiusUnk[6][6];
/* GLOBAL: HST 0x000973E5 */
extern Rect g_chartClipRect;
/* GLOBAL: HST 0x000973F5 */
extern char g_tavernOption0Unk;
/* GLOBAL: HST 0x000973F6 */
extern char g_tavernOption1Unk;
/* GLOBAL: HST 0x000973F7 */
extern char g_tavernOption2Unk;
/* GLOBAL: HST 0x000973F9 */
extern char g_visitClassUnk;
/* GLOBAL: HST 0x000973FA */
extern char g_shipOfferCount;
/* GLOBAL: HST 0x000973FB */
extern char g_chartCount;
/* GLOBAL: HST 0x000973FC */
extern char g_helmsmanCount;
/* GLOBAL: HST 0x000973FD */
extern int g_tavernSoldierMorale;
/* GLOBAL: HST 0x00097401 */
extern int g_tavernSailorMorale;
/* GLOBAL: HST 0x00097405 */
extern int g_tavernApprenticeMorale;
/* GLOBAL: HST 0x00097409 */
extern int g_visitPortIndex;
/* GLOBAL: HST 0x0009740D */
extern char g_blinkPhase;
/* GLOBAL: HST 0x0009740E */
extern int g_spawnCountdownUnk;
/* GLOBAL: HST 0x00097412 */
extern int g_stormTickUnk;
/* GLOBAL: HST 0x00097416 */
extern int g_stormRollCountUnk;
/* GLOBAL: HST 0x0009741A */
extern int g_seaSpriteDelayUnk;
/* GLOBAL: HST 0x0009741E */
extern char g_unchartedWarned;
/* GLOBAL: HST 0x0009741F */
extern char g_unchartedEventUnk;
/* GLOBAL: HST 0x00097420 */
extern int g_chartCheckCounter;
/* GLOBAL: HST 0x00097424 */
extern char g_moveDue;
/* GLOBAL: HST 0x00097429 */
extern int g_stepsSinceEventUnk;
/* GLOBAL: HST 0x0009742D */
extern char g_selectedGood;
/* GLOBAL: HST 0x0009742E */
extern char g_sellModeUnk;
/* GLOBAL: HST 0x0009742F */
extern int g_seaEventCountUnk;
/* GLOBAL: HST 0x00097434 */
extern char g_spriteViewIndex;
/* GLOBAL: HST 0x000976CE */
extern short g_mouseLeftHeld;
/* GLOBAL: HST 0x000976D8 */
extern unsigned short g_mouseX;
/* GLOBAL: HST 0x000976DA */
extern unsigned short g_mouseY;
/* GLOBAL: HST 0x00098C84 */
extern UnchartedZone g_unchartedZones[20];
/* GLOBAL: HST 0x00098D74 */
extern CannonBattery g_playerBatteries[8];
/* GLOBAL: HST 0x00098DDC */
extern ChartMarker g_chartMarkers[100];
/* GLOBAL: HST 0x0009928C */
extern Chart g_charts[20];
/* GLOBAL: HST 0x0009955C */
extern CannonType g_cannonTypes[6];
/* GLOBAL: HST 0x000995EC */
extern Ledger g_ledgers[2];
/* GLOBAL: HST 0x00099664 */
extern SeaMarker g_seaMarkers[68];
/* GLOBAL: HST 0x0009A99C */
extern Rect g_regionRects[42];
/* GLOBAL: HST 0x0009AC3C */
extern ShipOffer g_shipOffers[4];
/* GLOBAL: HST 0x0009AEDC */
extern Passenger g_passengers[4];
/* GLOBAL: HST 0x0009AF2C */
extern ViewColumn g_viewColumns[320];
/* GLOBAL: HST 0x0009B9AC */
extern DistanceStep g_distanceSteps[1152];
/* GLOBAL: HST 0x000A25AC */
extern PortPrice g_portPrices[62];
/* GLOBAL: HST 0x000A279C */
extern DistanceScale g_distanceScales[1152];
/* GLOBAL: HST 0x000A399C */
extern VisibleObject g_visibleObjects[8];
/* GLOBAL: HST 0x000A3AF4 */
extern char g_gossipMessages[100][70];
/* GLOBAL: HST 0x000A564C */
extern int g_soundSlotSize[8];
/* GLOBAL: HST 0x000A566C */
extern char g_streamBuffer0[16000];
/* GLOBAL: HST 0x000A94EC */
extern char g_streamBuffer1[16000];
/* GLOBAL: HST 0x000AD36C */
extern char *g_streamBufferPtrs[2];
/* GLOBAL: HST 0x000AD374 */
extern Sample *g_sampleSlots[16];
/* GLOBAL: HST 0x000AD3B4 */
extern char *g_soundSlotData[8];
/* GLOBAL: HST 0x000AD3D4 */
extern char g_stormPalUnk[768];
/* GLOBAL: HST 0x000AD6D4 */
extern char g_lightningPalUnk[768];
/* GLOBAL: HST 0x000AD9EC */
extern char g_palette[768];
/* GLOBAL: HST 0x000ADCEC */
extern PortEvent g_portEvents[12];
/* GLOBAL: HST 0x000ADD04 */
extern DistanceScale g_shotDistanceScales[1152];
/* GLOBAL: HST 0x000AEF04 */
extern int g_savedCargo4;
/* GLOBAL: HST 0x000AEF08 */
extern int g_savedCargo14;
/* GLOBAL: HST 0x000AEF0C */
extern int g_savedCargo9;
/* GLOBAL: HST 0x000AEF10 */
extern int g_savedCargo11;
/* GLOBAL: HST 0x000AEF14 */
extern int g_savedCargo7;
/* GLOBAL: HST 0x000AEF18 */
extern int g_savedCargo13;
/* GLOBAL: HST 0x000AEF1C */
extern int g_savedCargo10;
/* GLOBAL: HST 0x000AEF20 */
extern int g_savedCargo12;
/* GLOBAL: HST 0x000AEF24 */
extern int g_savedCargo5;
/* GLOBAL: HST 0x000AEF28 */
extern int g_savedCargo6;
/* GLOBAL: HST 0x000AEF2C */
extern int g_savedCargo8;
/* GLOBAL: HST 0x000AEF30 */
extern int g_newCargo4;
/* GLOBAL: HST 0x000AEF34 */
extern int g_newCargo14;
/* GLOBAL: HST 0x000AEF38 */
extern int g_portStock14;
/* GLOBAL: HST 0x000AEF3C */
extern int g_newCargo9;
/* GLOBAL: HST 0x000AEF40 */
extern int g_newCargo11;
/* GLOBAL: HST 0x000AEF44 */
extern int g_newCargo7;
/* GLOBAL: HST 0x000AEF48 */
extern int g_newCargo13;
/* GLOBAL: HST 0x000AEF4C */
extern int g_portStock13;
/* GLOBAL: HST 0x000AEF50 */
extern int g_savedCargo3;
/* GLOBAL: HST 0x000AEF54 */
extern int g_newCargo3;
/* GLOBAL: HST 0x000AEF58 */
extern int g_newCargo10;
/* GLOBAL: HST 0x000AEF5C */
extern int g_newCargo12;
/* GLOBAL: HST 0x000AEF60 */
extern int g_savedCargo1;
/* GLOBAL: HST 0x000AEF64 */
extern int g_newCargo1;
/* GLOBAL: HST 0x000AEF68 */
extern int g_newCargo5;
/* GLOBAL: HST 0x000AEF6C */
extern int g_newCargo6;
/* GLOBAL: HST 0x000AEF70 */
extern int g_tradeGold;
/* GLOBAL: HST 0x000AEF74 */
extern int g_savedCargo0;
/* GLOBAL: HST 0x000AEF78 */
extern int g_newCargo0;
/* GLOBAL: HST 0x000AEF7C */
extern int g_savedCargo2;
/* GLOBAL: HST 0x000AEF80 */
extern int g_newCargo2;
/* GLOBAL: HST 0x000AEF84 */
extern int g_newCargo8;
/* GLOBAL: HST 0x000AEF88 */
extern int g_portStock4;
/* GLOBAL: HST 0x000AEF8C */
extern int g_pendingStock14Unk;
/* GLOBAL: HST 0x000AEF90 */
extern int g_portStock9;
/* GLOBAL: HST 0x000AEF94 */
extern int g_pendingStock9Unk;
/* GLOBAL: HST 0x000AEF98 */
extern int g_portStock11;
/* GLOBAL: HST 0x000AEF9C */
extern int g_portStock7;
/* GLOBAL: HST 0x000AEFA0 */
extern int g_pendingStock11Unk;
/* GLOBAL: HST 0x000AEFA4 */
extern int g_pendingStock7Unk;
/* GLOBAL: HST 0x000AEFA8 */
extern int g_pendingStock13Unk;
/* GLOBAL: HST 0x000AEFAC */
extern int g_portStock3;
/* GLOBAL: HST 0x000AEFB0 */
extern int g_portStock10;
/* GLOBAL: HST 0x000AEFB4 */
extern int g_pendingStock10Unk;
/* GLOBAL: HST 0x000AEFB8 */
extern int g_portStock12;
/* GLOBAL: HST 0x000AEFBC */
extern int g_pendingStock12Unk;
/* GLOBAL: HST 0x000AEFC0 */
extern int g_portStock1;
/* GLOBAL: HST 0x000AEFC4 */
extern int g_portStock5;
/* GLOBAL: HST 0x000AEFC8 */
extern int g_portStock6;
/* GLOBAL: HST 0x000AEFCC */
extern int g_pendingStock6Unk;
/* GLOBAL: HST 0x000AEFD0 */
extern int g_portStock0;
/* GLOBAL: HST 0x000AEFD4 */
extern int g_portStock2;
/* GLOBAL: HST 0x000AEFD8 */
extern int g_portStock8;
/* GLOBAL: HST 0x000AEFDC */
extern int g_pendingStock8Unk;
/* GLOBAL: HST 0x000AEFE0 */
extern int g_pendingStock4Unk;
/* GLOBAL: HST 0x000AEFE4 */
extern int g_boughtUnits4;
/* GLOBAL: HST 0x000AEFE8 */
extern int g_boughtUnits14;
/* GLOBAL: HST 0x000AEFEC */
extern int g_boughtUnits9;
/* GLOBAL: HST 0x000AEFF0 */
extern int g_boughtUnits11;
/* GLOBAL: HST 0x000AEFF4 */
extern int g_boughtUnits7;
/* GLOBAL: HST 0x000AEFF8 */
extern int g_boughtUnits13;
/* GLOBAL: HST 0x000AEFFC */
extern int g_pendingStock3Unk;
/* GLOBAL: HST 0x000AF000 */
extern int g_boughtUnits3;
/* GLOBAL: HST 0x000AF004 */
extern int g_boughtUnits10;
/* GLOBAL: HST 0x000AF008 */
extern int g_boughtUnits12;
/* GLOBAL: HST 0x000AF00C */
extern int g_pendingStock1Unk;
/* GLOBAL: HST 0x000AF010 */
extern int g_boughtUnits1;
/* GLOBAL: HST 0x000AF014 */
extern int g_pendingStock5Unk;
/* GLOBAL: HST 0x000AF018 */
extern int g_boughtUnits5;
/* GLOBAL: HST 0x000AF01C */
extern int g_boughtUnits6;
/* GLOBAL: HST 0x000AF020 */
extern int g_pendingStock0Unk;
/* GLOBAL: HST 0x000AF024 */
extern int g_goodPendingUnits0;
/* GLOBAL: HST 0x000AF028 */
extern int g_pendingStock2Unk;
/* GLOBAL: HST 0x000AF02C */
extern int g_boughtUnits2;
/* GLOBAL: HST 0x000AF030 */
extern int g_boughtUnits8;
/* GLOBAL: HST 0x000AF070 */
extern int g_suppliesWater;
/* GLOBAL: HST 0x000AF074 */
extern int g_suppliesSailcloth;
/* GLOBAL: HST 0x000AF078 */
extern int g_suppliesPlanks;
/* GLOBAL: HST 0x000AF07C */
extern int g_suppliesSmallArms;
/* GLOBAL: HST 0x000AF080 */
extern int g_suppliesFruit;
/* GLOBAL: HST 0x000AF084 */
extern int g_grapeAmmoTrade;
/* GLOBAL: HST 0x000AF088 */
extern int g_chainAmmoTrade;
/* GLOBAL: HST 0x000AF08C */
extern int g_roundAmmoTrade;
/* GLOBAL: HST 0x000AF090 */
extern int g_playerMaxCannonsPerBattery;
/* GLOBAL: HST 0x000AF094 */
extern int g_suppliesRum;
/* GLOBAL: HST 0x000AF098 */
extern int g_suppliesMeat;
/* GLOBAL: HST 0x000AF150 */
extern PortInfo g_portInfos[62];
/* GLOBAL: HST 0x000AFC98 */
extern ShipClass g_shipClasses[6];
/* GLOBAL: HST 0x000B0470 */
extern int g_combatXUnk[7];
/* GLOBAL: HST 0x000B048C */
extern int g_combatYUnk[7];
/* GLOBAL: HST 0x000B04AC */
extern char g_nationRelation[4][5];
/* GLOBAL: HST 0x000B04C4 */
extern int g_volleyBaseHits;
/* GLOBAL: HST 0x000B04CC */
extern int g_volleyRange;
/* GLOBAL: HST 0x000B04D0 */
extern int g_volleyHits;
/* GLOBAL: HST 0x000B04D4 */
extern int g_volleyUnk;
/* GLOBAL: HST 0x000B04D8 */
extern int g_lastNewsYear;
/* GLOBAL: HST 0x000B04DC */
extern char g_lastNationRelation[4][5];
/* GLOBAL: HST 0x000B04F0 */
extern int g_seaViewY;
/* GLOBAL: HST 0x000B04F4 */
extern int g_outfitItem;
/* GLOBAL: HST 0x000B04F8 */
extern int g_outfitValueUnk;
/* GLOBAL: HST 0x000B04FC */
extern int g_sectionValueUnk;
/* GLOBAL: HST 0x000B0500 */
extern int g_mouseXInt;
/* GLOBAL: HST 0x000B0504 */
extern int g_mouseYInt;
/* GLOBAL: HST 0x000B0508 */
extern int g_seaViewX;
/* GLOBAL: HST 0x000B050C */
extern int g_outfitPriceUnk;
/* GLOBAL: HST 0x000B0510 */
extern int g_windSpeed;
/* GLOBAL: HST 0x000B0514 */
extern int g_seaColumnIndexUnk;
/* GLOBAL: HST 0x000B0518 */
extern int g_rayRow;
/* GLOBAL: HST 0x000B051C */
extern int g_windDirection;
/* GLOBAL: HST 0x000B0520 */
extern int g_rayCol;
/* GLOBAL: HST 0x000B0524 */
extern int g_leftAngleUnk;
/* GLOBAL: HST 0x000B0528 */
extern int g_rightAngleUnk;
/* GLOBAL: HST 0x000B0538 */
extern int g_vertWallCell;
/* GLOBAL: HST 0x000B0540 */
extern int g_horizWallCell;
/* GLOBAL: HST 0x000B0544 */
extern int g_horizWallOffset;
/* GLOBAL: HST 0x000B0548 */
extern int g_vertWallOffset;
/* GLOBAL: HST 0x000B054C */
extern int g_goldBarHeight;
/* GLOBAL: HST 0x000B0550 */
extern int g_gossipCount;
/* GLOBAL: HST 0x000B057C */
extern int *g_textFont;
/* GLOBAL: HST 0x000B0580 */
extern int *g_messageArea;
/* GLOBAL: HST 0x000B0584 */
extern int *g_redFont;
/* GLOBAL: HST 0x000B058C */
extern Sprite *g_markerSpritesUnk;
/* GLOBAL: HST 0x000B0590 */
extern EventSlot g_eventSlots[12];
/* GLOBAL: HST 0x000B05CC */
extern Sprite *g_state2SpritesUnk;
/* GLOBAL: HST 0x000B05D0 */
extern Sprite *g_state1SpritesUnk;
/* GLOBAL: HST 0x000B05D4 */
extern Sprite *g_currentMeterSprite;
/* GLOBAL: HST 0x000B05DC */
extern Sprite *g_viewSprites;
/* GLOBAL: HST 0x000B05E0 */
extern Sprite *g_shotSprites;
/* GLOBAL: HST 0x000B05E4 */
extern Sprite *g_headingSpritesUnk;
/* GLOBAL: HST 0x000B05E8 */
extern Sprite *g_shipSprites;
/* GLOBAL: HST 0x000B05F0 */
extern Sprite *g_chartSprites;
/* GLOBAL: HST 0x000B05F4 */
extern Sprite *g_windSpritesUnk;
/* GLOBAL: HST 0x000B05F8 */
extern Sprite *g_panelSprites;
/* GLOBAL: HST 0x000B05FC */
extern Sprite *g_smallPanelSprites;
/* GLOBAL: HST 0x000B0600 */
extern Sprite *g_meterSpritesLarge4Unk;
/* GLOBAL: HST 0x000B0604 */
extern Sprite *g_meterSpritesSmall4Unk;
/* GLOBAL: HST 0x000B0608 */
extern Sprite *g_portSprites;
/* GLOBAL: HST 0x000B060C */
extern Sprite *g_meterSpritesLarge3Unk;
/* GLOBAL: HST 0x000B0610 */
extern Sprite *g_meterSpritesSmall3Unk;
/* GLOBAL: HST 0x000B0614 */
extern Sprite *g_meterSpritesUnk;
/* GLOBAL: HST 0x000B0618 */
extern Sprite *g_meterSpritesSmall1Unk;
/* GLOBAL: HST 0x000B061C */
extern Sprite *g_damageSpritesUnk;
/* GLOBAL: HST 0x000B0620 */
extern Sprite *g_meterSpritesSmall2Unk;
/* GLOBAL: HST 0x000B0624 */
extern char *g_iconsImage;
/* GLOBAL: HST 0x000B0628 */
extern char *g_personImage1Unk;
/* GLOBAL: HST 0x000B062C */
extern char *g_personImage2Unk;
/* GLOBAL: HST 0x000B0630 */
extern char *g_personImage3Unk;
/* GLOBAL: HST 0x000B0634 */
extern char *g_personImage4Unk;
/* GLOBAL: HST 0x000B0638 */
extern char *g_terrainImage;
/* GLOBAL: HST 0x000B063C */
extern Sprite *g_cannonSprites;
/* GLOBAL: HST 0x000B0648 */
extern char *g_panelImageUnk;
/* GLOBAL: HST 0x000B064C */
extern Sprite *g_cannonSprites0Unk;
/* GLOBAL: HST 0x000B0650 */
extern char *g_telescopeImage;
/* GLOBAL: HST 0x000B0654 */
extern Sprite *g_cannonSprites1Unk;
/* GLOBAL: HST 0x000B0658 */
extern char *g_buf3ImageUnk;
/* GLOBAL: HST 0x000B065C */
extern Sprite *g_cannonSprites2Unk;
/* GLOBAL: HST 0x000B0660 */
extern char *g_sceneImage;
/* GLOBAL: HST 0x000B0664 */
extern char *g_seaViewImage;
/* GLOBAL: HST 0x000B0668 */
extern char *g_cannonImage;
/* GLOBAL: HST 0x000B066C */
extern float g_playerScaledSailSpeedUnk;
/* GLOBAL: HST 0x000B0670 */
extern int g_currentSoundSize;
/* GLOBAL: HST 0x000B0674 */
extern char *g_musicData;
/* GLOBAL: HST 0x000B0678 */
extern Sequence *g_musicSequence;
/* GLOBAL: HST 0x000B067C */
extern MdiDriver *g_musicDriver;
/* GLOBAL: HST 0x000B0680 */
extern int g_sellSumIndex;
/* GLOBAL: HST 0x000B0684 */
extern int g_soundSlotCount;
/* GLOBAL: HST 0x000B0688 */
extern int g_musicSequenceNum;
/* GLOBAL: HST 0x000B068C */
extern int g_seaFillCellUnk;
/* GLOBAL: HST 0x000B0690 */
extern DigDriver *g_digitalDriver;
/* GLOBAL: HST 0x000B0694 */
extern Shot g_shots[4];
/* GLOBAL: HST 0x000B06F0 */
extern float g_playerWindAngleSpeedUnk;
/* GLOBAL: HST 0x000B06F4 */
extern float g_playerWindFactorUnk;
/* GLOBAL: HST 0x000B06F8 */
extern float g_playerConditionFactorUnk;
/* GLOBAL: HST 0x000B06FC */
extern float g_playerHullFactorUnk;
/* GLOBAL: HST 0x000B0700 */
extern int g_playerMoveSpeedUnk;
/* GLOBAL: HST 0x000B0708 */
extern char *g_quitStripBackup;
/* GLOBAL: HST 0x000B070C */
extern int g_delayTable[25];
/* The places of the known delays in it. */
#define DELAY_HIRE_STEP         1
#define DELAY_BANK              2
#define DELAY_BUTTON            3
#define DELAY_REPAIR            5
#define DELAY_OUTFIT            6
#define DELAY_ANIM_FRAME        7
#define DELAY_ANIM_CYCLE_EXTRA  9
#define DELAY_VOYAGE_FRAME      10
#define DELAY_BOARDING          14
#define DELAY_COMBAT            16
#define DELAY_VOYAGE_STEP       18
/* GLOBAL: HST 0x000B0770 */
extern int g_artPrice;
/* GLOBAL: HST 0x000B0774 */
extern char g_driveRootUnk[20];
/* GLOBAL: HST 0x000B07C2 */
extern BankAccount g_bankAccounts[6];
/* GLOBAL: HST 0x000B0814 */
extern Port g_ports[62];
/* The two setup bytes. LoadSetupConfig reads and writes both as one 2-byte block (fread and fwrite of size 2);
   g_setupFlagUnk[1] is the byte at 0xB85C7. */
/* GLOBAL: HST 0x000B85C6 */
extern char g_setupFlagUnk[2];
/* GLOBAL: HST 0x000B8D30 */
extern Helmsman g_helmsmen[13];
/* GLOBAL: HST 0x000B8D71 */
extern SlotInfoUnk g_slotInfos[3];
/* GLOBAL: HST 0x000B8EAE */
extern HireSlot g_hireSlots[3];
/* GLOBAL: HST 0x000B8ED3 */
extern unsigned char g_soundDriver;
/* GLOBAL: HST 0x000B8ED4 */
extern unsigned char g_soundPortIndex;
/* GLOBAL: HST 0x000B8ED5 */
extern unsigned char g_soundIrqIndex;
/* GLOBAL: HST 0x000B8ED6 */
extern char g_soundDmaSetting;
/* GLOBAL: HST 0x000B8ED7 */
extern char g_routeStateUnk;
/* GLOBAL: HST 0x000B8ED8 */
extern char g_tavernStepUnk;
/* GLOBAL: HST 0x000B8ED9 */
extern unsigned char g_lastNewsMonth;
/* GLOBAL: HST 0x000B8EDC */
extern char g_inZoneUnk;
/* GLOBAL: HST 0x000B8EDF */
extern char g_inPortUnk;
/* GLOBAL: HST 0x000B8EE1 */
extern char g_tavernOutcomeUnk;
/* GLOBAL: HST 0x000B8EE3 */
extern char g_musicOn;
/* GLOBAL: HST 0x000B8EE4 */
extern char g_soundReady;
/* GLOBAL: HST 0x000B8EE5 */
extern char g_portScreenActiveUnk;

/* GLOBAL: HST 0x000B8EDA */
extern char g_routeIndexUnk;
/* GLOBAL: HST 0x000B07E0 */
extern PassengerOffer g_passengerOffers[2];

/* The Miles file loaders. miles.h declares them too, but the game does not include it. */
extern void *__cdecl MssLoadFile(char *filename, void *buffer);
extern int __cdecl MssGetFileLength(char *filename);

/* The file-handle calls of the raw sound stream (io.h and fcntl.h of Watcom): open takes its flags, and more
   arguments, after the path; read and close take the handle first. */
int open(const char *name, int mode, ...);
int read(int handle, void *buffer, unsigned int count);
int close(int handle);

/* 0x10B8B */
void LoadSoundStreamBuffer ARGS((Sample *sample, char **buffers, int count, int fileHandle));
/* 0x10BDA */
int IsSoundStreamOpen ARGS((void));
/* 0x10BED */
int UpdateSoundStream ARGS((void));
/* 0x10C47 */
void CloseSoundStream ARGS((void));
/* 0x10C99 */
int StartSoundStream ARGS((char *fileName));
/* 0x10DE4 */
void InitMusicDriver ARGS((char *driverName));
/* 0x10E3F */
void PlayMusic ARGS((char *fileName));
/* 0x10F19 */
void LoadSoundSlot ARGS((char *fileName, int slot));
/* 0x10F58 */
void LoadCurrentSound ARGS((char *fileName));
/* 0x10F91 */
void InitDigitalDriver ARGS((char *driverName));
/* 0x1104B */
void SetSoundSlotPan ARGS((int slot, int pan));
/* 0x1106B */
void SetRandomSoundSlotVolume ARGS((int slot));
/* 0x1109C */
void PlayCurrentSound ARGS((unsigned char soundType));
/* 0x11257 */
void PlaySoundEffect ARGS((unsigned char soundId));
/* 0x115F8 */
int CalcCannonTons ARGS((void));
/* 0x11659 */
int CalcSupplyTons ARGS((void));
/* 0x11775 */
int CalcPassengerTons ARGS((void));
/* 0x117CD */
int CalcCargoTons ARGS((void));
/* 0x118B7 */
int CalcTotalTons ARGS((void));
/* 0x11927 */
void RollYearLedger ARGS((void));
/* 0x11A2A */
void RaiseEstatePricesUnk ARGS((void));
/* 0x11AD1 */
void ResetPortGoods ARGS((void));
/* 0x11F18 */
void UpdatePortMarkets ARGS((void));
/* 0x1300F */
void RollEventSlot ARGS((char eventSlot));
/* 0x13B0F */
void ApplyRegionShortage ARGS((char eventSlot));
/* 0x14377 */
void ApplyEventGoodsEffects ARGS((char eventSlot));
/* 0x14AAC */
void ApplyPortShortage ARGS((char eventSlot));
/* 0x14EF4 */
void FinishPortEventUnk ARGS((char eventSlot));
/* 0x151B3 */
void UpdateMonthlyRatingUnk ARGS((void));
/* 0x15292 */
int CalcShipMoveDelay ARGS((int windSpeed, int windDirection, int heading, int shipIndex));
/* 0x153F2 */
int CalcPlayerMoveDelay ARGS((int windSpeed, int windDirection, int heading));
/* 0x1555D */
void DrawVisibleObjects ARGS((void));
/* 0x15C9B */
void CastSeaRay ARGS((int angle, int maxSteps));
/* 0x15D4F */
int CastVerticalWallRay ARGS((int angle));
/* 0x15FEC */
int CastHorizontalWallRay ARGS((int angle));
/* 0x162BB */
float GetLevelFactorUnk ARGS((char index, char useSecondTable));
/* 0x163AF */
void ResolveShipEncounterUnk ARGS((int shipIndex, char resolve));
/* 0x17B68 */
int GetPlayerSailSpeed ARGS((void));
/* 0x17B8A */
int GetShipSailSpeed ARGS((int shipIndex));
/* 0x17C48 */
int GetShipRatingBonusUnk ARGS((int shipIndex));
/* 0x17D07 */
int SimulateShipEncounters ARGS((int shipIndex, int blockCount, int headingAngle));
/* 0x18365 */
void UpdateHostileShips ARGS((void));
/* 0x185F4 */
void UpdateStorm ARGS((void));
/* 0x18D64 */
void SettleShipGold ARGS((int shipIndex));
/* 0x18E28 */
void UpdateGoldAndCrewStatus ARGS((char mode));
/* 0x19437 */
void UpdateSeaScreen ARGS((void));
/* 0x19C73 */
void DrawWindIndicator ARGS((void));
/* 0x19E46 */
void CheckUnchartedWaters ARGS((void));
/* 0x19FE3 */
void CheckUnchartedEventUnk ARGS((void));
/* 0x1A0F7 */
void UpdateSeaFrame ARGS((void));
/* 0x1B10F */
void DrawForwardView ARGS((void));
/* 0x1B58B */
void SailRoute ARGS((int unusedUnk));
/* 0x1BCFF */
int TradeGoodUnit ARGS((int port, int good, int isBuy));
/* 0x1D685 */
void ResetTransaction ARGS((int portIndex));
/* 0x1E1B9 */
void RunMarketScreen ARGS((int portIndex));
/* 0x1EFBF */
void DrawBankScreen ARGS((int portIndex, int unitAmount));
/* 0x1F2E3 */
void RunBankScreen ARGS((int port));
/* 0x1F677 */
void SettlePassengersAtPort ARGS((int port));
/* 0x1FE06 */
int CalcPlayerShipRatingUnk ARGS((void));
/* 0x1FE77 */
int CalcShipRatingUnk ARGS((int shipIndex));
/* 0x1FF1A */
int GenerateShipOffers ARGS((int port));
/* 0x203FB */
void AnnounceShipReady ARGS((int port));
/* 0x2055F */
void DrawCharthouseScreen ARGS((int port, int chartSlot));
/* 0x20ACD */
void DrawAreYouSurePrompt ARGS((void));
/* 0x210B2 */
void GenerateHelmsmen ARGS((char count, int port));
/* 0x21154 */
void DrawHireScreen ARGS((void));
/* 0x21397 */
int ConfirmHireHelmsman ARGS((int slot));
/* 0x217DE */
void HireHelmsman ARGS((int port, int chartSlot));
/* 0x21AF0 */
void RunCharthouse ARGS((int port));
/* 0x21F25 */
void GeneratePortCharts ARGS((int port));
/* 0x2227B */
void PlayPortMusic ARGS((int port));
/* 0x222F7 */
void LoadPortScene ARGS((int port));
/* 0x2306F */
void RunPortScreen ARGS((int portIndex));
/* 0x249C1 */
void DrawCaptainDialog ARGS((int stateArg, int shipIndex, int slotsUsedUnk));
/* 0x24D80 */
void RunCaptainDialog ARGS((int shipIndex));
/* 0x25346 */
void HailShip ARGS((int shipIndex));
/* 0x26534 */
int ApplyShotDamage ARGS((int shipIndex, int damage, char sector));
/* 0x26DA3 */
void LoseRandomCargo ARGS((void));
/* 0x26FD9 */
void ApplyPlayerShotDamage ARGS((int damage, char sector, char attackerUnk));
/* 0x278F3 */
void DrawMarketScreen ARGS((char isSelling, char goodIndex, char firstRow, int portCount));
/* 0x290B7 */
void CollectPortBuyPrices ARGS((char good));
/* 0x291EB */
void CollectPortSellPrices ARGS((char good));
/* 0x295C9 */
int ComparePortPrices ARGS((const void *first, const void *second));
/* 0x29622 */
void SortPortsByBuyPrice ARGS((int good, int count));
/* 0x2964D */
void SortPortsBySellPrice ARGS((int good, int count));
/* 0x29663 */
void RunPriceListScreen ARGS((void));
/* 0x29D0A */
void ShowTradingLogPage ARGS((char page, char skipCabin));
/* 0x29E7A */
void PlacePortPopup ARGS((int portIndex));
/* 0x29EF2 */
void DrawPortListPage ARGS((int firstIndex, char *entries, int count));
/* 0x2A09C */
void RunPortListScreen ARGS((void));
/* 0x2A547 */
void ShowPortInfoAt ARGS((int mapX, int mapY));
/* 0x2A897 */
void DrawSeaMapView ARGS((int viewX, int viewY));
/* 0x2AE0F */
void ResetRoute ARGS((void));
/* 0x2AE65 */
void DrawCourseButtons ARGS((void));
/* 0x2AFAE */
void PlotCourse ARGS((void));
/* 0x2BC3A */
void DrawSeaButtons ARGS((void));
/* 0x2BD43 */
void BrowseCharts ARGS((void));
/* 0x2C450 */
void RepairShipIfSupplies ARGS((void));
/* 0x2C479 */
void ShowTitles ARGS((void));
/* 0x2C63B */
void ShowGuildRatings ARGS((void));
/* 0x2CDDD */
void DrawLogMenu ARGS((void));
/* 0x2CF5E */
void RunCabinLogMenu ARGS((void));
/* 0x2D295 */
void DoNothing2Unk ARGS((void));
/* 0x2D2A0 */
int HandleSeaCellEventUnk ARGS((int cellCode));
/* 0x2D49F */
void DrawCannonBatteries ARGS((void));
/* 0x2DA69 */
void AdvanceCannonPanelUnk ARGS((void));
/* 0x2DC6A */
void DrawAmmunitionMenu ARGS((void));
/* 0x2DE74 */
void SelectAmmunitionType ARGS((void));
/* 0x2E212 */
int RollBroadsideHit ARGS((int side, int maxSteps));
/* 0x2E410 */
void ShowAmmoMessage ARGS((char fromAmmoType, char toAmmoType));
/* 0x2E553 */
void FireCannonBattery ARGS((char battery));
/* 0x2EF4E */
void FireShipBattery ARGS((char shipIndex, char battery));
/* 0x2F483 */
void FireCannonGroup ARGS((char group));
/* 0x2F737 */
void DrawShipDamageChar ARGS((char shipIndex));
/* 0x2F744 */
void DrawShipDamage ARGS((int shipIndex));
/* 0x2F827 */
void CheckShipAltSpeedUnk ARGS((void));
/* 0x2F882 */
void DrawCannonStatus ARGS((void));
/* 0x2FA42 */
void RevealNearbyPorts ARGS((void));
/* 0x2FB93 */
void RunVoyage ARGS((void));
/* 0x31CCE */
void ClearTextScreen ARGS((void));
/* 0x31CF0 */
void LoadPDelayTable ARGS((void));
/* 0x31D44 */
void Load4DelayTable ARGS((void));
/* 0x31D8D */
void LoadSetupConfig ARGS((void));
/* 0x31E10 */
void LoadSoundConfig ARGS((void));
/* 0x31F23 */
/* The standalone game has a main of its own, which calls this one. */
#ifndef __WATCOMC__
#define main RunGame
#endif
void main ARGS((int argc, char **argv));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U10B8B)
/* 0x17797 */
char CompareShipToPlayerUnk ARGS((int shipIndex));
/* 0x17BC1 */
char IsShipFasterThanPlayer ARGS((char shipIndex));
/* 0x18B64 */
char RollStormAttack ARGS((void));
/* 0x1B38F */
char AdvanceVoyageTick ARGS((int playerHeadingUnk));
/* 0x1D901 */
char ConfirmQuitToDos ARGS((void));
/* 0x1DC06 */
char ConfirmAreYouSure ARGS((void));
/* 0x1DED7 */
char ConfirmLeaveTransaction ARGS((void));
/* 0x20BA2 */
char ConfirmBuyChart ARGS((int port, int chartSlot));
/* 0x2207E */
char ConfirmPortPrompt ARGS((void));
/* 0x22543 */
char ShowWorldMap ARGS((char viewOnly));
/* 0x22820 */
char RunCabinScreen ARGS((char inPortUnk));
/* 0x2559B */
char HandleSeaViewClick ARGS((int viewX));
#endif

#endif
