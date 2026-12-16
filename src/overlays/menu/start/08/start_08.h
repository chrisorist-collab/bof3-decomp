#ifndef OVERLAY_ETC_START_08_H
#define OVERLAY_ETC_START_08_H

#include "shared/etc.h"
#include "platform/platform.h"
#include "overlays/menu/shared/menu_formats.h"

/* The commands of the skills screen. */
#define SKILLS_COMMAND_COUNT             4
#define NEW_GAME_ITEM_COUNT              8
#define NEW_GAME_VITAL_BYTES             16
#define NEW_GAME_PARTY_PAD_BYTES         3
#define NEW_GAME_EVENT_FLAG_BYTES        0x10
#define CAMP_STEP_COUNTER_SLOTS          1
#define MENU_CONFIG_ROW_COUNT            6
#define MENU_CONFIG_CAPTION_BYTES        21
#define MENU_CONFIG_LABEL_BYTES          12
#define MENU_CONFIG_SHORT_LABEL_BYTES    8
#define MENU_CONFIG_MED_COPY_BYTES       10
#define MENU_CONFIG_LONG_COPY_BYTES      11
#define MENU_CONFIG_SHORT_COPY_BYTES     6
#define MENU_CONFIG_AUTORUN_COPY_BYTES   8
#define MENU_CONFIG_GROUP_COUNT          8
#define MENU_CONFIG_LABEL_COUNT          17
#define MENU_CONFIG_STEP_COUNT           5
#define MENU_CONFIG_OPEN_STEP_COUNT      3
#define MENU_CONFIG_CLOSE_STEP_COUNT     2
#define MENU_CONFIG_BUTTON_ROW_COUNT     8
#define MENU_CONFIG_ROW_FLAG_COUNT       8
#define START_LABEL_TEXT_BYTES           6
#define NAME_ENTRY_PAGE_COUNT            3
#define NAME_ENTRY_GRID_ROWS             8
#define NAME_ENTRY_GRID_COLS             12
#define NAME_ENTRY_CMD_BYTES             5
#define NAME_ENTRY_CMD_LABEL_COUNT       7
#define NAME_ENTRY_CONTROLS_FRAME_PARTS  54
#define NAME_ENTRY_STEP_COUNT            4
#define START_PANEL_SLOT_COUNT           11
#define START_SKILL_WINDOW_BYTES         0x65
#define START_SKILL_LATCH_BYTES          0x49
#define SAVE_CARD_DIRECTORY_BYTES        0x168
#define SAVE_CARD_FILENAME_FORMAT_SIZE   24
#define MENU_SAVE_SLOT_TIME_FORMAT_SIZE  12
#define MENU_INVENTORY_COUNT_FORMAT_SIZE 8
#define CAMP_MENU_PANEL_COUNT            8
#define CAMP_MENU_ICON_COUNT             8
#define MENU_CAMP_STEP_COUNT             5
#define MENU_CAMP_CHOICE_STEP_COUNT      7
#define MENU_LOAD_GAME_STEP_COUNT        17
#define MENU_CAMP_MEMBER_FRAME_PARTS     54
#define MENU_START_MAIN_SUBSTEP_COUNT    3
#define MENU_ITEMS_SORT_STEP_COUNT       3
#define MENU_ITEM_SORT_STEP_COUNT        7
#define MENU_EQUIP_SUBSTEP_COUNT         9
#define START_EQUIP_COMMAND_COUNT        4
#define START_EQUIP_SLOT_CAT_BYTES       8
#define MENU_SKILLS_STEP_COUNT           10
#define MENU_SKILLS_SUBSTEP_COUNT        3
#define MENU_SKILLS_LIST_STEP_COUNT      5
#define MENU_SKILLS_SORT_COUNT           3
#define FORMATION_GRID_CELL_COUNT        9
#define MENU_PARTY_CHANGE_STEP_COUNT     3
#define MENU_START_STEP8_SUBSTEP_COUNT   4
#define MENU_CONFIG_SCREEN_SUBSTEP_COUNT 3
#define MENU_ABILITY_USE_COUNT           10
#define MENU_ITEM_USE_COUNT              34
#define SAVE_RECORD_TYPE_COMMAND_BYTES   92
#define MENU_START_CURSOR_FRAME_COUNT    4
#define MENU_SORT_LABEL_COUNT            11
#define MENU_SORT_LIST_COUNT             7
#define MENU_SORT_LIST_COLS              6
#define MENU_SORT_LONG_LABEL_BYTES       12
#define START_PARTY_ORDER_GROUP_COUNT    2
#define PARTY_CHANGE_RESERVE_COUNT       4
#define PARTY_CHANGE_SLOT_COUNT          4
#define PARTY_CHANGE_SIDE_COUNT          2
#define START_FOUND_GENE_BYTES           24
#define START_CHOICE_VALUE_COUNT         8
#define START_CHOICE_CURSOR_COUNT        12
#define SKILL_ORDER_GROUP_COUNT          4
#define SKILL_ORDER_CURSOR_COUNT         4
#define SKILL_ORDER_ITEM_COUNT           6
#define SKILL_ORDER_TYPE_COUNT           3
#define START_ITEM_SORT_ROW_BYTES        32
#define START_SKILL_SORT_ROW_BYTES       12
#define START_PANEL_ICON_SELECTOR_BYTES  24
#define MENU_PANEL_TAIL_BYTES            7
#define MENU_GENE_BAR_PART_COUNT         4
#define START_FAKE_ALIAS_SLOTS           1
#define START_ALIGN_PAD_BYTES            4

typedef s32 (*MenuAbilityCallback)(s32 caster_index, s32 target_index, s32 use_battle_record);
typedef s32 (*MenuItemCallback)(s32 save_slot, s32 record_value);

/* Panel slots of the start menu, by the role the modes assigned to them give. */
#define MENU_START_PANEL_DESCRIPTION  11 /* header bar with the selected entry's description */
#define MENU_START_PANEL_COMMANDS     12 /* command row */
#define MENU_START_PANEL_ITEMS        13 /* item list */
#define MENU_START_PANEL_CURSOR_FRAME 19 /* frame drawn around the cursor */
#define MENU_START_PANEL_CURSOR       21 /* pointing-hand cursor */

/* Panel modes of the start menu; the member stays u8. */
typedef enum MenuStartMode {
    MENU_START_MODE_CHARACTER     = 0,
    MENU_START_MODE_ZENNY         = 1,
    MENU_START_MODE_PLAY_TIME     = 2,
    MENU_START_MODE_CAMP_ICONS    = 3,
    MENU_START_MODE_TITLE         = 4,
    MENU_START_MODE_STATS         = 5,
    MENU_START_MODE_EQUIPMENT     = 6,
    MENU_START_MODE_MESSAGE       = 9,
    MENU_START_MODE_CURSOR_FRAME  = 10,
    MENU_START_MODE_FORMATION     = 11,
    MENU_START_MODE_INVENTORY     = 12,
    MENU_START_MODE_COMMANDS      = 13,
    MENU_START_MODE_CURSOR        = 14,
    MENU_START_MODE_EQUIP_COMPARE = 16,
    MENU_START_MODE_ABILITIES     = 17,
} MenuStartMode;

/* Kept: tested as an inline, the member's local frame disappears and the bytes move; the do/while form moves bytes too. */
#define ETC_TICK_SCENE_TIMER()                  \
    Menu_DrawClutStrip(g_SaveData.window_clut); \
    timer  = &g_MenuSelectValue;                \
    count  = *timer - 1;                        \
    *timer = count;                             \
    if (count == 0) {                           \
        g_MenuPhaseSubStep += 1;                \
    }

/* Kept: as an inline the limit is an argument used after the branch and the store moves (tested; bytes differ in the member). */
#define MENU_CLAMP_PANEL(limit)                            \
    do {                                                   \
        MenuPanelTask* panel;                              \
        u16            next;                               \
                                                           \
        panel         = g_UIPanelCurrent;                  \
        next          = panel->pos.vx + MENU_PANEL_STEP_X; \
        panel->pos.vx = next;                              \
        if ((s16)next >= 17) {                             \
            panel->pos.vx = (limit);                       \
            panel->state  = 0;                             \
        }                                                  \
    } while (0)

