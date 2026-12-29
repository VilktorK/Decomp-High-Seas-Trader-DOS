#ifndef HST_U53AA1_H
#define HST_U53AA1_H

#include "types.h"

/* GLOBAL: HST 0x00097399 */
extern char g_isSailingUnk;
/* GLOBAL: HST 0x000AF09C */
extern int g_shipGoodBase0;
/* GLOBAL: HST 0x000AF0A0 */
extern int g_shipGoodBase1;
/* GLOBAL: HST 0x000AF0A4 */
extern int g_shipGoodBase2;
/* GLOBAL: HST 0x000AF0A8 */
extern int g_shipGoodBase3;
/* GLOBAL: HST 0x000AF0AC */
extern int g_workStartUnk4;
/* GLOBAL: HST 0x000AF0B0 */
extern int g_shipGoodBase5;
/* GLOBAL: HST 0x000AF0B4 */
extern int g_shipGoodBase6;
/* GLOBAL: HST 0x000AF0B8 */
extern int g_shipGoodBase7;
/* GLOBAL: HST 0x000AF0BC */
extern int g_shipGoodBase8;
/* GLOBAL: HST 0x000AF0C0 */
extern int g_shipGoodBase9;
/* GLOBAL: HST 0x000AF0C4 */
extern int g_shipGoodBase10;
/* GLOBAL: HST 0x000AF0C8 */
extern int g_shipGoodBase11;
/* GLOBAL: HST 0x000AF0CC */
extern int g_workStartUnk12;
/* GLOBAL: HST 0x000AF0D0 */
extern int g_workStartUnk13;
/* GLOBAL: HST 0x000AF0D4 */
extern int g_shipGoodBase14;
/* GLOBAL: HST 0x000AF0D8 */
extern int g_shipGoodUnits0;
/* GLOBAL: HST 0x000AF0DC */
extern int g_shipGoodUnits1;
/* GLOBAL: HST 0x000AF0E0 */
extern int g_shipGoodUnits2;
/* GLOBAL: HST 0x000AF0E4 */
extern int g_shipGoodUnits3;
/* GLOBAL: HST 0x000AF0E8 */
extern int g_shipGoodUnits4;
/* GLOBAL: HST 0x000AF0EC */
extern int g_shipGoodUnits5;
/* GLOBAL: HST 0x000AF0F0 */
extern int g_shipGoodUnits6;
/* GLOBAL: HST 0x000AF0F4 */
extern int g_shipGoodUnits7;
/* GLOBAL: HST 0x000AF0F8 */
extern int g_shipGoodUnits8;
/* GLOBAL: HST 0x000AF0FC */
extern int g_shipGoodUnits9;
/* GLOBAL: HST 0x000AF100 */
extern int g_shipGoodUnits10;
/* GLOBAL: HST 0x000AF104 */
extern int g_shipGoodUnits11;
/* GLOBAL: HST 0x000AF108 */
extern int g_shipGoodUnits12;
/* GLOBAL: HST 0x000AF10C */
extern int g_shipGoodUnits13;
/* GLOBAL: HST 0x000AF110 */
extern int g_shipGoodUnits14;
/* GLOBAL: HST 0x000AF114 */
extern int g_workCargo0;
/* GLOBAL: HST 0x000AF118 */
extern int g_workCargo1;
/* GLOBAL: HST 0x000AF11C */
extern int g_workCargo2;
/* GLOBAL: HST 0x000AF120 */
extern int g_workCargo3;
/* GLOBAL: HST 0x000AF124 */
extern int g_workCargo4;
/* GLOBAL: HST 0x000AF128 */
extern int g_workCargo5;
/* GLOBAL: HST 0x000AF12C */
extern int g_workCargo6;
/* GLOBAL: HST 0x000AF130 */
extern int g_workCargo7;
/* GLOBAL: HST 0x000AF134 */
extern int g_workCargo8;
/* GLOBAL: HST 0x000AF138 */
extern int g_workCargo9;
/* GLOBAL: HST 0x000AF13C */
extern int g_workCargo10;
/* GLOBAL: HST 0x000AF140 */
extern int g_workCargo11;
/* GLOBAL: HST 0x000AF144 */
extern int g_workCargo12;
/* GLOBAL: HST 0x000AF148 */
extern int g_workCargo13;
/* GLOBAL: HST 0x000AF14C */
extern int g_workCargo14;
/* GLOBAL: HST 0x000B0588 */
extern int *g_smallFont;
/* GLOBAL: HST 0x000B0644 */
extern char *g_drawSurface;
/* GLOBAL: HST 0x000B8EDE */
extern char g_revealedPortCount;
/* GLOBAL: HST 0x000B8EE0 */
extern char g_passengerTravel;

