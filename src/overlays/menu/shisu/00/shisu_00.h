#ifndef OVERLAY_ETC_SHISU_00_H
#define OVERLAY_ETC_SHISU_00_H

/* The etc/shisu/00 overlay's local declarations. */

#include "shared/etc.h"
#include "platform/platform.h"
#include "overlays/menu/shared/menu_formats.h"

#define g_ScenarioState (*(struct ScenarioState*)&g_ScenarioState)

/* g_EmiOverlayHeader */
/* D_801D0D64 */
extern char g_SaveSlotLevelFormat[MENU_FORMAT_SHORT_SIZE];
/* D_801D0D68 */
extern char g_SaveSlotTimeFormat[MENU_SAVE_SLOT_TIME_FORMAT_SIZE];
/* D_801D0D74 */
extern u8   g_SaveSlotTimeColon[MENU_FORMAT_SHORT_SIZE];
/* Entries of the handler tables. */
#define SHISU_BASE_MODE_COUNT    5
#define SHISU_TOPPING_MODE_COUNT 6
#define SHISU_INGREDIENT_COUNT   4
#define SHISU_SCALE_COUNT        21
#define SHISU_MENU_TITLE_SIZE    8
#define SHISU_STEP_COUNT         5
#define SHISU_TASK_COUNT         4
#define SHISU_STEP1_COUNT        2
#define SHISU_STEP2_COUNT        3
#define SHISU_STEP2_SUB2_COUNT   5
#define SHISU_STEP3_COUNT        2
#define SHISU_TASK1_STATE_COUNT  3
#define SHISU_TASK2_STATE_COUNT  3
#define SHISU_TASK3_STATE_COUNT  3

/* How far above and below the ground the topping and base models start, in 16.16. */
#define SHISU_HEIGHT_BIAS        (512 << 16)

/* The overlay's step and sub-step handler pools; the tables are views into one callback run, selected by the shared menu step byte. */
/* D_801D96DC */
extern PORT(const) Callback g_ShisuStepHandlers[SHISU_STEP_COUNT];
/* D_801D96F0 */
extern PORT(const) Callback g_ShisuStep1SubStepHandlers[SHISU_STEP1_COUNT];
/* D_801D96F8 */
extern PORT(const) Callback g_ShisuStep3SubStepHandlers[SHISU_STEP3_COUNT];
/* D_801D9700 */
extern PORT(const) Callback g_ShisuStep2SubStepHandlers[SHISU_STEP2_COUNT];
/* D_801D970C */
extern PORT(const) Callback g_ShisuStep2Sub2StepHandlers[SHISU_STEP2_SUB2_COUNT];
/* D_801D9720 */
extern PORT(const) Callback g_ShisuBaseModeHandlers[SHISU_BASE_MODE_COUNT];
/* D_801D9734 */
extern PORT(const) Callback g_ShisuToppingModeHandlers[SHISU_TOPPING_MODE_COUNT];
extern PORT(const) Callback g_ShisuTaskStepHandlers[SHISU_TASK_COUNT];
/* D_801D975C */
extern PORT(const) Callback g_ShisuTask1StepHandlers[SHISU_TASK1_STATE_COUNT];
/* D_801D9768 */
extern PORT(const) Callback g_ShisuTask2StepHandlers[SHISU_TASK2_STATE_COUNT];
/* D_801D9774 */
extern PORT(const) Callback g_ShisuTask3StepHandlers[SHISU_TASK3_STATE_COUNT];
FAKE_ALIAS_DECL(u8 g_MenuSelectValue);
/* D_801D9780 */
extern SpriteRunPart      g_ShisuLine1Run[MENU_LINE_RUN_PART_COUNT];
/* D_801D978C */
extern SpriteRunPart      g_ShisuLine2Run[MENU_LINE_RUN_PART_COUNT];
/* D_801D9798 */
extern u8                 g_ShisuIngredientItemIds[SHISU_INGREDIENT_COUNT];
/* D_801D979C */
extern u8                 g_ShisuMenuTitle[SHISU_MENU_TITLE_SIZE];
/* D_801D9EF0 */
extern u8                 g_ShisuSavedToppingRGB[PARTY_MEMBER_RGB_COUNT];
/* D_801D9EF4 */
extern u8                 g_ShisuSavedBaseRGB[PARTY_MEMBER_RGB_COUNT];
extern MenuPortraitSprite g_MenuPortraitAtlas[MENU_PORTRAIT_ATLAS_COUNT];
/* D_801D9688 */
extern u32                g_ShisuScales[SHISU_SCALE_COUNT];
extern s32*               D_801F501C;

extern const char g_MenuInventoryCountFormat[MENU_INVENTORY_COUNT_FORMAT_SIZE];

