#ifndef OVERLAY_SCENARIO_SCENA03_00_H
#define OVERLAY_SCENARIO_SCENA03_00_H

/* The scenario/scena03/00 overlay's local declarations. */
#define SCENE_ACTOR_DISPATCH_COUNT     9
#define SCENE_ACTOR_MODE_HANDLER_COUNT 3
#define SCENE_ENTITY_DISPATCH_COUNT    3
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      9
#include "overlays/scenario/scenario.h"

enum {
    SCENA03_WYNDIA_CELL_HANDLERS_COUNT = 1,
    SCENA03_FAST_TREMOR_STEPS_COUNT    = 2,
    SCENA03_BURST_HANDLERS_COUNT       = 3,
    SCENA03_EMITTER_HANDLERS_COUNT     = 3,
    SCENA03_RAY_HANDLERS_COUNT         = 3,
    SCENA03_SLOW_TREMOR_STEPS_COUNT    = 4,
    SCENA03_DISC_HANDLERS_COUNT        = 5,
    SCENA03_BURST_ARM_HANDLERS_COUNT   = 6,
    SCENA03_WYNDIA_CELL_TRIGGERS_COUNT = 8,
    SCENA03_AFTERIMAGE_SETUP_COUNT     = 16,
    SCENA03_FADE_PAIR_SETUP_COUNT      = 20,
};

#define SCENE_GLYPH_BLIT_COUNT 4

/* The line record Scene_RayDrawLine draws at +0x0C of the task row. */
typedef struct Scena03Line {
    s16   radius;      /* +0x00 */
    s16   yaw;         /* +0x02 */
    s16   pitch;       /* +0x04 */
    s16   start_scale; /* +0x06 */
    s16   end_scale;   /* +0x08 */
    RGBU8 color;       /* +0x0A */
    u8    pad_0D;
} Scena03Line;

ASSERT_OFFSET(Scena03Line, start_scale, 0x06);
ASSERT_OFFSET(Scena03Line, color, 0x0A);
ASSERT_SIZE(Scena03Line, 0x0E);

/* The ray actor keeps its line record over its velocity, at +0x0C of the task row. */
#define SCENE_RAY_LINE ((Scena03Line*)&SELF(Actor)->vel)

typedef struct Scena03Quad {
    Vec3S32 pos;                       /* +0x00 centre */
    VECTOR  corner[QUAD_VERTEX_COUNT]; /* +0x0C the centre plus a rotated offset, placed by Scene_ArmBuildQuad */
    s16     angle;                     /* +0x4C offset direction */
    s16     rotation_y;                /* +0x4E */
    s16     rotation_z;                /* +0x50 */
    s16     length;                    /* +0x52 offset length */
} Scena03Quad;

ASSERT_OFFSET(Scena03Quad, pos, 0x00);
ASSERT_OFFSET(Scena03Quad, corner, 0x0C);
ASSERT_OFFSET(Scena03Quad, angle, 0x4C);
ASSERT_OFFSET(Scena03Quad, length, 0x52);
ASSERT_SIZE(Scena03Quad, 0x54);

FAKE_ALIAS_DECL(u8 g_Scenario3FlagByte2);
FAKE_ALIAS_DECL(u8 g_PartyFieldOrderSlot1);
FAKE_ALIAS_DECL(u8 g_PartyFieldOrderSlot2);
FAKE_ALIAS_DECL(u8 g_PartyBattleOrderSlot2);
/* D_8014600E and D_801468E4 declared in game/state.h and sys/actor.h. */
FAKE_ALIAS_DECL(s16 g_AreaCameraAngleY);
/* D_801FCF24 */
/* D_801FCF30 */
extern u8               g_SceneAfterimageSetup[SCENA03_AFTERIMAGE_SETUP_COUNT];
/* D_801FCF40 */
extern DVECTOR          g_SceneGlyphBlits[SCENE_GLYPH_BLIT_COUNT];
/* D_801FCF5C */
extern u8               g_SceneFadePairSetup[SCENA03_FADE_PAIR_SETUP_COUNT];
/* D_801FCF70 */
extern Callback         g_SceneBurstArmHandlers[SCENA03_BURST_ARM_HANDLERS_COUNT];
/* D_801FCF88 */
extern Callback         g_SceneBurstHandlers[SCENA03_BURST_HANDLERS_COUNT];
/* D_801FCF94 */
extern Callback         g_SceneEmitterHandlers[SCENA03_EMITTER_HANDLERS_COUNT];
/* D_801FCFA0 */
extern Callback         g_SceneRayHandlers[SCENA03_RAY_HANDLERS_COUNT];
/* D_801FCFAC */
extern Callback         g_SceneDiscHandlers[SCENA03_DISC_HANDLERS_COUNT];
extern ScenarioHandlers g_Scenario03Handlers;

