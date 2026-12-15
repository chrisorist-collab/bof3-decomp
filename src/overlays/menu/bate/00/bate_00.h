#ifndef OVERLAY_ETC_BATE_00_H
#define OVERLAY_ETC_BATE_00_H

/* The etc/bate/00 overlay's local declarations. */

#include "shared/etc.h"
#include "platform/platform.h"

FAKE_ALIAS_DECL(u8 D_8014835F);
FAKE_ALIAS_DECL(u8 D_80148361);
FAKE_ALIAS_DECL(s16 D_80148388);
FAKE_ALIAS_DECL(s16 D_801483AC);
FAKE_ALIAS_DECL(u8 g_MenuSelectValue);

#define g_ScenarioState (*(struct ScenarioState*)&g_ScenarioState)

FAKE_ALIAS_DECL(char D_80144DE4[5]);
extern char          g_MenuStatFormat[];
extern char          g_MenuExperienceFormat[];
extern char          g_MenuExperienceBlank[];
extern char          g_MenuZennyFormat[];
extern u8            D_80148656;
/* D_801D0C48 */
extern char          g_MenuClockFormat[];
/* g_EmiOverlayHeader */
/* D_801D0D80 */
extern u8            g_SaveSlotLevelFormat[];
/* D_801D0D84 */
extern u8            g_SaveSlotTimeFormat[];
extern u8*           D_801D8744[4];
/* The icon of each equipment slot. */
extern u8            D_801D8754[];
/* The item category of each equipment slot. */
extern u8            D_801D875C[];
/* D_801D8ECC */
extern u16           g_BateEquipPreviewStats[];
extern SpriteRunPart g_MenuCaptionRight[4];
extern SpriteRunPart g_MenuClockCaption[6];
extern SpriteRunPart g_MenuCommandFrame[8];
extern SpriteRunPart g_MenuCommandFrameSelected[8];
/* D_801D0D90 */
extern u8            g_SaveSlotTimeColon[];
/* D_801D0D94 */
extern u8            g_SaveCardPortLabelFirst[];
/* D_801D0D98 */
extern u8            g_SaveCardPortLabelSecond[];

/* The eighth character record is the equipment menu's work record. */
#define MENU_BATE_CHARACTER_RECORD 7

#define BATE_EQUIP_OUTLINE_INSET_X 1

#define BATE_RESULTS_TITLE_X       81
#define BATE_RESULTS_TITLE_Y       6
#define BATE_RESULTS_COUNTER_X     6
#define BATE_RESULTS_NUMBER_X      30
#define BATE_RESULTS_UNIT_X        90
#define BATE_RESULTS_GAIN_X        148
#define BATE_RESULTS_LABEL_Y       30
#define BATE_RESULTS_NUMBER_Y      43
#define BATE_RESULTS_ROW_HEIGHT    32
#define BATE_RESULTS_ROW_COUNT     3

/* Entries of the handler tables. */
#define MENU_BATE_STEP_COUNT       4
#define MENU_BATE_STEP2_COUNT      3
#define MENU_BATE_STEP2_SUB0_COUNT 3
#define MENU_BATE_STEP2_SUB1_COUNT 2
#define MENU_BATE_STEP2_SUB2_COUNT 2
#define MENU_BATE_STEP3_COUNT      3
#define MENU_BATE_STEP3_SUB0_COUNT 2

