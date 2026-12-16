#ifndef OVERLAY_SCENARIO_SCENA07_00_H
#define OVERLAY_SCENARIO_SCENA07_00_H

/* The scenario/scena07/00 overlay's local declarations. Only this image
 * includes the file. */

#define SCENE_ACTOR_DISPATCH_COUNT     5
#define SCENE_ACTOR_STEP_HANDLER_COUNT 3
#define SCENE_ENTITY_DISPATCH_COUNT    10
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      9
#include "overlays/scenario/scenario.h"
#include "platform/platform.h"

enum {
    SCENA07_POSITION_DISPATCH_COUNT = 1,
    SCENA07_AREA_TINT_STEPS_COUNT   = 2,
    SCENA07_LEFT_RING_STEPS_COUNT   = 2,
    SCENA07_PAD_12_BYTES            = 2,
    SCENA07_PAD_39D6_BYTES          = 2,
    SCENA07_PAD_512_BYTES           = 2,
    SCENA07_RIGHT_RING_STEPS_COUNT  = 2,
    SCENA07_SPHERE_STEPS_COUNT      = 2,
    SCENA07_RING_SPARK_STEPS_COUNT  = 3,
    SCENA07_SPARK_CALLBACKS_COUNT   = 3,
    SCENA07_STREAK_STEPS_COUNT      = 3,
    SCENA07_COLUMN_STEPS_COUNT      = 4,
    SCENA07_PAD_420_BYTES           = 4,
    SCENA07_TOWER_SHAKE_Y_COUNT     = 4,
    SCENA07_COLUMN_DELTAS_COUNT     = 8,
    SCENA07_COLUMN_MASKS_COUNT      = 8,
    SCENA07_DROP_TRAIL_STEPS_COUNT  = 8,
    SCENA07_GLIDE_TRAIL_STEPS_COUNT = 8,
    SCENA07_POSITIONS_COUNT         = 8,
    SCENA07_RING_COUNT              = 8,
    SCENA07_SPARKS_COUNT            = 8,
    SCENA07_STREAK_COUNTS_COUNT     = 8,
    SCENA07_STREAK_MASKS_COUNT      = 8,
    SCENA07_VOLCANO_SPAWNS_COUNT    = 12,
    SCENA07_FLAG_ALIAS_BYTES        = 16,
    SCENA07_RUBBLE_DELAYS_COUNT     = 16,
    SCENA07_RING_STEP_COUNT         = 32,
    SCENA07_EFFECTS_COUNT           = 64,
    SCENA07_RUBBLE_RECORDS_COUNT    = 240,
    SCENA07_SCREEN_COUNT            = 482,
    SCENA07_SHADE_COUNT             = 482,
    SCENA07_VERTICES_COUNT          = 482,
    SCENA07_SPHERE_QUAD_COUNT       = 512,
};

/* D_800E4C1E declared in area/area.h. */
/* D_801FDD48 */
extern Callback g_SceneAreaTintSteps[SCENA07_AREA_TINT_STEPS_COUNT];
/* D_801FDD50 */
extern Callback g_SceneDropTrailSteps[SCENA07_DROP_TRAIL_STEPS_COUNT];
/* D_801FDD70 */
extern Callback g_SceneStreakSteps[SCENA07_STREAK_STEPS_COUNT];
/* D_801FDD8C */
extern Callback g_SceneColumnSteps[SCENA07_COLUMN_STEPS_COUNT];
/* D_801FDDAC */
extern Callback g_SceneRightRingSteps[SCENA07_RIGHT_RING_STEPS_COUNT];
/* D_801FDDB4 */
extern Callback g_SceneRingSparkSteps[SCENA07_RING_SPARK_STEPS_COUNT];
/* D_801FDDC0 */
extern Callback g_SceneLeftRingSteps[SCENA07_LEFT_RING_STEPS_COUNT];
/* D_801FDDC8 */
extern Callback g_SceneSphereSteps[SCENA07_SPHERE_STEPS_COUNT];
/* D_801FDDD0 */
extern Callback g_SceneGlideTrailSteps[SCENA07_GLIDE_TRAIL_STEPS_COUNT];
/* D_801FDDF0 */
extern void (*g_SceneSparkCallbacks[SCENA07_SPARK_CALLBACKS_COUNT])(FallingSpark* spark);

