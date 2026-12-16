#ifndef GAME_GAME_H
#define GAME_GAME_H

#include "gfx/prim.h"
#include "match/match.h"
#include "game/character.h"
#include "game/encoding.h"
#include "game/fairy.h"
#include "game/gene.h"
#include "game/item.h"
#include "game/enemy.h"
#include "game/records.h"
#include "game/script.h"
#include "game/spawn.h"
#include "game/ability.h"
#include "game/text.h"
#include "gfx/vram.h"
#include "common/callback.h"
#include "common/facing.h"
#include "common/geometry.h"
#include "common/util.h"
#include "sys/actor.h"
#include "types.h"

/* Rows in the palette fade table g_PaletteFades. */
#define PALETTE_FADE_COUNT 32

/* `PaletteFade.flags` bit 0 marks a row in use (@source: write:GFX_PaletteAllocFade@0x8019651C, read:GFX_PaletteFreeFade@0x80196670). */
typedef enum PaletteFadeFlags {
    PALETTE_FADE_ACTIVE = 1 << 0,
} PaletteFadeFlags;

/* The fields of a task record (actor, battler, effect) that a palette fade reads and restores.
 * The battle cell routines read +0x27 as the cell number and +0x28 as the cell bank. */
#define PALETTE_OWNER_PAD_00_BYTES          0x24
#define PALETTE_OWNER_PAD_25_BYTES          2
#define GAME_AREA_PAD_12_BYTES              2
#define WORLD_MAP_REGION_SPAN_BYTES         0x2A0
#define GAME_ZERO_PAD_BYTES                 232
#define WORLD_MAP_BATTLEFIELD_CONTEXT_BYTES 38
#define ROUTE_STEP_BYTES                    128
#define ROUTE_STEP_ALT_BYTES                56

typedef struct PaletteOwner {
    u8 pad_00[PALETTE_OWNER_PAD_00_BYTES];
    u8 flags; /* +0x24 bit 2 is cleared when a fade that flagged its row with 0x80 frees */
    u8 pad_25[PALETTE_OWNER_PAD_25_BYTES];
    u8 saved_byte;   /* +0x27 restored from PaletteFade.saved_byte when the fade frees */
    u8 palette_type; /* +0x28 a PaletteType: how many palette cells the owner's fade covers */
} PaletteOwner;

ASSERT_OFFSET(PaletteOwner, flags, 0x24);
ASSERT_OFFSET(PaletteOwner, saved_byte, 0x27);
ASSERT_OFFSET(PaletteOwner, palette_type, 0x28);
ASSERT_SIZE(PaletteOwner, 0x29);

#define PALETTE_OWNER(record) ((PaletteOwner*)(record))

/* Largest value of one 5-bit colour channel of a palette cell. */
#define COLOR_CHANNEL_MAX     31

/* One 0xC-byte row of the palette fade table g_PaletteFades. */
typedef struct PaletteFade {
    u8            flags;      /* PaletteFadeFlags */
    u8            saved_byte; /* the target byte at +0x27, restored on free */
    RGBS8         offset;
    u8            table_index;
    u8            cell_index; /* the free palette cell GFX_PaletteMarkCells assigned */
    u8            pad_07;
    PaletteOwner* target; /* the record whose palette fades */
} PaletteFade;

ASSERT_OFFSET(PaletteFade, target, 0x08);
ASSERT_PSX_SIZE(PaletteFade, 0x0C);

/* One 4-byte step of a palette animation: the destination and source cell
 * columns, the cells to copy and the frames to hold. A step whose first byte is
 * GAME_NONE ends the list; its second byte is the step count back to the loop. */
typedef struct PaletteAnimationStep {
    u8 dest_column; /* 0x00 */
    u8 src_column;  /* 0x01 */
    u8 count;       /* 0x02 */
    u8 frames;      /* 0x03 */
} PaletteAnimationStep;

ASSERT_OFFSET(PaletteAnimationStep, dest_column, 0x00);
ASSERT_OFFSET(PaletteAnimationStep, src_column, 0x01);
ASSERT_OFFSET(PaletteAnimationStep, count, 0x02);
ASSERT_OFFSET(PaletteAnimationStep, frames, 0x03);
ASSERT_SIZE(PaletteAnimationStep, 0x04);

/* One 0x10-byte slot of the palette animation table at g_PaletteAnimations; bit 0 of flags marks it in use. */
typedef struct GraphicsPaletteAnimation {
    u8                    flags;
    u8                    frames_left;
    u8                    last_script_record;
    u8                    clut_select;
    u8*                   source_table;
    PaletteAnimationStep* current_entry;
    u8*                   owner;
} GraphicsPaletteAnimation;

