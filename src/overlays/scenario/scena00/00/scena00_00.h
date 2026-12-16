#ifndef OVERLAY_SCENARIO_SCENA00_00_H
#define OVERLAY_SCENARIO_SCENA00_00_H

#define SCENE_ACTOR_MODE_HANDLER_COUNT 2
#define SCENE_ACTOR_STEP_HANDLER_COUNT 5
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      12
#include "overlays/scenario/scenario.h"

enum {
    SCENA00_ACTOR_DISPATCH_COUNT       = 1,
    SCENA00_PAD_00_BYTES               = 0x1,
    SCENA00_PAD_32_BYTES               = 0x2,
    SCENA00_TRI_VERTEX_COUNT           = 3,
    SCENA00_FUSE_STEP_HANDLERS_COUNT   = 4,
    SCENA00_PAD_02_BYTES               = 0x4,
    SCENA00_PAD_14_BYTES               = 0x4,
    SCENA00_PAD_2A_BYTES               = 0x4,
    SCENA00_STEAM_OFFSET_COUNT         = 4,
    SCENA00_PAD_24_BYTES               = 0x5,
    SCENA00_PAD_58_BYTES               = 0x5,
    SCENA00_STEAM_MODE_HANDLERS_COUNT  = 5,
    SCENA00_HEX_VERTEX_COUNT           = 6,
    SCENA00_WHELP_ROOM_STEPS_COUNT     = 8,
    SCENA00_BLADES_STEP_HANDLERS_COUNT = 10,
    SCENA00_PAD_40_BYTES               = 0x0C,
    SCENA00_QUAKE_OFFSETS_COUNT        = 16,
    SCENA00_STEAM_DRIFT_Y_COUNT        = 16,
};

/* The third vertex is `size` rotated by this angle (4096 per turn); the vertices are grey (r = g = b) at these levels. */
#define SCN_TRI_APEX_ANGLE 0x4F
#define SCN_TRI_SHADE_V0   0x28
#define SCN_TRI_SHADE_V1   0x6E
#define SCN_TRI_SHADE_V2   0x64

/* g_ScriptVars[2] in Scene_DaunaMineWhelpPart1Run: retail loads every access through its own `lui $r, %hi(D_80146866)`; the array
 * member shares one %hi across the accesses and the function grows by 12 bytes (an absolute address and a local
 * pointer also move bytes). */
FAKE_ALIAS_DECL(u8 g_ScriptVar2);

#ifndef g_AreaLoads
  #define g_AreaLoads ((void**)g_AreaLoads)
#endif

#define SCENE_EFFECT_SLOT_COUNT   30
#define SCENE_EFFECT_CELL_COUNT   12
#define SCENE_EFFECT_WEIGHT_COUNT 3
#define SCENE_CAGE_PAD_COUNT      16

/* Active flag and resulting actor facing for one d-pad bitmask during the cage scene. */
typedef struct SceneCagePadDir {
    u8 active;
    u8 direction;
} SceneCagePadDir;

ASSERT_OFFSET(SceneCagePadDir, direction, 0x01);
ASSERT_SIZE(SceneCagePadDir, 0x02);

/* Field-space endpoints passed by value to Scene_DrawLine. */
typedef struct SceneLinePoint {
    s32   x;
    s32   y;
    Coord z;
} SceneLinePoint;

ASSERT_OFFSET(SceneLinePoint, x, 0x00);
ASSERT_OFFSET(SceneLinePoint, y, 0x04);
ASSERT_OFFSET(SceneLinePoint, z, 0x08);
ASSERT_SIZE(SceneLinePoint, 0x0C);

/* Scene effects: Scene_ChapterFadeDraw draws the actor-relative sprite; Scene_DrawLine draws its field-space lines and Scene_DrawTriangle its rotated triangles. */
typedef struct SceneEffect {
    u8             pad_00[SCENA00_PAD_00_BYTES];
    /* 0x01 */ u8  step; /* the scenario step byte */
    u8             pad_02[SCENA00_PAD_02_BYTES];
    u8             channel_06; /* the 0x238 animation channel */
    u8             channel_07; /* the 0x71C animation channel */
    u8             channel_08; /* the 0xE3 animation channel */
    u8             counter_09; /* the step counter */
    u8             channel_0A; /* the 0x31C animation channel */
    u8             channel_0B; /* the third animation channel */
    s32            counter_0C; /* a counter bounded by 0x80 */
    s32            counter_10; /* a counter bounded by 0xB6 */
    u8             pad_14[SCENA00_PAD_14_BYTES];
    s32            channel_18; /* the first animation channel */
    s32            channel_1C; /* the second animation channel */
    s32            channel_20; /* the 0xC00 animation channel */
    u8             pad_24[SCENA00_PAD_24_BYTES];
    s8             ot_index;
    u8             pad_2A[SCENA00_PAD_2A_BYTES];
    Vec2U16        origin;
    u8             pad_32[SCENA00_PAD_32_BYTES];
    SceneLinePoint pos; /* 0x34 */
    u8             pad_40[SCENA00_PAD_40_BYTES];
    void*          sprite_section;
    u8*            script;
    ActorRange     range_54;
    u8             pad_58[SCENA00_PAD_58_BYTES];
    RGBU8          color;     /* +0x5D..0x5F: setRGB0 source, Scene_ChapterFadeDraw and func_801F8BCC */
    /* 0x60 */ s32 projected; /* RotTransPers depth result */
    Angle3         angle;
} SceneEffect;

