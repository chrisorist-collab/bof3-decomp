#ifndef GAME_00_DATA_H
#define GAME_00_DATA_H

/* The game overlay's data tables. */

#include "game/game.h"
#include "scenario/state.h"

/* Cells in the square-spiral search order around a formation: the centre, then rings one to three, and a closing centre. */
/* The scroll step of one cell quarter. */
#define CAMERA_SCROLL_STEP           4

#define ENCOUNTER_SPAWN_OFFSET_COUNT 50
#define ENTITY_SPAWN_SEARCH_COUNT    (ENCOUNTER_SPAWN_OFFSET_COUNT - 1)

/* Eight-byte area entry: the area id it applies to, then the map id and the x and y that Game_TryWorldMapExit stages for the transition. */
typedef struct WorldMapDestination {
    u16 area_id;
    u16 map_id;

    Vec2U16 pos;
} WorldMapDestination;

ASSERT_SIZE(WorldMapDestination, 0x8);

/* One of five source slots; Game_GatherSelectMember reads the four bytes. */
typedef struct SlotSource {
    u8 mode;
    u8 step;
    u8 sub_step;
    u8 vars;
} SlotSource;

ASSERT_SIZE(SlotSource, 0x4);

/* Eight-byte map hook: the map id byte and the handler at +4. */
#define AREA_HOOK_PAD_01_BYTES           3
#define AREA_HOOK_BYTE_COUNT             224
#define WORLD_MAP_BATTLEFIELD_BYTE_COUNT 40
#define WORLD_MAP_REGION_PAD_19_BYTES    3

typedef struct AreaHook {
    u8       map;
    u8       pad_01[AREA_HOOK_PAD_01_BYTES];
    Callback handler;
} AreaHook;

ASSERT_PSX_SIZE(AreaHook, 0x8);

/* Four-byte world routing row: a world id and the context seed it selects. */
typedef struct WorldMapBattlefield {
    u16 world;
    u16 context;
} WorldMapBattlefield;

/* The ten rows fill the 40 bytes of g_WorldMapBattlefields. */
ASSERT_SIZE(WorldMapBattlefield, 0x4);

/* Byte views of two typed tables. */
#define AREA_HOOK_COUNT                28
#define WORLD_MAP_BATTLEFIELD_COUNT    10
#define AREA_ACTION_COUNT              11
#define UI_SPRITE_896_COUNT            62
#define UI_SPRITE_832_COUNT            53
#define GAME_GATHER_MEMBER_STATE_COUNT 5
#define ENCOUNTER_ENEMY_OFFSET_COUNT   36
#define ENCOUNTER_ORIGIN_NUDGE_COUNT   6
#define CAMERA_ENCOUNTER_OFFSET_COUNT  5

typedef union AreaHooks {
    AreaHook rows[AREA_HOOK_COUNT];
    u8       bytes[AREA_HOOK_BYTE_COUNT];
} AreaHooks;

ASSERT_PSX_SIZE(AreaHooks, 0xe0);

typedef union WorldMapBattlefields {
    WorldMapBattlefield rows[WORLD_MAP_BATTLEFIELD_COUNT];
    u8                  bytes[WORLD_MAP_BATTLEFIELD_BYTE_COUNT];
} WorldMapBattlefields;

ASSERT_SIZE(WorldMapBattlefields, 0x28);

/* Four-byte battle party slot. */
typedef struct PartySlot {
    u8 active;
    u8 key;
    u8 pad_02;
    u8 pad_03;
} PartySlot;

ASSERT_OFFSET(PartySlot, active, 0x0);
ASSERT_OFFSET(PartySlot, key, 0x1);
ASSERT_SIZE(PartySlot, 0x4);

/* One 0x1C-byte world map region row. */
typedef struct WorldMapRegion {
    Callback       walk;
    Callback       entry;
    Callback       flock;
    Callback       script;
    Callback       clouds;
    WorldMapPoint* map_points;
    u8             area_id;
    u8             pad_19[WORLD_MAP_REGION_PAD_19_BYTES];
} WorldMapRegion;

/* g_WorldMapRegions[11] spans 0x134 bytes up to g_ActorScreenSpriteModeHandlers. */
ASSERT_PSX_SIZE(WorldMapRegion, 0x1C);

typedef u8 (*ActorStepCallback)(Actor* entity, u8 param, s32 phase);
typedef void (*AreaActionCallback)(s32 character_id, s32 index);

/* D_801C7B74 */
extern Step2          s_BattleScrollCellSteps[CAMERA_DIR_COUNT];
extern WorldMapRegion g_WorldMapRegions[WORLD_MAP_REGION_COUNT];
/* D_801C83BC */
extern PORT(const) ActorStepCallback g_ActorPaceStepHandlers[ACTOR_PACE_COUNT];
/* D_801C83D8 */
extern PORT(const) ActorModeCallback g_ActorModeHandlers[ACTOR_MODE_COUNT];
extern ScenarioHandlers* g_ScenarioHandlers[SCENARIO_COUNT];
extern AreaHooks         g_AreaHooks;
/* D_801C890C */
extern PORT(const) AreaActionCallback g_AreaActions[AREA_ACTION_COUNT];
extern ShopStock            g_GameShopStock[SHOP_COUNT];
/* D_801CCE84 */
extern UvRect               g_UISpriteRects896[UI_SPRITE_896_COUNT];
/* D_801CCF7C */
extern UvRect               g_UISpriteRects832[UI_SPRITE_832_COUNT];
/* D_801CD224 */
extern WorldMapBattlefields g_WorldMapBattlefields;
#define WORLD_MAP_DESTINATION_COUNT 10
/* D_801CD24C */
extern WorldMapDestination g_WorldMapDestinations[WORLD_MAP_DESTINATION_COUNT];
/* D_801CD4AC */
extern SlotSource          g_GameGatherMemberStates[GAME_GATHER_MEMBER_STATE_COUNT];
extern Step2               s_CameraScrollDeltas[CAMERA_DIR_COUNT];
extern Step2               s_EncounterSpawnOffsets[ENCOUNTER_SPAWN_OFFSET_COUNT];
/* D_801CD620 */
extern Offset2             s_EncounterEnemyOffsets[ENCOUNTER_ENEMY_OFFSET_COUNT];
/* D_801CD740 */
extern Offset2             s_EncounterOriginNudges[ENCOUNTER_ORIGIN_NUDGE_COUNT];
/* D_801CD778 */
extern Pos2                g_CameraEncounterOffsets[CAMERA_ENCOUNTER_OFFSET_COUNT];
/* D_801CD944 */
extern PartySlot           g_EncounterPartySlots[PARTY_SLOT_COUNT];

/* func_801A17A0 */
/* func_801ACE9C */
s32 Area_GetSceneActorDefId(s32 index);
/* func_801A79A4 */

#endif