ASSERT_OFFSET(GraphicsPaletteAnimation, flags, 0x00);
ASSERT_PSX_OFFSET(GraphicsPaletteAnimation, source_table, 0x04);
ASSERT_PSX_OFFSET(GraphicsPaletteAnimation, current_entry, 0x08);
ASSERT_PSX_OFFSET(GraphicsPaletteAnimation, owner, 0x0C);
ASSERT_PSX_SIZE(GraphicsPaletteAnimation, 0x10);

/* D_80145BD4 */
extern PaletteFade g_PaletteFades[PALETTE_FADE_COUNT];
/* The palette animation slots. */
#define PALETTE_ANIMATION_COUNT 8

/* D_80145D94 */
extern GraphicsPaletteAnimation g_PaletteAnimations[PALETTE_ANIMATION_COUNT];

/* The game's area state at 0x80143F00: the area being run, the area to return to and the pending area request.
 * Game_EnterArea stores the current area, its cell type and the scroll target into last_*, and Actor_EndFieldStep hands
 * them back to Game_RequestAreaChange; Game_RequestAreaChange stores the request fields in the order of its
 * arguments. The members keep their own globals (several images read them with a different width or volatile). */
typedef struct GameAreaState {
    /* 0x00 */ u16 area_id;
    /* 0x02 */ u8  request_flags;
    /* 0x03 */ u8  cell_type;
    /* 0x04 */ u16 last_area_id;
    /* 0x06 */ u8  last_cell_type;
    /* 0x07 */ u8  pad_07;
    /* 0x08 */ u32 last_x;
    /* 0x0C */ u32 last_y;
    /* 0x10 */ u16 request_area_id;
    /* 0x12 */ u8  pad_12[GAME_AREA_PAD_12_BYTES];
    /* 0x14 */ u32 request_x;
    /* 0x18 */ u32 request_y;
    /* 0x1C */ u8  request_facing;
    /* 0x1D */ u8  request_type;
    /* 0x1E */ u8  entry_mode;
    /* 0x1F */ u8  prev_selection;
} GameAreaState;

ASSERT_OFFSET(GameAreaState, request_flags, 0x02);
ASSERT_OFFSET(GameAreaState, last_area_id, 0x04);
ASSERT_OFFSET(GameAreaState, last_x, 0x08);
ASSERT_OFFSET(GameAreaState, last_y, 0x0C);
ASSERT_OFFSET(GameAreaState, request_area_id, 0x10);
ASSERT_OFFSET(GameAreaState, request_x, 0x14);
ASSERT_OFFSET(GameAreaState, request_y, 0x18);
ASSERT_OFFSET(GameAreaState, request_facing, 0x1C);
ASSERT_OFFSET(GameAreaState, request_type, 0x1D);
ASSERT_OFFSET(GameAreaState, entry_mode, 0x1E);
ASSERT_OFFSET(GameAreaState, prev_selection, 0x1F);
ASSERT_SIZE(GameAreaState, 0x20);

/* D_80143F00 */
extern GameAreaState g_GameArea;
/* g_GameCellType: the members of g_GameArea that the area and scenario overlays read on their own */
/* D_80143F03 */
FAKE_ALIAS_DECL(u8 g_GameCellType);
/* D_80143F04 */
FAKE_ALIAS_DECL(u16 g_GameLastAreaId);

/* GAME.EMI#0 exports: the frontend's data and entry points, in address order. */