typedef struct NewGameStart {
    u32 entry_x;                                   /* 0x00 */
    u32 entry_y;                                   /* 0x04 */
    u16 area;                                      /* 0x08 */
    u8  facing;                                    /* 0x0A */
    u8  party[PARTY_SLOT_COUNT];                   /* 0x0B */
    u8  party_flags[LEVEL_GROWTH_CHARACTER_COUNT]; /* 0x0E */
    u8  pad_15[NEW_GAME_PARTY_PAD_BYTES];          /* 0x15 */
    u32 exp[LEVEL_GROWTH_CHARACTER_COUNT];         /* 0x18 */
    u32 zenny;                                     /* 0x34 */
    u16 items[NEW_GAME_ITEM_COUNT];                /* 0x38 */
    u8  vitals[NEW_GAME_VITAL_BYTES];              /* 0x48 */
    u32 found_genes;                               /* 0x58 */
} NewGameStart;

ASSERT_OFFSET(NewGameStart, entry_x, 0x00);
ASSERT_OFFSET(NewGameStart, entry_y, 0x04);
ASSERT_OFFSET(NewGameStart, area, 0x08);
ASSERT_OFFSET(NewGameStart, facing, 0x0A);
ASSERT_OFFSET(NewGameStart, party, 0x0B);
ASSERT_OFFSET(NewGameStart, party_flags, 0x0E);
ASSERT_OFFSET(NewGameStart, exp, 0x18);
ASSERT_OFFSET(NewGameStart, zenny, 0x34);
ASSERT_OFFSET(NewGameStart, items, 0x38);
ASSERT_OFFSET(NewGameStart, vitals, 0x48);
ASSERT_OFFSET(NewGameStart, found_genes, 0x58);
ASSERT_SIZE(NewGameStart, 0x5C);
FAKE_ALIAS_DECL(u8 g_PartyStage[PARTY_SLOT_COUNT]);
FAKE_ALIAS_DECL(u8 g_CharSlotView[CHAR_ID_SLOT_COUNT]);
extern u8 D_80181B17;
extern u8 D_80181B18;

/* The new game's starting points and the tables its start menu copies. */
/* D_801EBA44 */
extern NewGameStart g_NewGamePresets[SCENARIO_COUNT];
/* D_801EC174 */
extern u8           g_NewGameScenarioFlagRows[SCENARIO_COUNT][SCENE_FLAG_ROW_BYTES];
/* D_801EC214 */
extern u8           g_NewGameEventFlags[SCENARIO_COUNT][NEW_GAME_EVENT_FLAG_BYTES];
FAKE_ALIAS_DECL(u8 D_801454FF);

/* The start overlay's step counter at 0x80143B92. Menu_CampInit takes its address before the increment (lui/addiu of the base, then lhu/shu through it), so that unit needs the one-element table view. */
typedef union CampMenuStepCounter {
    u16 value;
    u16 rows[CAMP_STEP_COUNTER_SLOTS];
} CampMenuStepCounter;

ASSERT_OFFSET(CampMenuStepCounter, rows, 0);
ASSERT_SIZE(CampMenuStepCounter, 2);

/* Byte-sized copy wrappers for the six config-menu row label strings (Msg Speed, Window Clr, Background, Sound, Autorun, Controller). */
typedef struct MenuConfigMediumLabel {
    u8 text[MENU_CONFIG_MED_COPY_BYTES]; /* 0x00 */
} MenuConfigMediumLabel;

ASSERT_SIZE(MenuConfigMediumLabel, 0x0A);

typedef struct MenuConfigLongLabel {
    u8 text[MENU_CONFIG_LONG_COPY_BYTES]; /* 0x00 */
} MenuConfigLongLabel;

ASSERT_SIZE(MenuConfigLongLabel, 0x0B);

typedef struct MenuConfigShortLabel {
    u8 text[MENU_CONFIG_SHORT_COPY_BYTES]; /* 0x00 */
} MenuConfigShortLabel;

ASSERT_SIZE(MenuConfigShortLabel, 0x06);

typedef struct MenuConfigAutorunLabel {
    u8 text[MENU_CONFIG_AUTORUN_COPY_BYTES]; /* 0x00 */
} MenuConfigAutorunLabel;

ASSERT_SIZE(MenuConfigAutorunLabel, 0x08);

/* D_801D0DE0 */
extern char g_ConfigLabelMsgSpeed[MENU_CONFIG_LABEL_BYTES];
/* D_801D0DEC */
extern char g_ConfigLabelWindowClr[MENU_CONFIG_LABEL_BYTES];
/* D_801D0DF8 */
extern char g_ConfigLabelBackground[MENU_CONFIG_LABEL_BYTES];
/* D_801D0E04 */
extern char g_ConfigLabelSound[MENU_CONFIG_SHORT_LABEL_BYTES];
/* D_801D0E0C */
extern char g_ConfigLabelAutorun[MENU_CONFIG_SHORT_LABEL_BYTES];
/* D_801D0E14 */
extern char g_ConfigLabelPad[MENU_CONFIG_LABEL_BYTES];
/* D_801D0E20 */
extern u8   g_ConfigButtonRows[MENU_CONFIG_BUTTON_ROW_COUNT];
/* D_801D0E28 */
extern char g_ConfigCaptionRows[MENU_CONFIG_ROW_COUNT][MENU_CONFIG_CAPTION_BYTES];
/* D_801D0EA8 */
extern u8   g_ConfigRowFlags[MENU_CONFIG_ROW_FLAG_COUNT];

typedef struct Start08Rotation {
    u16 x;
    u16 y;
    s32 frame_size;
} Start08Rotation;

ASSERT_SIZE(Start08Rotation, 0x8);

/* D_801EC4D0 */
extern Start08Rotation g_FormationGridCells[FORMATION_GRID_CELL_COUNT];

/* One 8-byte label row: glyph count, signed x nudge (read through (s8)), then the text. */
typedef struct StartLabel {
    u8 length;
    u8 offset_x;
    u8 text[START_LABEL_TEXT_BYTES];
} StartLabel;

ASSERT_SIZE(StartLabel, 0x8);

extern StartLabel g_MenuConfigLabels[MENU_CONFIG_LABEL_COUNT];

/* The command cells of the name entry grid, beside the letter cells (0 is an empty cell). */
typedef enum NameEntryCommand {
    NAME_ENTRY_NEXT  = 1,
    NAME_ENTRY_BACK  = 2,
    NAME_ENTRY_QUIT  = 3,
    NAME_ENTRY_START = 4,
} NameEntryCommand;

/* The four command labels of the grid ("Next", "Back", "Quit", "Start"), five characters each. */
typedef struct NameEntryLabels {
    u8 next[NAME_ENTRY_CMD_BYTES];
    u8 back[NAME_ENTRY_CMD_BYTES];
    u8 quit[NAME_ENTRY_CMD_BYTES];
    u8 start[NAME_ENTRY_CMD_BYTES];
} NameEntryLabels;

ASSERT_SIZE(NameEntryLabels, 0x14);

FAKE_ALIAS_DECL(u16 D_80145594[START_FAKE_ALIAS_SLOTS]);

FAKE_ALIAS_DECL(u8 D_8014849B);
FAKE_ALIAS_DECL(s16 D_801484C0);
FAKE_ALIAS_DECL(s16 D_801484C2);
FAKE_ALIAS_DECL(s16 D_801484CC);
FAKE_ALIAS_DECL(s16 D_801484E4);
FAKE_ALIAS_DECL(s16 D_801484E6);
FAKE_ALIAS_DECL(u8 D_801484EB);
/* The start-menu panel: slot 13 of g_UIPanelTasks (0x80148504), the shared choice-list view. */
FAKE_ALIAS_DECL(u8* D_80148500);
extern u8 g_NameEntryGrid[NAME_ENTRY_PAGE_COUNT][NAME_ENTRY_GRID_ROWS]
                         [NAME_ENTRY_GRID_COLS]; /* name entry grid: pages of 8 rows by 12 cells */
