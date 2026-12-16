#include "shop_00.h"

/* D_801E52C4 */
PORT(const)
Callback g_InnSubStepHandlers[INN_STEP_COUNT] = {
    Menu_InnOpen, Menu_UpdateInnMenu, Menu_UpdateInnRest, SAVE_DispatchState, Menu_InnClose,
};

/* D_801E52D8 */
PORT(const)
Callback g_InnMenuStepHandlers[INN_MENU_STATE_COUNT] = {
    Menu_InnMenuHeaderIn,   Menu_InnMenuAskStay, Menu_InnMenuChoiceIn,
    Menu_InnMenuChooseStay, Menu_InnMenuNoMoney, Menu_InnMenuChoiceOut,
};

/* D_801E52F0 */
PORT(const)
Callback g_InnRestStepHandlers[INN_REST_STATE_COUNT] = {
    Menu_InnRestFadeOut, Menu_InnRestWaitFade,       Menu_InnRestPlayJingle, Menu_InnRestWaitJingle,
    Menu_InnRestAskSave, Menu_InnRestWaitSaveAnswer, Menu_InnRestEnd,
};

/* D_801E530C */
PORT(const)
Callback g_SaveStepHandlers[SAVE_STATE_COUNT] = {
    Menu_SaveBegin,         Menu_SaveWaitCardCheck,    Menu_SaveCheckCards,    Menu_SavePortTabsIn,
    Menu_SaveChoosePort,    Menu_SaveScanPort,         Menu_SavePortTabsOut,   Menu_SaveSlotsIn,
    Menu_SaveChooseSlot,    Menu_SaveConfirmOverwrite, Menu_SaveOverwriteSlot, Menu_SaveSlotsOut,
    Menu_SaveReportResult,  Menu_SaveConfirmCreate,    Menu_SaveCreateSlot,    Menu_SaveAskFormat,
    Menu_SaveConfirmFormat, Menu_SaveFormatCard,       Menu_SaveAskNext,       Menu_SaveWaitMessage,
    Menu_SaveWaitAnswer,
};

/* D_801E5360 */
PORT(const)
Callback g_ShopCampRestSubStepHandlers[SHOP_STEP10_COUNT] = {
    Shop_CampRestPauseMusic, Shop_CampRestRestoreArea, Shop_CampRestPlayJingle,  Shop_CampRestWaitJingle,
    Shop_CampRestWaitFade,   Shop_CampRestDone,        Shop_CampRestWaitMessage,
};

/* D_801E537C */
ShopCampSpawnPos g_CampPartySpawnPositions[SHOP_CAMP_SPAWN_GROUP_COUNT][SHOP_CAMP_SPAWN_SLOT_COUNT] = {
    {
     {0x003D0000, 0x000E0000, 0x01000000, 0},
     {0x003E0000, 0x000C0000, 0x01000000, 0},
     {0x003C0000, 0x000C0000, 0x01000000, 0},
     },
    {
     {0x00328000, 0x002C0000, 0x01800000, 0},
     {0x00348000, 0x002B0000, 0x01800000, 0},
     {0x00348000, 0x002D0000, 0x01800000, 0},
     },
    {
     {0x00480000, 0x000E0000, 0x01000000, 0},
     {0x00490000, 0x000C0000, 0x01000000, 0},
     {0x00470000, 0x000C0000, 0x01000000, 0},
     },
};
