/* Record layouts of High Seas Trader (HST.EXE, Watcom C/C++ 9.5).

   One struct per record table that the game and library code (not Miles) reads.
   Each struct is packed to 1 byte (Watcom gets -zp1). Every byte of a record is a
   named field or an unknown filler (unk_N). Runs of equal fields are arrays.
   Table addresses, counts and proofs are in data/symbols/tables.csv.
   Globals inside a table are listed in data/symbols/covered.csv and must not be
   declared on their own.

   Sprite, PaletteFade and PaletteCycle hold 4-byte pointers. Their size checks are
   skipped when __LP64__ or _WIN64 is defined (64-bit hosts), where the pointers are wider.
   Single-field rows (char message[70], regionPorts[14], spreadFlags[8], seaMapRow) are
   plain arrays and stay globals. */

#ifndef HST_TYPES_H
#define HST_TYPES_H

#include <stdio.h>

/* The original declares a function of another file without its parameters, so Watcom passes each value as it is and does
   not narrow it. Behind the definition in the same file the parameter types apply. Other compilers get the full list. */
#ifdef __WATCOMC__
#define ARGS(list) ()
#else
#define ARGS(list) list
#endif

#ifndef __WATCOMC__
#pragma pack(push, 1)
#endif

/* Rect: a rectangle, left/top inclusive, right/bottom exclusive. Clip rectangles and the
   seven region tables (g_regionRects, 7 regions x 6 hot rectangles) use it. */
typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
} Rect;
typedef char CheckRect[sizeof(Rect) == 16 ? 1 : -1];

/* Sprite: one frame of a sprite list (CreateSpriteList, SetSpriteDataPointers, PutSprite,
   DrawSpriteColumn). Frames are 36 bytes apart (edx = 9 * frame, times 4). The origin is at
   +20 and +24 (PutSprite subtracts it from x and y), countUnk at +28 is compared with the
   sprite id ("total sprite <= id"), and pixels at +32 is the data pointer that the drawing
   code adds the row to. Fields at 0 to 15 are not proven. */
typedef struct Sprite {
    int sheetX;
    int sheetY;
    int width;
    int height;
    int transparent;
    int originX;
    int originY;
    int countUnk;
    char *pixels;
} Sprite;
#if !defined(__LP64__) && !defined(_WIN64)
typedef char CheckSprite[sizeof(Sprite) == 36 ? 1 : -1];
#endif

/* ViewColumn: one screen column of the forward view. Table of 320 columns at 0x9AF2C. */
typedef struct ViewColumn {
    short textureKind;
    short textureColumn;
    short screenTop;
    short textureStep;
} ViewColumn;
typedef char CheckViewColumn[sizeof(ViewColumn) == 8 ? 1 : -1];

/* Port: 62 ports of 519 bytes at 0xB0814 (the record printed as the port name in the
   passenger message, the chart list, the goods). */
typedef struct Port {
    char name[21];
    int revealLevelUnk;
    int chartList[7];
    unsigned char unk_53[12];
    int sizeUnk;
    int sizeLevelUnk;
    int neighbourCandidateUnk[3];
    int neighbourPort;
    int repairQuality;
    int goodStockBase[15];
    int goodPriceBase[15];
    int goodSupplyUnk[15];
    int goodDemandUnk[15];
    unsigned char unk_333[60];
    int goodStock[15];
    int goodPrice[15];
    int valueUnk;
    char savedSizeLevelUnk;
    char savedSizeUnk;
} Port;
typedef char CheckPort[sizeof(Port) == 519 ? 1 : -1];

/* PortInfo: 62 records of 46 bytes at 0xAF150: map position, port name, region and the
   first-visit event kind of each port. */
typedef struct PortInfo {
    int mapX;
    int mapY;
    int portIndex;
    int revealed;
    unsigned char region;
    char portName[20];
    char eventKind;
    int panelGoodUnk;
    int panelGoodBUnk;
} PortInfo;
typedef char CheckPortInfo[sizeof(PortInfo) == 46 ? 1 : -1];

/* PortReveal: 60 records of 17 bytes at 0xB85C9. The chart purchase sets revealed for
   the ports inside the chart. The 17th byte is not used. */