FAKE_ALIAS_DECL(s16 D_80148508);                 /* signed scalar view of the panel's x */
FAKE_ALIAS_DECL(u8 D_8014850E);                  /* the panel's group */
FAKE_ALIAS_DECL(u8 D_80148510);                  /* the panel's group cursor */
extern s8 D_80148511;                            /* signed scalar view of the panel's drawn cursor */
FAKE_ALIAS_DECL(u8* D_80148524);
FAKE_ALIAS_DECL(u8 D_80148532);
FAKE_ALIAS_DECL(u8 D_80148533);
FAKE_ALIAS_DECL(s8 D_8014854C);
/* D_80148570: the battle choice panel record, also the skill-order work area. */
#define START_SKILL_PANEL_BYTES ((u8*)&g_BattleChoicePanel)
FAKE_ALIAS_DECL(s16 D_80148576);
FAKE_ALIAS_DECL(u8 D_801485E7);
/* Slots 11 to 21 of g_UIPanelTasks under a symbol of their own: the start menu steps through them from one pointer; a g_UIPanelTasks view would share the base of the slot stores. */
FAKE_ALIAS_DECL(MenuPanelTask g_StartPanels[START_PANEL_SLOT_COUNT]);
FAKE_ALIAS_DECL(u8 g_StartSkillWindow[START_SKILL_WINDOW_BYTES]);
FAKE_ALIAS_DECL(u8 g_StartSkillLatch[START_SKILL_LATCH_BYTES]);
#ifdef FAKE_DECL_START08_TIMER_VOLATILE
FAKE_ALIAS_DECL(volatile u8 g_MenuSelectValue);
#else
FAKE_ALIAS_DECL(u8 g_MenuSelectValue);
#endif
/* The save/card probe's result word; the start rows read its low byte with LOBU, and etc/start/09 and etc/shop/00 test and store the whole word. */
/* D_8018E990 */
extern u8   g_SaveCardDirectory[SAVE_CARD_DIRECTORY_BYTES];
/* D_801D0C74 */
extern char g_SaveSlotLevelFormat[MENU_FORMAT_SHORT_SIZE];
extern char g_SaveSlotTimeFormat[MENU_SAVE_SLOT_TIME_FORMAT_SIZE];
extern char g_SaveSlotTimeColon[MENU_FORMAT_SHORT_SIZE];
extern char g_SaveFileNameFormat[SAVE_CARD_FILENAME_FORMAT_SIZE];

/* D_801D0F14 */
enum {
    SAVE_SCAN_PATTERN_SIZE       = 4,
    START_LEVEL_FORMAT_SIZE      = 4,
    START_RATIO_FORMAT_SIZE      = 8,
    MENU_CONFIG_BUTTON_SLOTS     = 6,
    START_PANEL_ICON_VALUE_COUNT = 12,
    MENU_BACKDROP_SPRITE_COUNT   = 4
};

typedef struct MenuBackdropSprite {
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    u16 clut;
} MenuBackdropSprite;

ASSERT_SIZE(MenuBackdropSprite, 0x0A);

/* D_801D0F14 */
extern char g_SaveScanPattern[SAVE_SCAN_PATTERN_SIZE];
/* D_801D0F18 */
extern char g_StartLevelFormat[START_LEVEL_FORMAT_SIZE];
/* D_801D0F1C */
extern char g_StartRatioCurrentFormat[START_RATIO_FORMAT_SIZE];
/* D_801D0F24 */
extern char g_StartRatioMaxFormat[START_RATIO_FORMAT_SIZE];

/* The party records the New Game screen starts from. */
typedef struct WillpowerCurve {
    u8 level_divisor;
    u8 base;
} WillpowerCurve;

ASSERT_SIZE(WillpowerCurve, 0x2);

extern Character      g_NewGameCharacters[CHAR_INDEX_COUNT];
extern WillpowerCurve g_NewGameWillpowerCurves[CHAR_INDEX_COUNT];
extern u8             s_CampMenuPanelIds[CAMP_MENU_PANEL_COUNT];

/* The rows of g_MenuStartStepHandlers, the steps of the start menu g_MenuStep.step selects; each is named for its handler. */
typedef enum MenuStartStep {
    MENU_START_STEP_INIT   = 0, /* Menu_StartInit */
    MENU_START_STEP_MAIN   = 1, /* Menu_RunStartMain */
    MENU_START_STEP_ITEMS  = 2, /* Menu_UpdateItems */
    MENU_START_STEP_SKILLS = 3, /* Menu_UpdateSkills */
    MENU_START_STEP_EQUIP  = 4, /* Menu_UpdateEquip */
    MENU_START_STEP_PARTY  = 5, /* Menu_UpdatePartyScreen */
    MENU_START_STEP_STATS  = 6, /* Menu_RunStats */
    MENU_START_STEP_CONFIG = 7, /* Menu_UpdateConfig */
    MENU_START_STEP_8      = 8, /* Menu_StartStep8 */
} MenuStartStep;

/* Entries of the step handler tables. */
#define MENU_START_STEP_COUNT          9
#define MENU_START_STEP2_COUNT         11
#define MENU_PARTY_STEP_COUNT          6
#define MENU_FORMATION_STEP_COUNT      3
#define MENU_START_STEP6_COUNT         5

/* Entries of the panel handler tables. */
#define MENU_START_MODE_COUNT          21
#define MENU_START_PANEL0_STATE_COUNT  11
#define MENU_START_PANEL1_STATE_COUNT  3
#define MENU_START_PANEL2_STATE_COUNT  3
#define MENU_START_PANEL3_STATE_COUNT  3
#define MENU_START_PANEL4_STATE_COUNT  3
#define MENU_START_PANEL5_STATE_COUNT  7
#define MENU_START_PANEL6_STATE_COUNT  3
#define MENU_START_PANEL7_STATE_COUNT  3
#define MENU_START_PANEL8_STATE_COUNT  3
#define MENU_START_PANEL9_STATE_COUNT  3
#define MENU_START_PANEL11_STATE_COUNT 3
#define MENU_START_PANEL12_STATE_COUNT 5
#define MENU_START_PANEL13_STATE_COUNT 3
#define MENU_START_PANEL16_STATE_COUNT 5
#define MENU_START_PANEL17_STATE_COUNT 5
#define MENU_START_PANEL18_STATE_COUNT 5
#define MENU_START_PANEL19_STATE_COUNT 3
#define MENU_START_PANEL20_STATE_COUNT 3