/* D_80143F14 */
FAKE_ALIAS_DECL(u32 g_GameEntryPosX);
/* D_80143F18 */
FAKE_ALIAS_DECL(u32 g_GameEntryPosY);
/* D_80143F1F */
FAKE_ALIAS_DECL(u8 g_GamePrevSelection);
/* D_80195FE0 */
#define PALETTE_FADE_TYPE_COUNT          8
#define PALETTE_FADE_STRIDE_COUNT        16
#define GAME_CAMP_MENU_STEP_COUNT        3
#define GAME_MENU_STEP_COUNT             3
#define DIRECTION_JITTER_COUNT           4
#define GAME_BATTLE_STEP_COUNT           8
#define GAME_SHOP_STEP_COUNT             3
#define GAME_FISHING_STEP_COUNT          4
#define GAME_ABILITY_MENU_STEP_COUNT     3
#define GAME_SHISU_STEP_COUNT            3
#define GAME_SCENE_CAMERA_STEP_COUNT     3
#define MENU_LINE_RUN_PART_COUNT         4
#define UI_PANEL_MODE_COUNT              5
#define UI_PANEL_STEP_COUNT              3
#define MENU_OPTION_STEP_COUNT           3
#define MENU_ACTION_STEP_COUNT           3
#define UI_PANEL_TASK_STEP_COUNT         4
#define ACTOR_SCREEN_SPRITE_MODE_COUNT   3
#define ACTOR_SCREEN_SPRITE_SCRIPT_COUNT 8
#define ACTOR_SCREEN_SPRITE_TYPE_COUNT   6
#define CAMERA_ANGLE_PAN_MODE_COUNT      3
#define CAMERA_ZOOM_PAN_MODE_COUNT       3
#define ACTOR_TOSS_MODE_COUNT            4
#define ACTOR_TOSS_ARC_COUNT             3
#define ACTOR_ANIM_ONCE_MODE_COUNT       3
#define ACTOR_PROJECTILE_MODE_COUNT      4
#define ACTOR_DEBRIS_MODE_COUNT          6
#define ACTOR_DEBRIS_BURST_STEP_COUNT    4
#define ACTOR_DEBRIS_AREA_COUNT          12
#define ACTOR_DEBRIS_HOP_STEP_COUNT      2
#define ACTOR_DEBRIS_RAIN_STEP_COUNT     4
#define ACTOR_DEBRIS_FALL_STEP_COUNT     2
#define ACTOR_DEBRIS_DRIFT_STEP_COUNT    2
#define ACTOR_FACING_CHECK_MODE_COUNT    3
#define ACTOR_VALUE_POPUP_MODE_COUNT     4
#define GAME_ENTRY_MODE_COUNT            4
#define WORLD_MAP_ENTRY_AREA_COUNT       12
#define SCRIPT_SELECTOR_SPEC_COUNT       16
#define SETUP_SCRIPT_OPCODE_COUNT        16
#define EVENT_FLAGS_RESET_COUNT          16
#define GAME_FADE_WHITE_STEP_COUNT       2
#define GAME_FADE_BLACK_STEP_COUNT       2
#define SCENE_STEP_COUNT                 2
#define SCENARIO_STATE_STEP_ARG_COUNT    8
#define SCRIPT_TINT_STEP_COUNT           2
#define FIND_ZENNY_COUNT                 4
#define ITEM_SPRITE_ID_COUNT             16
#define ITEM_ICON_ID_COUNT               12
#define ROUTE_STEP_SCRATCH_COUNT         32
#define ENTITY_PLACEMENT_OFFSET_COUNT    32
#define PARTY_LEADER_STEP_COUNT          3
#define GAME_MENU_RUN_STEP_COUNT         2
#define GAME_BATTLE_GATHER_STEP_COUNT    2
#define AREA_EXIT_SOUND_COUNT            4
#define GAME_LEADER_SWITCH_STEP_COUNT    5
#define ACTOR_LEADER_EXAMINE_STEP_COUNT  4
#define AREA_CLIMB_MOUNT_STEP_COUNT      5
#define AREA_CLIMB_DISMOUNT_STEP_COUNT   4
#define AREA_CLIMB_STEP_COUNT            4
#define AREA_SEARCH_STEP_COUNT           2
#define ENCOUNTER_STEP_THRESHOLD_COUNT   16
#define MENU_BATTLER_TYPE_COUNT          4
#define AREA_SCENE_POSITION_BYTE_COUNT   8
#define PARTY_SCRIPT_WALK_STEP_COUNT     6
#define PARTY_FADE_IN_STEP_COUNT         2
#define AREA_CELL_TYPE_COUNT             12
#define AREA_CLIMB_FOLLOWER_STEP_COUNT   4
#define PARTY_LADDER_UP_STEP_COUNT       8
#define PARTY_LADDER_DOWN_STEP_COUNT     10
#define PARTY_WALK_TRANSIT_STEP_COUNT    5
#define PARTY_CELL_WALK_STEP_COUNT       2
#define PARTY_FALL_THROUGH_STEP_COUNT    2
#define PARTY_FLOOR_DAMAGE_STEP_COUNT    2
#define PARTY_FOLLOWER_STEP_COUNT        2
#define GAME_GATHER_MODE_COUNT           4
#define AREA_PLACEMENT_CELL_CODE_COUNT   8
#define AREA_SCROLL_MODE_COUNT           2
#define AREA_SCROLL_STEP_COUNT           5
#define ENCOUNTER_PARTY_ORDER_BYTES      4

extern u8 s_FairyConstructionThresholds[FAIRY_AREA_LIMIT_COUNT]; /* 0x80195FE0 */
/* Image-local data, in retail address order. */
/* D_801C7AC0 */
extern u8 s_PaletteFadeCounts[PALETTE_FADE_TYPE_COUNT];
/* D_801C7AC8 */
extern u8 s_PaletteFadeDivisors[PALETTE_FADE_TYPE_COUNT];
/* D_801C7AD0 */
extern u8 s_PaletteFadeScales[PALETTE_FADE_TYPE_COUNT];
/* D_801C7AD8 */
extern u8 s_PaletteFadeColorCounts[PALETTE_FADE_TYPE_COUNT];
/* D_801C7AE0 */
extern u8 s_PaletteFadeRowDivisors[PALETTE_FADE_TYPE_COUNT];
/* D_801C7AE8 */
extern u8 s_PaletteFadeStrides[PALETTE_FADE_STRIDE_COUNT];
/* D_801C7AF8 */
extern u8 s_PaletteSlotDivisors[PALETTE_FADE_TYPE_COUNT];
/* D_801C7B00 */
extern u8 s_PaletteSlotStrides[PALETTE_FADE_TYPE_COUNT];
/* D_801C7B08 */
extern PORT(const) Callback g_GameCampMenuLoad[GAME_CAMP_MENU_STEP_COUNT];

