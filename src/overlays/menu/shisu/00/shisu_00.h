#ifndef OVERLAY_ETC_SHISU_00_H
#define OVERLAY_ETC_SHISU_00_H

/* The etc/shisu/00 overlay's local declarations. */

#include "shared/etc.h"
#include "platform/platform.h"

#define g_ScenarioState (*(struct ScenarioState*)&g_ScenarioState)

extern u8            D_80148656;
/* g_EmiOverlayHeader */
extern char          g_MenuStatFormat[];
/* The value formats Menu_DrawCharacterWindow prints. */
extern char          g_MenuCurrentValueFormat[];
extern char          g_MenuMaxValueFormat[];
/* D_801D0C18 */
extern char          g_MenuExperienceFormat[];
/* D_801D0C1C */
extern char          g_MenuExperienceBlank[];
extern SpriteRunPart g_MenuCharacterFrameSprites[47];
extern u8            D_801D9B3C[];
extern u8            D_801D9B44[];
extern char          g_MenuZennyFormat[];
/* D_801D0C2C */
extern char          g_MenuClockFormat[];
/* D_801D0D64 */
extern char          g_SaveSlotLevelFormat[];
/* D_801D0D68 */
extern char          g_SaveSlotTimeFormat[];
/* D_801D0D74 */
extern u8            g_SaveSlotTimeColon[];
/* D_801D0D78 */
extern u8            g_SaveCardPortLabelFirst[];
/* D_801D0D7C */
extern u8            g_SaveCardPortLabelSecond[];
/* Entries of the handler tables. */
#define SHISU_STEP_COUNT        5
#define SHISU_TASK_COUNT        4
#define SHISU_STEP1_COUNT       2
#define SHISU_STEP2_COUNT       3
#define SHISU_STEP2_SUB2_COUNT  5
#define SHISU_STEP3_COUNT       2
#define SHISU_TASK1_STATE_COUNT 3
#define SHISU_TASK2_STATE_COUNT 3
#define SHISU_TASK3_STATE_COUNT 3

/* How far above and below the ground the topping and base models start, in 16.16. */
#define SHISU_HEIGHT_BIAS       (512 << 16)

/* The overlay's step and sub-step handler pools; the tables are views into one callback run, selected by the shared menu step byte. */
/* D_801D96DC */
extern Callback      g_ShisuStepHandlers[SHISU_STEP_COUNT];
/* D_801D96F0 */
extern Callback      g_ShisuStep1SubStepHandlers[SHISU_STEP1_COUNT];
/* D_801D96F8 */
extern Callback      g_ShisuStep3SubStepHandlers[SHISU_STEP3_COUNT];
/* D_801D9700 */
extern Callback      g_ShisuStep2SubStepHandlers[SHISU_STEP2_COUNT];
/* D_801D970C */
extern Callback      g_ShisuStep2Sub2StepHandlers[SHISU_STEP2_SUB2_COUNT];
/* D_801D9720 */
extern Callback      g_ShisuBaseModeHandlers[];
/* D_801D9734 */
extern Callback      g_ShisuToppingModeHandlers[];
extern Callback      g_ShisuTaskStepHandlers[SHISU_TASK_COUNT];
/* D_801D975C */
extern Callback      g_ShisuTask1StepHandlers[SHISU_TASK1_STATE_COUNT];
/* D_801D9768 */
extern Callback      g_ShisuTask2StepHandlers[SHISU_TASK2_STATE_COUNT];
/* D_801D9774 */
extern Callback      g_ShisuTask3StepHandlers[SHISU_TASK3_STATE_COUNT];
extern SpriteRunPart g_MenuCaptionRight[4];
extern SpriteRunPart g_MenuClockCaption[6];
extern SpriteRunPart g_MenuCommandFrame[8];
extern SpriteRunPart g_MenuCommandFrameSelected[8];
FAKE_ALIAS_DECL(u8 g_MenuSelectValue);
extern u8*                g_ItemCategoryIds[];
extern u8*                g_ItemCategoryCounts[];
/* D_801D9780 */
extern SpriteRunPart      g_ShisuLine1Run[4];
/* D_801D978C */
extern SpriteRunPart      g_ShisuLine2Run[4];
extern u8                 D_801D9798[4];
extern u8                 D_801D979C[];
/* D_801D9960 */
extern SpriteRunPart      g_MenuListTab2OffSprites[4];
/* D_801D9978 */
extern SpriteRunPart      g_MenuListTab2OnSprites[4];
extern SpriteRunPart      g_MenuListTab1OffSprites[4];
extern SpriteRunPart      g_MenuListTab1OnSprites[4];
extern SpriteRunPart      g_MenuExperienceSprites[30];
/* D_801D9A60 */
extern u8                 g_MenuLabelAgility[];
/* D_801D9B5C */
extern u8                 g_MenuEquipRowIcons[];
/* D_801D9B64 */
extern u8                 g_MenuLabelEquip[];
extern u8                 D_801D9EF0[3];
extern u8                 D_801D9EF4[3];
extern MenuPortraitSprite g_MenuPortraitAtlas[12];
extern u8                 g_MenuStatLabels[24];
extern u8                 g_MenuLabelExp[4];
extern u8                 g_MenuLabelNext[8];
/* D_801D9688 */
extern u32                g_ShisuScales[];
extern u8                 g_MenuCaptionIcon[];
extern u8                 g_MenuClockColon[];
extern u8*                g_MenuCommandLabels[];
extern u8                 g_MenuCommandRows[][5];
extern u8*                g_MenuAbilityListNames[];
/* D_801DA088 */
extern s32                g_ShisuBaseScale;
extern s32                D_801DA098;
/* The two work pointers retail stores and then re-reads; volatile keeps the reload. */
extern s32* volatile D_801DA09C;
/* D_801DA0B4 */
extern s32 g_ShisuBaseAngle;
extern s32 D_801DA0FC;
extern s32 D_801DA110;
extern s32* volatile D_801DA114;
/* D_801DA12C */
extern s32  g_ShisuToppingAngle;
extern s32* D_801F501C;