/* D_801EC35C */
extern Callback            g_MenuStartStepHandlers[MENU_START_STEP_COUNT];
/* D_801EC380 */
extern Callback            g_MenuStartMainSubStepHandlers[MENU_START_MAIN_SUBSTEP_COUNT];
/* D_801EC38C */
extern u8                  g_CampMenuIconTypes[CAMP_MENU_ICON_COUNT];
/* D_801EC394 */
extern Callback            g_MenuStatsSubStepHandlers[MENU_START_STEP6_COUNT];
/* D_801EC3A8 */
extern Callback            g_MenuItemsSubStepHandlers[MENU_START_STEP2_COUNT];
/* D_801EC3D4 */
extern Callback            g_MenuItemsSortStepHandlers[MENU_ITEMS_SORT_STEP_COUNT];
/* D_801EC400 */
extern Callback            g_MenuItemSortStepHandlers[MENU_ITEM_SORT_STEP_COUNT];
/* D_801EC41C */
extern Callback            g_MenuEquipSubStepHandlers[MENU_EQUIP_SUBSTEP_COUNT];
/* D_801EC440 */
extern u16                 g_StartEquipCommandMessages[START_EQUIP_COMMAND_COUNT];
/* D_801EC448 */
extern u16                 g_StartEquipTargetMessages[START_EQUIP_COMMAND_COUNT];
/* D_801EC450 */
extern u16                 g_StartEquipCommandPanelFlags[START_EQUIP_COMMAND_COUNT];
extern u8                  s_EquipSlotCategories[START_EQUIP_SLOT_CAT_BYTES];
/* D_801EC460 */
extern Callback            g_MenuSkillsStepHandlers[MENU_SKILLS_STEP_COUNT];
extern Callback            g_MenuSkillsSubStepHandlers[MENU_SKILLS_SUBSTEP_COUNT];
/* D_801EC4B0 */
extern Callback            g_MenuSkillsListStepHandlers[MENU_SKILLS_LIST_STEP_COUNT];
extern Callback            g_MenuSkillsSortHandlers[MENU_SKILLS_SORT_COUNT];
/* D_801EC518 */
extern Callback            g_MenuPartySubStepHandlers[MENU_PARTY_STEP_COUNT];
/* D_801EC530 */
extern Callback            g_MenuFormationStepHandlers[MENU_FORMATION_STEP_COUNT];
/* D_801EC53C */
extern Callback            g_MenuPartyChangeStepHandlers[MENU_PARTY_CHANGE_STEP_COUNT];
/* D_801EC578 */
extern Callback            g_MenuStartStep8SubStepHandlers[MENU_START_STEP8_SUBSTEP_COUNT];
/* D_801EC58C */
extern Callback            g_MenuConfigScreenSubStepHandlers[MENU_CONFIG_SCREEN_SUBSTEP_COUNT];
extern char                g_MenuInventoryCountFormat[MENU_INVENTORY_COUNT_FORMAT_SIZE];
extern u8                  g_MenuPortraitAtlas[MENU_PORTRAIT_ATLAS_BYTES];
/* D_801ECCF8 */
extern Callback            g_MenuConfigOpenStepHandlers[MENU_CONFIG_OPEN_STEP_COUNT];
/* D_801ECD1C */
extern Callback            g_MenuConfigCloseStepHandlers[MENU_CONFIG_CLOSE_STEP_COUNT];
/* D_801ED100 */
extern u8                  g_NameEntryDraft[CHARACTER_NAME_LENGTH];
/* D_801ED105 */
extern u8                  g_NameEntryDimmed;
/* D_801ED11C */
extern Callback            g_MenuCampChoiceStepHandlers[MENU_CAMP_CHOICE_STEP_COUNT];
/* D_801ED138 */
extern Callback            g_MenuNameEntryStepHandlers[NAME_ENTRY_STEP_COUNT];
/* D_801ED148 */
extern Callback            g_MenuLoadGameStepHandlers[MENU_LOAD_GAME_STEP_COUNT];
/* D_801ED18C */
extern u8                  g_SaveLoadResetControls;
extern u8                  s_PanelIconSelectors[START_PANEL_ICON_SELECTOR_BYTES];
extern u8                  s_PanelIconValues[START_PANEL_ICON_VALUE_COUNT];
/* D_801ED1FC */
extern MenuBackdropSprite  g_MenuBackdropSprites[MENU_BACKDROP_SPRITE_COUNT];
/* D_801ED224 */
extern MenuAbilityCallback g_MenuAbilityUseHandlers[MENU_ABILITY_USE_COUNT];
/* D_801ED24C */
extern MenuItemCallback    g_MenuItemUseHandlers[MENU_ITEM_USE_COUNT];
extern u8                  g_SaveRecordTypeCommands[SAVE_RECORD_TYPE_COMMAND_BYTES];
/* D_801ED330 */
extern Callback            g_MenuStartPanelModeHandlers[MENU_START_MODE_COUNT];
/* D_801ED384 */
extern Callback            g_MenuStartCharacterStepHandlers[MENU_START_PANEL0_STATE_COUNT];
/* D_801ED3B0 */
extern Callback            g_MenuStartZennyStepHandlers[MENU_START_PANEL1_STATE_COUNT];
/* D_801ED3BC */
extern Callback            g_MenuStartPlayTimeStepHandlers[MENU_START_PANEL2_STATE_COUNT];
/* D_801ED3C8 */
extern Callback            g_MenuStartCampIconsStepHandlers[MENU_START_PANEL3_STATE_COUNT];
/* D_801ED3D4 */
extern Callback            g_MenuStartTitleStepHandlers[MENU_START_PANEL4_STATE_COUNT];
/* D_801ED3E0 */
extern Callback            g_MenuStartStatsStepHandlers[MENU_START_PANEL5_STATE_COUNT];
/* D_801ED3FC */
extern Callback            g_MenuStartEquipmentStepHandlers[MENU_START_PANEL6_STATE_COUNT];
/* D_801ED408 */
extern Callback            g_MenuExperienceStepHandlers[MENU_START_PANEL7_STATE_COUNT];
/* D_801ED414 */
extern Callback            g_MenuExperienceNextStepHandlers[MENU_START_PANEL8_STATE_COUNT];
/* D_801ED420 */
extern Callback            g_MenuStartMessageStepHandlers[MENU_START_PANEL9_STATE_COUNT];

typedef struct PartyChangeCell {
    u16 x;     /* 0x00 */
    u16 y;     /* 0x02 */
    s32 value; /* 0x04 */
} PartyChangeCell;

ASSERT_SIZE(PartyChangeCell, 8);

extern Vec2U16  g_MenuStartCursorFrames[MENU_START_CURSOR_FRAME_COUNT];
/* D_801ED43C */
extern Callback g_MenuFormationPanelStepHandlers[MENU_START_PANEL11_STATE_COUNT];
/* D_801ED448 */
extern Callback g_MenuStartInventoryStepHandlers[MENU_START_PANEL12_STATE_COUNT];
/* D_801ED45C */
extern Callback g_MenuStartCommandsStepHandlers[MENU_START_PANEL13_STATE_COUNT];
extern u8*      g_MenuSortLabels[MENU_SORT_LABEL_COUNT];
extern u8       g_MenuSortLists[MENU_SORT_LIST_COUNT][MENU_SORT_LIST_COLS];
/* D_801ED58C */
extern Callback g_MenuStartEquipCompareStepHandlers[MENU_START_PANEL16_STATE_COUNT];
/* D_801ED5A0 */
extern Callback g_MenuStartAbilitiesStepHandlers[MENU_START_PANEL17_STATE_COUNT];
/* D_801ED5B4 */
extern Callback g_MenuEquipChoiceStepHandlers[MENU_START_PANEL18_STATE_COUNT];
/* D_801ED5C8 */
extern Callback g_MenuPartyListStepHandlers[MENU_START_PANEL19_STATE_COUNT];
/* D_801ED5E4 */
extern Callback g_MenuGeneStepHandlers[MENU_START_PANEL20_STATE_COUNT];
extern u8       s_PartyCharacterIds[START_PARTY_ORDER_GROUP_COUNT][PARTY_SLOT_COUNT];
/* D_801ED618 */
extern s8       g_StartItemsCommandCursor;
/* D_801ED620 */
extern u8       g_StartEquipCommandCursor;
/* D_801ED63C */
extern u8       g_EquipPreview[EQUIP_SLOT_COUNT];
/* D_801ED648 */
extern s8       g_StartSkillsCommandCursor;
/* The start overlay's slot rows (three bytes per slot) and its byte table; every reader indexes or walks them as bytes. */
/* D_801ED680 */
extern u8
    g_FormationCells[PARTY_SLOT_COUNT]
                    [PARTY_SLOT_COUNT]; /* the 3x3 formation grid: column 0 a member present, 1 and 2 a usable cell */
/* D_801ED68C */
extern u8 g_MenuPartyCommand;
/* D_801ED690 */
extern u8 g_PartyChangeReserveIds[PARTY_CHANGE_RESERVE_COUNT];