typedef struct PortReveal {
    int mapX;
    int mapY;
    int revealLevelUnk;
    int revealed;
    char unk_16;
} PortReveal;
typedef char CheckPortReveal[sizeof(PortReveal) == 17 ? 1 : -1];

/* PortPrice: 62 entries of 8 bytes at 0xA25AC, sorted by price in the price list. */
typedef struct PortPrice {
    int portIndex;
    int listPrice;
} PortPrice;
typedef char CheckPortPrice[sizeof(PortPrice) == 8 ? 1 : -1];

/* ShipClass: 6 ship classes of 22 bytes at 0xAFC98. Class 0 is the smallest ship. */
typedef struct ShipClass {
    int capacityUnk;
    char altSailSpeedUnk;
    char sailSpeedUnk;
    char maxCannonsPerBattery;
    int cannonCountUnk;
    int crewCapacity;
    char crewRequiredUnk;
    char crewWage;
    float factorUnk;
    char repairPriceUnk;
} ShipClass;
typedef char CheckShipClass[sizeof(ShipClass) == 22 ? 1 : -1];

/* CannonBattery: one battery of 13 bytes. The player's eight batteries are at 0x98D74;
   a ship has eight at offset 195 (ship + 195). The manned flag gates firing. */
typedef struct CannonBattery {
    int gunCount;
    int cannonTypeUnk;
    int reloadTicksLeft;
    char manned;
} CannonBattery;
typedef char CheckCannonBattery[sizeof(CannonBattery) == 13 ? 1 : -1];

/* Ship: 4 ship slots of 469 bytes at 0xAFD1C. shipType -1 marks an empty slot. */
typedef struct Ship {
    char shipType;
    char listedUnk;
    char heading;
    int headingFine;
    int targetHeading;
    int distance;
    int worldRow;
    int worldCol;
    int worldRowFine;
    int worldColFine;
    unsigned char unk_31[16];
    int mapX;
    int mapY;
    char useAltSpeedUnk;
    float hullUnk;
    int hullMaxUnk;
    int targetMapX;
    int targetMapY;
    char isStationaryUnk;
    char targetShipUnk;
    char nation;
    int sectorHitUnk[12];
    int sectorWearUnk[12];
    int conditionUnk[3];
    int mastDamage[3];
    CannonBattery batteries[8];
    char ratingRowUnk;
    unsigned char levelUnk;
    int apprenticeCount;
    int soldierCount;
    int sailorCount;
    int armedApprenticeCount;
    int armedSailorCount;
    int armedSoldierCount;
    char skillUnk;
    int health;
    int morale;
    char value334Unk;
    char value335Unk;
    char baseSailSpeedUnk;
    char sailSpeedUnk;
    char altSailSpeedUnk;
    char value339Unk;
    char value340Unk;
    char stateUnk;
    char stateTimer;
    char stateDelayUnk;
    char altSpriteUnk;
    char value345Unk;
    int savedSeaCellUnk;
    char slotUnk[8];
    char slotExtraUnk[8];
    char chartIndex;
    int chartCost;
    int ratingUnk;
    char ammoType;
    int roundAmmo;
    int chainAmmo;
    int grapeAmmo;
    int broadsideAUnk;
    int broadsideBUnk;
    unsigned char unk_396[1];
    int smallArms;
    char value401Unk;
    char value402Unk;
    char isSailingUnk;
    int gold;
    int sailCrew;
    int gunCrewUnk;
    int crewCount;
    char sightingPendingUnk;
    char combatSlotUnk;
    char isPirate;
    int supplyUnk[6];
    int progressUnk;
    float scaledSailSpeedUnk;
    char combatState;
    char canFireUnk;
    int playerContactCount;
    char rollUnk;
    char fireSideUnk;
    char engagedUnk;
    char nearEngagedShipUnk;
    int engageTicksUnk;
} Ship;
typedef char CheckShip[sizeof(Ship) == 469 ? 1 : -1];

/* ShipOffer: 4 ship offers of 164 bytes at 0x9AC3C (the ships for sale at the port). */
typedef struct ShipOffer {
    char shipType;
    int sectorHitUnk[12];
    int sectorWearUnk[12];
    int conditionUnk[6];
    char unusedUnk[8];
    int price;
    int ratingUnk;
    char sectorHitTypeUnk[12];
    char sectorWearTypeUnk[12];
    char conditionTypeUnk[3];
} ShipOffer;
typedef char CheckShipOffer[sizeof(ShipOffer) == 164 ? 1 : -1];

