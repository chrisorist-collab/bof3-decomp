#ifndef OVERLAY_SCENARIO_SCENA08_00_H
#define OVERLAY_SCENARIO_SCENA08_00_H

/* The scenario/scena08/00 overlay's local declarations. Only this image
 * includes the file. */

#define SCENE_ACTOR_DISPATCH_COUNT     3
#define SCENE_ACTOR_MODE_HANDLER_COUNT 12
#define SCENE_ACTOR_STEP_HANDLER_COUNT 3
#define SCENE_ENTITY_DISPATCH_COUNT    3
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      12
#include "overlays/scenario/scenario.h"
#include "shared/AreaSprite.h"

enum {
    SCENA08_BILLBOARD_MODES_COUNT   = 2,
    SCENA08_REUNION_ORDER_COUNT     = 2,
    SCENA08_VIGNETTE_MODES_COUNT    = 2,
    SCENA08_ADULT_SPARK_STEPS_COUNT = 3,
    SCENA08_SLASH_LINE_MODES_COUNT  = 6,
    SCENA08_SWEEP_TRAIL_STEPS_COUNT = 6,
    SCENA08_SHADOW_LEAP_MODES_COUNT = 10,
    SCENA08_CAMERA_WORK_BYTES       = 0x20,
    SCENA08_REUNION_RECORDS_COUNT   = 32,
    SCENA08_WORK_SCRATCH_BYTES      = 0x20,
    SCENA08_RIPPLE_WAVES_COUNT      = 64,
};

#define SCRATCH_ROW_STRIDE              0x28
#define SCRATCH_ROW_OFFSET              0x00

/* Retail PS1 starts shifting at index 64 (off-by-one past the 64-entry ripple buffer);
 * non-matching builds clamp to the last valid index (63) to avoid OOB writes. */
#define SCENA08_RIPPLE_WAVE_SHIFT_START (SCENA08_RIPPLE_WAVES_COUNT PORT(-1))

/* D_800E4C1E declared in area/area.h. */

/* D_801FE894 */
/* D_801FE8D0 */
extern Callback g_SceneBillboardModes[SCENA08_BILLBOARD_MODES_COUNT];
/* D_801FE8E4 */
extern Callback g_SceneSweepTrailSteps[SCENA08_SWEEP_TRAIL_STEPS_COUNT];

/* A billboard row of the sprite work table: the world point it stands on, its shade and its size word. */
typedef struct Scena08Billboard {
    u8     active; /* +0x00 */
    u8     timer;  /* +0x01 */
    u8     stage;  /* +0x02 */
    u8     shade;  /* +0x03 */
    VECTOR pos;    /* +0x04 */
    VECTOR vel;    /* +0x14 */
    u32    size;   /* +0x24 */
} Scena08Billboard;

ASSERT_OFFSET(Scena08Billboard, size, 0x24);
ASSERT_SIZE(Scena08Billboard, 0x28);

#define SCENE_BILLBOARDS    AREA_WORK_AS(Scena08Billboard)

/* The SCENA08_SPARK_COUNT falling sparks at AREA_WORK; FallingSpark is in scenario.h. */
#define SCENA08_SPARK_COUNT 8U

/* The panel trail work record: the same 32-point record scena07 keeps after its sparks. */
#define SCENA08_TRAIL       MEM_PTR(Trail, AREA_WORK + SCENA08_SPARK_COUNT * sizeof(FallingSpark))

extern void (*g_SceneAdultSparkSteps[SCENA08_ADULT_SPARK_STEPS_COUNT])(FallingSpark* spark);

/* D_801FE908 */
extern Callback g_SceneVignetteModes[SCENA08_VIGNETTE_MODES_COUNT];
/* D_801FE910 */
extern Callback g_SceneShadowLeapModes[SCENA08_SHADOW_LEAP_MODES_COUNT];

/* D_801FE938 */
extern Callback g_SceneSlashLineModes[SCENA08_SLASH_LINE_MODES_COUNT];
/* D_801FE9A0 */
extern u8       g_SceneReunionRecords[SCENA08_REUNION_RECORDS_COUNT];
/* D_801FE9C0 */
/* D_801FE9EC */
extern u16      g_SceneRippleWaves[SCENA08_RIPPLE_WAVES_COUNT];
/* D_801FEA6C */
extern u8       g_SceneActiveCamSlot;
/* D_801FEA70: kept as separate globals; folding hoists a shared base under GCC 2.7.2. */
extern u8       g_SceneSavedFacing;
/* D_801FEA74 */
extern s32      g_SceneSavedPosX;
/* D_801FEA78 */
extern s32      g_SceneSavedPosY;
/* The party battle order the transition restores when it ends. */
/* D_801FEA7C */
extern u8       g_SceneReunionOrder[SCENA08_REUNION_ORDER_COUNT];

/* func_801F8D98 */
void Area_TrailUpdate(Trail* trail);

void Area_TrailDraw(Trail* trail);
/* func_801FE12C */
void Scene_ReplacePassportWithOldPassport(void);

/* The two screen-effect steps of 348.c. */
#define SCENA08_SCREEN_EFFECT_STEP(work, step)                                                           \
    Scene_DrawRippleDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, (s16)SELF(Actor)->sort_key); \
    (work) = SELF(Actor);                                                                                \
    (work)->sort_key += (step);                                                                          \
    if (--(work)->frame_cells == 0) {                                                                    \
        Actor_Clear();                                                                                   \
    }