/* D_801ED694 */
extern PartySwapSlotFlags g_PartyChangeSlotFlags[PARTY_CHANGE_SLOT_COUNT];
/* D_801ED6A0 */
extern u8                 g_StartSavedCampCursor;
/* D_801ED7D8 */
extern u8*                g_NameEntryBuffer;
/* D_801ED7DC */
extern u8                 g_NameEntryCharIndex;
/* D_801ED7E0 */
extern s8                 g_NameEntryGridCol;
/* D_801ED7E4 */
extern s8                 g_NameEntryGridRow;
/* D_801ED7E8 */
extern u8                 g_NameEntryGridPage;
/* D_801ED7EC */
extern u8                 g_TitleChoiceCursor;
/* D_801ED7F0 */
extern s8                 g_MenuStartTimer;
/* D_801ED7F4 */
extern u8                 g_LoadGameFirstPort;
/* D_801ED7F8 */
extern u8                 g_LoadGameSecondPort;
/* D_801ED800 */
extern u8                 g_MenuStartReturnStep;
extern u8                 g_MenuCampStep;
/* D_801ED864 */
extern u8                 g_TitleChoiceTopBrightness;
/* D_801ED868 */
extern u8                 g_TitleChoiceBottomBrightness;
/* D_801ED86C */
extern u8                 g_TitleHasSaveFile;
/* D_801ED870 */
extern u8                 g_LoadGamePortMask;
/* D_801ED890 */
extern u8                 g_StartGeneListFirst;
/* D_801ED891 */
extern u8                 g_StartGeneListCursor;
extern u8                 s_ChoiceMenuValues[START_CHOICE_VALUE_COUNT];
extern u8                 s_ChoiceMenuCursors[START_CHOICE_CURSOR_COUNT];
/* The g_SndMono byte under a plain view of its own (an alias row); the settings step reads and writes it through one pointer. */
FAKE_ALIAS_DECL(u8 g_SndMono_nv);
extern u8            s_SkillOrderCursors[SKILL_ORDER_GROUP_COUNT][SKILL_ORDER_CURSOR_COUNT];
extern u8            s_SkillOrderGroups[SKILL_ORDER_GROUP_COUNT][SKILL_ORDER_ITEM_COUNT];
extern u8            s_SkillOrderTypes[SKILL_ORDER_TYPE_COUNT][SKILL_ORDER_ITEM_COUNT];
extern Callback      g_MenuConfigStepHandlers[MENU_CONFIG_STEP_COUNT];
extern Callback      g_MenuCampStepHandlers[MENU_CAMP_STEP_COUNT];
/* D_801ED05C */
extern SpriteRunPart g_NameEntryControlsFrame[NAME_ENTRY_CONTROLS_FRAME_PARTS];

/* The name entry command labels, the grid's dot string and the control window's sprite table. */
/* D_801ED1B8 */
extern u8* g_NameEntryCommandLabels[NAME_ENTRY_CMD_LABEL_COUNT];
/* D_801ED1D4 */
extern u8* g_NameEntryGridDot;