/* D_801C7B14 */
typedef enum GameMode {
    GAME_MODE_NEW_GAME     = 0,
    GAME_MODE_AREA_LOAD    = 1,
    GAME_MODE_FIELD        = 2,
    GAME_MODE_MENU         = 3,
    GAME_MODE_MESSAGE      = 4,
    GAME_MODE_BATTLE       = 5,
    GAME_MODE_CAMERA_LOOK  = 6,
    GAME_MODE_SHOP         = 7,
    GAME_MODE_FISHING      = 8,
    GAME_MODE_ABILITY_MENU = 9,
    GAME_MODE_SHISU        = 10,
    GAME_MODE_SCENE_CAMERA = 11,
    GAME_MODE_COUNT        = 12,
} GameMode;

extern PORT(const) Callback g_GameModeHandlers[GAME_MODE_COUNT];
/* D_801C7B44 */
extern PORT(const) Callback g_GameMenuStepHandlers[GAME_MENU_STEP_COUNT];
/* D_801C7B50 */
extern u8 s_DirectionJitters[DIRECTION_JITTER_COUNT];
/* D_801C7B54 */
extern PORT(const) Callback g_GameBattleStepHandlers[GAME_BATTLE_STEP_COUNT];
/* D_801C7B7C */
extern PORT(const) Callback g_GameShopStepHandlers[GAME_SHOP_STEP_COUNT];
/* D_801C7B88 */
extern PORT(const) Callback g_GameFishingStepHandlers[GAME_FISHING_STEP_COUNT];
/* D_801C7B98 */
extern PORT(const) Callback g_MenuAbilityOpen[GAME_ABILITY_MENU_STEP_COUNT];
/* D_801C7BA4 */
extern PORT(const) Callback g_GameShisuStepHandlers[GAME_SHISU_STEP_COUNT];
/* D_801C7BB0 */
extern PORT(const) Callback g_GameSceneCameraStepHandlers[GAME_SCENE_CAMERA_STEP_COUNT];
/* D_801C7BBC */
extern SpriteRunPart s_MenuLine1Run[MENU_LINE_RUN_PART_COUNT];
/* D_801C7BC8 */
extern SpriteRunPart s_MenuLine2Run[MENU_LINE_RUN_PART_COUNT];
/* D_801C7BD4 */
extern SpriteRunPart s_MenuLine1FlagRun[MENU_LINE_RUN_PART_COUNT];
/* D_801C7BE0 */
extern SpriteRunPart s_MenuLine2FlagRun[MENU_LINE_RUN_PART_COUNT];
/* D_801C7BEC */
extern PORT(const) Callback g_UIPanelModeHandlers[UI_PANEL_MODE_COUNT];
/* D_801C7C00 */
extern PORT(const) Callback g_UIPanelStepHandlers[UI_PANEL_STEP_COUNT];
/* D_801C7C0C */
extern PORT(const) Callback g_MenuOptionStepHandlers[MENU_OPTION_STEP_COUNT];
/* D_801C7C18 */
extern PORT(const) Callback g_MenuActionStepHandlers[MENU_ACTION_STEP_COUNT];
/* D_801C7C24 */
extern PORT(const) Callback g_UIPanelTaskStepHandlers[UI_PANEL_TASK_STEP_COUNT];
extern u8* g_ItemCategoryLabelPointers[ITEM_CATEGORY_COUNT];
#define ACTOR_TYPE_COUNT 187
/* D_801C7C70 */
extern PORT(const) Callback g_ActorTypes[ACTOR_TYPE_COUNT];
FAKE_ALIAS_DECL(u8 g_WorldMapRegionAreaIds[WORLD_MAP_REGION_SPAN_BYTES]);
/* g_ActorScreenSpriteModeHandlers */
extern PORT(const) Callback g_ActorScreenSpriteModeHandlers[ACTOR_SCREEN_SPRITE_MODE_COUNT];
/* D_801C809C */
extern u8 s_ActorScreenSpriteScripts[ACTOR_SCREEN_SPRITE_SCRIPT_COUNT];
/* g_ActorScreenSpriteTypeHandlers */
extern PORT(const) Callback g_ActorScreenSpriteTypeHandlers[ACTOR_SCREEN_SPRITE_TYPE_COUNT];
/* g_ActorScreenSpriteDriftModeHandlers */
extern PORT(const) Callback g_ActorScreenSpriteDriftModeHandlers[ACTOR_SCREEN_SPRITE_MODE_COUNT];
/* g_ActorScreenSpriteDriftTypeHandlers */
extern PORT(const) Callback g_ActorScreenSpriteDriftTypeHandlers[ACTOR_SCREEN_SPRITE_TYPE_COUNT];
/* D_801C80E0 */
extern PORT(const) Callback g_CameraAnglePanModeHandlers[CAMERA_ANGLE_PAN_MODE_COUNT];
/* D_801C80EC */
extern PORT(const) Callback g_CameraZoomPanModeHandlers[CAMERA_ZOOM_PAN_MODE_COUNT];
/* D_801C80F8 */
extern PORT(const) Callback g_ActorTossModeHandlers[ACTOR_TOSS_MODE_COUNT];

