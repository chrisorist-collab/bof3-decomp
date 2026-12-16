#ifndef OVERLAY_ETC_SHOP_00_H
#define OVERLAY_ETC_SHOP_00_H

/* The shop overlay's local declarations. */

#include "hooks/viewport.h"
#include "shared/etc.h"
#include "platform/platform.h"
#include "overlays/menu/shared/menu_formats.h"

/* Antique IDs: GAME.EMI item table, @source: wiki:data/records#gameemi-fixed-tables. */
#define SHOP_ANTIQUE_FIRST                ITEM_CLAY_VASE
#define SHOP_ANTIQUE_COUNT                (ITEM_DRAGON_TEAR - ITEM_CLAY_VASE + 1U)
#define SHOP_ANTIQUE_PRICE_MULTIPLIER     50
#define SHOP_SELECTION_PAD_BYTES          0x34
#define SHOP_CAMP_SPAWN_GROUP_COUNT       3
#define SHOP_CAMP_SPAWN_SLOT_COUNT        3
#define SHOP_PARTY_SWAP_SIDE_COUNT        2
#define SHOP_SKILL_INK_CAPTION_SIDE_PARTS 4
#define SHOP_SKILL_INK_CAPTION_MID_PARTS  3
#define SHOP_ABILITY_STOCK_CMD_COUNT      3
#define SHOP_CURSOR_FRAME_WIDTH_COUNT     2
#define SHOP_ITEM_ICON_BYTES              0x10
#define SHOP_SORT_OPTION_COUNT            4
#define SHOP_MASTER_LINE_PART_COUNT       4
#define SHOP_PORTRAIT_ATLAS_COUNT         12
#define SHOP_MASTER_SKILL_LONG_BYTES      8
#define SHOP_MASTER_SKILL_SHORT_BYTES     4
#define SHOP_UNUSED_LABEL_WORDS           2
#define SHOP_STOCK_GAP_BYTES              0xDC
#define SHOP_PARTY_STANDBY_COUNT          4
#define SHOP_PARTY_SWAP_SLOT_FLAG_COUNT   4
#define SHOP_SKILL_INK_MEMBER_SLOTS       8
#define CAMP_PAUSED_SEQ_TRACK_COUNT       4
#define SAVE_CARD_DIRECTORY_BYTES         0x168
#define SAVE_CARD_FILENAME_FORMAT_SIZE    0x18
#define SAVE_SLOT_TITLE_FORMAT_SIZE       20
#define SAVE_CARD_ICON_TITLE_FORMAT_SIZE  0x44
#define SAVE_CARD_DATE_LABEL_BYTES        24
#define SAVE_CARD_NAME_BUFFER_BYTES       64
#define MENU_CLOCK_FORMAT_SIZE            12
#define MENU_SAVE_SLOT_TIME_FORMAT_SIZE   12
#define MENU_INVENTORY_COUNT_FORMAT_SIZE  8
#define SHOP_SORT_SHORT_LABEL_SIZE        5
#define SHOP_SORT_HIGH_AP_LABEL_SIZE      8
#define SHOP_SORT_LOW_AP_LABEL_SIZE       7
#define SHOP_MASTER_LIST_TITLE_SIZE       5
#define SHOP_SKILL_INK_COUNT_LABEL_SIZE   4
#define SHOP_SKILL_INK_GAP_BYTES          4

#ifndef g_AreaLoads
  #define g_AreaLoads ((s32**)g_AreaLoads)
#endif

/* Kept: as an inline the frame grows 4 bytes (0xBC, retail 0xB8) and the do/while form moves bytes. */
#define ETC_DRAW_CURSOR(row_y, icon, frame)                        \
    WinDrawCueText(MENU_PROMPT_X, (row_y), *cursor_byte + (icon)); \
    counter = &g_MenuSelectValue;                                  \
    count   = *counter;                                            \
    count--;                                                       \
    *counter = count;                                              \
    if (count == 0 || g_PadStates[0].pressed != 0) {               \
        *counter = (frame);                                        \
        *cursor_byte += 1;                                         \
        if (*cursor_byte == (palette_index & BYTE_MASK)) {         \
            return 1;                                              \
        }                                                          \
    }                                                              \
    return 0

/* Kept: the cue counter is a global lvalue; as an inline taking its address, the first lui moves from $v1 to $v0 in both members. */
#define ETC_ADVANCE_CUE_AFTER_COUNTDOWN(cue_counter) \
    do {                                             \
        u8* counter;                                 \
        u8  count;                                   \
                                                     \
        Shop_ClearScreenTile();                      \
        counter = &g_MenuSelectValue;                \
        count   = *counter;                          \
        if (count != 0) {                            \
            count--;                                 \
            *counter = count;                        \
            if (count != 0) {                        \
                return;                              \
            }                                        \
        }                                            \
        if ((SND_XAIsIdle() & BYTE_MASK) != 0) {     \
            count         = (cue_counter);           \
            (cue_counter) = count + 1;               \
            UI_ModeSet(UI_MODE_FADE_IN);             \
        }                                            \
    } while (0)

/* The scratchpad work row behind g_Self while Shop_CampRestRestoreArea fills it from the selection table (three words per row). */
typedef struct ShopSelection {
    u8  pad_00[SHOP_SELECTION_PAD_BYTES];
    s32 x;
    s32 y;
    s32 z;
} ShopSelection;

ASSERT_OFFSET(ShopSelection, x, 0x34);
ASSERT_SIZE(ShopSelection, 0x40);

