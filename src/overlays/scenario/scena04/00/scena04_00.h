#ifndef OVERLAY_SCENARIO_SCENA04_00_H
#define OVERLAY_SCENARIO_SCENA04_00_H

/* The scenario/scena04/00 overlay's local declarations. */

#define SCENE_ACTOR_DISPATCH_COUNT     1
#define SCENE_ACTOR_MODE_HANDLER_COUNT 3
#define SCENE_ENTITY_DISPATCH_COUNT    6
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      3
#include "overlays/scenario/scenario.h"

enum {
    SCENA04_POSITION_DISPATCH_COUNT = 1,
    SCENA04_PAD_BYTES               = 2,
    SCENA04_SMOKE_HANDLERS_COUNT    = 3,
    SCENA04_BLAST_TREMORS_COUNT     = 4,
    SCENA04_ROCKET_TREMORS_COUNT    = 4,
    SCENA04_LASER_CORNERS_COUNT     = 8,
    SCENA04_PLUME_OFFSETS_X_COUNT   = 8,
    SCENA04_PLUME_OFFSETS_Y_COUNT   = 8,
    SCENA04_POINTS_COUNT            = 8,
    SCENA04_POSITIONS_COUNT         = 8,
    SCENA04_CAMERA_WORK_BYTES       = 32,
    SCENA04_PARTICLES_COUNT         = 128,
    SCENA04_SPAWNED_ACTOR_BYTES     = 32 * 0x74,
};

/* One 0x28-byte row of SceneParticlePathWork.particles; a row is free while life is 0. */
typedef struct SceneParticle {
    VECTOR pos;                    /* +0x00 */
    VECTOR velocity;               /* +0x10 */
    s32    scale;                  /* +0x20 */
    u8     shade;                  /* +0x24 */
    u8     life;                   /* +0x25 */
    u8     pad[SCENA04_PAD_BYTES]; /* +0x26 */
} SceneParticle;

ASSERT_OFFSET(SceneParticle, velocity, 0x10);
ASSERT_OFFSET(SceneParticle, life, 0x25);
ASSERT_SIZE(SceneParticle, 0x28);

/* One 0x18-byte cross-section of the vertical box the scene's step draws: its corner point, a spare word, then the two half extents the four corners add to the point's y and z. */
typedef struct SceneBoxEdge {
    VECTOR pos;    /* 0x00 */
    s32    half_y; /* 0x10 */
    s32    half_z; /* 0x14 */
} SceneBoxEdge;

ASSERT_OFFSET(SceneBoxEdge, half_y, 0x10);
ASSERT_OFFSET(SceneBoxEdge, half_z, 0x14);
ASSERT_SIZE(SceneBoxEdge, 0x18);

/* The box Scene_BoxFillVertices stamps the eight corners of: one cross-section at the actor's velocity words and one at the actor's words from 0x24. */
typedef struct SceneBox {
    SceneBoxEdge near; /* 0x00 */
    SceneBoxEdge far;  /* 0x18 */
} SceneBox;

ASSERT_OFFSET(SceneBox, far, 0x18);
ASSERT_SIZE(SceneBox, 0x30);

/* One point of the path func_801F77EC builds in the area work memory. */
typedef VECTOR ScenePathPoint;

ASSERT_OFFSET(ScenePathPoint, vy, 0x04);
ASSERT_OFFSET(ScenePathPoint, vz, 0x08);
ASSERT_SIZE(ScenePathPoint, 0x10);

/* The work area: the area focus point, then the path points. */
typedef struct ScenePath {
    VECTOR         focus; /* 0x00 */
    ScenePathPoint points[SCENA04_POINTS_COUNT];
} ScenePath;

ASSERT_OFFSET(ScenePath, points, 0x10);
ASSERT_SIZE(ScenePath, 0x90);

/* The particles fly from the path's focus toward its points: the particle pool, then the path. */
typedef struct SceneParticlePathWork {
    SceneParticle particles[SCENA04_PARTICLES_COUNT]; /* 0x0000, 128 rows of 0x28, ends at 0x1400 */
    ScenePath     path;                               /* 0x1400 */
} SceneParticlePathWork;

ASSERT_OFFSET(SceneParticlePathWork, path, 0x1400);
ASSERT_SIZE(SceneParticlePathWork, 0x1490);

#define SCENE_PARTICLE_PATH_WORK AREA_WORK_AS(SceneParticlePathWork)

/* The eight 16-byte path points the scene's quad draws from: Scene_BoxFillVertices stamps the box's eight corners into D_801FA240 and Scene_BoxDrawQuad draws them. */
extern ScenePathPoint g_SceneLaserCorners[SCENA04_LASER_CORNERS_COUNT];

#define SCENE_LASER_RAY_COUNT 5

/* One segment key of Scene_BoxDrawLines: a 16.16 start and end point with a spare word after each. */
typedef struct SceneLaserRay {
    /* 0x00 */ s32 start_x;
    /* 0x04 */ s32 start_y;
    /* 0x08 */ s32 start_z;
    /* 0x0C */ s32 start_pad;
    /* 0x10 */ s32 end_x;
    /* 0x14 */ s32 end_y;
    /* 0x18 */ s32 end_z;
    /* 0x1C */ s32 end_pad;
} SceneLaserRay;

ASSERT_SIZE(SceneLaserRay, 0x20);

