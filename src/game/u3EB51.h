#ifndef HST_U3EB51_H
#define HST_U3EB51_H

#include "types.h"

/* GLOBAL: HST 0x0009733C */
extern char g_value9733CUnk;
/* GLOBAL: HST 0x0009735F */
extern char g_value9735FUnk;
/* GLOBAL: HST 0x00097376 */
extern char g_value97376Unk;

/* 0x3EB51 */
void AskNewShipName ARGS((void));
/* 0x3EBE6 */
void RunTavernScreen ARGS((int portIndex, char personIndex));
/* 0x3F6AD */
Sprite *PickMeterSprites ARGS((int value, char large));
/* 0x3F745 */
void DrawShipClassPanel ARGS((int shipClass));
/* 0x3FE66 */
void DrawSectionInfo ARGS((void));
/* 0x40021 */
void DrawOutfitScreen ARGS((int portIndex, int repairAmount));
/* 0x408F9 */
int WaitForOutfitClick ARGS((char selectCannonUnk));
/* 0x40A55 */
void DrawCannonRepairScreen ARGS((int port, int battery, int gold, float cargoTons));
/* 0x416A8 */
void AddCannonToBattery ARGS((int battery));
/* 0x416DA */
void RemoveCannonFromBattery ARGS((int battery));
/* 0x41721 */
int RunBatteryCannonMenu ARGS((int portIndex, int batteryIndex));
/* 0x42931 */
void ReloadShipScreenGraphics ARGS((void));
/* 0x42DA6 */
void RepairAllAtPort ARGS((int portIndex));
/* 0x42F23 */
void UpgradeAllAtPort ARGS((int portIndex));
/* 0x4315A */
void RunOutfitScreen ARGS((int portIndex, int unusedUnk));
/* 0x44403 */
void DrawRepairPanel ARGS((int sailFlagUnk, int repairs));
/* 0x447FA */
void RunRepairScreen ARGS((void));
/* 0x45239 */
void DrawSuppliesScreen ARGS((int port, char showMaterials, float gold, float cargoTons));
/* 0x45E5D */
void DrawAmmunitionScreen ARGS((int portIndex, float gold, float cargoTons));
/* 0x464D4 */
void RunAmmunitionScreen ARGS((int portIndex, float gold, float cargoTons));
/* 0x46D57 */
void RunSuppliesScreen ARGS((int portIndex, int unusedUnk));
/* 0x48650 */
void ViewShipOffer ARGS((int offerIndex));
/* 0x48AF1 */
void DrawShipOfferList ARGS((int port));
/* 0x48E8F */
void DrawCommissionPriceList ARGS((int port));
/* 0x493FD */
void DrawCommissionConfirm ARGS((int cost, int months, char *typeName));
/* 0x4956A */
int TryCommissionShip ARGS((int shipType, int months, int port));
/* 0x49631 */
void ConfirmShipPurchase ARGS((int port, int shipType));
/* 0x49B13 */
void RunShipyard ARGS((int port));
/* 0x4A20E */
void TakeOfferedShip ARGS((int offerIndex));
/* 0x4A3A5 */
void ApplyShipTypeStats ARGS((void));
/* 0x4A489 */
void RunBuyShipScreen ARGS((int port));
/* 0x4AAA9 */
void DrawSellShipPrompt ARGS((int port, int shipValue));
/* 0x4AC73 */
int ResetPlayerShipState ARGS((void));
/* 0x4AD5B */
int AddSoldShipToOffers ARGS((int port));
/* 0x4B02E */
void ReceiveCommissionedShip ARGS((int port));
/* 0x4B183 */
void SellShipAtDock ARGS((int port));
/* 0x4B5D6 */
void DrawDockMenu ARGS((void));
/* 0x4B72D */
int ConfirmBuyShipOffer ARGS((int offerIndex, int port));
/* 0x4BC31 */
void OfferCommissionShip ARGS((int port));
/* 0x4BF55 */
void RunDockMenu ARGS((int port));
/* 0x4C32F */
void DrawPortGoodsTable ARGS((int portIndex));
/* 0x4DCFE */
void ResetGameState ARGS((void));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U3EB51)
/* 0x42A6A */
char ConfirmCost ARGS((int cost));
/* 0x49D3D */
char SellCurrentShip ARGS((void));
#endif

#endif
