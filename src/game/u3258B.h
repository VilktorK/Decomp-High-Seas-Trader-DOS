#ifndef HST_U3258B_H
#define HST_U3258B_H

#include "types.h"

/* 0x3258B */
void RefuseShipSale ARGS((int portIndex));
/* 0x32624 */
int RandomBelow ARGS((unsigned int limit));
/* 0x32644 */
void LoadSeaMap ARGS((void));
/* 0x32778 */
void FreeSeaMap ARGS((void));
/* 0x3279C */
void LoadGameGraphics ARGS((void));
/* 0x32B85 */
void ReadTextInput ARGS((char *text, int x, int y, int maxLength, char lowerRest, char altStyle));
/* 0x32D42 */
void PlayIntro ARGS((void));
/* 0x32E62 */
void PlaceTavernPeople ARGS((void));
/* 0x32FA2 */
void StartNewGame ARGS((void));
/* 0x335DB */
void DrawTitleMenu ARGS((void));
/* 0x3370E */
void RunTitleMenu ARGS((void));
/* 0x3399E */
void LoadPortTable ARGS((void));
/* 0x33DAB */
void LoadPortCoordsAndRegionTables ARGS((void));
/* 0x3454B */
void InitPairTableUnk ARGS((void));
/* 0x3461F */
void InitRouteTableUnk ARGS((void));
/* 0x3471F */
void InitShipClassTable ARGS((void));
/* 0x348FE */
float GetTotalTonsFloat ARGS((void));
/* 0x3491C */
int UpdateRateTotalsUnk ARGS((void));
/* 0x34A25 */
void ResetVoyageState ARGS((void));
/* 0x35046 */
void ApplyCaptainNameCheat ARGS((void));
/* 0x35478 */
void SetupStartingChart ARGS((void));
/* 0x35535 */
void InitShipClasses ARGS((void));
/* 0x3573A */
void DoNothingUnk ARGS((void));
/* 0x357EE */
void DrawGameOptions ARGS((void));
/* 0x366BF */
void QuitToDos ARGS((void));
/* 0x3671F */
int WaitForKey ARGS((void));
/* 0x3672E */
int HandleKeyPress ARGS((void));
/* 0x36850 */
void InitDistanceTables ARGS((void));
/* 0x36988 */
void LoadTrigTable ARGS((void));
/* 0x369CD */
void LoadWindChartsAndZones ARGS((void));
/* 0x36C29 */
void RerollRandomZone ARGS((void));
/* 0x36CB1 */
void PlacePortsOnSeaMap ARGS((void));
/* 0x37372 */
void DrawPanel ARGS((int x, int y, char tilesWide, char tilesHigh, char style));
/* 0x377E9 */
void DrawTileStripUnk ARGS((int x, int y, int tileCount));
/* 0x378C5 */
void DrawSmallPanel ARGS((int x, int y, char tilesWide, char tilesHigh, char style));
/* 0x37BB3 */
void DrawEventMessage ARGS((void));
/* 0x3840D */
void SetActiveEvent ARGS((char eventType));
/* 0x3846F */
void DrawSeaDate ARGS((void));
/* 0x38566 */
void UpdateBankRatesUnk ARGS((void));
/* 0x38667 */
void DrawSeaMinimap ARGS((void));
/* 0x38C2A */
void DrawHeadingIndicatorUnk ARGS((int argUnk));
/* 0x38C77 */
void DrawWindLevelSprite ARGS((void));
/* 0x38CE6 */
void StepViewSprite ARGS((char step));
/* 0x38D53 */
int TraceSeaLine ARGS((int fromMapX, int fromMapY, int toMapX, int toMapY, char mode));
/* 0x3909A */
void AddVisibleObject ARGS((int objectIndex, char kind));
/* 0x39390 */
void DrawCourseWindIndicator ARGS((void));
/* 0x394DE */
int GetDamageLevel ARGS((int damage));
/* 0x3950C */
void DrawPlayerShipStatus ARGS((void));
/* 0x3985E */
void DrawCrewHireOffer ARGS((int crewKind, int hireCount));
/* 0x39CEF */
void RunCrewHireScreen ARGS((int crewKind));
/* 0x3A1DB */
void DrawNewsPage ARGS((char *firstLine, char *secondLine));
/* 0x3A42B */
void RunDockmasterNews ARGS((void));
/* 0x3AAE7 */
void CopyRegionName ARGS((char *buffer, int region));
/* 0x3AB5A */
void DrawGossipPage ARGS((int firstMessage, int messageCount));
/* 0x3AD0F */
void CopyNationName ARGS((char *dest, unsigned int nation));
/* 0x3AD62 */
void CopyPortSizeName ARGS((char *dest, unsigned int sizeLevel));
/* 0x3ADDF */
void ShowGossipScreen ARGS((int port, int personIndex));
/* 0x3B7A7 */
void WaitForDoneButton ARGS((int x, int y));
/* 0x3B8F7 */
void WaitForCombatDoneButton ARGS((int x, int y));
/* 0x3BA43 */
void BuyCrewEntertainment ARGS((int portIndex, int personIndex));
/* 0x3BFB8 */
void DrawBartenderMenu ARGS((void));
/* 0x3C0B7 */
void RunBartenderMenu ARGS((int portIndex, int personIndex));
/* 0x3C518 */
void ShowPassengerTalk ARGS((int passengerSlot));
/* 0x3D23F */
void RunPassengerOffer ARGS((int passengerSlot, int portIndex));
/* 0x3D78F */
void ShowArtOffer ARGS((char artIndex, int price));
/* 0x3DB07 */
int OfferArtFromPerson ARGS((int portIndexUnk, char personIndex));
/* 0x3DFFF */
void DrawTavernScene ARGS((char personIndex));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U3258B)
/* 0x3574C */
char GetNationRelation ARGS((char nationA, char nationB));
/* 0x3578A */
char GetNationStandingUnk ARGS((char nationA, char nationB));
/* 0x357C8 */
char GetMatrixCellUnk ARGS((char column, char row));
/* 0x35C67 */
char RunGameOptions ARGS((void));
/* 0x3E2DC */
char OfferEstate ARGS((int portIndexUnk, char estateTier));
#endif

#endif