/* Passenger: 4 passenger slots of 20 bytes at 0x9AEDC (slot 3 is at 0x9AF18). */
typedef struct Passenger {
    int destinationPort;
    int goldReward;
    char tagUnk;
    char tag2Unk;
    int refUnk;
    int turnsAboard;
    char kind;
    char tag3Unk;
} Passenger;
typedef char CheckPassenger[sizeof(Passenger) == 20 ? 1 : -1];

/* PassengerOffer: the passenger being talked to (one 17-byte record at 0xB07E0). */
typedef struct PassengerOffer {
    int destinationPort;
    int goldReward;
    unsigned char variantUnk;
    char good;
    int tons;
    char kind;
    char tag3Unk;
    char available;
} PassengerOffer;
typedef char CheckPassengerOffer[sizeof(PassengerOffer) == 17 ? 1 : -1];

/* Person: the six tavern people at 0xB0802, 3 bytes each. */
typedef struct Person {
    char portIndex;
    char variantUnk;
    unsigned char kind;
} Person;
typedef char CheckPerson[sizeof(Person) == 3 ? 1 : -1];

/* BankAccount: the balance and rate of one nation, 6 records of 5 bytes at 0xB07C2. */
typedef struct BankAccount {
    int bankBalance;
    char bankRate;
} BankAccount;
typedef char CheckBankAccount[sizeof(BankAccount) == 5 ? 1 : -1];

/* Ledger: the year's accounts, 2 records of 60 bytes at 0x995EC (0 this year, 1 last year). */
typedef struct Ledger {
    int expense0Unk;
    int expense1Unk;
    int expense2Unk;
    int expense3Unk;
    int expense4Unk;
    int expense5Unk;
    int expense6Unk;
    int expense7Unk;
    int expense8Unk;
    int income9Unk;
    int income10Unk;
    int income11Unk;
    int income12Unk;
    int passengerIncomeUnk;
    int openingGold;
} Ledger;
typedef char CheckLedger[sizeof(Ledger) == 60 ? 1 : -1];

/* UnchartedZone: 20 zones of 12 bytes at 0x98C84 (CheckUnchartedWaters). */
typedef struct UnchartedZone {
    int zoneX;
    int zoneY;
    int chartIndex;
} UnchartedZone;
typedef char CheckUnchartedZone[sizeof(UnchartedZone) == 12 ? 1 : -1];

/* ChartMarker: 100 markers of 12 bytes at 0x98DDC (sea map row, cell and chart). */
typedef struct ChartMarker {
    int mapX;
    int mapY;
    int chartIndex;
} ChartMarker;
typedef char CheckChartMarker[sizeof(ChartMarker) == 12 ? 1 : -1];

/* Chart: 20 charts of 36 bytes at 0x9928C (sea map bounds and the chart name). */
typedef struct Chart {
    int minX;
    int minY;
    int maxX;
    int maxY;
    char name[20];
} Chart;
typedef char CheckChart[sizeof(Chart) == 36 ? 1 : -1];

/* CannonType: 6 rows of 24 bytes at 0x9955C, one per battery type (the reload ticks of
   a battery are read at 24 times its type). */
typedef struct CannonType {
    int reloadTicks;
    int classHullMaxUnk;
    int rangeCells;
    int ammoPerShot;
    char hitsMin;
    char hitsMax;
    char classByte18Unk;
    char classByte19Unk;
    float classFactorUnk;
} CannonType;
typedef char CheckCannonType[sizeof(CannonType) == 24 ? 1 : -1];

/* SeaMarker: 68 markers of 12 bytes at 0x99664 (DrawSeaMapView). */
typedef struct SeaMarker {
    int mapX;
    int mapY;
    int spriteIndex;
} SeaMarker;
typedef char CheckSeaMarker[sizeof(SeaMarker) == 12 ? 1 : -1];

/* RoutePoint: the ship's position (record 0) and the waypoints (1 to 11) at 0xB8C48. */
typedef struct RoutePoint {
    int mapX;
    int mapY;
} RoutePoint;
typedef char CheckRoutePoint[sizeof(RoutePoint) == 8 ? 1 : -1];

