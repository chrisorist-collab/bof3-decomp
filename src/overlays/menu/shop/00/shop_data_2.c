#include "shop_00.h"

/* D_801E5144 */
PORT(const)
Callback g_MenuScreenStepHandlers[MENU_SCREEN_COUNT] = {
    Menu_SelectScreen,  Menu_ScreenStep1,       Shop_RunScreen,       Menu_UpdateInn,
    Menu_ScreenStep1,   Menu_UpdateInoculation, Menu_UpdatePartySwap, Menu_UpdateSkillInk,
    Master_PickQuitter, Shop_UpdateStep9,       Shop_UpdateCampRest,
};

/* D_801E5170 */
PORT(const)
Callback g_ShopScreenStepHandlers[SHOP_STEP2_COUNT] = {
    Shop_RunOpen, Shop_RunCommandChoice, Shop_RunBuy, Shop_RunSell, Shop_WaitClose,
};

/* D_801E5184 */
PORT(const)
Callback g_ShopOpenStepHandlers[SHOP_STEP2_SUB0_COUNT] = {
    Shop_OpenSlideIn,
    Shop_OpenWait,
};

/* D_801E518C */
PORT(const)
Callback g_ShopCommandChoiceStepHandlers[SHOP_STEP2_SUB1_COUNT] = {
    Shop_SelectBuyOrSell,
};

/* D_801E5190 */
PORT(const)
Callback g_ShopBuyStepHandlers[SHOP_STEP2_SUB2_COUNT] = {
    Shop_BuyOpen,     Shop_BuyChooseItem,   Shop_BuyChooseCount, Shop_BuyConfirm,
    Shop_BuyAskEquip, Shop_BuyChooseMember, Shop_BuyEquip,       Shop_BuyEquipMessage,
};

/* D_801E51B0 */
PORT(const)
Callback g_ShopSellStepHandlers[SHOP_STEP2_SUB3_COUNT] = {
    Shop_SellOpen, Shop_SellChooseItem, Shop_SellChooseCount, Shop_SellConfirm, Shop_SellEnd,
};

/* D_801E51C4 */
PORT(const)
Callback g_ShopSellOnlyStepHandlers[SHOP_STEP8_COUNT] = {
    Shop_SellOnlyOpen,
    Shop_SellOnlySlideIn,
    Shop_RunSellOnlySell,
    Shop_SellOnlyClose,
};