/* D_801FD004 */
extern s8 g_SceneSlowTremorSteps[SCENA03_SLOW_TREMOR_STEPS_COUNT];
/* D_801FD008 */
extern s8 g_SceneFastTremorSteps[SCENA03_FAST_TREMOR_STEPS_COUNT];
/* D_801FD00C */
/* D_801FD030 */
extern u8 g_SceneWyndiaCellTriggers[SCENA03_WYNDIA_CELL_TRIGGERS_COUNT];
/* D_801FD038 */
extern PORT(const) Callback g_SceneWyndiaCellHandlers[SCENA03_WYNDIA_CELL_HANDLERS_COUNT];

/* The camera nudges of 270.c: step the scroll words by the table entry picked with the low bits of the facing counter. They differ only in table and mask. */
#define SCENA03_NUDGE_SCROLL(table, mask)                   \
    do {                                                    \
        u16* scroll;                                        \
        u16  dir;                                           \
                                                            \
        dir    = g_ScenarioState.timer & (mask);            \
        scroll = (u16*)&COORD_INT(g_Game.members[0].pos.z); \
        *scroll += (table)[dir] * 16;                       \
        g_PartyFollower1Height += (table)[dir] * 16;        \
    } while (0)

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
/* func_801F8DE4 */
void Scene_InitWyndiaChapter(void);
void Party_JoinNinaYoung(void);
void Party_ResetToRyuYoung(void);
void Scene_PromptBoumoreBurst(void);
void Scene_RemoveNina(void);

void Scene_SpawnAfterimages(void);
void Scene_StepAfterimages(void);
void Scene_FadePairStart(void);
void Scene_FreePaletteFades(void);
void Scene_InitBurstArm(void);
void Scene_ExtendBurstArm(void);
void Scene_WidenBurstArm(void);
void Scene_HoldBurstArm(void);
void Scene_SpinBurstArm(void);
void Scene_CollapseBurstArm(void);
void Scene_BurstStart(void);
void Scene_BurstSpawn(void);
void Scene_BurstWait(void);
void Scene_InitRayEmitter(void);
void Scene_StepRayEmitter(void);
void Scene_ClearActor(void);
void Scene_RayStart(void);
void Scene_RayDraw(void);
void Scene_RayClear(void);
void Scene_DiscGrow(void);
void Scene_DiscPulse(void);
void Area_ShrinkDisc(void);
void Scene_DiscClear(void);
void Scene_RunFrame(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_CheckWyndiaStep(s32 entry_x, s32 entry_y);
s8   Scene_CheckWyndiaArrive(s32 x, s32 y);
s8   Scene_CheckWyndiaCell(s32 entry_x, s32 entry_y);
void Scene_ModeIdle(void);
void Scene_RunMyrnegAwakening(void);
void Scene_RunMyrnegEntry(void);
void Scene_RunCastlePrison(void);
void Scene_WyndiaLowerRun(void);
void Scene_RunGenmelArrival(void);
void Scene_RunBoumoreClimb(void);
void Scene_RunBoumoreBurst(void);
void Scene_RunBoumoreWarp(void);
void Scene_WyndiaLowerBegin(void* entity, void* bits);
void Scene_FindFirstKid(void* entity, void* flags);
void Scene_FindSecondKid(void* entity, void* flags);
void Scene_FindThirdKid(void* entity, void* flags);
void Scene_FindFourthKid(void* entity, void* flags);
void Scene_GiveFlier(void);
void Scene_ActorIdleSlot6(void);
s32  Scene_BeginBoumoreClimb(void);
s32  Scene_BeginBoumoreBurst(void);

/* D_801FD03C */
extern PORT(const) Callback g_Scenario03RunHandlers[SCENARIO_03_RUN_HANDLER_COUNT];
/* D_801FD044 */
extern PORT(const) Callback g_Scenario03DispatchHandlers[SCENARIO_03_DISPATCH_HANDLER_COUNT];

#endif