/* Helmsman: candidate helmsmen of the charthouse, 13 records of 5 bytes at 0xB8D30. */
typedef struct Helmsman {
    char skill;
    int wage;
} Helmsman;
typedef char CheckHelmsman[sizeof(Helmsman) == 5 ? 1 : -1];

/* SlotInfoUnk: 45-byte slot records at 0xB8D71; the first byte is the slot id. */
typedef struct SlotInfoUnk {
    char slotIdUnk;
    unsigned char unk_1[44];
} SlotInfoUnk;
typedef char CheckSlotInfoUnk[sizeof(SlotInfoUnk) == 45 ? 1 : -1];

/* HireSlot: 5-byte hire slots at 0xB8EAE; the byte at offset 3 is -1 for a free slot. */
typedef struct HireSlot {
    unsigned char unk_0[3];
    char ownerUnk;
    unsigned char unk_4;
} HireSlot;
typedef char CheckHireSlot[sizeof(HireSlot) == 5 ? 1 : -1];

/* EventSlot: 12 event slots of 5 bytes at 0xB0590 (RollEventSlot). */
typedef struct EventSlot {
    char eventKind;
    char countdown;
    char port;
    char eventType;
    char secondEventType;
} EventSlot;
typedef char CheckEventSlot[sizeof(EventSlot) == 5 ? 1 : -1];

/* PortEvent: 11 port events of 2 bytes at 0xADCEC (ShowPortInfoAt). */
typedef struct PortEvent {
    char port;
    char eventType;
} PortEvent;
typedef char CheckPortEvent[sizeof(PortEvent) == 2 ? 1 : -1];

/* Shot: 4 shot records of 23 bytes at 0xB0692. The delay is read as a dword at 21 whose
   top two bytes are the next record's first bytes, so it is kept as two bytes here. */
typedef struct Shot {
    char listedUnk;
    char spriteIndex;
    char inUse;
    int worldRow;
    int worldCol;
    int cellValue;
    int distance;
    int delayUnk;
} Shot;
typedef char CheckShot[sizeof(Shot) == 23 ? 1 : -1];

/* VisibleObject: 8 visible-object slots of 12 bytes at 0xA399C (ship or shot index, kind,
   distance), -1 index when empty. */
typedef struct VisibleObject {
    int index;
    int kind;
    int distance;
} VisibleObject;
typedef char CheckVisibleObject[sizeof(VisibleObject) == 12 ? 1 : -1];

/* RayStep: per view angle 0 to 1919, 12 bytes at 0x9CBAC (CastSeaRay). */
typedef struct RayStep {
    int rowStep;
    int colStep;
    int colPerRow;
} RayStep;
typedef char CheckRayStep[sizeof(RayStep) == 12 ? 1 : -1];

/* DistanceScale: per distance index 0 to 1151, 4 bytes at 0xA279C (sprite scale and y). */
typedef struct DistanceScale {
    short spriteScaleUnk;
    short spriteY;
} DistanceScale;
typedef char CheckDistanceScale[sizeof(DistanceScale) == 4 ? 1 : -1];

/* DistanceStep: per distance index 0 to 1151, 4 bytes at 0x9B9AC (texture step, screen top). */
typedef struct DistanceStep {
    unsigned short textureStep;
    short screenTop;
} DistanceStep;
typedef char CheckDistanceStep[sizeof(DistanceStep) == 4 ? 1 : -1];

/* AnimSequence: one animation sequence of 52 bytes; the table is on the heap
   (g_animSequences), and g_animFrameRecord is one record at 0xB955D. */
typedef struct AnimSequence {
    int dataOffset;
    int dataSize;
    char hasPalette;
    char paletteNum;
    char fadeInFlag;
    char fadeOutFlag;
    char fadeFromLastFlag;
    int fadeDelay;
    int frameDelay;
    int hookUnk;
    char cycleFlagUnk;
    unsigned char unk_26[4];
    unsigned char cycleFirstUnk;
    unsigned char cycleLastUnk;
    unsigned char unk_32[20];
} AnimSequence;
typedef char CheckAnimSequence[sizeof(AnimSequence) == 52 ? 1 : -1];