ASSERT_OFFSET(SceneEffect, step, 0x01);
ASSERT_OFFSET(SceneEffect, channel_18, 0x18);
ASSERT_OFFSET(SceneEffect, pos, 0x34);
ASSERT_PSX_SIZE(SceneEffect, 0x70);
DECOMP_STATIC_ASSERT(SceneEffect_pos_z, DECOMP_OFFSETOF(SceneEffect, pos.z) == 0x3C);
ASSERT_PSX_OFFSET(SceneEffect, range_54, 0x54);
ASSERT_PSX_OFFSET(SceneEffect, color, 0x5D);
ASSERT_PSX_OFFSET(SceneEffect, projected, 0x60);
ASSERT_PSX_OFFSET(SceneEffect, angle, 0x64);
DECOMP_STATIC_ASSERT(SceneEffect_script_parity, DECOMP_OFFSETOF(SceneEffect, script) == DECOMP_OFFSETOF(Actor, script));
DECOMP_STATIC_ASSERT(SceneEffect_range_54_parity,
                     DECOMP_OFFSETOF(SceneEffect, range_54) == DECOMP_OFFSETOF(Actor, range_54));
DECOMP_STATIC_ASSERT(SceneEffect_color_parity,
                     DECOMP_OFFSETOF(SceneEffect, color) == DECOMP_OFFSETOF(Actor, tint.rgb.r));
DECOMP_STATIC_ASSERT(SceneEffect_angle_parity, DECOMP_OFFSETOF(SceneEffect, angle) == DECOMP_OFFSETOF(Actor, angle));

/* The scenario line colour, copied from D_801F6C04 and passed to Scene_DrawLine by value. */

/* The twelve s32 cells of one effect slot. */
typedef struct SceneEffectSlot {
    s32 cell[SCENE_EFFECT_CELL_COUNT];
} SceneEffectSlot;

ASSERT_SIZE(SceneEffectSlot, 0x30);

/* Cell `k` of the slot at byte offset `slot` in a SceneSampleEffect table; indexing the table by slot number reorders the frame setup. */
#define SCENE_EFFECT_CELL(table, slot, k) (((SceneEffectSlot*)((u8*)(table) + (slot)))->cell[k])

/* The per-slot sample effect: func_801FC01C seeds it from the sample table at
 * g_PartyActors[2].script and func_801FC3A0 steps it every frame. `accum` is the 16.16 sample,
 * `delta` its per-frame step and `life_delta` the amount taken off the cell's
 * lifetime. */
typedef struct SceneSampleEffect {
    SceneEffectSlot delta[SCENE_EFFECT_SLOT_COUNT];
    SceneEffectSlot accum[SCENE_EFFECT_SLOT_COUNT];
    SceneEffectSlot life_delta[SCENE_EFFECT_SLOT_COUNT];
} SceneSampleEffect;

ASSERT_SIZE(SceneSampleEffect, 0x10E0);

/* One row of the per-slot effect arrays. */

/* D_1F800010 lives in ScratchPad.area_load_record. */
/* D_801448FC */
/* D_801448FF */
/* D_80144900 */
/* D_80144904 */
#define GENE_COMBO_ROWS ((u8(*)[4])g_GeneCombos)
/* D_801468A4 and D_80147B28 declared in sys/actor.h. */
/* D_801F6C04 */
extern const RGBU8 g_SceneFuseLineColor;
/* D_801FC99C */
extern PORT(const) Callback g_SceneFuseStepHandlers[SCENA00_FUSE_STEP_HANDLERS_COUNT];
/* D_801FC9AC */
extern PORT(const) Callback g_SceneBladesStepHandlers[SCENA00_BLADES_STEP_HANDLERS_COUNT];
/* D_801FC9D4 */
extern PORT(const) Callback g_SceneSteamModeHandlers[SCENA00_STEAM_MODE_HANDLERS_COUNT];
/* D_801FC9E8 */
extern s8                g_SceneSteamOffset[SCENA00_STEAM_OFFSET_COUNT];
/* D_801FC9EC */
extern s8                g_SceneSteamDriftY[SCENA00_STEAM_DRIFT_Y_COUNT];
/* D_801FCA4C */
extern u8                g_SceneQuakeOffsets[SCENA00_QUAKE_OFFSETS_COUNT];
/* D_801FCA5C */
extern u8                g_SceneWhelpRoomSteps[SCENA00_WHELP_ROOM_STEPS_COUNT];
/* D_801FCA64 */
extern SceneCagePadDir   g_SceneCagePadPairs[SCENE_CAGE_PAD_COUNT];
/* D_801FCA90 */
extern SceneSampleEffect g_SceneEffect;

/* func_80164020 */
void SND_XAStreamNoop(s32 stream_id, s32 mode);
/* func_801F8D70 */
void Scene_UpdateTetherCable(void);
/* func_801FA7D8 */
void Scene_RunWhelpAwakening(void);
/* func_801FAF6C */
void Scene_RunWhelpEscape(void);
/* func_801FB204 */
void Scene_RunWhelpCapture(void);
/* func_801FB620 */
void Scene_BeginMineBreakout(void);
/* func_801FB67C */
void Scene_EnterCageDock(void);
/* func_801FB744 */
void Scene_RattleTrainCage(void);
/* func_801FB924 */
void Scene_RunCageEscape(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_TestStepTrigger(s32 x, s32 y);
/* func_801FC8F4 */
s8   Scene_SkipMineTrigger(s32 x, s32 y);

extern ScenarioHandlers g_Scenario00Handlers;

/* D_801FCA88 */
extern PORT(const) Callback g_Scenario00RunHandlers[SCENARIO_00_RUN_HANDLER_COUNT];

#endif
