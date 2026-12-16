#include "shop_00.h"

/* clang-format off */
/* D_801E5DB4 */
PORT(const) Callback g_ShopMessageStepHandlers[SHOP_PANEL0_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_MessagePanelSlideOut,
    Shop_MessagePanelSlideIn,
};

/* D_801E5DC0 */
PORT(const) Callback g_ShopCommandsStepHandlers[SHOP_PANEL2_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_CommandsPanelSlideOut,
    Menu_AdvancePanelY,
};

/* D_801E5DCC */
PORT(const) Callback g_ShopZennyStepHandlers[SHOP_PANEL1_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_ZennyPanelSlideOut,
    Shop_ZennyPanelAdvanceY,
};

/* D_801E5DD8 */
u16 g_ShopCursorFrameWidths[SHOP_CURSOR_FRAME_WIDTH_COUNT] = { 0x0070, 0x0000 };

/* D_801E5DDC */
PORT(const) Callback g_ShopEquipStatStepHandlers[SHOP_PANEL5_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_EquipStatPanelRetreatX,
    Shop_EquipStatPanelSlideRight,
    Shop_EquipStatPanelSlideUp,
    Shop_EquipStatPanelSlideToMember,
};

/* D_801E5DF0 */
PORT(const) Callback g_ShopEquipmentStepHandlers[SHOP_PANEL6_STATE_COUNT] = {
    Menu_IdleStep,
    Menu_RetreatPanelX,
    Shop_EquipmentPanelSlideRight,
};

/* D_801E5DFC */
PORT(const) Callback g_ShopItemsStepHandlers[SHOP_PANEL7_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_ItemsPanelSlideOut,
    Shop_ItemsPanelSlideLeft,
    Shop_ItemsPanelSlideLeft2,
};

/* D_801E5E0C */
u8 g_ShopBuyListItemIcons[SHOP_ITEM_ICON_BYTES] = {
    0x06, 0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x06, 0x06, 0x06, 0x06, 0x14, 0x15,
    0x16, 0x00, 0x00, 0x00,
};

/* D_801E5E1C */
u8 g_ShopBuyCountItemIcons[SHOP_ITEM_ICON_BYTES] = {
    0x06, 0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x06, 0x06, 0x06, 0x06, 0x14, 0x15,
    0x16, 0x00, 0x00, 0x00,
};

/* D_801E5E2C */
PORT(const) Callback g_ShopInventoryStepHandlers[SHOP_PANEL9_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_InventoryPanelSlideOut,
    Shop_InventoryPanelSlideLeft,
};

/* D_801E5E38 */
u8 g_ShopSellCountItemIcons[SHOP_ITEM_ICON_BYTES] = {
    0x06, 0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x06, 0x06, 0x06, 0x06, 0x14, 0x15,
    0x16, 0x00, 0x00, 0x00,
};

/* D_801E5E48 */
PORT(const) Callback g_ShopAbilityStockStepHandlers[SHOP_PANEL11_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_AbilityStockPanelSlideOut,
    Shop_AbilityStockPanelSlideLeft,
    Shop_AbilityStockPanelSlideRight,
    UI_PanelSlideLeft,
};

/* D_801E5E5C */
PORT(const) Callback g_ShopSkillListStepHandlers[SHOP_PANEL12_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_SkillListPanelSlideOut,
    Shop_SkillListPanelSlideLeft,
    Shop_SkillListPanelSlideEdge,
    Shop_SkillListPanelSlideRight,
};

/* D_801E5E70 */
PORT(const) Callback g_ShopCharacterStepHandlers[SHOP_PANEL13_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_CharacterPanelRetreatX,
    Shop_CharacterPanelSlideRight,
};

/* D_801E5E7C */
SpriteRunPart g_MenuSortWindowHeader[MENU_SORT_HEADER_PART_COUNT] = {
    {0, 0, 11}, {1, 0, 12}, {4, 0, 1}, {5, 0, 1},
    {6, 0, 1}, {7, 0, 1}, {8, 0, 1}, {9, 0, 1},
    {10, 0, 9}, {12, 0, 10}, {13, 0, 3}, {0, 0, SPRITE_RUN_END},
};

/* D_801E5EA0 */
SpriteRunPart g_MenuSortRowFrame[MENU_SORT_ROW_FRAME_PART_COUNT] = {
    {0, 0, 4}, {13, 0, 8}, {0, 0, SPRITE_RUN_END},
};

/* D_801E5EAC */
SpriteRunPart g_MenuSortWindowFooter[MENU_SORT_FOOTER_PART_COUNT] = {
    {0, 0, 5}, {1, 0, 6}, {2, 0, 6}, {3, 0, 6},
    {4, 0, 6}, {5, 0, 6}, {6, 0, 6}, {7, 0, 6},
    {8, 0, 6}, {9, 0, 6}, {10, 0, 6}, {11, 0, 6},
    {12, 0, 6}, {13, 0, 7}, {0, 0, SPRITE_RUN_END},
};

static char s_ShopSortTitle[SHOP_SORT_SHORT_LABEL_SIZE] = "SORT";