/* PaletteFade: 10 fade channels of 36 bytes at 0xB9E94 (the step delay reloads the counter). */
typedef struct PaletteFade {
    int stepDelay;
    int dacIndex;
    unsigned char unk_8[4];
    char *rgbBase;
    int dirtyUnk;
    volatile int delayCounter;     /* the timer interrupt counts it down */
    char *colorPtrUnk;
    char *altColorPtrUnk;
    int toggleUnk;
} PaletteFade;
#if !defined(__LP64__) && !defined(_WIN64)
typedef char CheckPaletteFade[sizeof(PaletteFade) == 36 ? 1 : -1];
#endif

/* PaletteCycle: 10 palette cycles of 36 bytes at 0xB9FFC. */
typedef struct PaletteCycle {
    int stepDelay;
    int firstIndex;
    int lastIndex;
    char *rgbBase;
    int stateUnk;
    volatile int delayCounter;
    char *firstColorPtr;
    char *lastColorPtr;
    int shiftCount;
} PaletteCycle;
#if !defined(__LP64__) && !defined(_WIN64)
typedef char CheckPaletteCycle[sizeof(PaletteCycle) == 36 ? 1 : -1];
#endif

/* Records that the save game writes as one block (SaveGame, 0x623C8). */
typedef struct {
    int supply[15];                         /* +0x000 */
    int demand[15];                         /* +0x03C */
} GoodTotals;

typedef struct {
    char shipType;                          /* +0x000 */
    int port;                               /* +0x001 */
    int monthsLeft;                         /* +0x005 */
    char unk_9[49];                         /* +0x009 */
} Commission;

typedef struct {
    char valueUnk;                          /* +0x000 */
    PortReveal reveals[60];                 /* +0x001 */
    char unk_3FD[16];                       /* +0x3FD */
} PortRecordsUnk;

typedef struct {
    int lastCellX;                          /* +0x000 */
    int lastCellY;                          /* +0x004 */
    char shipType;                          /* +0x008 */
    char moveCountdown;                     /* +0x009 */
    float cargoLoad;                        /* +0x00A */
    int cargoCapacity;                      /* +0x00E */
    int sailSpeed;                          /* +0x012 */
    char sailSpeedUnk;                      /* +0x016 */
    char unk_17[4];                         /* +0x017 */
    int moveDelay;                          /* +0x01B */
    char nation;                            /* +0x01F */
    char slotFlagsUnk[6];                   /* +0x020 */
    char ammoType;                          /* +0x026 */
    int cargo[15];                          /* +0x027 */
    int gold;                               /* +0x063 */
    char captainName[20];                   /* +0x067 */
    char shipName[20];                      /* +0x07B */
    int upperHullDamage[12];                /* +0x08F */
    int lowerHullDamage[12];                /* +0x0BF */
    int stormDamage[3];                     /* +0x0EF */
    int mastDamage[3];                      /* +0x0FB */
    char cannonOrdersUnk[8];                /* +0x107 */
    char upperHullQualityUnk[12];           /* +0x10F */
    char lowerHullQualityUnk[12];           /* +0x11B */
    char componentQualityUnk[6];            /* +0x127 */
    int apprenticeCount;                    /* +0x12D */
    int soldierCount;                       /* +0x131 */
    int sailorCount;                        /* +0x135 */
    int boardingApprenticeCount;            /* +0x139 */
    int boardingSailorCount;                /* +0x13D */
    int boardingSoldierCount;               /* +0x141 */
    char helmsmanSkill;                     /* +0x145 */
    char hasHelmsman;                       /* +0x146 */
    int crewHealth;                         /* +0x147 */
    int morale;                             /* +0x14B */
    int apprenticeWageRate;                 /* +0x14F */
    int soldierWageRate;                    /* +0x153 */
    int sailorWageRate;                     /* +0x157 */
    int helmsmanWage;                       /* +0x15B */
    char unk_15F[1];                        /* +0x15F */
    char valueB8B35Unk;                     /* +0x160 */
    char valueB8B36Unk;                     /* +0x161 */
    char passengerCount;                    /* +0x162 */
    char unk_163[4];                        /* +0x163 */
    int planks;                             /* +0x167 */
    int sailcloth;                          /* +0x16B */
    int smallArms;                          /* +0x16F */
    char unk_173[12];                       /* +0x173 */
    int meat;                               /* +0x17F */
    int fruitStock;                         /* +0x183 */
    int water;                              /* +0x187 */
    char waterRation;                       /* +0x18B */
    char meatRation;                        /* +0x18C */
    char rumRation;                         /* +0x18D */
    char fruitRation;                       /* +0x18E */
    char waterRationSetting;                /* +0x18F */
    char meatRationSetting;                 /* +0x190 */
    char rumRationSetting;                  /* +0x191 */
    char fruitRationSetting;                /* +0x192 */
    int hudNumberUnk;                       /* +0x193 */
    int hudNumber1Unk;                      /* +0x197 */
    int hudNumber2Unk;                      /* +0x19B */
    int hudNumber3Unk;                      /* +0x19F */
    int wagesOwed;                          /* +0x1A3 */
    char unk_1A7[12];                       /* +0x1A7 */
    int rum;                                /* +0x1B3 */
    char unk_1B7[24];                       /* +0x1B7 */
    int roundAmmo;                          /* +0x1CF */
    int chainAmmo;                          /* +0x1D3 */
    int grapeAmmo;                          /* +0x1D7 */
    int chartLevel[20];                     /* +0x1DB */
    int chartAge[18];                       /* +0x22B */
    RoutePoint routePoints[13];             /* +0x273 */
    char visitedPorts[62];                  /* +0x2DB */
    char visitedPortCount;                  /* +0x319 */
    int ratingUnk;                          /* +0x31A */
    int holdWater;                          /* +0x31E */
    int valueB8CF7Unk;                      /* +0x322 */
    int crew;                               /* +0x326 */
    int gunCrew;                            /* +0x32A */
    int spareCrewUnk;                       /* +0x32E */
    float taxRate;                          /* +0x332 */
    int taxOwed;                            /* +0x336 */
    float monthsSinceResetUnk;              /* +0x33A */
    char homePort;                          /* +0x33E */
    char ownedArt[6];                       /* +0x33F */
    char ownedArtCount;                     /* +0x345 */
    char estateLevelUnk;                    /* +0x346 */
    char rank;                              /* +0x347 */
    float honor;                            /* +0x348 */
    float scoreUnk;                         /* +0x34C */
    float nobility;                         /* +0x350 */
    float daring;                           /* +0x354 */
    char estateTierBlockedUnk[3];           /* +0x358 */
} Player;

