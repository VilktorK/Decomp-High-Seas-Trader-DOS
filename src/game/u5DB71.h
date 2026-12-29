#ifndef HST_U5DB71_H
#define HST_U5DB71_H

#include "types.h"

/* GLOBAL: HST 0x00097220 */
extern char *g_shipPicture0;
/* GLOBAL: HST 0x00097224 */
extern char *g_shipPicture1;
/* GLOBAL: HST 0x00097228 */
extern char *g_shipPicture2;
/* GLOBAL: HST 0x0009733B */
extern char g_inVoyageLeg;
/* GLOBAL: HST 0x000973DD */
extern FILE *g_animTableFile;
/* GLOBAL: HST 0x000973E1 */
extern FILE *g_animDataFile;
/* GLOBAL: HST 0x0009743C */
extern char g_lastSeenArtCount;
/* GLOBAL: HST 0x00097440 */
extern AnimSequence *g_animSequences;
/* GLOBAL: HST 0x00097444 */
extern int g_animSetupFlag;
/* GLOBAL: HST 0x00097448 */
extern int g_value97448Unk;
/* GLOBAL: HST 0x0009744C */
extern int g_animPaletteCount;
/* GLOBAL: HST 0x00097458 */
extern int g_animSequenceCount;
/* GLOBAL: HST 0x0009745C */
extern int g_lastPaletteNum;
/* GLOBAL: HST 0x000976D0 */
extern short g_mouseRightHeld;
/* GLOBAL: HST 0x000AFD1C */
extern Ship g_ships[4];
/* GLOBAL: HST 0x000B05D8 */
extern Sprite *g_artSprites;
/* GLOBAL: HST 0x000B8EE8 */
extern char g_blackPalette[768];
/* GLOBAL: HST 0x000B91E8 */
extern char *g_animPalettes[20];

/* 0x5DB71 */
void CopyRationLevelName ARGS((char *text, char level));
/* 0x5DBBC */
void DrawRationsScreen ARGS((void));
/* 0x5E45A */
void UpdateRationLevels ARGS((void));
/* 0x5E567 */
void RunRationsScreen ARGS((void));
/* 0x5EC8E */
void ShowCurrentRationsMessage ARGS((void));
/* 0x5ED14 */
void ShowCrewComplaintMessage ARGS((void));
/* 0x5EDC4 */
void ShowNextRationsMessage ARGS((void));
/* 0x5EE3B */
void ShowMutinyMessage ARGS((void));
/* 0x5EF03 */
void ShowMutiny ARGS((void));
/* 0x5EFE1 */
void WarnUnpaidWages ARGS((void));
/* 0x5F0CA */
void WarnUnchartedWaters ARGS((void));
/* 0x5F16C */
void WarnShortCrewForSails ARGS((void));
/* 0x5F1E6 */
void PayCrewWages ARGS((void));
/* 0x5F389 */
void UpdateCrewTurn ARGS((void));
/* 0x5FAC8 */
void RollMutiny ARGS((void));
/* 0x5FB43 */
void RollCrewDesertion ARGS((void));
/* 0x5FFC4 */
void AssessMonthlyTax ARGS((void));
/* 0x6010D */
void RunEstateScreen ARGS((void));
/* 0x605B5 */
void GeneratePassengers ARGS((int slotCount, int portIndex));
/* 0x60D44 */
void GainHelmsmanSkill ARGS((void));
/* 0x60DA6 */
void LoadShipClassImageUnk ARGS((void));
/* 0x60DF9 */
void DrawShipPanel ARGS((void));
/* 0x60F90 */
void ReloadShipPicture ARGS((int shipIndex));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U5DB71)
/* 0x5E34C */
char ClampRationLevels ARGS((void));
/* 0x5FE44 */
char RunTaxCollector ARGS((void));
#endif

/* GLOBAL: HST 0x000B9238 */
extern AnimState g_anim;
#endif