static char s_ShopSortOptionLook[SHOP_SORT_SHORT_LABEL_SIZE] = "LOOK";

static char s_ShopSortOptionHighAP[SHOP_SORT_HIGH_AP_LABEL_SIZE] = "High" T_SP "AP";

static char s_ShopSortOptionLowAP[SHOP_SORT_LOW_AP_LABEL_SIZE] = "Low" T_SP "AP";

/* D_801E5EFC */
uptr g_ShopSortOptionLabels[SHOP_SORT_OPTION_COUNT] = {
    (uptr)&s_ShopSortTitle[0],
    (uptr)&s_ShopSortOptionLook[0],
    (uptr)&s_ShopSortOptionHighAP[0],
    (uptr)&s_ShopSortOptionLowAP[0],
};

/* D_801E5F0C */
ShopSortLabels g_ShopSortLabels = {
    3,
    {1, 2, 3, 0, 0, 0, 0},
};

/* D_801E5F14 */
PORT(const) Callback g_ShopPanel15StepHandlers[SHOP_PANEL15_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_Panel15Step1,
    Shop_Panel15SlideRight,
    Shop_Panel15SlideLeft,
};

/* D_801E5F24 */
PORT(const) Callback g_ShopCueStepHandlers[SHOP_PANEL16_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_CuePanelSlideOut,
    Shop_CuePanelSlideLeft,
};

/* D_801E5F30 */
PORT(const) Callback g_ShopPanel17StepHandlers[SHOP_PANEL17_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_Panel17SlideDown,
    Shop_Panel17Step2,
};

/* D_801E5F3C */
PORT(const) Callback g_ShopSkillInkCountStepHandlers[SHOP_PANEL18_STATE_COUNT] = {
    Menu_IdleStep,
    Shop_SkillInkCountPanelSlideOut,
    Shop_SkillInkCountPanelSlideLeft,
};

/* D_801E5F48 */
SpriteRunPart g_ShopMasterLine1Run[SHOP_MASTER_LINE_PART_COUNT] = {
    {0, 0, 11}, {1, 0, 20}, {2, 0, 12}, {0, 0, SPRITE_RUN_END},
};

/* D_801E5F54 */
SpriteRunPart g_ShopMasterLine2Run[SHOP_MASTER_LINE_PART_COUNT] = {
    {10, 0, 9}, {12, 0, 10}, {13, 0, 21}, {0, 0, SPRITE_RUN_END},
};

/* D_801E5F60 */
char g_ShopMasterListTitle[SHOP_MASTER_LIST_TITLE_SIZE] = "MSTR";

/* D_801E5F68 */
u32 g_ShopMasterClearedGlyph = 132;

static u8 s_MasterSkillsBunyan[SHOP_MASTER_SKILL_LONG_BYTES] = {
    0xAA, 0x27, 0x03, 0x14, 0xFF, 0x00, 0x00, 0x00,
};

static u8 s_MasterSkillsMygas[SHOP_MASTER_SKILL_LONG_BYTES] = {
    0xC4, 0xA3, 0xAC, 0xCB, 0xFF, 0x00, 0x00, 0x00,
};

static u8 s_MasterSkillsYggdrasil[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0x3A, 0x24, 0xB9, 0xFF,
};

static u8 s_MasterSkillsDlonzo[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0xA6, 0xAD, 0xD8, 0xFF,
};

static u8 s_MasterSkillsFahl[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0x0F, 0x1A, 0x99, 0xFF,
};

static u8 s_MasterSkillsDurandal[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0x0A, 0xA4, 0xA5, 0xFF,
};

static u8 s_MasterSkillsGiotto[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0x8C, 0x29, 0x3F, 0xFF,
};

static u8 s_MasterSkillsHondara[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0xB3, 0xCF, 0xA9, 0xFF,
};

static u8 s_MasterSkillsEmitai[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0xBC, 0x06, 0x28, 0xFF,
};

static u8 s_MasterSkillsDeis[SHOP_MASTER_SKILL_LONG_BYTES] = {
    0xC3, 0xC6, 0xC9, 0xCE, 0x3E, 0xFF, 0x00, 0x00,
};

static u8 s_MasterSkillsHachio[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0x9A, 0x9D, 0xFF, 0x00,
};

static u8 s_MasterSkillsBais[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0xFF, 0x00, 0x00, 0x00,
};

static u8 s_MasterSkillsLang[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0xFF, 0x00, 0x00, 0x00,
};

static u8 s_MasterSkillsLee[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0xFF, 0x00, 0x00, 0x00,
};

static u8 s_MasterSkillsWynn[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0xFF, 0x00, 0x00, 0x00,
};

static u8 s_MasterSkillsLadon[SHOP_MASTER_SKILL_LONG_BYTES] = {
    0x2A, 0x9C, 0x2B, 0x13, 0xFF, 0x00, 0x00, 0x00,
};

static u8 s_MasterSkillsMeryleep[SHOP_MASTER_SKILL_SHORT_BYTES] = {
    0x9E, 0xAB, 0x26, 0xFF,
};