/* 0x53AA1 */
void FireCannonBatteryAtShip ARGS((int shipIndex, int distance, char sector, char battery));
/* 0x53CFE */
void FireShipBatteryAtPlayer ARGS((char shipIndex, int distance, int playerSector, char battery));
/* 0x53F70 */
void DrawAutocombatShipDamage ARGS((int shipSlot, int row, char empty));
/* 0x5446B */
void DrawAutocombatScreen ARGS((char phase));
/* 0x5504C */
void ShowNoCrewEnding ARGS((void));
/* 0x550C9 */
void ShowBankruptcyEnding ARGS((void));
/* 0x55304 */
void ShowCaptainSinkEnding ARGS((void));
/* 0x554DE */
void AnimateShipSinking ARGS((void));
/* 0x55613 */
void ReplaceLostShip ARGS((char lossKindUnk));
/* 0x55E8E */
void ShowBoatSunkMessage ARGS((int shipIndex));
/* 0x55EE9 */
void RunAutoCombat ARGS((void));
/* 0x5719F */
void DrawCargoTable ARGS((void));
/* 0x57C04 */
void ResetWorkCargo ARGS((void));
/* 0x57D53 */
void CopyRankTitle ARGS((char *title, unsigned char rank));
/* 0x57DB3 */
int CalcEstate ARGS((void));
/* 0x57DE7 */
void ShowEndingAndQuit ARGS((void));
/* 0x580DF */
void ShowNewTitle ARGS((void));
/* 0x5843F */
char *CopyGoodName ARGS((char *buffer, int good));
/* 0x584E6 */
void DrawStrandChoices ARGS((char *marked));
/* 0x58703 */
int ChooseStrandedPassengers ARGS((void));
/* 0x58AE6 */
void AwardPlunderGold ARGS((char shipIndex));
/* 0x58C37 */
void RunPlunderScreen ARGS((char shipIndex));
/* 0x597B3 */
void CopyCapturedNationName ARGS((char nation, char *name));
/* 0x598AF */
void DrawJournalPage ARGS((int pageArg));
/* 0x5A176 */
void RunJournalScreen ARGS((void));
/* 0x5A4E5 */
int ComparePortNames ARGS((void *first, void *second));
/* 0x5A4F4 */
int PassValueUnk ARGS((int value));
/* 0x5A4FF */
void BuildRevealedPortList ARGS((char *entries));
/* 0x5A595 */
void DrawEventsLogPage ARGS((int firstLine, int gossipCount));
/* 0x5A7AF */
void RunEventsLogScreen ARGS((void));
/* 0x5AAA8 */
void DrawCrewLogPage ARGS((void));
/* 0x5B037 */
void RunCrewLogScreen ARGS((void));
/* 0x5B4F4 */
void DrawRecordsScreen ARGS((char page));
/* 0x5D815 */
void RunRecordsScreen ARGS((void));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U53AA1)
/* 0x54C51 */
char CanShipBoardPlayer ARGS((int shipSlot));
/* 0x54DA7 */
char CanPlayerBoardShip ARGS((char shipSlot));
/* 0x54F88 */
char ShipWinsSpeedRoll ARGS((char shipSlot));
/* 0x5822F */
char TryGrantNextTitle ARGS((void));
/* 0x59812 */
char DescribeNationRelation ARGS((char nationA, char nationB, char *text));
#endif

#endif