/* g_SavePromptMessage: the save message shown during the timed wait, named for the step it precedes. */
enum {
    SAVE_WAIT_OVERWRITE  = 20,
    SAVE_WAIT_FORMAT     = 21,
    SAVE_WAIT_CREATE     = 22,
    SAVE_WAIT_CARD_CHECK = 23,
    SAVE_WAIT_SCAN       = 25,
};

FAKE_ALIAS_DECL(s16 D_80148340);
FAKE_ALIAS_DECL(u8 D_80148355);
FAKE_ALIAS_DECL(u8 D_8014835F);
FAKE_ALIAS_DECL(u8 D_80148360);
FAKE_ALIAS_DECL(u8 D_80148361);
FAKE_ALIAS_DECL(u8 D_80148382);
FAKE_ALIAS_DECL(u8 D_80148383);
FAKE_ALIAS_DECL(u8 D_8014839C);
FAKE_ALIAS_DECL(u8 D_801483A7);
FAKE_ALIAS_DECL(u8 D_801483CB);
FAKE_ALIAS_DECL(u8 D_801483EF);
FAKE_ALIAS_DECL(u8 D_80148434);
FAKE_ALIAS_DECL(u8 D_80148435);
FAKE_ALIAS_DECL(u8 D_80148436);
FAKE_ALIAS_DECL(u8 D_80148437);
FAKE_ALIAS_DECL(u8 D_80148438);
FAKE_ALIAS_DECL(u8 D_80148439);
FAKE_ALIAS_DECL(u16 D_8014843C);
FAKE_ALIAS_DECL(u16 D_8014843E);
FAKE_ALIAS_DECL(u8* D_80148470);
/* D_80148480 declared in menu/panel.h. */
FAKE_ALIAS_DECL(u8* D_80148494);
FAKE_ALIAS_DECL(u8 D_80148601);
FAKE_ALIAS_DECL(u8 D_80148602);
/* D_80148628 and D_8014862A declared in menu/panel.h. */
FAKE_ALIAS_DECL(u8* D_80148644);
FAKE_ALIAS_DECL(u8 g_MenuSelectValue);
extern u8 D_80148656;
FAKE_ALIAS_DECL(s8 g_MenuStateSlot3);
FAKE_ALIAS_DECL(s8 g_MenuStateSlot4);
/* D_8018E990 */
extern u8        g_SaveCardDirectory[SAVE_CARD_DIRECTORY_BYTES];
extern ShopStock g_GameShopStock[SHOP_COUNT];
/* D_801D0C1C */
extern char      g_InnCostFormat[MENU_FORMAT_SHORT_SIZE];
/* D_801D0C20 */
extern char      g_SaveCardFileNameFormat[SAVE_CARD_FILENAME_FORMAT_SIZE];
/* D_801D0C68 */
extern char      g_SaveSlotTitleFormat[SAVE_SLOT_TITLE_FORMAT_SIZE];
/* D_801D0C94 */
extern char      g_SaveScanWildcard[MENU_FORMAT_SHORT_SIZE];
/* D_801D0C98 */
extern char      g_SaveCardIconTitleFormat[SAVE_CARD_ICON_TITLE_FORMAT_SIZE];
/* D_801D0CDC */
extern char      g_InoculationCostFormat[MENU_FORMAT_PAIR_SIZE];
/* D_801D0CE8 */
/* D_801D0CF0 */
/* D_801D0CF8 */
/* D_801D0CFC */
/* D_801D0D0C */
extern char      g_MenuClockFormat[MENU_CLOCK_FORMAT_SIZE];
extern char      g_SaveSlotLevelFormat[MENU_FORMAT_SHORT_SIZE];
extern char      g_SaveSlotTimeFormat[MENU_SAVE_SLOT_TIME_FORMAT_SIZE];
extern char      g_SaveSlotTimeColon[MENU_FORMAT_SHORT_SIZE];
/* D_801D0E58 */
extern u8        g_SaveCardPortLabelFirst[SAVE_CARD_PORT_LABEL_BYTES];
/* D_801D0E5C */
extern u8        g_SaveCardPortLabelSecond[SAVE_CARD_PORT_LABEL_BYTES];
/* D_801D0E60 */
extern char      g_PartySlotNumberFormat[MENU_FORMAT_SHORT_SIZE];
/* D_801D0E64 */
extern char      g_MenuLevelFormat[MENU_FORMAT_SHORT_SIZE];
/* D_801D0E68 */
extern char      g_PartySwapCurrentValueFormat[MENU_FORMAT_PAIR_SIZE];
/* D_801D0E70 */
extern char      g_PartySwapMaxValueFormat[MENU_FORMAT_PAIR_SIZE];
extern char      D_801D0E78[MENU_FORMAT_SHORT_SIZE];
/* D_801D0E7C */
extern char      g_MenuAbilityStockCountFormat[MENU_FORMAT_PAIR_SIZE];
/* D_801D0E84 */
extern char      g_ShopSkillInkCountFormat[MENU_FORMAT_SHORT_SIZE];
/* D_801D0E88 */
extern char      g_ShopUnitPriceFormat[MENU_FORMAT_PAIR_SIZE];
/* D_801D0E90 */
extern char      g_ShopTotalPriceFormat[MENU_FORMAT_PAIR_SIZE];
/* D_801D0E98 */
extern char      g_ShopCountFormat[MENU_FORMAT_PAIR_SIZE];
/* Entries of the step handler tables. */
#define MENU_SCREEN_COUNT        11
#define SHOP_STEP2_COUNT         5
#define SHOP_STEP2_SUB0_COUNT    2
#define SHOP_STEP2_SUB1_COUNT    1
#define SHOP_STEP2_SUB2_COUNT    8
#define SHOP_STEP2_SUB3_COUNT    5
#define INN_STEP_COUNT           5
#define INN_MENU_STATE_COUNT     6
#define INN_REST_STATE_COUNT     7
#define INOCULATION_STEP_COUNT   8
#define PARTY_SWAP_STEP_COUNT    4
#define PARTY_SWAP_SUB0_COUNT    3
#define PARTY_SWAP_SUB3_COUNT    4
#define SKILL_INK_STEP_COUNT     5
#define SKILL_INK_SUB2_COUNT     5
#define SKILL_INK_SUB3_COUNT     3
#define SHOP_STEP8_COUNT         4
#define SHOP_STEP8_SUB2_COUNT    5
#define SHOP_STEP9_COUNT         3
#define SHOP_STEP9_SUB0_COUNT    2
#define SHOP_STEP9_SUB1_COUNT    3
#define SHOP_STEP9_SUB2_COUNT    3
#define SHOP_STEP10_COUNT        7
#define SAVE_STATE_COUNT         21

