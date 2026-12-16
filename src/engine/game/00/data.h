#ifndef GAME_00_DATA_H
#define GAME_00_DATA_H

/* The game overlay's data tables. */

#include "scenario/state.h"

#define WORLD_MAP_REGION_COUNT       11

/* Cells in the square-spiral search order around a formation: the centre, then rings one to three, and a closing centre. */
/* Camera directions and the scroll step of one cell quarter. */
#define CAMERA_DIR_COUNT             4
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
typedef struct AreaHook {
    u8       map;
    u8       pad_01[3];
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
typedef union AreaHooks {
    AreaHook rows[28];
    u8       bytes[224];
} AreaHooks;

ASSERT_PSX_SIZE(AreaHooks, 0xe0);

typedef union WorldMapBattlefields {
    WorldMapBattlefield rows[10];
    u8                  bytes[40];
} WorldMapBattlefields;

ASSERT_SIZE(WorldMapBattlefields, 0x28);

/* Four-byte battle party slot. */
typedef struct PartySlot {
    u8 active;
    u8 key;
    u8 unk_02;
    u8 unk_03;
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
    u8             pad_19[3];
} WorldMapRegion;

/* g_WorldMapRegions[11] spans 0x134 bytes up to g_ActorScreenSpriteModeHandlers. */
ASSERT_PSX_SIZE(WorldMapRegion, 0x1C);

typedef u8 (*ActorStepCallback)(Actor* entity, u8 param, s32 phase);
typedef void (*AreaActionCallback)(s32 character_id, s32 index);

/* D_801C7B74 */
extern Step2                s_BattleScrollCellSteps[4];
extern WorldMapRegion       g_WorldMapRegions[WORLD_MAP_REGION_COUNT];
/* D_801C83BC */
extern ActorStepCallback    g_ActorPaceStepHandlers[ACTOR_PACE_COUNT];
/* D_801C83D8 */
extern ActorModeCallback    g_ActorModeHandlers[ACTOR_MODE_COUNT];
extern ScenarioHandlers*    g_ScenarioHandlers[20];
extern AreaHooks            g_AreaHooks;
/* D_801C890C */
extern AreaActionCallback   g_AreaActions[11];
extern u8*                  g_ItemCategoryIds[ITEM_CATEGORY_COUNT];
extern u8*                  g_ItemCategoryCounts[ITEM_CATEGORY_COUNT];
extern ShopStock            g_GameShopStock[SHOP_COUNT];
/* D_801CCE84 */
extern UvRect               g_UISpriteRects896[62];
/* D_801CCF7C */
extern UvRect               g_UISpriteRects832[53];
/* D_801CD224 */
extern WorldMapBattlefields g_WorldMapBattlefields;
#define WORLD_MAP_DESTINATION_COUNT 10
extern WorldMapDestination D_801CD24C[WORLD_MAP_DESTINATION_COUNT];
/* D_801CD4AC */
extern SlotSource          g_GameGatherMemberStates[5];
extern Step2               s_CameraScrollDeltas[CAMERA_DIR_COUNT];
extern Step2               s_EncounterSpawnOffsets[ENCOUNTER_SPAWN_OFFSET_COUNT];
/* D_801CD620 */
extern Offset2             s_EncounterEnemyOffsets[36];
/* D_801CD740 */
extern Offset2             s_EncounterOriginNudges[6];
/* D_801CD778 */
extern Pos2                g_CameraEncounterOffsets[5];
/* D_801CD944 */
extern PartySlot           g_EncounterPartySlots[3];

/* func_801A17A0 */
/* func_801ACE9C */
s32 Area_GetSceneActorDefId(s32 index);
/* func_801A79A4 */

#endif
