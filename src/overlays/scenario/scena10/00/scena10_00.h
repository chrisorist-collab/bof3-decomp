#ifndef OVERLAY_SCENARIO_SCENA10_00_H
#define OVERLAY_SCENARIO_SCENA10_00_H

/* The scenario/scena10/00 overlay's local declarations. */

#define SCENE_ACTOR_DISPATCH_COUNT     10
#define SCENE_ACTOR_MODE_HANDLER_COUNT 4
#define SCENE_ENTITY_DISPATCH_COUNT    5
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      14
#include "overlays/scenario/scenario.h"
#include "platform/platform.h"

enum {
    SCENA10_PART_CURSOR_POS_COUNT    = 2,
    SCENA10_PART_SPRITE_OFFSET_COUNT = 2,
    SCENA10_DOCK_CHAR_IDS_COUNT      = 3,
    SCENA10_DOCK_MESSAGES_COUNT      = 3,
    SCENA10_ANGLER_CHAR_IDS_COUNT    = 4,
    SCENA10_ANGLER_MESSAGES_COUNT    = 4,
    SCENA10_FORMAT_STRING_BYTES      = 4,
    SCENA10_DEIS_CHAR_IDS_COUNT      = 5,
    SCENA10_DEIS_MESSAGES_COUNT      = 5,
    SCENA10_ITEM_WINDOW_BOXES_COUNT  = 7,
    SCENA10_COUNT_FORMAT_BYTES       = 8,
    SCENA10_PART_COUNT_FORMAT_BYTES  = 8,
    SCENA10_PART_GLYPH_POS_COUNT     = 11,
    SCENA10_PARTS_TITLE_COUNT        = 12,
    SCENA10_PART_PICKUPS_COUNT       = 16,
    SCENA10_DOCK_NPC_SPAWN_COUNT     = 20,
};

FAKE_ALIAS_DECL(u8 g_StashedPartyIds[PARTY_SLOT_COUNT]);
FAKE_ALIAS_DECL(s16 g_AreaCameraAngleY);
extern u8         D_80181BD7;
/* D_801F6C04 */
extern const char g_FormatString[SCENA10_FORMAT_STRING_BYTES];
/* D_801F6C08 */
extern const char g_SceneCountFormat[SCENA10_COUNT_FORMAT_BYTES];
/* D_801F6C10 */
extern const char g_ScenePartCountFormat[SCENA10_PART_COUNT_FORMAT_BYTES];

/* A scene rectangle the panel draws: position and size. */
/* D_801FE7CC */
extern RectU16 g_ItemWindowBoxes[SCENA10_ITEM_WINDOW_BOXES_COUNT];
/* D_801FE804 */
extern u8      g_ScenePartSpriteOffset[SCENA10_PART_SPRITE_OFFSET_COUNT];
#define SCENE_PART_SLOT_COUNT            8
#define SCENE_PART_STOCK_MAX             3
#define SCENE_PART_GLYPH_EMPTY           10
#define SCENARIO10_TRIGGER_HANDLER_COUNT 2

/* D_801FE808 */
extern u8   g_ScenePartCursorPos[SCENA10_PART_CURSOR_POS_COUNT];
/* D_801FE830 */
extern u8   g_ScenePartSlotGlyphs[SCENE_PART_SLOT_COUNT][SCENE_PART_STOCK_MAX];
/* D_801FE848 */
extern Pos2 g_ScenePartGlyphPos[SCENA10_PART_GLYPH_POS_COUNT];
/* D_801FE874 */
extern u8   g_ScenePartsTitle[SCENA10_PARTS_TITLE_COUNT];

/* The g_SceneFlags bit the scene trigger row flags count from. */
#define SCENE_TRIGGER_FLAG_BASE 0x20

/* The scene trigger rows Scene_PickUpItem and Scene_SelectPickupScript search by cell. */
typedef struct SceneTriggerRow {
    u8  flag;   /* +0x0 - flag bit index, offset by SCENE_TRIGGER_FLAG_BASE, in g_SceneFlags */
    u8  script; /* +0x1 - Script_Select selector */
    u16 x;      /* +0x2 - cell x, compared with the work record's pos.x integer */
    u16 y;      /* +0x4 - cell y, compared with the work record's pos.y integer */
} SceneTriggerRow;

ASSERT_OFFSET(SceneTriggerRow, script, 0x01);
ASSERT_OFFSET(SceneTriggerRow, x, 0x02);
ASSERT_OFFSET(SceneTriggerRow, y, 0x04);
ASSERT_SIZE(SceneTriggerRow, 6);

/* D_801FE80C */
/* D_801FE894 */
extern SceneTriggerRow g_ScenePartPickups[SCENA10_PART_PICKUPS_COUNT];

/* D_801FE938 */
extern u8 g_SceneDockNpcSpawn[SCENA10_DOCK_NPC_SPAWN_COUNT];