/* The start overlay's handler tables call these functions. */
/* func_801D177C */
void        Menu_StartInit(void);
/* func_801D1B24 */
void        Menu_RunStartMain(void);
/* func_801D2410 */
void        Menu_RunStats(void);
/* func_801D244C */
void        Menu_StatsOpen(void);
/* func_801D24AC */
void        Menu_StatsOpenWait(void);
/* func_801D2564 */
void        Menu_StatsChooseMember(void);
/* func_801D27CC */
void        Menu_StatsShowMember(void);
/* func_801D28C8 */
void        Menu_StatsClose(void);
/* func_801D2DAC */
void        Menu_UpdateItems(void);
/* func_801D2DE8 */
void        Menu_ItemsOpen(void);
/* func_801D2E48 */
void        Menu_ItemsOpenWait(void);
/* func_801D2EAC */
void        Menu_ItemsChooseCommand(void);
/* func_801D3174 */
void        Menu_ItemsChooseItem(void);
/* func_801D3768 */
void        Menu_ItemsClose(void);
/* func_801D3848 */
void        Menu_UpdateItemsSort(void);
/* func_801D40D8 */
void        Menu_ItemsConfirmDiscard(void);
/* func_801D42F0 */
void        Menu_ItemsChooseTarget(void);
/* func_801D455C */
void        Menu_ItemsIdle(void);
/* func_801D4564 */
void        Menu_ItemsBrowseVital(void);
/* func_801D485C */
void        Menu_ItemsWaitUse(void);
/* Menu_ItemSortPack */
void        Menu_ItemSortPack(void);
/* Menu_ItemSortAllTargetsFirst */
void        Menu_ItemSortAllTargetsFirst(void);
/* Menu_ItemSortSelectableFirst */
void        Menu_ItemSortSelectableFirst(void);
/* Menu_ItemSortWeaponsByPower */
void        Menu_ItemSortWeaponsByPower(void);
/* Menu_ItemSortArmorsByPower */
void        Menu_ItemSortArmorsByPower(void);
/* Menu_ItemSortAccessoriesByIcon */
void        Menu_ItemSortAccessoriesByIcon(void);
/* Menu_ItemSortEquippableFirst */
void        Menu_ItemSortEquippableFirst(void);
/* func_801D52AC */
void        Menu_UpdateEquip(void);
/* func_801D7204 */
void        Menu_UpdateSkills(void);
/* Menu_SkillsListOpen */
void        Menu_SkillsListOpen(void);
/* Menu_SkillsListSlideIn */
void        Menu_SkillsListSlideIn(void);
/* Menu_SkillsListChoose */
void        Menu_SkillsListChoose(void);
/* Menu_SkillsListSlideOut */
void        Menu_SkillsListSlideOut(void);
/* Menu_SkillsListClose */
void        Menu_SkillsListClose(void);
/* func_801D970C */
void        Menu_UpdatePartyScreen(void);
/* func_801D9748 */
void        Menu_OpenPartyScreen(void);
/* func_801D98BC */
void        Menu_ChoosePartyCommand(void);
/* func_801D9AF0 */
void        Menu_RunFormation(void);
/* func_801D9B2C */
void        Menu_FormationOpen(void);
/* func_801D9BDC */
void        Menu_UpdateFormation(void);
/* func_801DA27C */
void        Menu_FormationClose(void);
/* func_801DA320 */
void        Menu_RunPartyChange(void);
/* func_801DA984 */
void        Menu_ClosePartyScreen(void);
/* func_801DAA68 */
void        Menu_OpenFormationScreen(void);
/* func_801DB550 */
void        Menu_StartStep8(void);
/* func_801DB5AC */
void        Menu_UpdateConfig(void);
/* func_801DBF04 */
extern void Menu_DrawEquipmentPanel(s16 x, s16 y, u8 record_index);
/* func_801DC150 */
extern void Menu_DrawExpWindow(s16 x, s16 y, u8 index, u8 flag);
/* func_801DCDB8 */
void        Menu_DrawFormationPreview(u16 x, u16 y, u8 index, u8 blink, s32 angle);
extern void Menu_DrawCommandRow(s16 x, s16 y, u8 row, u8 selected, s32 unused);
void        Menu_DrawCharacterWindow(s32 px, s32 py, u8 character_index, s32 shaded, s32 unused);
void        Menu_DrawEquipStatWindow(u16 x, u16 y, u8 character_index, u8 item_type, u8 item_id);
void        Menu_DrawWindowFrame(s16 x, s16 y, u8 width, u8 height);
/* func_801DFBF4 */
extern void Menu_DrawInventoryWindow(MenuPanelTask* task);
/* func_801E0354 */
extern void Menu_DrawAbilitiesPanel(MenuPanelTask* task);
/* func_801E0A70 */
extern void Menu_DrawEquipChoiceWindow(MenuPanelTask* task);
/* func_801E14A8 */
extern void Menu_DrawCardPanel(s32 x, s32 y, u8 flags, u8 row, u8 active);
/* func_801E16BC */
void        Menu_ConfigOpen(void);
void        SAVE_DrawSlot(u8 index, s32 left, s32 top, SaveSlotRow* slot);
/* func_801E18D0 */
void        Menu_ConfigChooseHeader(void);
/* func_801E1C20 */
void        Menu_ConfigChooseOption(void);
/* func_801E206C */
void        Menu_ConfigChooseButtons(void);
/* func_801E2408 */
void        Menu_ConfigClose(void);
/* func_801E2668 */
extern void Menu_DrawConfigCommandRow(s32 icon_type, s32 icon_x, s32 icon_y);
/* Menu_DrawConfigWindow */
extern void Menu_DrawConfigWindow(s32 x, s32 y);
u8*         Menu_DrawGlyphAt(s16 x, s16 y, u8 color, u8* cursor, u8 glyph_left, u8 glyph_right);
/* func_801E3EC4 */
void        Menu_CampInit(void);
/* func_801E4024 */
void        Menu_UpdateCampChoice(void);
/* Menu_CampChoiceBegin */
void        Menu_CampChoiceBegin(void);
/* Menu_CampChoiceDelay */
void        Menu_CampChoiceDelay(void);
/* Menu_CampChoiceScanCards */
void        Menu_CampChoiceScanCards(void);
/* Menu_CampChoiceSetupSlide */
void        Menu_CampChoiceSetupSlide(void);
/* Menu_CampChoiceSlideIn */
void        Menu_CampChoiceSlideIn(void);
/* Menu_CampChoicePick */
void        Menu_CampChoicePick(void);
/* Menu_CampChoiceEnd */
void        Menu_CampChoiceEnd(void);
/* func_801E462C */
void        Menu_UpdateCamp(void);
/* Menu_NameEntryInit */
void        Menu_NameEntryInit(void);
/* Menu_NameEntryFadeIn */
void        Menu_NameEntryFadeIn(void);
/* Menu_NameEntryPick */
void        Menu_NameEntryPick(void);
/* Menu_NameEntryEnd */
void        Menu_NameEntryEnd(void);
/* func_801E4ED4 */
void        Menu_UpdateLoadGame(void);
void        Menu_ExitCamp(void);
/* Menu_DrawCampMember */
/* func_801E7210 */
extern void Menu_RollPanelIcons(u32 panel_index);
/* func_801E7D20 */
s32         Menu_Ability_Use(s32 character_index, s32 target_index, s32 ability_id, s32 use_battle_record);
/* func_801E8C9C */
s32         Menu_Item_Use(u8 save_slot, u8 item_id, u8 record_value);
/* func_801E8D58 */
void        Menu_PanelIdle(void);
/* func_801E8D60 */
void        Menu_CharacterPanel(void);
/* func_801E8EA8 */
void        Menu_CharacterPanelSlideRight(void);
/* func_801E8EE8 */
void        Menu_CharacterPanelSlideEdge(void);
/* func_801E8F28 */
void        Menu_CharacterPanelSlideLeft(void);
/* func_801E8F68 */
void        Menu_CharacterPanelSlideRight2(void);
/* func_801E8FA8 */
void        Menu_CharacterPanelSlideUp(void);
/* func_801E8FE8 */
void        Menu_CharacterPanelAdvanceY(void);
/* func_801E9040 */
void        Menu_CharacterPanelSlideOut(void);
/* func_801E9080 */
void        Menu_CharacterPanelClamp(void);
/* func_801E90C0 */
void        Menu_CharacterPanelSlideOutRight(void);
/* func_801E9100 */
void        Menu_CharacterPanelSlideLeft2(void);
/* func_801E9140 */
void        Menu_ZennyPanel(void);
/* func_801E91A4 */
void        Menu_ZennyPanelSlideOut(void);
/* func_801E91E4 */
void        Menu_ZennyPanelSlideLeft(void);
/* func_801E9224 */
void        Menu_PlayTimePanel(void);
/* func_801E9284 */
void        Menu_PlayTimePanelSlideOut(void);
/* func_801E92C4 */
void        Menu_PlayTimePanelClamp(void);
/* func_801E9304 */
void        Menu_CampIconsPanel(void);
/* func_801E94D4 */
void        Menu_CampIconsPanelSlideOut(void);
/* func_801E9514 */
void        Menu_CampIconsPanelSlideDown(void);
/* func_801E9554 */
void        Menu_TitlePanel(void);
/* func_801E964C */
void        Menu_TitlePanelSlideOut(void);
/* func_801E968C */
void        Menu_TitlePanelSlideIn(void);
/* func_801E96CC */
void        Menu_StatsPanel(void);
/* func_801E9748 */
void        Menu_StatsPanelSlideOut(void);
/* func_801E9788 */
void        Menu_StatsPanelSlideToCard(void);
/* func_801E97E0 */
void        Menu_StatsPanelSlideUp(void);
/* func_801E9820 */
void        Menu_StatsPanelAdvanceY(void);
/* func_801E9878 */
void        Menu_StatsPanelSlideLeft(void);
/* func_801E98B8 */
void        Menu_StatsPanelSlideRight(void);
/* func_801E98F8 */
void        Menu_EquipmentPanel(void);
/* func_801E9974 */
void        Menu_EquipmentPanelSlideOut(void);
/* func_801E99B4 */
void        Menu_EquipmentPanelSlideLeft(void);
/* func_801E99F4 */
void        Menu_ExperiencePanel(void);
/* func_801E9A70 */
void        Menu_ExperiencePanelSlideLeft(void);
/* func_801E9AB0 */
void        Menu_ExperiencePanelSlideRight(void);
/* func_801E9AF0 */
void        Menu_ExperienceNextPanel(void);
/* func_801E9B6C */
void        Menu_ExperienceNextPanelSlideOut(void);
/* func_801E9BAC */
void        Menu_ExperienceNextPanelSlideRight(void);
/* func_801E9BEC */
void        Menu_MessagePanel(void);
/* func_801E9D18 */
void        Menu_MessagePanelSlideOut(void);
/* func_801E9D58 */
void        Menu_MessagePanelSlideIn(void);
/* func_801E9D98 */
void        Menu_CursorFramePanel(void);
/* func_801E9DF4 */
void        Menu_FormationPanel(void);
/* func_801E9EAC */
void        Menu_FormationPanelSlideOut(void);
/* func_801E9F04 */
void        Menu_FormationPanelSlideIn(void);
/* func_801E9F5C */
void        Menu_InventoryPanel(void);
/* func_801E9FB0 */
void        Menu_InventoryPanelSlideOut(void);
/* func_801E9FF0 */
void        Menu_InventoryPanelSlideRight(void);
/* func_801EA030 */
void        Menu_InventoryPanelSlideOutRight(void);
/* func_801EA0B0 */
void        Menu_CommandsPanel(void);
/* func_801EA118 */
void        Menu_CommandsPanelSlideOut(void);
/* func_801EA158 */
void        Menu_AdvancePanelY(void);
/* func_801EA1C8 */
void        Menu_SortPanel(void);
/* func_801EA50C */
void        Menu_EquipComparePanel(void);
/* func_801EA598 */
void        Menu_EquipComparePanelSlideOut(void);
/* func_801EA5D8 */
void        Menu_EquipComparePanelSlideLeft(void);
/* func_801EA618 */
void        Menu_EquipComparePanelSlideEdge(void);
/* func_801EA658 */
void        Menu_EquipComparePanelSlideRight(void);
/* func_801EA698 */
void        Menu_AbilitiesPanel(void);
/* func_801EA6EC */
void        Menu_AbilitiesPanelSlideOut(void);
/* func_801EA72C */
void        Menu_AbilitiesPanelSlideLeft(void);
/* func_801EA76C */
void        Menu_AbilitiesPanelSlideRight(void);
/* func_801EA7AC */
void        Menu_AbilitiesPanelSlideEdge(void);
/* func_801EA7EC */
void        Menu_EquipChoicePanel(void);
/* func_801EA840 */
void        Menu_EquipChoicePanelSlideOut(void);
/* func_801EA880 */
void        Menu_EquipChoicePanelSlideRight(void);
/* func_801EA8C0 */
void        Menu_EquipChoicePanelSlideOutRight(void);
/* func_801EA900 */
void        Menu_MasterPanelSlideLeft(void);
/* func_801EA940 */
void        Menu_PartyListPanel(void);
/* func_801EA994 */
void        Menu_PartyListPanelSlideOut(void);
/* func_801EA9D4 */
void        Menu_PartyListPanelSlideLeft(void);
/* func_801EAEC4 */
void        Menu_GenePanel(void);
extern s8   SAVE_AccessFile(u8 port, char* name, s32 mode, s32 size, s32 offset);

/* Slide the master panel in to x 320 and stop it there. */
static inline void Menu_SlidePanelIn(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx += MENU_PANEL_STEP_X;
    if (task->pos.vx >= 321) {
        task->pos.vx = 320;
        task->state  = 0;
    }
}

/* Retreat the master panel left and clamp it. */
static inline void Menu_RetreatPanelXToMinus200(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < -200) {
        task->pos.vx = -200;
        task->state  = 0;
    }
}