extern const char g_MenuInventoryCountFormat[];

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
    /* 0x00 */ u8 held[4];
    /* 0x04 */ u8 used[4];
    /* 0x08 */ u8 rounds;       /* mixing rounds done, at most 8; nonzero commits the use */
    /* 0x09 */ u8 command;      /* 0 mixes, 1 leaves: left and right flip it */
    /* 0x0A */ u8 cursor;       /* the ingredient row the list opens on: up picks 3, down 0 */
    /* 0x0B */ u8 topping_size; /* the topping's g_ShisuScales index, 9-16 from D_80144FF9 */
} ShisuIngredients;

ASSERT_OFFSET(ShisuIngredients, used, 0x04);
ASSERT_SIZE(ShisuIngredients, 12);

FAKE_ALIAS_DECL(s8 D_80144E5E);

FAKE_ALIAS_DECL(u8 D_80144FF9);
FAKE_ALIAS_DECL(s16 D_80148364);
FAKE_ALIAS_DECL(u8 D_8014839C);
/* func_801D2308 */
extern void             Shisu_DrawDishModel(void* record);
/* D_801DA028 */
extern ShisuIngredients g_ShisuIngredients;
extern s32              D_801DA034;
extern s32              D_801DA038;
extern s32              D_801DA03C;
extern s32              D_801DA040;
extern s32              g_ShisuDishScore;
extern Actor            D_801DA048;
extern u8               D_801DA04E;
extern s32              D_801DA084;
/* D_801DA0A5 */
extern s8               g_ShisuBase[3];
extern u8               g_ShisuBaseR;
extern u8               g_ShisuBaseG;
extern u8               g_ShisuBaseB;
extern Actor            D_801DA0C0;
extern u8               D_801DA0C6;
/* D_801DA100 */
extern u32              g_ShisuToppingScale;
/* kept: Shisu_UpdateToppingScale reads the tint bytes as three globals; one array shares their base register and leaves it eight bytes short. */
/* D_801DA11D */
extern s8               g_ShisuTopping[3];
extern u8               g_ShisuToppingR;
extern u8               g_ShisuToppingG;
extern u8               g_ShisuToppingB;

void Menu_DrawClutStrip(u8 clut_index);

void Menu_AdvancePanelY(void);
void Menu_DoNothing(void);
void Menu_DoNothing_801D2DE4(void);
void Menu_DoNothing_801D2FE0(void);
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
#endif