/* D_801FE94C */
extern s8  g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT];
/* D_801FE950 */
extern u8  g_SceneAnglerCharIds[SCENA10_ANGLER_CHAR_IDS_COUNT];
/* D_801FE954 */
extern u16 g_SceneAnglerMessages[SCENA10_ANGLER_MESSAGES_COUNT];
/* D_801FE95C */
extern u8  g_SceneDeisCharIds[SCENA10_DEIS_CHAR_IDS_COUNT];
/* D_801FE964 */
extern u16 g_SceneDeisMessages[SCENA10_DEIS_MESSAGES_COUNT];
/* D_801FE970 */
extern u8  g_SceneDockCharIds[SCENA10_DOCK_CHAR_IDS_COUNT];
/* D_801FE974 */
extern u16 g_SceneDockMessages[SCENA10_DOCK_MESSAGES_COUNT];
/* D_801FE9D8 */
extern u8  g_SceneCameraActorSlot;
/* D_801FE9DC */
extern u8  g_SceneCameraShaking;
/* D_801FE97C */

/* The two end-of-pan actors of Scene_RunTidalCaves: spawn a type 0x13 actor on layer 0x40 with the given x and z scene rotation and the current y. */
#define SCENA10_SPAWN_ANGLED_ACTOR(angle_x, angle_z)                                          \
    do {                                                                                      \
        u8 slot;                                                                              \
                                                                                              \
        slot                        = Actor_FindFreeSpawned();                                \
        g_ScratchPad.cells.bytes[0] = slot;                                                   \
        if (slot != GAME_NONE) {                                                              \
            g_SpawnedActors[slot].header.flags                          = 1;                  \
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;               \
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = (angle_x);          \
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY; \
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = (angle_z);          \
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x40;               \
        }                                                                                     \
    } while (0)

/* The actor-start members of 3D8C.c: start the actor, then raise a scene flag. They differ only in the three constants. */
#define SCENA10_ACTOR_START(scene, step, flag) \
    do {                                       \
        SCENE_START_ACTOR(actor, scene, step); \
        SYS_SetFlag(g_SceneFlags, (flag));     \
    } while (0)

/* The party lookups of 3D8C.c: return the value paired with the first id in `ids` that a party member holds, else `none`. The members differ only in table and count. */
#define SCENA10_PARTY_LOOKUP(count, ids, values, none)                        \
    do {                                                                      \
        u8 slot;                                                              \
        u8 member;                                                            \
                                                                              \
        for (slot = 0; slot < (count); slot++) {                              \
            for (member = 0; member < g_Game.party_size; member++) {          \
                if (g_Game.members[member].chr.character_id == (ids)[slot]) { \
                    return (values)[slot];                                    \
                }                                                             \
            }                                                                 \
        }                                                                     \
        return (none);                                                        \
    } while (0)

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
/* func_801F7F8C */
void Scene_ModeStart(void);

void Scene_ClearActor(void);
void Scene_PartsBoardSelect(void);
void Scene_PartsBoardShow(void);
void Scene_PartsBoardStart(void);
void Scene_RunCaveTrigger(void);
void Scene_RunTowerEntry(void);
void Scene_RunTidalCaves(void);
void Scene_RunGarrFlashback(void);
void Scene_RunDeisMeeting(void);
void Scene_RunGuildDock(void);
void Scene_RunShipParts(void);
void Scene_RunAnglerFight(void);
void Scene_RunSeaVoyage(void);
void Scene_RunZigVoyage(void);
void Scene_ModeIdle(void);
/* func_801FCD80 */
void Scene_RunGaistDuel(void);

void Scene_PartsWindowsGrow(void);
void Scene_PartsWindowsShow(void);
void Scene_PartsWindowsShrink(void);
void Scene_PartsWindowsStart(void);

void Scene_DispatchActor(Actor* entity);
s8   Scene_Scenario10TestStepTrigger(s32 x, s32 y);
s8   Scene_Scenario10TestArriveTrigger(s32 x, s32 y);
void Scene_SetupDockParty(void);
void Scene_SetupPartsParty(void);
void Scene_BeginDeisMeeting(void);
void Scene_BeginDockBriefing(void);
void Scene_UnlockPartsHunt(Actor* actor);
void Scene_PickUpItem(Actor* actor);
void Scene_BeginShipLaunch(Actor* actor);
void Scene_BeginShipReturn(Actor* actor);
void Scene_AdvanceVoyageStep(Actor* actor);
void Scene_MarkVoyageFlag(void);
void Scene_BeginCaveTrigger(void);
void Scene_BeginGaistTalk(void);
void Scene_JoinPartyRyuAdultGarrNinaAdult(void);
void Party_LoadRyuMomo(void);
void Party_JoinNinaAdult(void);
void Party_JoinMomo(void);
void Party_RestoreSavedMembers(void);
void Scene_RebuildRyuGarrParty(void);
void Party_RemoveMomo(void);
void Scene_RemoveMomo(void);
void Party_KeepOnlyRyuAdult(void);
void Scene_StashPartyExceptRyuAdult(void);

void                    Scene_RunFrame(void);
extern ScenarioHandlers g_Scenario10Handlers;
/* D_801FE9B0 */
extern PORT(const) Callback g_Scenario10RunHandlers[SCENARIO_10_RUN_HANDLER_COUNT];
/* D_801FE9C8 */
extern PORT(const) Callback g_Scenario10DispatchHandlers[SCENARIO_10_DISPATCH_HANDLER_COUNT];

#endif