/* Step the master panel down and clamp it at the field limit. */
static inline void Menu_AdvancePanelYField6(void) {
    MenuPanelTask* panel;
    u8*            bytes;
    u16            next;

    panel         = g_UIPanelCurrent;
    bytes         = (u8*)panel;
    next          = panel->pos.vy + MENU_PANEL_STEP_Y;
    panel->pos.vy = next;
    if ((s16)next >= bytes[10] * 0x36 + 0x3E) {
        panel->pos.vy = bytes[10] * 54 + 62;
        panel->state  = 0;
    }
}

s32 Char_GetExpForLevel(s32 character, s32 level);
/* D_801485B9 and D_801485BA declared in menu/panel.h. */
FAKE_ALIAS_DECL(s8 g_MenuStateSlot3);
FAKE_ALIAS_DECL(u8 g_MenuStateSlot4);
extern u8  D_80181B1A;
extern u8* D_801C8940;
extern u8* D_801C8944;

/* The 0x7E-byte six-row panel table and the seven-byte attribute tail copied out of the fixed tables at the top of this unit. */
typedef struct MenuPanelRows {
    u8 rows[MENU_CONFIG_ROW_COUNT][MENU_CONFIG_CAPTION_BYTES];
} MenuPanelRows;

ASSERT_SIZE(MenuPanelRows, 0x7E);

typedef struct MenuPanelTail {
    u8 bytes[MENU_PANEL_TAIL_BYTES];
} MenuPanelTail;

ASSERT_SIZE(MenuPanelTail, 0x07);

void        Party_InitDefaults(void);
/* func_801D2C7C */
extern void Menu_StartCardsHighlight(void);
void        Menu_StatsClosePanels(void);
void        Menu_DrawPlayTimeWindow(u16 panel_x, u16 panel_y);
void        Menu_DrawPanelIcon(u16 icon_x, u16 icon_y, s32 icon_u, s32 icon_v, u16 icon_clut, u8 icon_shade);
void        Menu_DrawEquipCompareWindow(u8 index, s32 x, s32 y, u8* patch, u8 hide_changes, MenuPanelTask* task);
/* func_801E6D88 */
void        Menu_DrawTitleChoices(s32 prompt_x);
/* func_801E7000 */
void        Menu_DrawNameEntryScreen(void);
/* Menu_ScanSaveCards */
extern s32  Menu_ScanSaveCards(void);
/* Menu_ClearSaveSlots */
extern void Menu_ClearSaveSlots(void);
/* func_801EAF18 */
void        Menu_GenePanelSlideOut(void);
/* func_801EAF58 */
void        Menu_GenePanelSlideLeft(void);
/* D_801EC3E0 */
extern u8   g_StartItemSortRows[START_ITEM_SORT_ROW_BYTES]; /* 6-byte rows: entry count, then up to five entries */
/* D_801EC488 */
extern s32  g_StartSkillCommandMessages[SKILLS_COMMAND_COUNT];
/* D_801EC4A4 */
extern u8   g_StartSkillSortRows[START_SKILL_SORT_ROW_BYTES]; /* 6-byte rows: entry count, then up to five entries */
/* D_801EC548 */
extern PartyChangeCell g_PartyChangeCells[PARTY_SLOT_COUNT][PARTY_CHANGE_SIDE_COUNT]; /* by row, then side */
/* D_801485B8 declared in menu/panel.h. */
/* D_801ECD14 */
extern u8              g_MenuConfigInputSlots[MENU_CONFIG_BUTTON_SLOTS];
extern u8              g_MenuConfigGroupFirstLabels[MENU_CONFIG_GROUP_COUNT];
extern u8              g_MenuConfigGroupLabelCounts[MENU_CONFIG_GROUP_COUNT];
extern SpriteRunPart   g_MenuCampMemberFrame[MENU_CAMP_MEMBER_FRAME_PARTS];
/* The poison and confusion labels the character rows draw. */
/* D_801ED5D4 */
extern u8              g_StartStatusLabelPoison[MENU_MEDIUM_LABEL_SIZE];
/* D_801ED5DC */
extern u8              g_StartStatusLabelConfusion[MENU_MEDIUM_LABEL_SIZE];
extern SpriteRunPart   g_MenuGeneBarLeft[MENU_GENE_BAR_PART_COUNT];
extern SpriteRunPart   g_MenuGeneBarRight[MENU_GENE_BAR_PART_COUNT];
extern u8              g_MenuGeneTitle[MENU_MEDIUM_LABEL_SIZE];
/* D_801ED654 */
extern s8              g_StartSkillsMember;
/* D_801ED660 */
extern u8              g_FormationSwapColumn;
/* D_801ED664 */
extern u8              g_FormationSwapRow;
/* D_801ED668 */
extern s8              g_FormationCursorColumn;
/* D_801ED66C */
extern s8              g_FormationCursorRow;
/* D_801ED670 */
extern s8              g_FormationColumn;
/* D_801ED674 */
extern s8              g_FormationRow;
/* D_801ED678 */
extern s8              g_FormationPickColumn;
/* D_801ED67C */
extern s8              g_FormationPickRow;
/* D_801ED69C */
extern u8              g_PartyChangeSelectedChar;
/* D_801ED7FC */
extern u8              g_LoadGamePromptMessage;
/* D_801ED878 */
extern u8              g_StartFoundGenes[START_FOUND_GENE_BYTES];

void Menu_DrawCharacterPortrait(u16 sprite_x, u16 sprite_y, u8 atlas_index, u8 shade_mode);

/* func_801AF930 */
void UI_ListDrawAbilityRow(s32 x, s32 y, u8 shade, u8 element, u8* name, u8 cost, u8 flags);

/* No prototype: the retail callers pass a byte the callee ignores. */
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
/* func_801E2D84 */
void Menu_DrawButtonConfigWindow(s16 x, s32 y);

void Menu_DrawPortrait(s32 sprite_x, s32 sprite_y, s32 atlas_index, s32 shade_mode);
void Menu_DrawIcon(u16 sprite_x, u16 sprite_y, u8 icon_column, u8 shade_mode);

/* func_801E7608 */
void Menu_DrawBackdrop(void);
/* func_801E7720 */
void Menu_DrawShadowBand(s16 tile_x, u8 tile_type);

/* Step the master panel up 16 pixels and stop it at y 62. The member declares task. */
#define MENU_STEP_PANEL_UP()           \
    task = g_UIPanelCurrent;           \
    task->pos.vy -= MENU_PANEL_STEP_Y; \
    if (task->pos.vy < 63) {           \
        task->pos.vy = 62;             \
        task->state  = 0;              \
    }

/* Step the master panel right 32 pixels and stop it at x 45. The member declares task. */
#define MENU_STEP_PANEL_RIGHT()        \
    task = g_UIPanelCurrent;           \
    task->pos.vx += MENU_PANEL_STEP_X; \
    if (task->pos.vx >= 46) {          \
        task->pos.vx = 45;             \
        task->state  = 0;              \
    }

/* Return the master panel left to x 150. The member declares task. */
#define MENU_STEP_PANEL_LEFT()         \
    task = g_UIPanelCurrent;           \
    task->pos.vx -= MENU_PANEL_STEP_X; \
    if (task->pos.vx < 150) {          \
        task->pos.vx = 150;            \
        task->state  = 0;              \
    }