/* The two sparkle steps of 348.c: stir the seed, advance the frame counters and move to the next mode after `reset` frames. They differ only in `reset`. */
#define SCENA08_SPARKLE_STEP(count, timer, reset)            \
    Scene_StepRippleOrb();                                   \
    SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK);        \
    if ((SELF(Actor)->frame_cells & 3) == 0) {               \
        SELF(Actor)->script_section += 1;                    \
    }                                                        \
    (count)                  = SELF(Actor)->sort_key + 1;    \
    (timer)                  = SELF(Actor)->frame_cells - 1; \
    SELF(Actor)->frame_cells = (timer);                      \
    SELF(Actor)->sort_key    = (count);                      \
    if ((timer) == 0) {                                      \
        SELF(Actor)->frame_cells = (reset);                  \
        SELF(Actor)->header.mode += 1;                       \
    }

/* The two sparkle starts of 348.c: seed the frame counters, stir the seed 0x40 times and play `cue`. They differ only in `cue`. */
#define SCENA08_SPARKLE_START(i, cue)                     \
    SELF(Actor)->frame_cells = 0x20;                      \
    SELF(Actor)->sort_key    = 0;                         \
    SELF(Actor)->script_pc   = 0;                         \
    for ((i) = 0; (i) < 0x40; (i)++) {                    \
        SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK); \
        Scene_PushRippleWave(SELF(Actor)->script_pc);     \
    }                                                     \
    SELF(Actor)->script_section = 0;                      \
    SND_SEPlay(cue);                                      \
    SELF(Actor)->header.mode += 1;

extern u8 D_80181B17;
extern u8 D_80181B18;

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_ModeStart(void);

void Scene_BillboardEmitterInit(void);
void Scene_BillboardEmitterRun(void);
void Scene_BillboardEmitterEnd(void);
void Scene_SparkleStart(void);
void Scene_SparkleGrow(void);
void Scene_SparkleWait(void);
void Scene_SparkleShrink(void);
void Scene_SparkleRingTighten(void);
void Scene_SparkleRingGrow(void);
void Scene_SmallSparkleStart(void);
void Scene_SmallSparkleGrow(void);
void Scene_SmallSparkleWait(void);
void Scene_SmallSparkleRingTighten(void);
void Scene_StartRippleDisc(void);
void Scene_SparkleRingShrink(void);
void Scene_SparkEmitterInit(void);
void Scene_StepSweepTrail(void);
void Scene_SparkEmitterRun(void);
void Scene_SparkEmitterEnd(void);
void Scene_StartTrailSweep(void);
void Scene_AdvanceTrailSweep(void);
void Scene_ResetTrailSweep(void);
void Scene_RetractTrailSweep(void);
void Scene_HoldTrailSweep(void);
void Scene_FadeTrailSweep(void);
void Scene_SparkStepGlow(FallingSpark* spark);
void Actor_Wait(Actor* actor);
void Scene_SparkStepFly(FallingSpark* spark);
void Scene_HoldMineVignette(void);
void Scene_ClearActor(void);
void Scene_WaitShadowLeap(void);
void Scene_StartShadowArc(void);
void Scene_StepShadowWest(void);
void Scene_StepShadowSouth(void);
void Scene_StartShadowExit(void);
void Scene_StepShadowExit(void);
void Scene_StartFarmShadow(void);
void Scene_StepFarmShadow(void);
void Scene_StartMikbaShadow(void);
void Scene_StepMikbaShadow(void);
void Scene_InitSlashLine(void);
void Scene_SweepSlashLine(void);
void Scene_CloseSlashLine(void);
void Scene_StepAdvanceActorMode(void);
void Scene_EndSlashLine(void);
void Scene_ClearSlashLine(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_CheckAdultStep(s32 x, s32 y);
s8   Scene_CheckAdultArrive(s32 x, s32 y);
void Scene_ModeIdle(void);
void Scene_RunAdultAwakening(void);
void Scene_EnterDaunaMine(void);
void Scene_RunMineDragon(void);
void Scene_RunMineWages(void);
void Scene_RunMineDeparture(void);
void Scene_OgreRoadRun(void);
void Scene_RunMcNeilRest(void);
void Scene_RunHouseMemory(void);
void Scene_RunManorVisit(void);
void Scene_RunSynCity(void);
void Scene_RunMikbaFight(void);
void Scene_BeginMcNeilTalk(void);
void Scene_BeginMcNeilRest(void);
void Scene_BeginSynCity(void);
void Scene_SetPartyWhelp(void);
void Scene_SetPartyRyuAdult(void);
void Party_JoinGarr(void);
void Party_LoadRyuGarr(void);
void Scene_SetPartyRyuAdultGarrNinaAdult(void);
void Party_JoinRyuNinaReiAdult(void);
void Party_LoadRyuNinaRei(void);
void Party_RemoveGarr(void);

void                    Scene_RunActorStep(void);
void                    Scene_RunFrame(void);
extern ScenarioHandlers g_Scenario08Handlers;
/* D_801FE9CC */
extern PORT(const) Callback g_Scenario08RunHandlers[SCENARIO_08_RUN_HANDLER_COUNT];
/* D_801FE9E8 */
extern PORT(const) Callback g_Scenario08DispatchHandlers[SCENARIO_08_DISPATCH_HANDLER_COUNT];

void GFX_DrawFan(Pos2* point, s16 radius, u16 angle, u8 color);
u32  MATH_AverageAngle(u16 a, u16 b);

#endif