/* Launch of a tossed actor: initial vertical speed and the gravity pulling it back, both 16.16. */
typedef struct ActorToss {
    s32 vz;
    s32 gravity;
} ActorToss;

ASSERT_SIZE(ActorToss, 0x8);

extern ActorToss s_ActorTossArcs[ACTOR_TOSS_ARC_COUNT];
/* D_801C8120 */
extern PORT(const) Callback g_ActorAnimOnceModeHandlers[ACTOR_ANIM_ONCE_MODE_COUNT];

/* D_801C812C */
/* The modes of a rock actor (ACTOR_TYPE_ROCK), selected by header.mode. */
typedef enum ActorRockMode {
    ACTOR_ROCK_MODE_START,  /* blocks its cell and selects its sprite */
    ACTOR_ROCK_MODE_WAIT,   /* waits for a kick */
    ACTOR_ROCK_MODE_ROLL,   /* rolls on with the kick's velocity, slowed by friction */
    ACTOR_ROCK_MODE_SETTLE, /* moves on to the target cell edge and lands */
    ACTOR_ROCK_MODE_END,    /* grows and disappears */
    ACTOR_ROCK_MODE_REST,   /* rests, then waits again */
    ACTOR_ROCK_MODE_COUNT
} ActorRockMode;

extern PORT(const) Callback g_ActorRockModeHandlers[ACTOR_ROCK_MODE_COUNT];
/* D_801C8144 */
extern PORT(const) Callback g_ActorProjectileModeHandlers[ACTOR_PROJECTILE_MODE_COUNT];

/* D_801C8154 */
/* The modes of a block actor (ACTOR_TYPE_BLOCK), selected by header.mode. */
typedef enum ActorBlockMode {
    ACTOR_BLOCK_MODE_START,   /* claims its cells */
    ACTOR_BLOCK_MODE_WAIT,    /* waits for a push */
    ACTOR_BLOCK_MODE_SLIDE,   /* moves on by one push */
    ACTOR_BLOCK_MODE_SHATTER, /* breaks into shards and dust */
    ACTOR_BLOCK_MODE_COUNT
} ActorBlockMode;

extern PORT(const) Callback g_ActorBlockModeHandlers[ACTOR_BLOCK_MODE_COUNT];
/* g_ActorDebrisModeHandlers */
extern PORT(const) Callback g_ActorDebrisModeHandlers[ACTOR_DEBRIS_MODE_COUNT];
/* g_ActorDebrisBurstStepHandlers */
extern PORT(const) Callback g_ActorDebrisBurstStepHandlers[ACTOR_DEBRIS_BURST_STEP_COUNT];
/* D_801C818C */
extern u8 s_AreaSEIds[ACTOR_DEBRIS_AREA_COUNT];
/* g_ActorDebrisHopStepHandlers */
extern PORT(const) Callback g_ActorDebrisHopStepHandlers[ACTOR_DEBRIS_HOP_STEP_COUNT];
/* g_ActorDebrisRainStepHandlers */
extern PORT(const) Callback g_ActorDebrisRainStepHandlers[ACTOR_DEBRIS_RAIN_STEP_COUNT];
/* g_ActorDebrisFallStepHandlers */
extern PORT(const) Callback g_ActorDebrisFallStepHandlers[ACTOR_DEBRIS_FALL_STEP_COUNT];
/* g_ActorDebrisDriftStepHandlers */
extern PORT(const) Callback g_ActorDebrisDriftStepHandlers[ACTOR_DEBRIS_DRIFT_STEP_COUNT];
/* D_801C81C0 */
extern PORT(const) Callback g_ActorFacingCheckModeHandlers[ACTOR_FACING_CHECK_MODE_COUNT];
/* D_801C81CC */
extern PORT(const) Callback g_ActorValuePopupModeHandlers[ACTOR_VALUE_POPUP_MODE_COUNT];
#define TASK_MODE_COUNT 105
extern PORT(const) Callback g_TaskModeHandlers[TASK_MODE_COUNT];
/* D_801C8380 */
extern u8 s_EntityModes[GAME_ENTRY_MODE_COUNT];