/* One 32-byte row of SceneSphereWork.effects; a row is free while active is 0. */
typedef struct SceneEffectRow {
    u8  active;      /* +0x00 */
    u8  unk_1;       /* +0x01 */
    u8  life;        /* +0x02 */
    u8  pad_03;      /* +0x03 */
    s32 x;           /* +0x04 */
    s32 y;           /* +0x08 */
    s32 z;           /* +0x0C */
    s32 pad_10;      /* +0x10 */
    s32 half_height; /* +0x14 */
    s32 vz;          /* +0x18 */
    s32 floor_z;     /* +0x1C */
} SceneEffectRow;

ASSERT_OFFSET(SceneEffectRow, x, 0x04);
ASSERT_OFFSET(SceneEffectRow, floor_z, 0x1C);
ASSERT_SIZE(SceneEffectRow, 0x20);

/* The spawn rows func_801FC094 reads. */
typedef struct SceneTimerSpawn {
    u16 x;     /* +0x0 */
    u16 y;     /* +0x2 */
    s16 timer; /* +0x4 */
} SceneTimerSpawn;

ASSERT_OFFSET(SceneTimerSpawn, y, 0x02);
ASSERT_OFFSET(SceneTimerSpawn, timer, 0x04);
ASSERT_SIZE(SceneTimerSpawn, 6);
/* D_801FDD7C */
extern u8              g_SceneStreakMasks[SCENA07_STREAK_MASKS_COUNT];
/* D_801FDD84 */
extern u8              g_SceneStreakCounts[SCENA07_STREAK_COUNTS_COUNT];
/* D_801FDD9C */
extern u8              g_SceneColumnMasks[SCENA07_COLUMN_MASKS_COUNT];
/* D_801FDDA4 */
extern u8              g_SceneColumnDeltas[SCENA07_COLUMN_DELTAS_COUNT];
/* D_801FDE40 */
extern SceneTimerSpawn g_SceneVolcanoSpawns[SCENA07_VOLCANO_SPAWNS_COUNT];
/* D_801FDE88 */
extern u8              g_SceneTowerShakeY[SCENA07_TOWER_SHAKE_Y_COUNT];
/* D_801FDE8C */
extern u8              g_SceneRubbleRecords[SCENA07_RUBBLE_RECORDS_COUNT];
/* D_801FDF7C */
extern u8              g_SceneRubbleDelays[SCENA07_RUBBLE_DELAYS_COUNT];
/* D_801FDF8C */
/* D_801FDFC4 */
extern u8              g_SceneSparkGlowPlayed;

/* The record D_801FDFBC points at: a world position the burst draws around and its size. */
typedef struct Scena07Burst {
    VECTOR pos;
    u16    shade;
    u8     pad_12[SCENA07_PAD_12_BYTES];
} Scena07Burst;

ASSERT_SIZE(Scena07Burst, 0x14);

/* The burst position record the start step fills. */
#define SCENA07_BURST_RECORD (&SCENE_SPHERE_WORK->burst)

/* D_801FDFBC */
extern Scena07Burst* g_SceneBurstRecord;

/* The burst buffer D_801FDFC0 points at, at g_SceneBurstRings. */
typedef struct Scena07BurstBuffer {
    VECTOR  pos;                                                 /* 0x000 */
    DVECTOR points[SCENA07_RING_COUNT][SCENA07_RING_STEP_COUNT]; /* 0x010 */
    u8      shade[SCENA07_RING_COUNT][SCENA07_RING_STEP_COUNT];  /* 0x410 */
    u16     angle;                                               /* 0x510 */
    u8      pad_512[SCENA07_PAD_512_BYTES];
    VECTOR  light_dir; /* 0x514 */
} Scena07BurstBuffer;

ASSERT_OFFSET(Scena07BurstBuffer, points, 0x10);
ASSERT_OFFSET(Scena07BurstBuffer, shade, 0x410);
ASSERT_OFFSET(Scena07BurstBuffer, angle, 0x510);
ASSERT_OFFSET(Scena07BurstBuffer, light_dir, 0x514);
ASSERT_SIZE(Scena07BurstBuffer, 0x524);