/* Entries of the panel handler tables. */
#define SHOP_MODE_COUNT          19
#define SHOP_PANEL0_STATE_COUNT  3
#define SHOP_PANEL1_STATE_COUNT  3
#define SHOP_PANEL2_STATE_COUNT  3
#define SHOP_PANEL5_STATE_COUNT  5
#define SHOP_PANEL6_STATE_COUNT  3
#define SHOP_PANEL7_STATE_COUNT  4
#define SHOP_PANEL9_STATE_COUNT  3
#define SHOP_PANEL11_STATE_COUNT 5
#define SHOP_PANEL12_STATE_COUNT 5
#define SHOP_PANEL13_STATE_COUNT 3
#define SHOP_PANEL15_STATE_COUNT 4
#define SHOP_PANEL16_STATE_COUNT 3
#define SHOP_PANEL17_STATE_COUNT 3
#define SHOP_PANEL18_STATE_COUNT 3

/* D_801E5144 */
extern Callback g_MenuScreenStepHandlers[MENU_SCREEN_COUNT];
/* D_801E5170 */
extern Callback g_ShopScreenStepHandlers[SHOP_STEP2_COUNT];
/* D_801E5184 */
extern Callback g_ShopOpenStepHandlers[SHOP_STEP2_SUB0_COUNT];
/* D_801E518C */
extern Callback g_ShopCommandChoiceStepHandlers[SHOP_STEP2_SUB1_COUNT];
/* D_801E5190 */
extern Callback g_ShopBuyStepHandlers[SHOP_STEP2_SUB2_COUNT];
/* D_801E51B0 */
extern Callback g_ShopSellStepHandlers[SHOP_STEP2_SUB3_COUNT];
/* D_801E51C4 */
extern Callback g_ShopSellOnlyStepHandlers[SHOP_STEP8_COUNT];
/* D_801E51D4 */
extern Callback g_ShopSellOnlySellStepHandlers[SHOP_STEP8_SUB2_COUNT];
extern u8       D_801E51E8[SHOP_STOCK_GAP_BYTES];
/* D_801E52C4 */
extern Callback g_InnSubStepHandlers[INN_STEP_COUNT];
/* D_801E52D8 */
extern Callback g_InnMenuStepHandlers[INN_MENU_STATE_COUNT];
/* D_801E52F0 */
extern Callback g_InnRestStepHandlers[INN_REST_STATE_COUNT];
/* D_801E530C */
extern Callback g_SaveStepHandlers[SAVE_STATE_COUNT];
/* D_801E5360 */
extern Callback g_ShopCampRestSubStepHandlers[SHOP_STEP10_COUNT];

typedef struct ShopCampSpawnPos {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} ShopCampSpawnPos;

ASSERT_SIZE(ShopCampSpawnPos, 0x10);

/* D_801E537C */
extern ShopCampSpawnPos g_CampPartySpawnPositions[SHOP_CAMP_SPAWN_GROUP_COUNT][SHOP_CAMP_SPAWN_SLOT_COUNT];
/* D_801E5434 */
extern const char*      g_SaveCardFullWidthDigits[SAVE_CARD_DIGIT_COUNT];
/* D_801E545C */
extern Callback         g_InoculationSubStepHandlers[INOCULATION_STEP_COUNT];
extern SpriteRunPart    g_MenuCaptionRight[MENU_CAPTION_SIDE_PART_COUNT];
extern SpriteRunPart    g_MenuClockCaption[MENU_CLOCK_CAPTION_PART_COUNT];
extern SpriteRunPart    g_MenuCommandFrame[MENU_COMMAND_FRAME_PART_COUNT];
extern SpriteRunPart    g_MenuCommandFrameSelected[MENU_COMMAND_FRAME_PART_COUNT];
/* D_801E5638 */
extern SpriteRunPart    g_MenuListTab2OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
/* D_801E5650 */
extern SpriteRunPart    g_MenuListTab2OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern char             g_MenuInventoryCountFormat[MENU_INVENTORY_COUNT_FORMAT_SIZE];
/* D_801E5668 */
extern SpriteRunPart    g_MenuListTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
/* D_801E5674 */
extern SpriteRunPart    g_MenuListTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart    g_MenuExperienceSprites[MENU_EXPERIENCE_SPRITE_COUNT];
extern u8               g_MenuLabelAgility[MENU_SHORT_LABEL_SIZE];
/* D_801E5834 */
extern u8               g_MenuEquipRowIcons[MENU_EQUIP_SLOT_ICON_BYTES];
/* D_801E583C */
extern u8               g_MenuLabelEquip[MENU_MEDIUM_LABEL_SIZE];
/* D_801E5844 */
extern u8               g_MenuLabelExp[MENU_SHORT_LABEL_SIZE];
/* D_801E5848 */
extern u8               g_MenuLabelNext[MENU_MEDIUM_LABEL_SIZE];
extern u8               g_MenuPortraitAtlas[MENU_PORTRAIT_ATLAS_BYTES];
/* D_801E5880 */
extern u8               g_MenuStatLabels[MENU_STAT_LABELS_BYTES];
extern u8               g_MenuCaptionIcon[MENU_SHORT_LABEL_SIZE];
extern u8               g_MenuClockColon[MENU_SHORT_LABEL_SIZE];
extern u8*              g_MenuCommandLabels[MENU_COMMAND_LABEL_COUNT];
extern u8               g_MenuCommandRows[MENU_COMMAND_ROW_COUNT][MENU_COMMAND_ROW_BYTES];
/* D_801E5B7C */
extern u8*              g_MenuAbilityListNames[MENU_ABILITY_LIST_COUNT];