typedef struct ScriptSelectorSpec {
    u8 script_id;
    u8 mirror;
} ScriptSelectorSpec;

ASSERT_SIZE(ScriptSelectorSpec, 0x02);

/* D_801C8384 */
extern u16                g_WorldMapEntryAreaIds[WORLD_MAP_ENTRY_AREA_COUNT];
/* D_801C839C */
extern ScriptSelectorSpec g_ScriptSelectorSpecs[SCRIPT_SELECTOR_SPEC_COUNT];
/* D_801C8404 */
#define ENTITY_ROUTE_DIR_COUNT 4
extern u8  s_EntityRouteIndices[FACING_COUNT][ENTITY_ROUTE_DIR_COUNT];
extern u16 g_ActorFacingAngles[FACING_COUNT];
/* D_801C8434 */
extern PORT(const) Callback g_GameFadeWhiteStepHandlers[GAME_FADE_WHITE_STEP_COUNT];
/* D_801C843C */
extern PORT(const) Callback g_GameFadeBlackStepHandlers[GAME_FADE_BLACK_STEP_COUNT];
/* D_801C8444 */
extern u8 s_ScriptOpcodeLengths[SETUP_SCRIPT_OPCODE_COUNT];
/* D_801C84A4 */
extern PORT(const) Callback g_SceneStepHandlers[SCENE_STEP_COUNT];
/* D_801C84AC */
extern u8 s_EventFlagsReset[EVENT_FLAGS_RESET_COUNT];
#define SCENE_EVENT_COUNT         64
#define WORLD_MAP_REGION_COUNT    11
#define SCENE_ACTOR_HANDLER_COUNT 66
/* D_801C84BC */
extern PORT(const) Callback g_SceneEvents[SCENE_EVENT_COUNT];
/* D_801C85BC */
extern u8 s_ScenarioStateStepArgs[SCENARIO_STATE_STEP_ARG_COUNT];
/* D_801C85C4 */
extern PORT(const) Callback g_WorldMapGuides[WORLD_MAP_REGION_COUNT];
/* D_801C85F0 */
extern SceneActorCallback g_SceneObjects[SCENE_ACTOR_HANDLER_COUNT];

#define TALK_MESSAGE_ROW_COUNT  3
#define TALK_MESSAGE_CHAR_COUNT 11

/* D_801C87D8 */
extern u8 s_TalkMessageIds[TALK_MESSAGE_ROW_COUNT][TALK_MESSAGE_CHAR_COUNT];
/* D_801C87FC */
extern u8 s_ActorScriptLengths[BYTE_VALUE_COUNT];
/* D_801C88FC */
extern PORT(const) Callback g_ScriptTintLightenStepHandlers[SCRIPT_TINT_STEP_COUNT];
/* D_801C8904 */
extern PORT(const) Callback g_ScriptTintDarkenStepHandlers[SCRIPT_TINT_STEP_COUNT];
/* D_801C8938 */
extern u8  g_FindZenny[FIND_ZENNY_COUNT];
/* D_801C93F8 */
extern u8* g_ItemCategoryIds[ITEM_CATEGORY_COUNT];
/* D_801C9408 */
extern u8* g_ItemCategoryCounts[ITEM_CATEGORY_COUNT];
extern u8  D_801CA624[GAME_ZERO_PAD_BYTES];
/* D_801CD050 */
extern u8  s_ItemSpriteIds[ITEM_SPRITE_ID_COUNT];
/* D_801CD060 */
extern u8  s_ItemIconIds[ITEM_ICON_ID_COUNT];
/* D_801CD06C */
extern u8  s_RouteStepScratch[ROUTE_STEP_SCRATCH_COUNT];
/* D_801CD08C */
extern s8  s_EntityPlacementOffsets[ENTITY_PLACEMENT_OFFSET_COUNT];
#define PARTY_LEADER_MODE_COUNT 15
/* D_801CD0AC */
extern PORT(const) Callback g_PartyLeaderModeHandlers[PARTY_LEADER_MODE_COUNT];
/* D_801CD0E8 */
extern PORT(const) Callback g_PartyLeaderStepHandlers[PARTY_LEADER_STEP_COUNT];
/* D_801CD0F4 */
extern u16 g_AreaExitSounds[AREA_EXIT_SOUND_COUNT];
/* D_801CD0FC */
extern PORT(const) Callback g_GameLeaderSwitchStepHandlers[GAME_LEADER_SWITCH_STEP_COUNT];
/* D_801CD110 */
extern PORT(const) Callback g_GameMenuRunStepHandlers[GAME_MENU_RUN_STEP_COUNT];
/* D_801CD118 */
extern PORT(const) Callback g_GameBattleGatherStepHandlers[GAME_BATTLE_GATHER_STEP_COUNT];
/* D_801CD120 */
extern PORT(const) Callback g_ActorLeaderExamineStepHandlers[ACTOR_LEADER_EXAMINE_STEP_COUNT];
/* D_801CD130 */
extern PORT(const) Callback g_AreaClimbStepHandlers[AREA_CLIMB_STEP_COUNT];
/* D_801CD140 */
extern PORT(const) Callback g_AreaClimbMountStepHandlers[AREA_CLIMB_MOUNT_STEP_COUNT];
/* D_801CD154 */
extern PORT(const) Callback g_AreaClimbDismountStepHandlers[AREA_CLIMB_DISMOUNT_STEP_COUNT];
#define PERSONAL_ACTION_COUNT 19
/* D_801CD164 */
extern PORT(const) Callback g_PersonalActions[PERSONAL_ACTION_COUNT];
/* D_801CD1B0 */
extern PORT(const) Callback g_AreaSearchStepHandlers[AREA_SEARCH_STEP_COUNT];
/* D_801CD1B8 */
extern u8 s_EncounterStepThresholds[ENCOUNTER_STEP_THRESHOLD_COUNT];
/* D_801CD1C8 */
extern u8 s_MenuBattlerTypes[MENU_BATTLER_TYPE_COUNT];
/* D_801CD1CC */
extern u8 s_RouteSlotAlternates[CHAR_ID_SLOT_COUNT];
/* D_801CD1D8 */
extern PORT(const) Callback g_PersonalActionHandlers[PERSONAL_ACTION_COUNT];
/* D_801CD226 */
extern u8 g_WorldMapBattlefieldContexts[WORLD_MAP_BATTLEFIELD_CONTEXT_BYTES];
/* D_801CD29C */
extern u8 s_AreaScenePositions[AREA_SCENE_POSITION_BYTE_COUNT];
/* D_801CD2A4 */
extern u8 s_AreaCellTypes[AREA_CELL_TYPE_COUNT];