/* The area work memory (AREA_WORK) of this overlay: each table sits where its code puts it; the vertex and quad tables are the burst sphere. */
typedef struct SceneSphereWork {
    FallingSpark       sparks[SCENA07_SPARKS_COUNT]; /* 0x000 */
    Trail              panel_trail;                  /* 0x0E0 32 points of 0x18 bytes */
    u8                 pad_420[SCENA07_PAD_420_BYTES];
    Scena07BurstBuffer burst_buffer;                            /* 0x424 */
    Scena07Burst       burst;                                   /* 0x948 */
    SceneEffectRow     effects[SCENA07_EFFECTS_COUNT];          /* 0x95C */
    SVECTOR            vertices[SCENA07_VERTICES_COUNT];        /* 0x115C pole, 15 rings of 32, pole */
    DVECTOR            screen[SCENA07_SCREEN_COUNT];            /* 0x206C one projected point per vertex */
    u16    quads[SCENA07_SPHERE_QUAD_COUNT][QUAD_VERTEX_COUNT]; /* 0x27F4 32 cap + 14 x 32 band + 32 cap quads */
    u8     shade[SCENA07_SHADE_COUNT]; /* 0x37F4 one tone per vertex; D_800E81D8 follows after 2 pad bytes */
    u8     pad_39D6[SCENA07_PAD_39D6_BYTES];
    VECTOR normal; /* 0x39D8 the light direction D_800E81D8..D_800E81E0 */
} SceneSphereWork;

ASSERT_OFFSET(SceneSphereWork, panel_trail, 0x0E0);
ASSERT_OFFSET(SceneSphereWork, burst_buffer, 0x424);
ASSERT_OFFSET(SceneSphereWork, burst, 0x948);
ASSERT_OFFSET(SceneSphereWork, effects, 0x95C);
ASSERT_OFFSET(SceneSphereWork, vertices, 0x115C);
ASSERT_OFFSET(SceneSphereWork, screen, 0x206C);
ASSERT_OFFSET(SceneSphereWork, quads, 0x27F4);
ASSERT_OFFSET(SceneSphereWork, shade, 0x37F4);
ASSERT_OFFSET(SceneSphereWork, normal, 0x39D8);
ASSERT_SIZE(SceneSphereWork, 0x39E8);

#define SCENE_SPHERE_WORK MEM_PTR(SceneSphereWork, AREA_WORK)

/* D_800E81D8..E0 declared in area/area.h. */
/* D_801FDFC0 */
extern Scena07BurstBuffer* g_SceneBurstBuffer;
/* func_801F9330 */
void                       Scene_DrawBurstRings(Scena07BurstBuffer* buffer);

/* The burst rotation step Scene_TurnBurstRight and Scene_TurnBurstLeft share. Every change must keep both members matching. */
static inline void Scene_TurnBurst(s32 step) {
    Scene_DrawBurstRings(g_SceneBurstBuffer);
    if (SELF(Actor)->vel.x >= 9) {
        g_SceneBurstBuffer->angle += step;
    }
    if (--SELF(Actor)->vel.x == 0) {
        Actor_Clear();
    }
}

/* func_801F81D4 */
void Scene_SparkDraw(FallingSpark* spark);

/* The position setup func_801F7A30 and func_801F7D6C share. Every change must keep both members matching. */
static inline void Scene_PlaceAtLead(void) {
    SELF(Actor)->pos.x.fixed = g_Game.members[0].pos.x.fixed;
    SELF(Actor)->pos.y.fixed = g_Game.members[0].pos.y.fixed;
    {
        Coord sample_x = {SELF(Actor)->pos.x.fixed};
        Coord sample_y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
    }
}

/* func_801F88B8 */
void Area_TrailUpdate(Trail* trail);

void      Area_TrailDraw(Trail* trail);
/* D_801FDFC8 */
extern u8 g_SceneSparkRisePlayed;

/* The panel's trail in the work memory: 32 points of 0x18 bytes. kept: a folded constant, so a symbol cannot replace it without growing every panel step. */
#define SCENA07_TRAIL (&SCENE_SPHERE_WORK->panel_trail)

/* The panel fade step Scene_PanelFadeStep and func_801F80F0 share. Every change must keep both members matching. */
#define SCENA07_PANEL_FADE_STEP()    \
    Area_TrailUpdate(SCENA07_TRAIL); \
    Area_TrailDraw(SCENA07_TRAIL);   \
    g_SceneTrailWidth -= 0xC;        \
    if (--SELF(Actor)->timer == 0) { \
        SELF(Actor)->header.step++;  \
    }

/* The panel brighten step Scene_PanelBrightenStep and func_801F805C share. Every change must keep both members matching. */
#define SCENA07_PANEL_BRIGHTEN_STEP() \
    Area_TrailUpdate(SCENA07_TRAIL);  \
    Area_TrailDraw(SCENA07_TRAIL);    \
    g_SceneTrailWidth += 6;           \
    if (--SELF(Actor)->timer == 0) {  \
        SELF(Actor)->timer = 32;      \
        SELF(Actor)->header.step++;   \
    }