typedef struct {
    char active;                            /* +0x000 */
    int x;                                  /* +0x001 */
    int y;                                  /* +0x005 */
} Encounter;

#ifndef __WATCOMC__
#pragma pack(pop)
#endif

/* OutfitWork: the damage and cannon numbers on the outfit screen, before the player pays (0x9B92C, 128 bytes). */
typedef struct {
    int upperHull[12];                      /* +0x00 */
    int lowerHull[12];                      /* +0x30 */
    int sails[3];                           /* +0x60 */
    int masts[3];                           /* +0x6C */
    char cannon[8];                         /* +0x78 */
} OutfitWork;

/* SeaTarget: what the last ray over the sea map hit (0x9AECC, 16 bytes). */
typedef struct {
    int distance;                           /* +0x0 */
    int code;                               /* +0x4 */
    int row;                                /* +0x8 */
    int col;                                /* +0xC */
} SeaTarget;

/* SoundIo: the settings of the sound card, in the form that AIL_install_DIG_driver_file and
 * AIL_install_MDI_driver_file take (0xAD9D4, 24 bytes). */
typedef struct {
    short port;                             /* +0x0 */
    short irq;                              /* +0x2 */
    short dma8;                             /* +0x4 */
    short dma16;                            /* +0x6 */
    int reserved[4];                        /* +0x8 */
} SoundIo;

/* AnimState: the animation that plays (0xB9238, 857 bytes). */
typedef struct {
    char fileName[13];                      /* +0x000 */
    char *inputBuf;                         /* +0x00D */
    char *frameBuf;                         /* +0x011 */
    int frameIndex;                         /* +0x015 */
    int frameCount;                         /* +0x019 */
    char unk_1D[768];                       /* +0x01D: not used, the size of a palette */
    int tableOffset;                        /* +0x31D */
    int unk_321;                            /* +0x321: not used */
    AnimSequence frame;                     /* +0x325 */
} AnimState;

#endif /* HST_TYPES_H */