/* The steps of mode 2 of the leader and follower (header.step), the rows of g_PartyMoveStepHandlers. */
typedef enum PartyMoveStep {
    PARTY_MOVE_STEP_SCRIPT_WALK    = 0,
    PARTY_MOVE_STEP_ATTACH         = 1,
    PARTY_MOVE_STEP_FADE_IN        = 2,
    PARTY_MOVE_STEP_JUMP           = 3,
    PARTY_MOVE_STEP_LADDER_TRANSIT = 4,
    PARTY_MOVE_STEP_WALK_TRANSIT   = 5,
    PARTY_MOVE_STEP_CELL_WALK      = 6,
    PARTY_MOVE_STEP_FALL_THROUGH   = 7,
    PARTY_MOVE_STEP_FLOOR_DAMAGE   = 8,
    PARTY_MOVE_STEP_COUNT
} PartyMoveStep;

/* The sub-steps of the jump step (Actor.vars[0]), the rows of g_PartyJumpStepHandlers. */
typedef enum PartyJumpStep {
    PARTY_JUMP_STEP_START,
    PARTY_JUMP_STEP_LAUNCH,
    PARTY_JUMP_STEP_TRAVEL,
    PARTY_JUMP_STEP_FALL,
    PARTY_JUMP_STEP_LAND,
    PARTY_JUMP_STEP_COUNT
} PartyJumpStep;

/* The ladder transit of the ladder step (Actor.vars[0]), the rows of g_PartyLadderTransits: up when the actor faces up or left. */
typedef enum PartyLadderTransit {
    PARTY_LADDER_TRANSIT_UP,
    PARTY_LADDER_TRANSIT_DOWN,
    PARTY_LADDER_TRANSIT_COUNT
} PartyLadderTransit;