/* The overlay's step and sub-step handler pools; the tables are views into one callback run, selected by the shared menu step bytes. */
/* D_801D86E0 */
extern Callback           g_MenuBateStepHandlers[MENU_BATE_STEP_COUNT];
extern s8                 D_801D86F0[];
extern u8                 g_MenuLabelAgility[];
extern u8                 D_801D8B18[];
extern u8                 D_801D8B20[];
/* D_801D8B38 */
extern u8                 g_MenuEquipRowIcons[];
/* D_801D8B40 */
extern u8                 g_MenuLabelEquip[];
/* D_801D8B48 */
extern u8                 g_MenuLabelExp[];
/* D_801D8B4C */
extern u8                 g_MenuLabelNext[];
extern MenuPortraitSprite g_MenuPortraitAtlas[12];
extern u8                 g_MenuStatLabels[24];
/* D_801D8700 */
extern Callback           g_MenuBateStep2SubStepHandlers[MENU_BATE_STEP2_COUNT];
extern u8                 g_MenuCaptionIcon[];
extern u8                 g_MenuClockColon[];
extern u8*                g_MenuCommandLabels[];
extern u8                 g_MenuCommandRows[][5];
extern u8*                g_ItemCategoryIds[];
extern u8*                g_ItemCategoryCounts[];
/* D_801D870C */
extern Callback           g_MenuBateStep2Sub0StepHandlers[MENU_BATE_STEP2_SUB0_COUNT];
/* D_801D8718 */
extern Callback           g_MenuBateStep2Sub1StepHandlers[MENU_BATE_STEP2_SUB1_COUNT];
/* D_801D8720 */
extern Callback           g_MenuBateStep2Sub2StepHandlers[MENU_BATE_STEP2_SUB2_COUNT];
/* D_801D8764 */
extern Callback           g_MenuBateStep3StepHandlers[MENU_BATE_STEP3_COUNT];
/* D_801D8770 */
extern Callback           g_MenuBateStep3Sub0StepHandlers[MENU_BATE_STEP3_SUB0_COUNT];
extern u8                 D_801D8778[];
/* D_801D893C */
extern SpriteRunPart      g_MenuListTab2OffSprites[4];
/* D_801D8954 */
extern SpriteRunPart      g_MenuListTab2OnSprites[4];
/* D_801D896C */
extern SpriteRunPart      g_MenuListTab1OffSprites[4];
/* D_801D8978 */
extern SpriteRunPart      g_MenuListTab1OnSprites[4];
/* D_801D8984 */
extern SpriteRunPart      D_801D8984[];
/* D_801D8E80 */
extern u8*                g_MenuAbilityListNames[];

extern const char g_MenuInventoryCountFormat[];

typedef struct BateState {
    u8 unk_00;
    u8 pad_01[3];
    u8 unk_04;
    u8 pad_05[3];
    u8 unk_08;
    u8 pad_09[3];
    /* The equipped item in each slot before the change. */
    u8 equipped_items[EQUIP_SLOT_COUNT];
} BateState;

ASSERT_SIZE(BateState, 0x12);

FAKE_ALIAS_DECL(s8 g_MenuStateSlot3);
extern u8        D_801D86F8[];
extern BateState D_801D8ED4;
/* The stat tally: the six targets it counts to and the six shown counters. */
extern s32       D_801D8EE8[6];
/* D_801D8F00 */
extern s32       g_BateTrainingShown[6];

void Menu_DrawPortrait(s32 sprite_x, s32 sprite_y, s32 atlas_index, s32 shade_mode);
void Menu_DrawCharacterPortrait(u16 sprite_x, u16 sprite_y, u8 atlas_index, u8 shade_mode);
void Menu_DrawIcon(u16 sprite_x, u16 sprite_y, u8 icon_column, u8 shade_mode);

void Menu_DrawFormationPreview(u16 x, u16 y, u8 index, u8 blink, s32 angle);

/* func_801AF930 */
void UI_ListDrawAbilityRow(s32 x, s32 y, u8 shade, u8 element, u8* name, u8 cost, u8 flags);
/* func_801AF494 */

/* func_801D78A8 */
void Menu_DrawPanelFrame(s16 x, s16 y, s32 width, s32 height);

/* The stat, empty and blank cell formats. */
extern char          g_BateEquipStatFormat[];
extern char          g_BateEquipUnavailable[];
extern char          g_BateUnequipped[];
extern char          g_BateTrainingTallyFormat[];
extern char          g_BateTrainingGainFormat[];
extern char          D_801D0C24[];
extern char          D_801D0C2C[];
extern SpriteRunPart D_801D8780[];
extern u8            D_801D8EE0[];

void Menu_BateEquipChooseItem(void);
void Menu_UpdateBateStep2Sub0(void);
void Menu_UpdateBateStep2Sub1(void);
void Menu_RunBateStep2Sub2(void);
void Menu_StartFadeIn(void);
/* func_801D0EE4 */
void Menu_BateOpenEquipPanels(void);
/* func_801D0F70 */
void Menu_BateWaitPanelsOpen(void);
/* func_801D1044 */
void Menu_BateSelectEquipSlot(void);
/* func_80164EF8 */
void Char_PreviewEquipStats(s32 index, u8* patch, u8* flags, u16* values);
/* func_801D1C90 */
void Menu_BateInitEquipPanels(void);
void Menu_BateStatsCount(void);
void Menu_BateStatsEnd(void);
void Menu_RunBateStep3Sub0(void);

/* func_801D0DD8 */
void Menu_BateStep0(void);

/* func_801D0E04 */
void Menu_ResetPanels(void);

/* func_801D2070 */
void Menu_RunBateStep3(void);

/* func_801D0E38 */
void Menu_UpdateBateStep2(void);

void Menu_BateFadeOutCountdown(void);
void Menu_BateFadeOutEnd(void);
void Menu_StartFadeIn_801D20E8(void);
void Menu_BateStatsOpen(void);

#endif