/* The handler tables of the data file call these functions. */
void Menu_SkillOrderPickMember(void);
void Menu_UpdateStartSkillsListStep(void);
s32  Item_AddAgility(s32 character_index, s32 record_index);
s32  Item_AddDefense(s32 character_index, s32 record_index);
s32  Item_AddIntelligence(s32 character_index, s32 record_index);
s32  Item_AddMaxAP(s32 character_index, s32 record_index);
s32  Item_AddMaxHP(s32 character_index, s32 record_index);
s32  Item_AddPower(s32 character_index, s32 record_index);
s32  Item_AddWillpower(s32 character_index, s32 record_index);
s32  Item_CureBlind(s32 character_index, s32 record_index);
s32  Item_CurePoison(s32 character_index, s32 record_index);
s32  Item_CurePoisonParty(s32 slot_count, s32 record_index);
s32  Item_Revive(s32 character_index, s32 record_index);
s32  Menu_Ability_CureConfusionPoison(s32 caster_index, s32 target_index, s32 use_battle_record);
s32  Menu_Ability_CurePoison(s32 caster_index, s32 target_index, s32 use_battle_record);
s32  Menu_Ability_RestoreHPByInt120Party(s32 caster_index, s32 target_index, s32 use_battle_record);
s32  Menu_Ability_RestoreHPByInt20(s32 character_index, s32 target_index, s32 record_index);
s32  Menu_Ability_RestoreHPByInt40(s32 character_index, s32 quarter_limit, s32 record_index);
s32  Menu_Ability_RestoreHPByInt40Party(s32 character_index, s32 intelligence_step, s32 slot_count);
s32  Menu_Ability_RestoreHPFull(s32 caster_index, s32 target_index, s32 use_battle_record);
s32  Menu_Ability_RestoreHPFullCureConfusionPoison(s32 caster_index, s32 target_index, s32 use_battle_record);
void Menu_ConfigFadeIn(void);
void Menu_ConfigShow(void);
void Menu_ConfigSlideIn(void);
void Menu_ConfigSlideOut(void);
void Menu_DoNothing(void);
void Menu_StartStep8Idle1(void);
void Menu_StartStep8Idle2(void);
void Menu_StartStep8Idle3(void);
void Menu_EquipChooseCommand(void);
void Menu_EquipOpen(void);
void Menu_EquipOpenWait(void);
s32  Menu_Item_AddFatigueFullHP(s32 record_index, s32 use_battle_record);
s32  Menu_Item_CureConfusionPoison(s32 character_index, s32 use_battle_copy);
s32  Menu_Item_CurePetrify(s32 character_index, s32 use_battle_copy);
s32  Menu_Item_RestoreAP100(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreAP20(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreAP40(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreAP5(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreAP5Alt(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreHP1(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreHP100(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreHP100Party(s32 slot_count, s32 record_index);
s32  Menu_Item_RestoreHP240Party(s32 slot_count, s32 record_index);
s32  Menu_Item_RestoreHP40(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreHP5(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreHP5CureStatusChance(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreHP80(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreHP80Party(s32 slot_count, s32 record_index);
s32  Menu_Item_RestoreHPFull(s32 character_index, s32 record_index);
s32  Menu_Item_RestoreHPFullCureStatusParty(s32 first_index, s32 last_index);
s32  Menu_Item_SetDesertReserve(s32 unused_character, s32 unused_record);
void Menu_LoadGameCardPanelIn(void);
void Menu_LoadGameCardPanelOut(void);
void Menu_LoadGameChooseCard(void);
void Menu_LoadGameChooseSlot(void);
void Menu_LoadGameConfirm(void);
void Menu_LoadGameFadeIn(void);
void Menu_LoadGameFadeOut(void);
void Menu_LoadGameHeaderIn(void);
void Menu_LoadGameReadDirectory(void);
void Menu_LoadGameReportStatus(void);
void Menu_LoadGameScanCards(void);
void Menu_LoadGameShowChecking(void);
void Menu_LoadGameShowMessage(void);
void Menu_LoadGameSlotsIn(void);
void Menu_LoadGameSlotsOut(void);
void Menu_PackSkills(void);
void Menu_ReorderSkills(void);
void Menu_UpdateSkillsSubStep(void);
void Menu_SkillsChooseCommand(void);
void Menu_SkillsOpenWait(void);
void Menu_SortSkillsAscending(void);
void Menu_SortSkillsDescending(void);
void Menu_StartChooseCampIcon(void);
void Menu_StartChooseMember(void);
void Menu_StartCursorReset(void);
void Menu_StartEnterCommand(void);
void Menu_StartNewGame(void);
void Menu_UpdatePartyChange(void);
void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index);
void SAVE_RunLoadRestore(void);
void SAVE_RunLoadVerify(void);
/* func_801D1FB4 */
void Menu_StartDrawClutStrip(void);
/* func_801D3884 */
void Menu_ItemsSortChooseCategory(void);
/* func_801D3A98 */
void Menu_ItemsSortChooseMethod(void);
/* func_801D3D00 */
void Menu_ItemsSortReorder(void);
/* func_801D59C4 */
void Menu_EquipWaitSlide(void);
/* func_801D5A28 */
void Menu_EquipChooseSlot(void);
/* func_801D5E90 */
void Menu_EquipChooseGear(void);
/* func_801D62AC */
void Menu_EquipClose(void);
/* func_801D639C */
void Menu_EquipCycleSlot(void);
/* func_801D78FC */
void Menu_SkillsChooseAbility(void);
/* func_801D7E4C */
void Menu_SkillsChooseTarget(void);
/* func_801D8188 */
void Menu_SkillsConfirmAction(void);
/* func_801D8390 */
void Menu_SkillsSortChooseCategory(void);
/* func_801D8680 */
void Menu_SkillsSortChooseMethod(void);
/* func_801D8BA0 */
void Menu_SkillsClose(void);
/* func_801D9110 */
void Menu_SkillsOpenPanels(void);
/* func_801DA35C */
void Menu_PartyChangeOpen(void);
/* func_801DA8E0 */
void Menu_PartyChangeClose(void);
/* func_801DB5E8 */
void Menu_ConfigScreenOpen(void);
/* func_801DB65C */
void Menu_ConfigScreenUpdate(void);
/* func_801DB67C */
void Menu_ConfigScreenClose(void);
/* func_801E792C */
s32  Menu_Ability_CannotUse(s32 unused_caster_index, s32 unused_target_index, s32 unused_use_battle_record);
/* func_801E7C70 */
s32  Menu_Ability_NoEffect(s32 unused_caster, s32 unused_target, s32 unused_record);
/* func_801E7EB4 */
s32  Menu_Item_CannotUse(s32 unused_character, s32 unused_record);
/* func_801E7EBC */
s32  Menu_Item_RestoreHP20(s32 character_index, s32 record_index);
/* func_801E8BA0 */
s32  Menu_Item_UseFaerieTiara(s32 unused_character, s32 unused_record);

/* func_80164EF8 */
void Char_PreviewEquipStats(s32 index, u8* patch, u8* flags, u16* values);

/* step values of g_MenuCampStepHandlers: one per handler. */
typedef enum MenuCampStep {
    MENU_CAMP_STEP_INIT             = 0,
    MENU_CAMP_STEP_UPDATE_CHOICE    = 1,
    MENU_CAMP_STEP_UPDATE           = 2,
    MENU_CAMP_STEP_UPDATE_LOAD_GAME = 3,
    MENU_CAMP_STEP_EXIT             = 4,
} MenuCampStep;

/* func_801D0F2C */
void Menu_StartSeedNewGame(u8 start);
void Menu_DrawZennyWindow(s32 panel_x, s32 panel_y, s32 panel_type, s32 caption_value);
u8   Menu_ChooseYesNo(void);
void Menu_DrawCursorFrame(u16 x, u16 y, s32 width, s32 height, u8 color, s32 frame_mode);
void Menu_DrawFilledPanel(s16 x, s16 y, s16 width, s32 height);
void SAVE_DrawSlots(s16 panel_x, s16 panel_y, u8 slot_cursor);

/* Resets the start-menu sub-panels and returns the menu state machine to the main command ring. */
static inline void Menu_StartReturnToMain(u8 select_value) {
    g_UIPanelTasks[7].state  = 2;
    g_UIPanelTasks[8].state  = 2;
    g_UIPanelTasks[9].state  = 2;
    g_UIPanelTasks[10].state = 2;
    g_MenuSelectValue        = select_value;
    g_MenuStep.step          = MENU_START_STEP_MAIN;
    g_MenuStep.sub_step      = 0;
}

/* Activates the shared start-menu message description panel in its sliding-in state. */
static inline void Menu_StartInitDescriptionPanel(MenuPanelTask* panel) {
    panel->panel  = 6;
    panel->mode   = MENU_START_MODE_MESSAGE;
    panel->state  = 2;
    panel->active = 1;
}

#endif
