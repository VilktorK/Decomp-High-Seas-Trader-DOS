#ifndef HST_U4DE34_H
#define HST_U4DE34_H

#include "types.h"

/* GLOBAL: HST 0x00097438 */
extern char g_batterySideUnk;
/* GLOBAL: HST 0x0009722C */
extern char *g_boardImage;
/* GLOBAL: HST 0x00099994 */
extern unsigned char *g_seaMapRows[996];
/* GLOBAL: HST 0x0009CBAC */
extern RayStep g_raySteps[1920];

/* 0x4DE34 */
int ReleaseBatteryCrewUnk ARGS((char shipIndex, int crew));
/* 0x4DF11 */
void AssignShipCrew ARGS((char shipIndex));
/* 0x4E3A3 */
void AssignPlayerCrew ARGS((void));
/* 0x4E4E4 */
void InitShipNearPlayer ARGS((char shipIndex));
/* 0x4EA10 */
void SpawnShipGroup ARGS((char largeGroup, char nation));
/* 0x4EC20 */
void SpawnHostileShip ARGS((void));
/* 0x4F91C */
void FireShipBroadside ARGS((int shipIndex));
/* 0x4FA79 */
int CalcShipTargetHeading ARGS((int shipIndex));
/* 0x4FE7C */
void AddDaringForShip ARGS((char shipIndex));
/* 0x4FF39 */
void MoveShip ARGS((int shipIndex));
/* 0x504A2 */
void UpdateEngagedShip ARGS((int shipIndex));
/* 0x50BC2 */
void UpdatePassingShip ARGS((int shipIndex));
/* 0x50F7C */
void BoardShip ARGS((int shipIndex));
/* 0x50FB3 */
void EnterCombatMode ARGS((void));
/* 0x511DD */
void CheckShipWithdraws ARGS((int shipIndex));
/* 0x512A8 */
int IsPlayerDisabledUnk ARGS((void));
/* 0x5149F */
void UpdateShipCombatState ARGS((int shipIndex));
/* 0x5152C */
void UpdateShipEngagement ARGS((int shipIndex));
/* 0x517B3 */
void TickHostileShip ARGS((int shipIndex));
/* 0x520F8 */
void DrawBattleStatusPanel ARGS((int shipIndex, char surrender));
/* 0x52BF9 */
void RunBoarding ARGS((int shipIndex, char enemyBoards));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U4DE34)
/* 0x4FB37 */
char AskInvestigateShip ARGS((void));
/* 0x5133D */
char IsShipDisabledUnk ARGS((int shipIndex));
/* 0x51420 */
char IsPlayerOutgunnedUnk ARGS((int shipIndex));
/* 0x51A1F */
char ResolveBoardingRound ARGS((int shipIndex, char shipBoards));
#endif

#endif