typedef struct PartySwapCell {
    u16 x;
    u16 y;
    u8  compact;
    u8  pad_05;
} PartySwapCell;

/* D_801E5BC8 */
extern PartySwapCell g_PartySwapCells[PARTY_SLOT_COUNT][SHOP_PARTY_SWAP_SIDE_COUNT];
/* D_801E5BEC */
extern Callback      g_PartySwapSubStepHandlers[PARTY_SWAP_STEP_COUNT];
/* D_801E5BFC */
extern Callback      g_PartySwapOpenStepHandlers[PARTY_SWAP_SUB0_COUNT];
/* D_801E5C08 */
extern Callback      g_PartySwapReplaceStepHandlers[PARTY_SWAP_SUB3_COUNT];

typedef VECTOR BoatPartyPos;

extern BoatPartyPos  g_ShopBoatPartyPositions[PARTY_SLOT_COUNT];
extern Pos2          g_ShopFacingSteps[FACING_COUNT];
/* D_801E5C68 */
extern u8            g_ShopStatusLabelPoison[MENU_MEDIUM_LABEL_SIZE];
/* D_801E5C70 */
extern u8            g_ShopStatusLabelConfusion[MENU_MEDIUM_LABEL_SIZE];
extern SpriteRunPart g_ShopLine1Run[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_ShopLine2Run[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_ShopLine1FlagRun[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_ShopLine3Run[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_ShopLine3FlagRun[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_ShopSkillInkCaptionLeft[SHOP_SKILL_INK_CAPTION_SIDE_PARTS];
extern SpriteRunPart g_ShopSkillInkCaptionMiddle[SHOP_SKILL_INK_CAPTION_MID_PARTS];
extern SpriteRunPart g_ShopSkillInkCaptionRight[SHOP_SKILL_INK_CAPTION_SIDE_PARTS];
/* D_801E5CE8 */
extern Callback      g_SkillInkSubStepHandlers[SKILL_INK_STEP_COUNT];
/* D_801E5CFC */
extern Callback      g_SkillInkSub2StepHandlers[SKILL_INK_SUB2_COUNT];
/* D_801E5D10 */
extern Callback      g_SkillInkSub3StepHandlers[SKILL_INK_SUB3_COUNT];
/* D_801E5D1C */
extern u8            g_SkillInkNoteTitle[MENU_MEDIUM_LABEL_SIZE];
/* D_801E5D2C */
extern Callback      g_AbilityStockCommands[SHOP_ABILITY_STOCK_CMD_COUNT];
/* D_801E5D38 */
extern u8            g_SkillInkCountLabel[SHOP_SKILL_INK_COUNT_LABEL_SIZE];
/* D_801E5D3C */
extern Callback      g_ShopStep9SubStepHandlers[SHOP_STEP9_COUNT];
/* D_801E5D48 */
extern Callback      g_ShopStep9Sub0StepHandlers[SHOP_STEP9_SUB0_COUNT];
/* D_801E5D50 */
extern Callback      g_ShopStep9Sub1StepHandlers[SHOP_STEP9_SUB1_COUNT];
/* D_801E5D5C */
extern Callback      g_ShopStep9Sub2StepHandlers[SHOP_STEP9_SUB2_COUNT];
/* D_801E5D68 */
extern Callback      g_ShopPanelModeHandlers[SHOP_MODE_COUNT];
extern Callback      g_ShopMessageStepHandlers[SHOP_PANEL0_STATE_COUNT];
/* D_801E5DC0 */
extern Callback      g_ShopCommandsStepHandlers[SHOP_PANEL2_STATE_COUNT];
/* D_801E5DCC */
extern Callback      g_ShopZennyStepHandlers[SHOP_PANEL1_STATE_COUNT];
/* D_801E5DD8 */
extern u16           g_ShopCursorFrameWidths[SHOP_CURSOR_FRAME_WIDTH_COUNT];
/* D_801E5DDC */
extern Callback      g_ShopEquipStatStepHandlers[SHOP_PANEL5_STATE_COUNT];
/* D_801E5DF0 */
extern Callback      g_ShopEquipmentStepHandlers[SHOP_PANEL6_STATE_COUNT];
/* D_801E5DFC */
extern Callback      g_ShopItemsStepHandlers[SHOP_PANEL7_STATE_COUNT];
/* D_801E5E0C */
extern u8            g_ShopBuyListItemIcons[SHOP_ITEM_ICON_BYTES];
/* D_801E5E1C */
extern u8            g_ShopBuyCountItemIcons[SHOP_ITEM_ICON_BYTES];
/* D_801E5E2C */
extern Callback      g_ShopInventoryStepHandlers[SHOP_PANEL9_STATE_COUNT];
/* D_801E5E38 */
extern u8            g_ShopSellCountItemIcons[SHOP_ITEM_ICON_BYTES];
/* D_801E5E48 */
extern Callback      g_ShopAbilityStockStepHandlers[SHOP_PANEL11_STATE_COUNT];
/* D_801E5E5C */
extern Callback      g_ShopSkillListStepHandlers[SHOP_PANEL12_STATE_COUNT];
/* D_801E5E70 */
extern Callback      g_ShopCharacterStepHandlers[SHOP_PANEL13_STATE_COUNT];
extern SpriteRunPart g_MenuSortWindowHeader[MENU_SORT_HEADER_PART_COUNT];
extern SpriteRunPart g_MenuSortRowFrame[MENU_SORT_ROW_FRAME_PART_COUNT];
extern SpriteRunPart g_MenuSortWindowFooter[MENU_SORT_FOOTER_PART_COUNT];
/* D_801E5EFC */
extern uptr          g_ShopSortOptionLabels[SHOP_SORT_OPTION_COUNT];

#define SHOP_SORT_LABEL_MAX 7

typedef struct ShopSortLabels {
    u8 count;
    u8 indices[SHOP_SORT_LABEL_MAX];
} ShopSortLabels;

/* D_801E5F0C */
extern ShopSortLabels     g_ShopSortLabels;
/* D_801E5F14 */
extern Callback           g_ShopPanel15StepHandlers[SHOP_PANEL15_STATE_COUNT];
/* D_801E5F24 */
extern Callback           g_ShopCueStepHandlers[SHOP_PANEL16_STATE_COUNT];
/* D_801E5F30 */
extern Callback           g_ShopPanel17StepHandlers[SHOP_PANEL17_STATE_COUNT];
/* D_801E5F3C */
extern Callback           g_ShopSkillInkCountStepHandlers[SHOP_PANEL18_STATE_COUNT];
extern SpriteRunPart      g_ShopMasterLine1Run[SHOP_MASTER_LINE_PART_COUNT];
extern SpriteRunPart      g_ShopMasterLine2Run[SHOP_MASTER_LINE_PART_COUNT];
/* D_801E5F60 */
extern char               g_ShopMasterListTitle[SHOP_MASTER_LIST_TITLE_SIZE];
/* D_801E5F68 */
extern u32                g_ShopMasterClearedGlyph;
/* D_801E5FC0 */
extern u8*                g_ShopMasterSkillLists[MASTER_COUNT];
extern MenuPortraitSprite g_ShopPortraitAtlas[SHOP_PORTRAIT_ATLAS_COUNT];
extern u8                 D_801E603C;
/* D_801E6040 */
extern u8                 g_ShopCommandCursor;
/* D_801E6044 */
extern s8                 g_ShopStockIndex;
/* D_801E6048 */
extern u8                 g_ShopItemCategory;
/* D_801E604C */
extern u8                 g_ShopItemId;
/* D_801E6050 */
extern u8                 g_ShopItemCount;
/* D_801E6054 */
extern u8                 g_ShopAccessorySlotCursor;
/* D_801E6058 */
extern u8                 g_ShopHasEquipment;
/* D_801E605C */
extern s32                g_ShopItemCountMax;
/* D_801E6060 */
extern s32                g_ShopItemPrice;
/* D_801E6064 */
extern u16                g_ShopPricePercent;
/* D_801E606C */
extern u8                 g_ShopSellOnlyMode;
extern u8                 D_801E607C;
/* D_801E6080 */
extern u8                 g_SaveSlotsExitFlag;
/* D_801E6088 */
extern u8                 g_SaveCardFirstPort;
/* D_801E608C */
extern u8                 g_SaveCardSecondPort;
/* D_801E6094 */
extern u8                 g_SaveNextState;
/* D_801E60EC */
extern u8                 g_SavePromptMessage;
/* D_801E60F0 */
extern u8                 g_SaveSlotCursor;
extern u8                 g_InnCancelled;
/* D_801E60F8 */
extern u8                 g_SaveCardPortMask;
/* D_801E60FC */
extern u8                 g_SaveCardFreeBlocks;
/* D_801E6100 */
extern s16                g_CampPausedSeqTracks[CAMP_PAUSED_SEQ_TRACK_COUNT];
/* D_801E6108 */
extern u8                 g_SaveSlotDisplayNumber;
/* D_801E610C */
extern u8                 g_SaveFileCount;
/* D_801E6110 */
extern u8                 g_SaveCompleted;
extern u8                 g_PartyStandby[SHOP_PARTY_STANDBY_COUNT];
/* D_801E6248 */
extern PartySwapSlotFlags g_PartySwapSlotFlags[SHOP_PARTY_SWAP_SLOT_FLAG_COUNT];
extern u8                 g_PartySwapStandbyCount;
extern u8                 g_PartySwapLockedCharacter;
extern u8                 g_SkillInkMemberCount;
extern u8                 g_SkillInkMemberIndex;
extern volatile u8        g_SkillInkCommandCursor;
extern u8                 g_SkillInkMemberIds[SHOP_SKILL_INK_MEMBER_SLOTS];

void Menu_DrawFormationPreview(u16 x, u16 y, u8 index, u8 blink, s32 angle);
/* func_801AF494 */
/* func_801AF930 */
void UI_ListDrawAbilityRow(s32 x, s32 y, u8 shade, u8 element, u8* name, u8 cost, u8 flags);
/* func_801D0EDC */
void Menu_SelectScreen(void);
/* func_801D1000 */
void Menu_ScreenStep1(void);
/* func_801D10E4 */
void Shop_RunScreen(void);
/* func_801D1120 */
void Shop_RunOpen(void);
/* func_801D115C */
void Shop_OpenSlideIn(void);
/* func_801D1254 */
void Shop_OpenWait(void);
/* func_801D12C0 */
void Shop_RunCommandChoice(void);
/* func_801D12FC */
void Shop_SelectBuyOrSell(void);
/* func_801D14B0 */
void Shop_RunBuy(void);
/* func_801D14EC */
void Shop_BuyOpen(void);
/* func_801D163C */
void Shop_BuyChooseItem(void);
/* func_801D1A90 */
void Shop_BuyChooseCount(void);
/* func_801D1D60 */
void Shop_BuyConfirm(void);
/* func_801D1F74 */
void Shop_BuyAskEquip(void);
/* func_801D20D0 */
void Shop_BuyChooseMember(void);
/* func_801D23E4 */
void Shop_BuyEquip(void);
/* func_801D26A8 */
void Shop_BuyEquipMessage(void);
/* func_801D27EC */
void Shop_RunSell(void);
/* func_801D2828 */
void Shop_SellOpen(void);
/* func_801D28D0 */
void Shop_SellChooseItem(void);
/* func_801D2D64 */
void Shop_SellChooseCount(void);
/* func_801D3014 */
void Shop_SellConfirm(void);
/* func_801D3280 */
void Shop_SellEnd(void);
/* func_801D32C0 */
void Shop_WaitClose(void);
/* func_801D334C */
void Shop_SellOnlyOpen(void);
/* func_801D349C */
void Shop_SellOnlySlideIn(void);
/* func_801D34F0 */
void Shop_RunSellOnlySell(void);
/* func_801D352C */
void Shop_SellOnlyClose(void);
s32  Shop_ApplyPercent(s32 value, s32 percent);
u32  Shop_GetSellPrice(ItemCategory category, s32 item_id, s32 antique_shop);
/* func_801D39BC */
void Menu_UpdateInn(void);
/* func_801D39F8 */
void Menu_InnOpen(void);
/* func_801D3AA8 */
void Menu_UpdateInnMenu(void);
/* func_801D3AE4 */
void Menu_InnMenuHeaderIn(void);
/* func_801D3B98 */
void Menu_InnMenuAskStay(void);
/* func_801D3C9C */
void Menu_InnMenuChoiceIn(void);
/* func_801D3D84 */
void Menu_InnMenuChooseStay(void);
/* func_801D3FD4 */
void Menu_InnMenuNoMoney(void);
/* func_801D408C */
void Menu_InnMenuChoiceOut(void);
/* func_801D41B0 */
void Menu_UpdateInnRest(void);
/* func_801D41EC */
void Menu_InnRestFadeOut(void);
/* func_801D430C */
void Menu_InnRestWaitFade(void);
/* func_801D43A4 */
void Menu_InnRestPlayJingle(void);
/* func_801D43F0 */
void Menu_InnRestWaitJingle(void);
/* func_801D446C */
void Menu_InnRestAskSave(void);
/* func_801D456C */
void Menu_InnRestWaitSaveAnswer(void);
/* func_801D4614 */
void Menu_InnRestEnd(void);
void SAVE_DispatchState(void);
/* func_801D46E0 */
void Menu_SaveBegin(void);
/* func_801D472C */
void Menu_SaveWaitCardCheck(void);
/* func_801D47AC */
void Menu_SaveCheckCards(void);
/* func_801D4970 */
void Menu_SavePortTabsIn(void);
/* func_801D4A3C */
void Menu_SaveChoosePort(void);
/* func_801D4BBC */
void Menu_SaveScanPort(void);
/* func_801D4CF0 */
void Menu_SavePortTabsOut(void);
/* func_801D4DB4 */
void Menu_SaveSlotsIn(void);
/* func_801D4E74 */
void Menu_SaveChooseSlot(void);
/* func_801D50C0 */
void Menu_SaveConfirmOverwrite(void);
/* func_801D51B8 */
void Menu_SaveOverwriteSlot(void);
/* func_801D5390 */
void Menu_SaveSlotsOut(void);
/* func_801D543C */
void Menu_SaveReportResult(void);
/* func_801D5790 */
void Menu_SaveConfirmCreate(void);
/* func_801D5894 */
void Menu_SaveCreateSlot(void);
/* func_801D5AD0 */
void Menu_SaveAskFormat(void);
/* func_801D5BB0 */
void Menu_SaveConfirmFormat(void);
/* func_801D5CB0 */
void Menu_SaveFormatCard(void);
/* func_801D5D98 */
void Menu_SaveAskNext(void);
/* func_801D5E88 */
void Menu_SaveWaitMessage(void);
/* func_801D6018 */
void Menu_SaveWaitAnswer(void);
/* func_801D60B0 */
void Menu_InnClose(void);
/* func_801D6184 */
void Shop_UpdateCampRest(void);
/* func_801D61C0 */
void Shop_CampRestPauseMusic(void);
/* func_801D62DC */
void Shop_CampRestRestoreArea(void);
/* func_801D65A0 */
void Shop_CampRestPlayJingle(void);
/* func_801D65EC */
void Shop_CampRestWaitJingle(void);
/* func_801D6668 */
void Shop_CampRestWaitFade(void);
/* func_801D66AC */
void Shop_CampRestDone(void);
/* func_801D66C8 */
void Shop_CampRestWaitMessage(void);
void Shop_RestoreParty(s32 reset_slots);
void SAVE_BuildSlotImage(void);
void Menu_SaveCopySlotRow(u8 slot_index, u8* source_record);
void Menu_InnDrawChoiceWindow(s32 strip_x, s32 strip_y);
void Shop_ClearScreenTile(void);
/* func_801D6F00 */
void SAVE_ScanCardSlots(void);
/* Menu_ClearSaveSlots */
void Menu_ClearSaveSlots(void);
/* func_801D7344 */
void Menu_UpdateInoculation(void);
/* func_801D7380 */
void Menu_InoculationSlideIn(void);
/* func_801D7444 */
void Menu_InoculationChooseMember(void);
/* func_801D76B8 */
void Menu_InoculationChooseType(void);
/* func_801D7960 */
void Menu_InoculationConfirm(void);
/* func_801D7AE4 */
void Menu_InoculationSlideOut(void);
/* func_801D7B74 */
void Menu_InoculationDoneMessage(void);
/* func_801D7CC8 */
void Menu_InoculationQuitMessage(void);
/* func_801D7D48 */
void Menu_InoculationRefuseMessage(void);
void Menu_DrawCharacterWindow(s32 px, s32 py, u8 character_index, s32 shaded, s32 unused);
void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index);
void Menu_DrawEquipmentPanel(s16 x, s16 y, u8 record_index);
void Menu_DrawPortrait(s32 sprite_x, s32 sprite_y, s32 atlas_index, s32 shade_mode);
void Menu_DrawCharacterPortrait(u16 sprite_x, u16 sprite_y, u8 atlas_index, u8 shade_mode);
void Menu_DrawIcon(u16 sprite_x, u16 sprite_y, u8 icon_column, u8 shade_mode);
/* func_801DA120 */
void Menu_DrawPanelIcon(u16 icon_x, u16 icon_y, s32 icon_u, s32 icon_v, u16 icon_clut, u8 icon_shade);
void Menu_DrawPlayTimeWindow(u16 panel_x, u16 panel_y);
void Menu_DrawCommandRow(s16 x, s16 y, u8 row, u8 selected, s32 unused);
u16  Item_GetPrice(ItemCategory category, s32 item_id);
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
void Menu_DrawEquipStatWindow(u16 x, u16 y, u8 character_index, u8 item_type, u8 item_id);
void Menu_DrawWindowFrame(s16 x, s16 y, u8 width, u8 height);
/* func_801DC6FC */
void Menu_DrawInventoryWindow(MenuPanelTask* task);
void SAVE_DrawSlot(u8 index, s32 left, s32 top, SaveSlotRow* slot);
void SAVE_DrawPortTabs(s16 x, s16 y, u32 tab_flags, u8 port, u8 variant);
/* func_801DE188 */
void Menu_UpdatePartySwap(void);
void Menu_StartFadeIn(void);
/* func_801DF978 */
void Menu_UpdateSkillInk(void);
/* func_801DF9B4 */
void Menu_SkillInkOpen(void);
/* func_801DF9EC */
void Menu_SkillInkChooseCommand(void);
/* func_801DFDB8 */
void Menu_UpdateSkillInkSub2(void);
/* func_801DFDF4 */
void Menu_SkillInkSub2Step0(void);
/* func_801E0028 */
void Menu_SkillInkSub2Step1(void);
/* func_801E006C */
void Menu_SkillInkSub2Step2(void);
/* func_801E032C */
void Menu_SkillInkSub2Step3(void);
/* func_801E05E0 */
void Menu_SkillInkSub2Step4(void);
/* func_801E092C */
void Menu_UpdateSkillInkSub3(void);
/* func_801E0968 */
void Menu_SkillInkSub3Step0(void);
/* func_801E09F4 */
void Menu_SkillInkSub3Step1(void);
/* func_801E0BAC */
void Menu_SkillInkSub3Step2(void);
/* func_801E0F28 */
void Menu_SkillInkWaitClose(void);
/* func_801E112C */
void Shop_DrawAbilityStock(MenuPanelTask* task);
/* func_801E1710 */
void Shop_DrawSkillList(MenuPanelTask* task);
/* func_801E1B80 */
void Menu_UpdateAbilityStockSort(s32 cursor_row);
/* func_801E1BCC */
void Menu_PackAbilityStock(void);
/* func_801E1C88 */
void Menu_SortAbilityStockByCostDescending(void);
/* func_801E1D84 */
void Menu_SortAbilityStockByCostAscending(void);
/* func_801E1E80 */
void Shop_DrawSkillInkCount(s16 panel_x, s16 panel_y);
/* func_801E200C */
void Shop_UpdateStep9(void);
/* func_801E2048 */
void Shop_UpdateStep9Sub0(void);
/* func_801E2084 */
void Shop_Step9Sub0Step0(void);
/* func_801E20CC */
void Shop_Step9Sub0Step1(void);
/* func_801E2114 */
void Shop_UpdateStep9Sub1(void);
/* func_801E2150 */
void Shop_Step9Sub1Step0(void);
/* func_801E2474 */
void Shop_Step9Sub1Step1(void);
/* func_801E254C */
void Shop_Step9Sub1Step2(void);
/* func_801E2590 */
void Shop_UpdateStep9Sub2(void);
/* func_801E25CC */
void Shop_Step9Sub2Step0(void);
/* func_801E2610 */
void Shop_Step9Sub2Step1(void);
/* func_801E262C */
void Shop_Step9Sub2Step2(void);
void Menu_IdleStep(void);
/* func_801E2808 */
void Menu_MessagePanel(void);
/* func_801E2948 */
void Shop_MessagePanelSlideOut(void);
/* func_801E2988 */
void Shop_MessagePanelSlideIn(void);
/* func_801E29C8 */
void Menu_CommandsPanel(void);
/* func_801E2A30 */
void Shop_CommandsPanelSlideOut(void);
/* func_801E2A70 */
void Menu_AdvancePanelY(void);
/* func_801E2AB0 */
void Menu_ZennyPanel(void);
/* func_801E2B14 */
void Shop_ZennyPanelSlideOut(void);
/* func_801E2B54 */
void Shop_ZennyPanelAdvanceY(void);
/* func_801E2BC4 */
void Menu_CursorFramePanel(void);
/* func_801E2C18 */
void Menu_EquipStatPanel(void);
/* func_801E2C9C */
void Shop_EquipStatPanelRetreatX(void);
/* func_801E2CDC */
void Shop_EquipStatPanelSlideRight(void);
/* func_801E2D1C */
void Shop_EquipStatPanelSlideUp(void);
/* func_801E2D5C */
void Shop_EquipStatPanelSlideToMember(void);
/* func_801E2DB4 */
void Menu_EquipmentPanel(void);
/* func_801E2E30 */
void Menu_RetreatPanelX(void);
/* func_801E2E70 */
void Shop_EquipmentPanelSlideRight(void);
/* func_801E2EB0 */
void Menu_ItemsPanel(void);
/* func_801E31C4 */
void Shop_ItemsPanelSlideOut(void);
/* func_801E3204 */
void Shop_ItemsPanelSlideLeft(void);
/* func_801E3244 */
void Shop_ItemsPanelSlideLeft2(void);
/* func_801E36F8 */
void Shop_PanelMode8(void);
/* func_801E3720 */
void Menu_InventoryPanel(void);
/* func_801E3774 */
void Shop_InventoryPanelSlideOut(void);
/* func_801E37B4 */
void Shop_InventoryPanelSlideLeft(void);
/* func_801E3B7C */
void Shop_PanelMode10(void);
/* func_801E3BA4 */
void Shop_AbilityStockPanel(void);
/* func_801E3BF8 */
void Shop_AbilityStockPanelSlideOut(void);
/* func_801E3C38 */
void Shop_AbilityStockPanelSlideLeft(void);
/* func_801E3C78 */
void Shop_AbilityStockPanelSlideRight(void);
/* func_801E3CB8 */
void UI_PanelSlideLeft(void);
/* func_801E3CF8 */
void Shop_SkillListPanel(void);
/* func_801E3D4C */
void Shop_SkillListPanelSlideOut(void);
/* func_801E3D8C */
void Shop_SkillListPanelSlideLeft(void);
/* func_801E3DCC */
void Shop_SkillListPanelSlideEdge(void);
/* func_801E3E0C */
void Shop_SkillListPanelSlideRight(void);
/* func_801E3E4C */
void Menu_CharacterPanel(void);
/* func_801E3EB4 */
void Shop_CharacterPanelRetreatX(void);
/* func_801E3EF4 */
void Shop_CharacterPanelSlideRight(void);
/* func_801E3F34 */
void Shop_PanelMode14(void);
/* func_801E4224 */
void Shop_PanelMode15(void);
/* func_801E4278 */
void Shop_Panel15Step1(void);
/* func_801E42B8 */
void Shop_Panel15SlideRight(void);
/* func_801E42F8 */
void Shop_Panel15SlideLeft(void);
/* func_801E4338 */
void Shop_CuePanel(void);
/* func_801E438C */
void Shop_CuePanelSlideOut(void);
/* func_801E43CC */
void Shop_CuePanelSlideLeft(void);
/* func_801E440C */
void Shop_PanelMode17(void);
/* func_801E4460 */
void Shop_Panel17SlideDown(void);
/* func_801E44A0 */
void Shop_Panel17Step2(void);
/* func_801E44E0 */
void Shop_SkillInkCountPanel(void);
/* func_801E4540 */
void Shop_SkillInkCountPanelSlideOut(void);
/* func_801E4580 */
void Shop_SkillInkCountPanelSlideLeft(void);
/* Returns the save probe's signed byte result; its caller tests it against -1. */
s8   SAVE_AccessFile(u8 port, char* name, s32 mode, s32 size, s32 offset);
/* func_801EF200 */
s32  SAVE_FormatCard(void);

/* func_80164EF8 */
void Char_PreviewEquipStats(s32 index, u8* patch, u8* flags, u16* values);

/* Decrement the countdown; on zero run the panel reset and latch g_MenuStep.step. */
static inline void Menu_TickCountdown(void) {
    volatile u8* p   = &g_MenuSelectValue;
    u8           val = *p - 1;

    *p = val;
    if (val == 0) {
        UI_PanelResetTasks();
        g_MenuStep.step = 1;
    }
}

/* Fill the screen with an opaque black 320x240 tile. */
static inline void Menu_ClearScreenTile(void) {
    TILE* prim = (TILE*)g_GfxPrimCursor;

    SetTile(prim);
    SetSemiTrans(prim, 0);
    prim->w = HOOK_VIEWPORT_WIDTH();
    setXY0(prim, HOOK_VIEWPORT_LEFT(), 0);
    prim->h = 240;
    setRGB0(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* Counts the cue counter down and steps the shop when it reaches zero. */
#define SHOP_TICK_COUNTDOWN_AND_STEP() \
    p   = &g_MenuSelectValue;          \
    val = *p - 1;                      \
    *p  = val;                         \
    if (val == 0) {                    \
        g_MenuPhaseState += 1;         \
    }

#endif