/* The five 0x20-byte segment keys Scene_BoxDrawLines draws; Scene_SeedLaserRays seeds each non-start_x word through its interior alias. */
extern SceneLaserRay g_SceneLaserRays[SCENE_LASER_RAY_COUNT];
/* D_801FA2C4 */
extern s32           g_SceneRayFirstStartY;
/* D_801FA2C8 */
extern s32           g_SceneRayFirstStartZ;
/* D_801FA2D0 */
extern s32           g_SceneRayFirstEndX;
/* D_801FA2D4 */
extern s32           g_SceneRayFirstEndY;
/* D_801FA2D8 */
extern s32           g_SceneRayFirstEndZ;
/* D_801FA2E4 */
extern s32           g_SceneRaySecondStartY;
/* D_801FA2E8 */
extern s32           g_SceneRaySecondStartZ;
/* D_801FA2F0 */
extern s32           g_SceneRaySecondEndX;
/* D_801FA2F4 */
extern s32           g_SceneRaySecondEndY;
/* D_801FA2F8 */
extern s32           g_SceneRaySecondEndZ;
/* D_801FA304 */
extern s32           g_SceneRayThirdStartY;
/* D_801FA308 */
extern s32           g_SceneRayThirdStartZ;
/* D_801FA310 */
extern s32           g_SceneRayThirdEndX;
/* D_801FA314 */
extern s32           g_SceneRayThirdEndY;
/* D_801FA318 */
extern s32           g_SceneRayThirdEndZ;
/* D_801FA324 */
extern s32           g_SceneRayFourthStartY;
/* D_801FA328 */
extern s32           g_SceneRayFourthStartZ;
/* D_801FA330 */
extern s32           g_SceneRayFourthEndX;
/* D_801FA334 */
extern s32           g_SceneRayFourthEndY;
/* D_801FA338 */
extern s32           g_SceneRayFourthEndZ;
/* D_801FA344 */
extern s32           g_SceneRayFifthStartY;
/* D_801FA348 */
extern s32           g_SceneRayFifthStartZ;
/* D_801FA350 */
extern s32           g_SceneRayFifthEndX;
/* D_801FA354 */
extern s32           g_SceneRayFifthEndY;
/* D_801FA358 */
extern s32           g_SceneRayFifthEndZ;
FAKE_ALIAS_DECL(u8 g_PartyFieldOrderSlot1);
FAKE_ALIAS_DECL(u8 g_PartyFieldOrderSlot2);
FAKE_ALIAS_DECL(u8 g_PartyBattleOrderSlot2);

/* The spawned-actor row fields Scene_MomoTowerHandOver stamps: the flag byte, the type byte, the camera angle and the layer, one record each 0x74 bytes apart. */
FAKE_ALIAS_DECL(u8 D_80143FC8[SCENA04_SPAWNED_ACTOR_BYTES]);
FAKE_ALIAS_DECL(u8 D_80143FCD[SCENA04_SPAWNED_ACTOR_BYTES]);
FAKE_ALIAS_DECL(u8 D_80143FD1[SCENA04_SPAWNED_ACTOR_BYTES]);
/* D_80146954 declared in sys/actor.h. */
FAKE_ALIAS_DECL(s16 g_AreaCameraAngleY);

FAKE_ALIAS_DECL(s16 g_AreaCameraAngleZ);

/* D_801FA180 */
/* D_801FA1A4 */
extern s32 g_ScenePlumeOffsetsX[SCENA04_PLUME_OFFSETS_X_COUNT];
/* D_801FA1C4 */
extern s32 g_ScenePlumeOffsetsY[SCENA04_PLUME_OFFSETS_Y_COUNT];
/* D_801FA1E4 */
extern PORT(const) Callback g_SceneSmokeHandlers[SCENA04_SMOKE_HANDLERS_COUNT];
extern ScenarioHandlers g_Scenario04Handlers;

/* D_801FA21C */
extern s8       g_SceneBlastTremors[SCENA04_BLAST_TREMORS_COUNT];
/* D_801FA220 */
extern s8       g_SceneRocketTremors[SCENA04_ROCKET_TREMORS_COUNT];
/* D_801FA224 */
/* D_801FA228 */
extern u8       g_ScenePositions[SCENA04_POSITIONS_COUNT];
/* D_801FA230 */
extern Callback g_ScenePositionDispatch[SCENA04_POSITION_DISPATCH_COUNT];

/* func_801F6DD4 */
void Scene_ExpandLaserBox(void);
/* func_801F7AC8 */
void Scene_InitRocketSmoke(void);
/* func_801F7BC0 */
void Scene_BurstRocketSmoke(void);
void Scene_RunFrame(void);
void Scene_ModeRun(void);
void Scene_ModeIdle(void);
void Scene_RunTowerVisit(void);
void Scene_RunRocketLaunch(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_CheckNever(s32 x, s32 y);
s8   Scene_CheckTowerStep(s32 x, s32 y);
s8   Scene_DispatchByPosition(s32 x, s32 y);

s32  Scene_MarkTowerIntro(void* entity, void* flags);
void Scene_BeginRocketLaunch(void);
void Party_ResetToRyuNinaYoung(void);
void Scene_SetPartyRyuYoungNinaYoungMomo(void);
void Scene_DispatchIdle(void);

/* D_801FA234 */
extern PORT(const) Callback g_Scenario04RunHandlers[SCENARIO_04_RUN_HANDLER_COUNT];
/* D_801FA23C */
extern PORT(const) Callback g_Scenario04DispatchHandlers[SCENARIO_04_DISPATCH_HANDLER_COUNT];

#endif