/* D_801E5FC0 */
u8 *g_ShopMasterSkillLists[MASTER_COUNT] = {
    s_MasterSkillsBunyan,
    s_MasterSkillsMygas,
    s_MasterSkillsYggdrasil,
    s_MasterSkillsDlonzo,
    s_MasterSkillsFahl,
    s_MasterSkillsDurandal,
    s_MasterSkillsGiotto,
    s_MasterSkillsHondara,
    s_MasterSkillsEmitai,
    s_MasterSkillsDeis,
    s_MasterSkillsHachio,
    s_MasterSkillsBais,
    s_MasterSkillsLang,
    s_MasterSkillsLee,
    s_MasterSkillsWynn,
    s_MasterSkillsLadon,
    s_MasterSkillsMeryleep,
};

u32 g_ShopUnusedLabel[SHOP_UNUSED_LABEL_WORDS] = { 0xA4120A13, 0x00000000 };

/* Portrait cells by portrait index, read by Shop_DrawPortraitSprite; the same cells as g_MenuPortraitAtlas. */
/* D_801E600C */
MenuPortraitSprite g_ShopPortraitAtlas[SHOP_PORTRAIT_ATLAS_COUNT] = {
    {120, 0, 176, 2},  {40, 48, 240, 2}, {80, 0, 32, 2},   {160, 0, 192, 2},  {200, 0, 208, 2}, {40, 0, 0, 2},
    {80, 48, 208, 1},  {0, 0, 16, 2},    {120, 48, 224, 1}, {120, 0, 176, 2},  {0, 48, 224, 2},  {160, 48, 240, 1},
};

/* D_801E603C */
u8         g_ShopOpenResetFlag ALIGNED(4)         = 0;
/* D_801E6040 */
u8         g_ShopCommandCursor ALIGNED(4)         = 0;
/* D_801E6044 */
s8         g_ShopStockIndex ALIGNED(4)   = 0;
/* D_801E6048 */
u8         g_ShopItemCategory ALIGNED(4) = 0;
/* D_801E604C */
u8         g_ShopItemId ALIGNED(4)       = 0;
/* D_801E6050 */
u8         g_ShopItemCount ALIGNED(4)    = 0;
/* D_801E6054 */
u8         g_ShopAccessorySlotCursor ALIGNED(4)         = 0;
/* D_801E6058 */
u8         g_ShopHasEquipment ALIGNED(4)         = 0;
/* D_801E605C */
s32        g_ShopItemCountMax            = 0;
/* D_801E6060 */
s32        g_ShopItemPrice               = 0;
/* D_801E6064 */
u16        g_ShopPricePercent ALIGNED(4) = 0;
static u32 s_ShopPad0                    = 0;
/* D_801E606C */
u8         g_ShopSellOnlyMode ALIGNED(4)         = 0;
static u32 s_ShopPad1                    = 0;
/* D_801E6074 */
u8         g_SaveSlotFirst ALIGNED(4)    = 0;
/* D_801E6078 */
u8         g_SaveSlotCount ALIGNED(4)    = 0;
/* D_801E607C */
u8         g_SaveCardNewResetFlag ALIGNED(4)         = 0;
/* D_801E6080 */
u8         g_SaveSlotsExitFlag ALIGNED(4)         = 0;
static u32 s_ShopPad2                    = 0;
/* D_801E6088 */
u8         g_SaveCardFirstPort ALIGNED(4)         = 0;
/* D_801E608C */
u8         g_SaveCardSecondPort ALIGNED(4)         = 0;
static u32 s_ShopPad3                    = 0;
/* D_801E6094 */
u8         g_SaveNextState ALIGNED(4)         = 0;

/* D_801E6098 */
SaveSlotRow g_SaveSlots[SAVE_SLOT_ROW_COUNT] = {0};

/* D_801E60EC */
u8  g_SavePromptMessage ALIGNED(4) = 0;
/* D_801E60F0 */
u8  g_SaveSlotCursor ALIGNED(4) = 0;
/* D_801E60F4 */
u8  g_InnCancelled ALIGNED(4) = 0;
/* D_801E60F8 */
u8  g_SaveCardPortMask ALIGNED(4) = 0;
/* D_801E60FC */
u8  g_SaveCardFreeBlocks ALIGNED(4) = 0;
/* D_801E6100 */
s16 g_CampPausedSeqTracks[CAMP_PAUSED_SEQ_TRACK_COUNT]         = {0};
/* D_801E6108 */
u8  g_SaveSlotDisplayNumber ALIGNED(4) = 0;
/* D_801E610C */
u8  g_SaveFileCount ALIGNED(4) = 0;
/* D_801E6110 */
u8  g_SaveCompleted ALIGNED(4) = 0;
/* D_801E6114 */
Offset2 g_MenuFormationArrowTurned[FORMATION_ARROW_VERTEX_COUNT] = {0};
/* D_801E612C */
Offset2 g_MenuFormationSpots[PARTY_SLOT_COUNT]       = {0};