void        Menu_DrawFormationPreview(u16 x, u16 y, u8 index, u8 blink, s32 angle);
/* func_801AF930 */
void        UI_ListDrawAbilityRow(s32 x, s32 y, u8 shade, u8 element, u8* name, u8 cost, u8 flags);
extern void Shisu_UpdateBaseScale(void);
/* func_801D2C0C */
extern void Shisu_UpdateBase(void);
/* func_801D2DA8 */
extern void Shisu_UpdateTopping(void);
extern void Menu_DrawIcon(u16 sprite_x, u16 sprite_y, u8 icon_column, u8 shade_mode);
extern void Menu_DrawCommandRow(s16 x, s16 y, u8 row, u8 selected, s32 unused);
void        Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);

/* The item stacks the screen counts and consumes: held[] and used[] follow the same four items. */
typedef struct ShisuIngredients {
    /* 0x00 */ u8 held[SHISU_INGREDIENT_COUNT];
    /* 0x04 */ u8 used[SHISU_INGREDIENT_COUNT];
    /* 0x08 */ u8 rounds;       /* mixing rounds done, at most 8; nonzero commits the use */
    /* 0x09 */ u8 command;      /* 0 mixes, 1 leaves: left and right flip it */
    /* 0x0A */ u8 cursor;       /* the ingredient row the list opens on: up picks 3, down 0 */
    /* 0x0B */ u8 topping_size; /* the topping's g_ShisuScales index, 9-16 from D_80144FF9 */
} ShisuIngredients;

ASSERT_OFFSET(ShisuIngredients, used, 0x04);
ASSERT_SIZE(ShisuIngredients, 12);

FAKE_ALIAS_DECL(s8 g_ShisuDishRank);

FAKE_ALIAS_DECL(u8 g_MackerelBestCatch);
/* func_801D2308 */
extern void             Shisu_DrawDishModel(void* record);
/* D_801DA028 */
extern ShisuIngredients g_ShisuIngredients;
/* D_801DA034 */
extern s32              g_ShisuToppingRatioScore;
/* D_801DA038 */
extern s32              g_ShisuSeasoningRatioScore;
/* D_801DA03C */
extern s32              g_ShisuRoundScore;
/* D_801DA040 */
extern s32              g_ShisuBalanceScore;
extern s32              g_ShisuDishScore;
/* D_801DA048 */
extern ActorBase        g_ShisuBaseActor;
/* D_801DA0C0 */
extern ActorBase        g_ShisuToppingActor;

void Menu_DrawClutStrip(u8 clut_index);

void Menu_AdvancePanelY(void);
void Menu_DoNothing(void);
void Shisu_ToppingIdle(void);
void Shisu_TaskPanelIdle(void);
void Menu_UpdateShisuStep1(void);
void Menu_UpdateShisuStep2(void);
void Menu_RunShisuStep2Sub2(void);
void Menu_UpdateShisuStep3(void);
void Menu_UpdateShisuTask1(void);
void Menu_UpdateShisuTask3(void);
void Menu_SetState(void);
void Shisu_BaseHold(void);
void Shisu_Begin(void);
void Shisu_DropBase(void);
void Shisu_End(void);
void Shisu_FadeInStart(void);
void Shisu_FadeInWait(void);
void Shisu_FadeOutStart(void);
void Shisu_FadeOutWait(void);
void Shisu_RunCommandMenu(void);
void Shisu_RunIngredientMenu(void);
void Shisu_StartColorFade(void);
void Shisu_StepColorFade(void);
void Shisu_ToppingFall(void);
void Shisu_ToppingHold(void);
void Shisu_TurnBaseRight(void);
void Shisu_TurnBaseStep(void);
void Shisu_TurnToppingLeft(void);
void Shisu_TurnToppingRight(void);
void Shisu_TurnToppingStep(void);
void Shisu_UpdateCommandPanel(void);
void UI_CursorDrawPanel(void);
void Shisu_Task1PanelSlideIn(void);
void Shisu_Task1PanelSlideOut(void);
void Shisu_Task2PanelSlideOut(void);
/* func_801D1910 */
void Shisu_WaitModelsReady(void);
/* func_801D1A20 */
void Shisu_FadeColorsUp(void);

void Shisu_Task3PanelSetPosX(void);
/* func_801D32A0 */
void Shisu_Task3PanelSlideOut(void);

/* func_8015B2AC */
void SYS_TransformLightVector(s16* out, s32* in);
/* func_80164EF8 */
void Char_PreviewEquipStats(s32 index, u8* patch, u8* flags, u16* values);

void Menu_DrawCharacterPortrait(u16 sprite_x, u16 sprite_y, u8 atlas_index, u8 shade_mode);
s32  Char_GetExpForLevel(s32 character, s32 level);

#endif