/* D_801FDD14 */

FAKE_ALIAS_DECL(u8 g_Scenario6Flags[SCENA07_FLAG_ALIAS_BYTES]);
/* D_801FDFA0 */
extern u8       g_ScenePositions[SCENA07_POSITIONS_COUNT];
/* D_801FDFA8 */
extern Callback g_ScenePositionDispatch[SCENA07_POSITION_DISPATCH_COUNT];

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);

/* func_801F7364 */
void Scene_HoldDropPanel(void);

void Scene_RunActorStep(void);
void Scene_StepAreaTint(void);
void Scene_UpdateDropTrail(void);
void Scene_UpdateStreak(void);
void Scene_UpdateColumn(void);
void Scene_UpdateRightRing(void);
void Scene_UpdateRingSpark(void);
void Scene_UpdateLeftRing(void);
void Scene_UpdateSphere(void);
void Scene_UpdateGlideTrail(void);
void Scene_SparkEmitterInit(void);
void Scene_SparkEmitterRun(void);
void Scene_InitAreaTint(void);
void Scene_FadeAreaTint(void);
void Scene_InitDropTrail(void);
void Scene_TrailDropStep(void);
void Scene_TrailWaitSound(void);
void Scene_PanelBrightenStep(void);
void Scene_PanelFadeStep(void);
void Scene_EndDropPanel(void);
void Scene_ClearActor(void);
void Scene_EffectEmitterInit(void);
void Scene_EffectEmitterRun(void);
void Scene_EffectEmitterEnd(void);
void Scene_BurstColumnStart(void);
void Scene_BurstColumnRise(void);
void Scene_BurstColumnGrow(void);
void Scene_BurstColumnLift(void);
void Scene_BurstRingsStart(void);
void Scene_TurnBurstRight(void);
void Scene_InitRingSparks(void);
void Scene_BurstRingsRun(void);
void Scene_RunSparksThenClear(void);
void Scene_BurstRingsStartAtLead(void);
void Scene_TurnBurstLeft(void);
void Scene_InitLightSphere(void);
void Scene_StepLightSphere(void);
void Scene_TrailPrime(void);
void Scene_TrailGlideStep(void);
void Scene_HoldGlideTrail(void);
void Scene_BrightenGlidePanel(void);
void Scene_FadeGlidePanel(void);
void Scene_HoldGlidePanel(void);
void Scene_EndGlidePanel(void);
void Scene_ClearGlidePanel(void);
void Scene_SparkStepGlow(FallingSpark* spark);
void Actor_Wait(Actor* actor);
void Scene_RiseSpark(FallingSpark* spark);
void Scene_InitAngelChapter(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_CheckAngelStep(s32 x, s32 y);
s8   Scene_BeginGisshanFight(s32 x, s32 y);
s8   Scene_DispatchByPosition(s32 x, s32 y);
void Scene_ModeIdle(void);
void Scene_RunDolphinIntro(void);
void Scene_RunDolphinBattle(void);
void Scene_FairyVillageDolphinRun(void);
void Scene_RunGisshanBattle(void);
void Scene_RunUrkanCamp(void);
void Scene_RunAngelTower(void);
void Scene_RunLoanedGear(void);
void Scene_WaitTidalNotice(void);
void Scene_TriggerUrkanTalk(Actor* actor);
void Scene_GrantGuildLetter(Actor* actor);
void Scene_TriggerTowerDoor(Actor* actor);
void Scene_BeginLoanWeapon(void);
void Scene_BeginLoanArmor(void);
void Scene_BeginAngelTower(void);
void Scene_SetPartyRyuYoungNinaYoungMomo(void);
void Scene_SetPartyRyuYoungNinaYoungGarr(void);
void Party_RemoveThirdMember(void);
void Party_RemoveCompanions(void);

void                    Scene_SparkEmitterEnd(void);
void                    Scene_RunFrame(void);
extern ScenarioHandlers g_Scenario07Handlers;
/* D_801FDFAC */
extern PORT(const) Callback g_Scenario07RunHandlers[SCENARIO_07_RUN_HANDLER_COUNT];
/* D_801FDFB4 */
extern PORT(const) Callback g_Scenario07DispatchHandlers[SCENARIO_07_DISPATCH_HANDLER_COUNT];

void GFX_DrawFan(Pos2* point, s16 radius, u16 angle, u8 color);
u32  MATH_AverageAngle(u16 a, u16 b);

#endif