/* D_801CD2B0 */
extern PORT(const) Callback g_PartyMoveStepHandlers[PARTY_MOVE_STEP_COUNT];
/* D_801CD2D4 */
extern PORT(const) Callback g_PartyScriptWalkStepHandlers[PARTY_SCRIPT_WALK_STEP_COUNT];
/* D_801CD2EC */
extern PORT(const) Callback g_PartyFadeInStepHandlers[PARTY_FADE_IN_STEP_COUNT];
/* D_801CD2F4 */
extern PORT(const) Callback g_PartyJumpStepHandlers[PARTY_JUMP_STEP_COUNT];
/* D_801CD308 */
extern PORT(const) Callback g_PartyLadderTransits[PARTY_LADDER_TRANSIT_COUNT];
/* D_801CD310 */
extern PORT(const) Callback g_PartyLadderUpStepHandlers[PARTY_LADDER_UP_STEP_COUNT];
/* D_801CD330 */
extern PORT(const) Callback g_PartyLadderDownStepHandlers[PARTY_LADDER_DOWN_STEP_COUNT];
/* D_801CD358 */
extern PORT(const) Callback g_PartyWalkTransitStepHandlers[PARTY_WALK_TRANSIT_STEP_COUNT];
/* D_801CD36C */
extern PORT(const) Callback g_PartyCellWalkStepHandlers[PARTY_CELL_WALK_STEP_COUNT];
/* D_801CD374 */
extern PORT(const) Callback g_PartyFallThroughStepHandlers[PARTY_FALL_THROUGH_STEP_COUNT];
/* D_801CD37C */
extern PORT(const) Callback g_PartyFloorDamageStepHandlers[PARTY_FLOOR_DAMAGE_STEP_COUNT];
extern u8 D_801CD384[ROUTE_STEP_BYTES];
#define PARTY_FOLLOWER_MODE_COUNT 15
/* D_801CD404 */
extern PORT(const) Callback g_PartyFollowerModeHandlers[PARTY_FOLLOWER_MODE_COUNT];
/* D_801CD440 */
extern PORT(const) Callback g_PartyFollowerStepHandlers[PARTY_FOLLOWER_STEP_COUNT];
/* D_801CD448 */
extern PORT(const) Callback g_AreaClimbFollowerStepHandlers[AREA_CLIMB_FOLLOWER_STEP_COUNT];
/* D_801CD458 */
/* D_801CD460 */
#define BATTLE_START_OFFSET_COUNT 12
#define CAMERA_DIR_COUNT          4
extern Cell2   s_BattleStartOffsets[BATTLE_START_OFFSET_COUNT];
/* D_801CD478 */
extern u8      s_BattleScrollFacings[CAMERA_DIR_COUNT];
/* D_801CD47C */
extern Vec2S32 g_PartyAnchorOffsets[CAMERA_DIR_COUNT];
/* D_801CD480 */
extern s32     g_PartyAnchorOffsetsY;
/* D_801CD49C */
extern PORT(const) Callback g_GameGatherModeHandlers[GAME_GATHER_MODE_COUNT];
#define SCENARIO_COUNT 20 /* SCENA00 to SCENA19 */

/* D_801CD4C0 */
extern PORT(const) Callback* PORT(const) g_ScenarioRunHandlers[SCENARIO_COUNT];
/* D_801CD510 */
extern PORT(const) Callback* PORT(const) g_ScenarioDispatchHandlers[SCENARIO_COUNT];
/* D_801CD560 */
extern u8 s_AreaProbeCellCodes[AREA_PLACEMENT_CELL_CODE_COUNT];
/* D_801CD568 */
extern PORT(const) Callback g_AreaScrollModeHandlers[AREA_SCROLL_MODE_COUNT];
/* D_801CD570 */
extern PORT(const) Callback g_AreaScrollStepHandlers[AREA_SCROLL_STEP_COUNT];
extern u8 D_801CD584[ROUTE_STEP_ALT_BYTES];
/* D_801CD5BC */
/* D_801CD770 */
#define BOSS_ARCHIVE_SLOT_COUNT 42
extern u8         s_EncounterSpawnChances[ENCOUNTER_ENEMY_COUNT];
extern u16        g_BossArchiveSlots[BOSS_ARCHIVE_SLOT_COUNT];
/* D_801CD8C0 */
extern u8         g_EncounterRolledEnemyCount;
/* D_801CD8C4 */
extern u8         g_EncounterPlacedEnemyCount;
/* D_801CD8C8 */
extern u8         g_EncounterScrollDir;
/* D_801CD8CC */
extern PsxAddress g_EncounterFormation;
/* D_801CD8D0 */
extern ActorBase  g_EncounterBuildActor;
/* D_801CD950 */
extern u8         s_PartySlotOrder[ENCOUNTER_PARTY_ORDER_BYTES];
/* D_801CD954 */
extern s32        g_EncounterAverageHeight;

/* The game system: the records, text and script formats the frontend and every overlay read. */

/* GAME.EMI entry points that other overlays call at their fixed address: emi/etc/game/00 (GAME.EMI#0) is resident beside the field overlays. */

/* Finds the first unused slot in the entry table at 0x80143FC8; the retail
 * callee reads no argument and zeroes $a0 before the scan. */
/* Kept (): retail callers load $a0 in the jal delay slot (`addiu a0,s0,116`; `move a0,s4` in Actor_MovementStep) and
 * the callee never reads it; with (void) that instruction is dropped. */
/* Selects a route direction away from the work record's current direction:
 * returns -1 when the current index lies in the selector's four-step span,
 * otherwise 1. */
/* Awards the proximity reward: sound SE, area request, owned money. */
/* Returns a field record slot holding a body near (pos_x, pos_y), or -1. */

#endif
