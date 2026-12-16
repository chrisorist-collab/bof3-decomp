#ifndef OVERLAY_SCENARIO_SCENA15_00_H
#define OVERLAY_SCENARIO_SCENA15_00_H

/* The scenario/scena15/00 overlay's local declarations. */

#define SCENE_ACTOR_DISPATCH_COUNT     12
#define SCENE_ACTOR_MODE_HANDLER_COUNT 4
#define SCENE_ENTITY_DISPATCH_COUNT    5
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      7
#include "overlays/scenario/scenario.h"
#include "platform/platform.h"

enum {
    SCENA15_MYRIA_DARKEN_HANDLERS_COUNT = 3,
    SCENA15_GLOW_MODE_HANDLERS_COUNT    = 4,
    SCENA15_PARTY_DARKEN_HANDLERS_COUNT = 4,
    SCENA15_BAND_MODE_HANDLERS_COUNT    = 7,
    SCENA15_CAMP_CHARACTER_IDS_COUNT    = 8,
    SCENA15_MYRIA_PARTY_SPAWNS_COUNT    = 32,
    SCENA15_MYRIA_ACTOR_SPAWNS_COUNT    = 52,
    SCENA15_SAMPLE_ENCOUNTERS_COUNT     = 100,
};

bool Scene_SpawnActor(u8 type, s16 angle_x, s16 angle_y, s16 angle_z, u8 layer, s32 vx);
/* func_801FDC6C */
s32  Scene_BandSpawn(s32 x, s32 y, s32 area_slot, s32 owner_slot, u8 link);

/* The sprite quad Scene_GlowDrawBright and Scene_GlowDraw draw. */
#define SCENA15_SPRITE_GEOMETRY(prim, x, y)                                                                      \
    setXY4(prim, x, y, (x) + 24, y, x, (y) + 48, (x) + 24, (y) + 48);                                            \
    setUV4(prim, (u8)SELF(Actor)->screen_x - 12, (u8)SELF(Actor)->screen_y - 37, (u8)SELF(Actor)->screen_x + 12, \
           (u8)SELF(Actor)->screen_y - 37, (u8)SELF(Actor)->screen_x - 12, (u8)SELF(Actor)->screen_y + 11,       \
           (u8)SELF(Actor)->screen_x + 12, (u8)SELF(Actor)->screen_y + 11)

#define SCENA15_SPRITE_END(prim)                                                              \
    (prim)->tpage = GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_ADD, 0x340, 0x100);                 \
    PSX_SET_SEMI_TRANSPARENT(prim);                                                           \
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_GT4))

/* D_801FE57C */
/* D_801FE5A0 */
extern PORT(const) Callback g_GlowModeHandlers[SCENA15_GLOW_MODE_HANDLERS_COUNT];
/* D_801FE5B0 */
extern PORT(const) Callback g_PartyDarkenHandlers[SCENA15_PARTY_DARKEN_HANDLERS_COUNT];
/* D_801FE5C0 */
extern PORT(const) Callback g_MyriaDarkenHandlers[SCENA15_MYRIA_DARKEN_HANDLERS_COUNT];

/* One textured cell of the scene's sprite sheet. */
typedef struct Scena15SpriteCell {
    s16 page_x; /* 0x0 */
    s16 page_y; /* 0x2 */
    u8  u;      /* 0x4 */
    u8  v;      /* 0x5 */
} Scena15SpriteCell;

ASSERT_OFFSET(Scena15SpriteCell, u, 0x4);
ASSERT_OFFSET(Scena15SpriteCell, v, 0x5);
ASSERT_SIZE(Scena15SpriteCell, 6);

#define SCENE_BAND_SPRITE_CELL_COUNT 2

/* D_801FE5E8 */
extern Scena15SpriteCell g_SceneBandSpriteCells[SCENE_BAND_SPRITE_CELL_COUNT];

/* func_801F75D8 */
void Area_AddSpark(void);
/* D_80143F49 */
FAKE_ALIAS_DECL(u8 g_AreaScrollMode);
FAKE_ALIAS_DECL(s16 g_AreaCameraAngleY);
FAKE_ALIAS_DECL(s16 g_AreaCameraAngleZ);
/* D_801FE5CC */
extern PORT(const) Callback g_BandModeHandlers[SCENA15_BAND_MODE_HANDLERS_COUNT];
/* D_801FE608 */
extern u8 g_SampleEncounters[SCENA15_SAMPLE_ENCOUNTERS_COUNT];
/* D_801FE694 */
extern u8 g_MyriaActorSpawns[SCENA15_MYRIA_ACTOR_SPAWNS_COUNT];

/* D_801FE6C8 */
extern u8      g_MyriaPartySpawns[SCENA15_MYRIA_PARTY_SPAWNS_COUNT];
/* D_801FE6E8 */
extern s8      g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT];
/* D_801FE71C */
extern u8      g_CampCharacterIds[SCENA15_CAMP_CHARACTER_IDS_COUNT];
/* The scene band's velocity. */
/* D_801FE738 */
extern Vec3S32 g_SceneBandVelocity;
/* D_801FE748 */
extern u8      g_SceneActorSlot;
/* D_801FE74C */
extern u8      g_ScenePulseTimer;
/* D_801FE750 */
extern u8      g_SceneShakeActive;
/* D_801FE754 */
extern u8      g_SceneShakeShift;

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
/* func_801F9CE8 */
void Scene_ModeStart(void);

void Scene_ClearActor(void);
/* func_801F8930 */
void Scene_MyriaDarkenHold(void);
/* func_801F8D30 */
void Scene_BandHold(void);
void Scene_CharacterSwapRun(void);
/* func_801FADFC */
void Scene_RunSampleFight(void);
/* func_801FCBAC */
void Scene_RunMyriaBattle(void);
void Scene_ModeIdle(void);
void Scene_TeepoMyriaFightsRun(void);
/* func_801FA9DC */
void Scene_RunDesertGuide(void);
/* func_801FAFA8 */
void Scene_RunStationVisions(void);

/* The callers compare the word result without a u16 mask. */
/* func_801ACE9C */
s32 Area_GetSceneActorDefId(s32 index);

void Scene_BeginSampleFight(u8 point);
void Scene_DispatchActor(Actor* entity);
s8   Scene_Scenario15TestStepTrigger(s32 x, s32 y);
s8   Scene_Scenario15TestArriveTrigger(s32 x, s32 y);
void Scene_ShowEntityMessage(Actor* entity);
void Scene_BeginDaunaVision(void);
void Scene_TalkReiRoom(void* entity);
void Scene_TalkGarrRoom(void* entity);
void Scene_TalkNinaRoom(void* entity);
void Scene_TalkMomoRoom(void* entity);
void Scene_TalkPecoRoom(void* entity);
void Scene_AdvanceActorScript(void* entity);
void Party_ReplaceWithRyuReiGarr(void);
void Party_JoinReiGarr(void);
void Scene_SetPartyRyuAdultNinaAdultGarr(void);
void Scene_SetPartyRyuAdultNinaAdultRei(void);
void Scene_DispatchIdle(void);

void                    Scene_RunFrame(void);
extern ScenarioHandlers g_Scenario15Handlers;
/* D_801FE724 */
extern PORT(const) Callback g_Scenario15RunHandlers[SCENARIO_15_RUN_HANDLER_COUNT];
/* D_801FE734 */
extern PORT(const) Callback g_Scenario15DispatchHandlers[SCENARIO_15_DISPATCH_HANDLER_COUNT];

#endif
