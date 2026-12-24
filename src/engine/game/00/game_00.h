#ifndef OVERLAY_ETC_GAME_00_H
#define OVERLAY_ETC_GAME_00_H
#define ENGINE_LOCAL_DECLS

/* The etc/game/00 overlay's local declarations. */

#define FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE
#define FAKE_DECL_GAME_REQUEST_FLAGS_VOLATILE
#include "shared/etc.h"
#include "sys/loader_tail.h"

#include "platform/platform.h"
#include "engine/actor/ops/ops.h"
#include "engine/actor/task/task.h"
#include "engine/area/action/action.h"
#include "engine/area/encounter/encounter.h"
#include "engine/area/map/map.h"
#include "engine/state/progress/progress.h"
#include "engine/game/00/data.h"

#define TILE_RUN_SIZE            0x8

/* Fixed retail addresses the units dereference. */
#define AREA_MESSAGE_REQUEST     0xD8 /* the message UI_MessageRunArea starts */

#define GAME_ENTITY_COUNTER      g_ScratchPad.cells.halves[0]
#define GAME_ENTITY_ENTRY_DATA   SP_REF(u16, 0x2u)
#define ENTITY_MAX               30
#define GAME_WORK_AREA_PTR       (*(volatile Actor**)&g_CurrentActor)

/* NOTE: retail reads the window style byte at 0x80144952 signed (`lb`) in UI_PanelUpdateTask and UI_WindowDrawFrame and unsigned (`lbu`) in UI_DrawItemListPanel and UI_WindowDrawOutline, so exports.h keeps u8 and only the signed readers view it as s8. */
#define GAME_WINDOW_STYLE        ((s8)g_SaveData.window_style)

/* FAKE: the game images call Area_CellGetCode as s32(s16, s16) and truncate at the call; the area images pass s32 coordinates untruncated, so one prototype cannot serve both (an s16 prototype changes 11 area images). */
#define AREA_CELL_CODE_S16(x, y) Area_CellGetCode((s16)(x), (s16)(y))
/* Non-const view preserves GCC 2.7.2 codegen under MATCHING=1 without shadowing HOOK_TABLE_BASE. */
#ifndef g_AreaLoads
  #define g_AreaLoads ((void**)g_AreaLoads)
s32 func_801F4FA4(s32 x, s32 y);

#endif
#define g_RouteSpeedScale ((u8*)g_RouteSpeedScale)

/* Kept: tested as an inline, the slot argument and the member's locals change the frame and register use; the do/while form moves bytes. */
#define GAME_START_STREAM_AND_STAGE_PALETTE(slot) \
    UI_ModeSet(2u);                               \
    if (WINDOW_EFFECT_BUSY()) {                   \
        do {                                      \
            Area_RunLoadingFrame();               \
            SYS_ThreadWait(1u);                   \
        } while (WINDOW_EFFECT_BUSY());           \
    }                                             \
    SYS_ThreadWait(1u);                           \
    SYS_ThreadWait(1u);                           \
    EMI_ArchiveLoad(slot);                        \
    while (EMI_IsReady() == 0) {                  \
        SYS_ThreadWait(1u);                       \
    }                                             \
    GFX_PaletteCopy(1u);                          \
    GFX_PaletteCopy(2u);                          \
    ent = (u16*)&g_GameEntrySubstate;             \
    ev  = *ent;                                   \
    ev += 1u;                                     \
    g_GfxPalettePending = 1u;                     \
    *ent                = ev

/* Kept: `entry` is a member name of the scenario handler record, so it cannot be an argument without an indirect call; the do/while form moves bytes. */
#define GAME_RUN_SCENARIO_ENTRY(entry)                                                         \
    saved  = SELF(Actor);                                                                      \
    result = g_ScenarioHandlers[(s32)g_ScenarioState.scenario_id]->entry(handler_x, handler_y)

/* Kept: it returns from the member and takes the flag value after a branch; tested as an inline, the bytes move. */
#define GAME_ARM_WORK_ON_CELL_HIT(code, new_step)                                  \
    if ((g_Game.flags & 0x400) == 0) {                                             \
        if ((Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, \
                               SELF(Actor)->voice_flags.scene_flag, code, 0) &     \
             BYTE_MASK) != 0) {                                                    \
            SELF(Actor)->header.mode = 2;                                          \
            SELF(Actor)->header.step = new_step;                                   \
            SELF(Actor)->vars[0]     = 0;                                          \
            SELF(Actor)->vars[1]     = 0;                                          \
            return 1;                                                              \
        }                                                                          \
    }                                                                              \
    return 0;

/* Kept: the two callee names differ per member and the body returns from the member; a callee argument would be an indirect call. */
#define GAME_TEST_MAP_CELLS(flagged_test, unflagged_test, pos_x, pos_y, flag, wanted_code, mask_cells) \
    do {                                                                                               \
        u8 value;                                                                                      \
                                                                                                       \
        if (flag != 0) {                                                                               \
            value = flagged_test(pos_x, pos_y, (u8)(wanted_code & BYTE_MASK), mask_cells);             \
        } else {                                                                                       \
            value = unflagged_test(pos_x, pos_y, (u8)(wanted_code & BYTE_MASK), mask_cells);           \
        }                                                                                              \
        return value;                                                                                  \
    } while (0)

/* The work record the shared scene-timer body reads. */

typedef enum TileRunFlags {
    TILE_RUN_FLAG_VERTICAL = 1 << 7,
} TileRunFlags;

/* `ScriptState.flags` bit 7 marks a cursor still moving between cells. */
typedef enum GameCursorFlags {
    GAME_CURSOR_FLAG_MOVING = 1 << 7,
} GameCursorFlags;

typedef struct GameReset {
    u8  flags;
    u8  countdown;
    u8  count;
    u8  script_index;
    u8  move_mode;
    u8  direction;
    u8  callback_index;
    u8  wait;
    u16 value;
    s16 cursor;
} GameReset;

ASSERT_SIZE(GameReset, 0xc);

typedef struct {
    u8  cx;    /* 0x00 */
    u8  cy;    /* 0x01 */
    u16 key;   /* 0x02 */
    u16 index; /* 0x04 */
    u16 alt;   /* 0x06 */
    u8  mode;  /* 0x08 */
    u8  span;  /* 0x09 */
    u8  type;  /* 0x0A */
    u8  pad;   /* 0x0B */
} GameLocale;

ASSERT_SIZE(GameLocale, 0x0C);

/* One destination of an area link whose key is 0xFFFF: the first whose scene flag is set is taken. */
typedef struct {
    u16 area_id;  /* 0x00 */
    u16 x;        /* 0x02 */
    u16 y;        /* 0x04 */
    u8  flag_row; /* 0x06: the row of g_SaveData.scene_flag_rows */
    u8  flag_bit; /* 0x07 */
    u8  facing;   /* 0x08 */
    u8  pad_09;
} GameLocaleChoice;

ASSERT_SIZE(GameLocaleChoice, 0x0A);

#define PALETTE_COLOR_COUNT             4
#define ITEM_CAPACITY_FORMAT_SIZE       8
#define ACTOR_VALUE_DIGITS_FORMAT_SIZE  4
#define AREA_ACTION_FIND_FORMAT_SIZE    4
#define UI_LIST_COUNT_FORMAT_SIZE       8
#define UI_LIST_ABILITY_ROW_FORMAT_SIZE 4
#define GAME_REWARD_ZENNY_FORMAT_SIZE   4

typedef struct TileRun {
    u8 x;
    u8 y;
    u8 flags; /* TileRunFlags */
    u8 length;

    union {
        Chest chest;
        u16   raw;
        s16   signed_raw;
    } key;
} TileRun;

ASSERT_SIZE(TileRun, TILE_RUN_SIZE);

/* The party leader's field action on an actor. */
typedef enum AreaActionStep {
    AREA_ACTION_STEP_ROLL,
    AREA_ACTION_STEP_SMALL_FIND,
    AREA_ACTION_STEP_LARGE_FIND,
    AREA_ACTION_STEP_NONE,
    AREA_ACTION_STEP_MESSAGE,
    AREA_ACTION_STEP_COUNT
} AreaActionStep;

/* The variant that fades the actor's tint back after the find. */
typedef enum AreaActionFadeStep {
    AREA_ACTION_FADE_STEP_ROLL,
    AREA_ACTION_FADE_STEP_NONE,
    AREA_ACTION_FADE_STEP_SMALL_FIND,
    AREA_ACTION_FADE_STEP_LARGE_FIND,
    AREA_ACTION_FADE_STEP_MESSAGE,
    AREA_ACTION_FADE_STEP_FADE,
    AREA_ACTION_FADE_STEP_COUNT
} AreaActionFadeStep;

/* Route step handler: advances one script cursor and reports a byte result. */

/* An area script call: the area load record names the routine. */
typedef void (*AreaScriptCallback)(void* area);

typedef struct AreaActionStepHandlers {
    Callback steps[AREA_ACTION_STEP_COUNT];
} AreaActionStepHandlers;

ASSERT_PSX_SIZE(AreaActionStepHandlers, 0x14);

typedef struct AreaActionFadeStepHandlers {
    Callback steps[AREA_ACTION_FADE_STEP_COUNT];
} AreaActionFadeStepHandlers;

ASSERT_PSX_SIZE(AreaActionFadeStepHandlers, 0x18);

/* What one damage floor takes from the party member that steps on it. */
typedef struct FloorDamage {
    u8 hp_loss; /* HP the step drains, never the last one */
    u8 ap_loss; /* AP the step drains */
    u8 status;  /* StatusFlags the step adds */
} FloorDamage;

ASSERT_SIZE(FloorDamage, 0x3);

typedef struct FloorDamages {
    FloorDamage damages[PARTY_FLOOR_DAMAGE_COUNT];
} FloorDamages;

ASSERT_SIZE(FloorDamages, 0x1b);

/* The PartyDamageColor each floor damage flashes the party member with. */
typedef struct FloorDamageColors {
    u8 colors[PARTY_FLOOR_DAMAGE_COUNT];
} FloorDamageColors;

ASSERT_SIZE(FloorDamageColors, 0x9);

typedef struct PaletteColors {
    u16 colors[PALETTE_COLOR_COUNT];
} PaletteColors;

ASSERT_SIZE(PaletteColors, 0x8);

FAKE_ALIAS_DECL(u16 g_ScratchPadHalf5); /* 0x1F80000A */
/* D_80143F06 */
FAKE_ALIAS_DECL(u8 g_GameLastCellType); /* 0x80143F06 */
/* D_80143F08 */
FAKE_ALIAS_DECL(volatile u32 g_GameLastX); /* 0x80143F08 */
/* D_80143F0C */
FAKE_ALIAS_DECL(volatile u32 g_GameLastY);   /* 0x80143F0C */
FAKE_ALIAS_DECL(s16 g_GameEntryCellX);       /* 0x80143F16; signed high halfword of the context bundle */
FAKE_ALIAS_DECL(s16 g_GameEntryCellY);       /* 0x80143F1A */
FAKE_ALIAS_DECL(s16 g_EncounterOriginCellY); /* integer half of g_EncounterOriginY */
/* Scene step byte, countdown halfword and the slot index cached in the scratchpad byte at 0x1F800000. */
/* D_80143F49 */
FAKE_ALIAS_DECL(u8 g_AreaScrollMode);
/* D_80143F4A */
FAKE_ALIAS_DECL(volatile u8 g_AreaScrollStep);
extern volatile u8 D_80143F4B; /* 0x80143F4B */
extern s8          D_80143F4E; /* 0x80143F4E */
/* D_80143F86 */
FAKE_ALIAS_DECL(s16 g_ScrollHeight); /* the exe declares it as an array; the scalar keeps these bytes */
FAKE_ALIAS_DECL(s16 D_801448F0);     /* 0x801448F0 */
FAKE_ALIAS_DECL(u8 g_SearchSpotFlags[SEARCH_SPOT_FLAG_BYTES]); /* 0x80144FC4; per-slot spawn-gate flag bytes */
FAKE_ALIAS_DECL(u8 g_ChestFlags[CHEST_FLAG_BYTES]);            /* 0x80145004 */
FAKE_ALIAS_DECL(u32 g_FishingSessions);                        /* 0x8014503C */
/* D_80145E9B declared in game/state.h. */
FAKE_ALIAS_DECL(u32 g_PartyLeaderSpeedWord); /* 0x80145F00 */
/* D_80145FB8 declared in game/state.h. */
FAKE_ALIAS_DECL(volatile u8 g_GameActionCooldown);
FAKE_ALIAS_DECL(u8 g_PartyGatherActive);
FAKE_ALIAS_DECL(u8 g_PartyGatherMode);
FAKE_ALIAS_DECL(u8 g_PartyGatherMemberIndex);
FAKE_ALIAS_DECL(s32 g_PartyGatherOriginX);     /* 0x80146264 */
FAKE_ALIAS_DECL(s16 g_PartyGatherOriginCellX); /* 0x80146266 */
FAKE_ALIAS_DECL(s32 g_PartyGatherOriginY);     /* 0x80146268 */
FAKE_ALIAS_DECL(s16 g_PartyGatherOriginCellY); /* 0x8014626A */
extern u8 D_80146893[ACTOR_POOL_BYTES];        /* 0x80146893 */
extern u8 D_801468BE[ACTOR_POOL_BYTES];        /* 0x801468BE */
extern u8 D_801468C2[ACTOR_POOL_BYTES];        /* 0x801468C2 */
/* D_80147A58 */
FAKE_ALIAS_DECL(s8 g_MenuSelectValue);    /* 0x80148654 */
FAKE_ALIAS_DECL(u8 g_TextVariable0Byte8); /* 0x801490E0 */
extern StoredEncounterZone* const g_EncounterZones[AREA_COUNT];
extern PORT(const) Offset2 g_FacingOffsets[FACING_COUNT]; /* 0x80181AC0 */
/* D_80181B1C */
extern PORT(const) u8 g_CharFootprintFlags[CHAR_ID_SLOT_COUNT]; /* 0x80181B1C */
/* D_80181B28 */
extern PORT(const) u8 g_CharIndicatorHeights[CHAR_ID_SLOT_COUNT]; /* 0x80181B28 */
/* D_80181B70 */
extern PORT(const) s16 g_AreaClimbHeightOffsets[CHAR_ID_SLOT_COUNT]; /* 0x80181B70 */
/* D_80181CA8 */
extern const Offset2          g_FormationPartyOffsets[FORMATION_COUNT * PARTY_SLOT_COUNT];
/* D_8018214C */
extern const MATRIX           g_AreaDefaultColorMatrix; /* 0x8018214C */
/* D_8018217C */
extern const ScriptOpCallback g_AreaScriptTests[AREA_SCRIPT_TEST_COUNT]; /* 0x8018217C */
/* D_801821C0 */
extern PORT(const) ScriptVarOpCallback g_ScriptFlowOperandHandlers[SCRIPT_FLOW_OPERAND_HANDLER_COUNT];
/* D_80195858 */
extern char g_ItemCapacityFormat[ITEM_CAPACITY_FORMAT_SIZE]; /* 0x80195858 */
/* D_80195860 */
extern char g_ActorValueDigitsFormat[ACTOR_VALUE_DIGITS_FORMAT_SIZE]; /* 0x80195860 */
/* D_80195ED4 */
extern PORT(const) AreaActionStepHandlers g_AreaActionStepHandlers; /* 0x80195ED4 */
/* D_80195F0C */
extern char                       g_AreaActionFindFormat[AREA_ACTION_FIND_FORMAT_SIZE]; /* 0x80195F0C */
/* D_80195F10 */
extern AreaActionStepHandlers     g_AreaActionAltStepHandlers; /* 0x80195F10 */
/* D_80195F44 */
extern AreaActionFadeStepHandlers g_AreaActionFadeStepHandlers; /* 0x80195F44 */
/* D_80195F90 */
extern char                       g_UIListCountFormat[UI_LIST_COUNT_FORMAT_SIZE];
/* The format that prints an ability row's cost. */
/* D_80195F98 */
extern char                       g_UIListAbilityRowFormat[UI_LIST_ABILITY_ROW_FORMAT_SIZE]; /* 0x80195F98 */
/* D_80195FBC */
extern char                       g_GameRewardZennyFormat[GAME_REWARD_ZENNY_FORMAT_SIZE]; /* 0x80195FBC */
/* D_80195FEC */
extern FloorDamageColors          g_PartyFloorDamageColors;
/* D_80195FF8 */
extern FloorDamages               g_PartyFloorDamages;
/* D_80196014 */
extern PaletteColors              g_PartyDamageColors;
extern WorldMapPoint              D_801F4C48; /* 0x801F4C48 */
extern WorldMapPoint              D_801F4CC8; /* 0x801F4CC8 */
extern WorldMapPoint              D_801F4D04; /* 0x801F4D04 */
extern WorldMapPoint              D_801F4D90; /* 0x801F4D90 */
extern WorldMapPoint              D_801F4DA0; /* 0x801F4DA0 */
extern WorldMapPoint              D_801F4DA4; /* 0x801F4DA4 */
extern WorldMapPoint              D_801F4DD4; /* 0x801F4DD4 */
extern WorldMapPoint              D_801F4DE0; /* 0x801F4DE0 */
extern WorldMapPoint              D_801F591C; /* 0x801F591C */
extern WorldMapPoint              D_801F64E8; /* 0x801F64E8 */

void func_80117004(void);
void func_80117610(void);
void func_80117A30(void);
void func_80117BF4(void);
/* func_8015A7E8 */
void Area_StepPartyActors(void);
/* func_80164020 */
void SND_XAStreamNoop(s32 stream_id, s32 mode);
/* func_80167910 */
void Area_DrawIndicator(void);

/* func_80167E00 */
void    Area_AssignDrawLayers(void);
/* func_801979D4 */
void    Game_MessageUpdate(void);
/* func_80198F1C */
void    Game_CameraOrbitByPad(void);
/* func_80199230 */
void    Area_RunScenarioFrame(void);
/* func_80199398 */
void    Game_RunFieldFrame(void);
/* func_801999F8 */
void    UI_DrawItemListPanel(MenuPanelTask* task);
void    WorldMap_StepWalk(void);
void    WorldMap_StepEntry(void);
void    WorldMap_StepFlock(void);
void    WorldMap_StepScript(void);
/* func_8019A330 */
void    WorldMap_DispatchTidalCaves(void);
void    WorldMap_DrawClouds(void);
void    Actor_ScreenSpriteUpdate(void);
void    Actor_ScreenSpriteStart(void);
void    Actor_ScreenSpriteTypeUpdate(void);
void    Actor_ScreenSpriteBlink(void);
void    Actor_ScreenSpritePlayOnce(void);
void    Actor_ScreenSpriteFade(void);
void    Actor_ScreenSpriteEnd(void);
void    Actor_ScreenSpriteDriftUpdate(void);
void    Actor_ScreenSpriteDriftTypeUpdate(void);
/* func_8019B10C */
void    Actor_AnimOnceUpdate(void);
/* func_8019B150 */
void    Actor_AnimOnceStart(void);
/* func_8019B1E8 */
void    Actor_AnimOncePlay(void);
/* func_8019B704 */
void    Actor_RockRoll(void);
/* func_8019C620 */
void    Actor_ProjectileUpdate(void);
/* func_8019C664 */
void    Actor_ProjectileStart(void);
/* func_8019C794 */
void    Actor_ProjectileFly(void);
/* func_8019C910 */
void    Actor_ProjectileEnd(void);
/* func_8019C954 */
void    Actor_ProjectileTrailStart(void);
void    Actor_DebrisUpdate(void);
void    Actor_DebrisBurstUpdate(void);
void    Actor_DebrisBurstStart(void);
void    Actor_DebrisBurstEnd(void);
void    Actor_DebrisPieceStart(void);
void    Actor_DebrisPieceFly(void);
void    Actor_DebrisHopUpdate(void);
void    Actor_DebrisHopStart(void);
void    Actor_DebrisHopFall(void);
void    Actor_DebrisRainUpdate(void);
void    Actor_DebrisRainStart(void);
void    Actor_DebrisRainSpawn(void);
void    Actor_DebrisRainPieceStart(void);
void    Actor_DebrisRainPieceFall(void);
void    Actor_DebrisFallUpdate(void);
void    Actor_DebrisFallStart(void);
void    Actor_DebrisFallDrop(void);
void    Actor_DebrisDriftRun(void);
void    Actor_DebrisDriftStart(void);
void    Actor_DebrisDriftMove(void);
void    Actor_DebrisEnd(void);
/* func_8019EB38 */
void    Actor_FacingCheckStart(void);
/* func_8019EC20 */
void    Actor_FacingCheckMove(void);
/* func_8019ED40 */
void    Actor_FacingCheckHitRun(void);
/* func_8019EE10 */
void    Actor_CopyLeaderSprite(void);
void    Actor_ValuePopupStart(void);
void    Actor_ValuePopupHold(void);
void    Actor_ValuePopupFall(void);
void    Actor_ValuePopupBounce(void);
/* func_8019F840 */
void    Actor_ResumePartyFromLift(void);
void    Actor_SelectModeFromParam(void);
/* func_801A02E8 */
void    Area_PickEntryRequestType(void);
/* func_801A0348 */
u8      Area_GetZoneType(s16 map_x, s16 map_y);
/* func_801A0380 */
void    Area_SelectEntryMusic(s16 x, s16 y, u16 type);
/* func_801A17A0 */
s32     Actor_StartMessage(ScriptState* entry_record);
/* func_801A21EC */
s32     Area_IsStepTooHighAt(s32 x, s32 y);
/* func_801A223C */
s32     Area_CheckStepTooHigh(s32 x, s32 y);
/* Kept (): retail callers load $a0 in the jal delay slot (`addiu a0,s0,116`) and the callee never reads it; with (void) that instruction is dropped (Area_SetXFixed) or the frame shrinks by 8 bytes (Actor_RunRoute). */
/* func_801A27C4 */
void    Actor_TryStepAside(Actor* entity);
/* func_801A2AE4 */
void    Actor_SyncRouteMovingState(Actor* entity, u8 route_flag);
/* func_801A3080 */
void    Actor_StartSlopeTurnRamp(Actor* actor, u8 facing);
/* func_801A3648 */
void    Game_FadeWhiteUpdate(void);
/* func_801A386C */
void    Game_FadeBlackUpdate(void);
/* func_801A79A4 */
s32     Area_TestStepHooks(s32 handler_x, s32 handler_y);
/* func_801A8714 */
s32     Scene_DefaultHandler(void);
/* func_801A8728 */
s8      Area_RunCellHook(s32 entry_x, s32 entry_y);
/* func_801A8A98 */
bool    Scene_TestReturnPoint(s32 candidate_x, s32 candidate_y);
/* func_801A8B84 */
s8      Scene_RunReturnPointHook(s32 handler_x, s32 handler_y);
/* func_801ABF30 */
VECTOR* Area_GetActorSelectorPos(VECTOR* out, s32 sel, s32 selector_type);
/* func_801AC33C */
bool    Area_StepActorWalk(s32 ease_in, s32 distance);
/* func_801ABD68 */
u8      Area_StartActorWalkTo(s32 pos_x, s32 pos_y, s32 step_count, ScriptState* deltas);
/* func_801AC768 */
void    Area_SetActorMode(ScriptState* cursor_state, s32 mode_byte, s32 value_18, s32 value_1C, s32 extra_value);
/* func_801AC9D0 */
void    Script_TintLightenDispatch(void);
/* func_801ACA14 */
void    Script_TintLightenStart(void);
/* func_801ACAC0 */
void    Script_TintLightenStep(void);
/* func_801ACBC4 */
void    Script_TintDarkenDispatch(void);
/* func_801ACC08 */
void    Script_TintDarkenStart(void);
/* func_801ACCD8 */
void    Script_TintDarkenStep(void);
/* func_801AF270 */
/* func_801AF494 */

/* func_801B016C */
void  Party_LeaderStart(void);
/* func_801B0320 */
void  Party_LeaderRun(void);
/* func_801B036C */
void  Party_LeaderIdle(void);
/* func_801B0568 */
void  Party_LeaderWalk(void);
/* func_801B0DA0 */
void  Party_LeaderMoveTimer(void);
/* func_801B13BC */
void  Actor_StageScratchpadCell(void);
/* func_801B146C */
void  Actor_EndFieldStep(void);
/* func_801B21E8 */
void  Game_LeaderSwitchPlaceMembers(void);
/* func_801B29BC */
void  Game_MenuRun(void);
/* func_801B2A70 */
void  Game_BattleGatherUpdate(void);
/* func_801B2AB4 */
void  Game_BattleGatherStart(void);
/* func_801B2B6C */
void  Game_BattleGatherWait(void);
/* func_801B2C38 */
void  Game_PersonalActionUpdate(void);
/* func_801B2D90 */
void  Actor_LeaderExamineRun(void);
/* func_801B2DDC */
void  Actor_LeaderExamineStart(void);
/* func_801B2FC8 */
void  Actor_LeaderExamineChest(void);
/* func_801B315C */
void  Actor_LeaderExamineEnd(void);
/* func_801B31F0 */
void  Actor_LeaderExamineRecord(void);
/* func_801B3690 */
void  Area_PersonalActionUpdate(void);
/* func_801B371C */
void  Area_SearchRun(void);
/* func_801B3768 */
void  Area_SearchGive(void);
/* func_801B3A3C */
void  Area_SearchEnd(void);
/* func_801B3BFC */
void  Area_RunLadderStep(void);
/* func_801B4150 */
s32   Area_FindInteractTarget(void);
/* func_801B4494 */
s32   Area_TestCellCodeAhead(u8 wanted_code);
/* func_801B544C */
bool  Area_TryLeaderIdleAction(void);
/* func_801B5C54 */
void* Actor_FindExamineRecord(void);
/* func_801B6258 */
bool  Game_RequestInteract(void);
/* func_801B6418 */
void  Game_SetBattlefieldEntry(void);
/* func_801B6674 */
bool  Game_WorldMapRequest(void);
/* func_801B9598 */
s32   Party_GetWalkType(void);
/* No prototype: the retail caller passes a leftover register value the callee ignores. */
/* func_801BB2B8 */
s32   Party_ClassifyStepCell(s32 x0, s32 y0, s32 x1, s32 y1);
/* func_801BB934 */
bool  Actor_SnapFacingByCells(s32 first_index, s32 second_index, s8 route_value, s32 expected_value);
/* func_801BBE98 */
void  Party_FollowerStart(void);
/* func_801BBFB4 */
void  Party_FollowerRun(void);
/* func_801BC000 */
void  Party_FollowerWalk(void);
/* func_801BC4D0 */
s32   Party_CheckWalkStep(void);
/* func_801BC760 */
u8    Area_UpdateFollowerFollow(void);
/* func_801BD32C */
void  Area_WaitLeaderSwitch(void);
/* func_801BD35C */
void  Area_WaitMenu(void);
/* func_801BD38C */
void  Area_FollowerDoNothing(void);
/* func_801BD394 */
void  Area_FollowerPersonalAction(void);
/* func_801BD5A4 */
void  Area_FollowerSurpriseUpdate(void);
/* func_801BD938 */
bool  Area_TryFollowerIdleAction(void);
/* func_801BDBC4 */
void  Party_ReadFieldInput(void);
/* func_801BDCF8 */
s16   Party_ClampFloorHeight(s32 x, s32 y);
/* func_801BE710 */
void  Scene_ClearMemberState(GameReset* record);
/* func_801BEBB0 */
void  Party_RollPreemptiveBattle(void);
/* func_801BFF9C */
void  Game_SpawnParty(u32 entry_x, u32 entry_y, u32 entry_facing);
/* func_801C05AC */
void  Game_UpdatePartyMembers(void);
/* func_801C0A68 */
void  Game_GatherUpdate(void);
/* func_801C0AB4 */
void  Game_GatherStepFollow(void);
/* func_801C0CDC */
void  Game_GatherStepByFacing(void);
/* func_801C0D34 */
void  Game_GatherStepMode4(void);
/* func_801C0D54 */
void  Game_GatherDropMember(void);
/* func_801C16B8 */
/* func_801C1840 */
void  Char_ClearBattleAbilityCursors(void);
/* func_801C2018 */
void  Game_UpdatePostBattleProgress(void);
/* func_801C22D8 */
void  Game_PartyFaceSceneCamera(void);
/* func_801C27E0 */
bool  Area_StepFadeIn(s8 tuning_delta);
/* func_801C2894 */
bool  Area_StepTintUp(s8 tuning_delta);
/* func_801C3154 */
void  Party_RestoreFlashPalette(void);
/* func_801C3204 */
void  Party_SetFieldFlagsByStatus(void);
/* func_801C3790 */
bool  Party_TestFloorDamageHeavy(s32 mode_byte);
/* func_801C37DC */
bool  Party_TestFloorDamageMedium(s32 mode_byte);
/* func_801C3828 */
void  Party_RegenHPByEquipment(void);
/* func_801C57F4 */
void  Actor_UpdateScrollMode(void);
/* func_801C5830 */
void  Actor_ScrollModeIdle(void);
/* func_801C5838 */
void  Actor_UpdateScrollStep(void);
/* func_801C5874 */
void  Actor_ScrollScriptStep(void);
/* func_801C5BB8 */
void  Actor_ScrollStepPan(void);
/* func_801C5C7C */
void  Actor_ScrollStepWaitMessage(void);
/* func_801C5CB4 */
void  Actor_ScrollStepRamp(void);
/* func_801C5D68 */
void  Actor_ScrollStepCount(void);
/* func_801C7064 */
bool  Area_IsFootprintOnScreen(s32 x, s32 y, s32 reach, s32 height);
/* func_801C7188 */
s16   Area_AbsDelta(s16 value);
/* func_801C71AC */
s32   Area_SignOfDelta(s32 delta);
/* func_801C71C4 */
u16*  Area_ProjectPosition(u16* out, s32 pos_x, s32 pos_y, s32 view_height);
/* func_801C7498 */
bool  Area_IsWithinReach(s32 from_x, s32 from_y, s32 to_x, s32 to_y, u8 reach, u8 other_reach);
/* func_801C7518 */
s32   Area_CheckReach(s32 pos_x, s32 pos_y, s32 reach);
/* func_801C7608 */
bool  Area_CanStepBetween(s16 x0, s16 y0, s16 x1, s16 y1);
/* func_801C7824 */
s32   Area_CanWalkBetween(s16 from_x, s16 from_y, s16 to_x, s16 to_y);
void  func_801CF5A8(void);
void  func_801CF650(void);
void  func_801CF694(void);
void  func_801CF878(void);
void  func_801CF8BC(void);
void  func_801CFA30(void);
void  func_801CFA74(void);
void  func_801CFAB8(void);
void  func_801CFAFC(void);
void  func_801CFC2C(void);
void  func_801CFC70(void);
void  func_801CFCF8(void);
void  func_801CFD3C(void);
void  func_801CFE54(void);
void  func_801CFE98(void);
void  func_801CFF64(void);
void  func_801D026C(void);
void  func_801D02B0(void);
void  func_801D0324(void);
void  func_801D0368(void);
void  func_801D04DC(void);
void  func_801D0520(void);
void  func_801D05A8(void);
void  func_801D05EC(void);
void  func_801D0704(void);
void  func_801D0748(void);
void  func_801D07D0(void);
void  func_801D0814(void);
void  func_801D0900(void);
void  func_801D0944(void);
void  func_801D09CC(void);
void  func_801D0A10(void);
s32   func_801D0C18(void);
void  func_801D0C98(void);
void  func_801D0D38(void);
void  func_801D0DA4(void);
void  func_801D0EAC(void);
void  func_801D0EF8(void);
void  func_801D1068(void);
void  func_801D10A4(void);
void  func_801D13DC(void);
void  func_801D1588(void);
void  Menu_DispatchStep(void);
void  func_801D1B10(void);
void  func_801D20C8(void);
void  func_801D2170(void);
/* func_801D2978 */
void  Fishing_ActorUpdate(void);
void  func_801D2BF0(void);
void  func_801D2DEC(void);
void  func_801D3358(void);
void  func_801D35CC(void);
void  func_801D42A0(void);
void  func_801D50E8(s16 x, s16 y, s16 width, s32 height, s32 window_style);
void  func_801D5634(s32 index, s16 x, s16 y, u8* patch, u8 hide_changes, void* task);
void  func_801D7AD0(MenuPanelTask* task);
void  func_801D9B14(void);
/* func_801DE1C0 */
void  Fishing_SpawnFish(void);
/* func_801E0BD0 */
void  Fishing_RunFrame(void);
/* func_801E0C20 */
void  Fishing_RunShopStep(void);
/* func_801E0C40 */
void  Fishing_RunSceneFrame(void);
void  func_801E3E88(void);
s32   func_801F2C04(void);
void  func_801F1294(void);
void  func_801F12C8(void);
void  func_801F1318(void);
void  func_801F13B8(void);
void  func_801F1444(void);
void  func_801F1484(void);
void  func_801F14C4(void);
void  func_801F14F8(void);
void  func_801F1538(void);
void  func_801F1578(void);
void  func_801F15B8(void);
void  func_801F15F8(void);
void  func_801F2C68(void);
void  func_801F2D28(void);
void  func_801F2D38(void);
void  func_801F2D48(void);
void  func_801F2D50(void);
void  func_801F2D70(void);
void  func_801F2DA0(void);
void  func_801F2DA8(void);
void  func_801F2DC4(void);
void  func_801F2DE0(void);
void  func_801F2E68(void);
void  func_801F2E94(void);
void  func_801F2F08(void);
void  func_801F2F34(void);
void  func_801F3140(void);
void  func_801F3184(void);
void  func_801F346C(void);
void  func_801F35BC(void);
void  func_801F3A34(void);
void  func_801F3AA4(void);
void  func_801F3ADC(void);
void  func_801F3B20(void);
void  func_801F3B9C(void);
void  func_801F3BEC(void);
void  func_801F3C9C(void);
void  func_801F3E00(void);
void  func_801F3F24(void);
void  func_801F3F48(void);
void  func_801F3F70(void);
void  func_801F3FF4(void);
void  func_801F4168(void);
void  func_801F4230(void);
void  func_801F4250(void);
void  func_801F4288(void);
void  func_801F439C(void);
void  func_801F4594(void);
void  func_801F4674(void);
void  func_801F5698(void);
void  func_801F56E0(void);
void  func_801F5708(void);
void  func_801F58F4(void);
void  func_801F599C(void);
void  func_801F5EBC(void);
void  func_801F2C18(void);
void  func_801F2C1C(void);
void  func_801F2C30(void);
void  func_801F2C34(void);
void  func_801F2C38(void);
void  func_801F2C40(void);
void  func_801F2C44(void);
void  func_801F2C48(void);
void  func_801F2C5C(void);
s32   func_801F2C64(s32 entry_x, s32 entry_y);
void  func_801F2C6C(void);
void  func_801F2C7C(void);
void  func_801F2C80(void);
void  func_801F2C88(void);
void  func_801F2C8C(void);
void  func_801F2C90(void);
s32   func_801F2C98(s32 entry_x, s32 entry_y);
s32   func_801F2C9C(s32 entry_x, s32 entry_y);
void  func_801F2CA0(void);
void  func_801F2CA8(void);
s32   func_801F2CC0(s32 entry_x, s32 entry_y);
void  func_801F2CC4(void);
void  func_801F2CDC(void);
s32   func_801F2CE4(s32 entry_x, s32 entry_y);
void  func_801F2CE8(void);
void  func_801F2CF0(void);
void  func_801F2CF8(void);
void  func_801F2D0C(void);
void  func_801F2D18(void);
s8    func_801F2D78(s32 x, s32 y, s32 offset, s32 current);
void  func_801F2D90(void);
void  func_801F2DA4(void);
void  func_801F2DB0(void);
s32   func_801F2DB4(s32 entry_x, s32 entry_y);
s32   func_801F2DCC(void);
void  func_801F2DE4(void);
void  func_801F2E10(void);
void  func_801F2E1C(void);
void  func_801F2E20(void);
void  func_801F2E5C(void);
s32   func_801F2E80(s32 entry_x, s32 entry_y);
void  func_801F2E88(void);
void  func_801F2E98(void);
void  func_801F2EA0(void);
void  func_801F2EEC(void);
void  func_801F2EF0(void);
void  func_801F2F04(void);
void  func_801F2F0C(void);
void  func_801F2F20(void);
void  func_801F2F24(void);
void  func_801F2F54(void);
s32   func_801F2F58(s32 entry_x, s32 entry_y);
void  func_801F2FB0(void);
void  func_801F2FD0(void);
void  func_801F2FF0(void);
void  func_801F3014(void);
void  func_801F3064(void);
void  func_801F3070(void);
void  func_801F307C(void);
void  func_801F309C(void);
void  func_801F30A8(void);
void  func_801F30BC(void);
void  func_801F30C8(void);
void  func_801F30EC(void);
s32   func_801F3118(s32 entry_x, s32 entry_y);
void  func_801F3120(void);
void  func_801F3180(void);
s8    func_801F3194(s32 x, s32 y, s32 offset, s32 current);
void  func_801F3198(void);
void  func_801F31AC(void);
void  func_801F31B0(void);
void  func_801F31E4(void);
void  func_801F31E8(void);
void  func_801F31EC(void);
s32   func_801F3210(s32 x, s32 y);
void  func_801F3234(void);
void  func_801F3244(void);
void  func_801F3254(void);
void  func_801F3264(void);
void  func_801F32DC(void);
void  func_801F32E0(void);
void  func_801F3304(void);
s8    func_801F3350(s32 x, s32 y, s32 offset, s32 current);
s8    func_801F3378(s32 x, s32 y, s32 offset, s32 current);
void  func_801F3380(void);
void  func_801F338C(void);
s8    func_801F33A8(s32 x, s32 y, s32 offset, s32 current);
void  func_801F33AC(void);
void  func_801F33B4(void);
void  func_801F33C8(void);
void  func_801F33D8(void);
void  func_801F33E0(void);
s32   func_801F33E4(s32 entry_x, s32 entry_y);
s32   func_801F3400(s32 handler_x, s32 handler_y);
void  func_801F3404(void);
void  func_801F3418(void);
void  func_801F3420(void);
void  func_801F3434(void);
void  func_801F343C(void);
void  func_801F3440(void);
void  func_801F3448(void);
void  func_801F344C(void);
void  func_801F3450(void);
void  func_801F3454(void);
void  func_801F3460(void);
void  func_801F3474(void);
void  func_801F34E0(void);
void  func_801F34FC(void);
void  func_801F352C(void);
void  func_801F3560(void);
void  func_801F358C(void);
void  func_801F35D8(void);
void  func_801F35E0(void);
void  func_801F35F4(void);
void  func_801F35FC(void);
s32   func_801F3628(void);
s32   func_801F3658(s32 entry_x, s32 entry_y);
void  func_801F3678(void);
void  func_801F36A4(void);
void  func_801F3740(void);
void  func_801F3764(void);
void  func_801F3798(void);
void  func_801F37B0(void);
void  func_801F37D0(void);
void  func_801F37E4(void);
void  func_801F37EC(void);
void  func_801F389C(void);
void  func_801F38D8(void);
void  func_801F38DC(void);
void  func_801F390C(void);
s32   func_801F3944(s32 entry_x, s32 entry_y);
void  func_801F394C(void);
void  func_801F39BC(void);
s8    func_801F3A14(s32 x, s32 y, s32 offset, s32 current);
void  func_801F3A24(void);
s32   func_801F3A28(void);
void  func_801F3A38(void);
void  func_801F3A50(void);
void  func_801F3A64(void);
s32   func_801F3A6C(s32 entry_x, s32 entry_y);
void  func_801F3A78(void);
void  func_801F3AFC(void);
void  func_801F3B4C(void);
void  func_801F3B5C(void);
void  func_801F3B94(void);
void  func_801F3BD0(void);
void  func_801F3BE0(void);
void  func_801F3BE8(void);
void  func_801F3C10(void);
void  func_801F3C24(void);
void  func_801F3C74(void);
void  func_801F3C98(void);
void  func_801F3CB0(void);
void  func_801F3CD0(void);
s32   func_801F3CD4(s32 entry_x, s32 entry_y);
s32   func_801F3CF0(s32 x, s32 y);
void  func_801F3D08(void);
void  func_801F3D28(void);
void  func_801F3D60(void);
void  func_801F3D6C(void);
s32   func_801F3D78(s32 x, s32 y);
void  func_801F3E04(void);
void  func_801F3E0C(void);
s8    func_801F3E14(s32 x, s32 y, s32 offset, s32 current);
void  func_801F3E20(void);
s32   func_801F3EBC(void);
void  func_801F3EE8(void);
void  func_801F3F04(void);
s32   func_801F3F2C(s32 entry_x, s32 entry_y);
void  func_801F3F34(void);
s32   func_801F3F68(s32 entry_x, s32 entry_y);
void  func_801F3FF8(void);
void  func_801F4034(void);
void  func_801F4038(void);
void  func_801F40C0(void);
void  func_801F40E4(void);
s32   func_801F4108(s32 handler_x, s32 handler_y);
void  func_801F410C(void);
s32   func_801F4140(s32 handler_x, s32 handler_y);
s8    func_801F4158(s32 x, s32 y, s32 offset, s32 current);
void  func_801F4164(void);
void  func_801F4178(void);
s8    func_801F41A0(s32 x, s32 y, s32 offset, s32 current);
void  func_801F41A8(void);
s32   func_801F41D8(void);
s32   func_801F41F4(s32 entry_x, s32 entry_y);
void  func_801F4238(void);
void  func_801F4254(void);
void  func_801F427C(void);
s32   func_801F42F4(s32 entry_x, s32 entry_y);
void  func_801F4344(void);
s8    func_801F4364(s32 x, s32 y, s32 offset, s32 current);
void  func_801F4378(void);
s8    func_801F4380(s32 x, s32 y, s32 offset, s32 current);
s32   func_801F43DC(s32 entry_x, s32 entry_y);
void  func_801F448C(void);
void  func_801F44B0(void);
void  func_801F44F8(void);
void  func_801F4500(void);
s8    func_801F4504(s32 x, s32 y, s32 offset, s32 current);
s8    func_801F4528(s32 x, s32 y, s32 offset, s32 current);
s8    func_801F4534(s32 x, s32 y, s32 offset, s32 current);
void  func_801F4538(void);
void  func_801F455C(void);
void  func_801F45BC(void);
void  func_801F45CC(void);
void  func_801F45E0(void);
void  func_801F45EC(void);
void  func_801F45FC(void);
void  func_801F4604(void);
void  func_801F4628(void);
void  func_801F469C(void);
void  func_801F46A0(void);
void  func_801F46D4(void);
void  func_801F4768(void);
void  func_801F477C(void);
void  func_801F4798(void);
void  func_801F47A0(void);
s32   func_801F48B4(s32 handler_x, s32 handler_y);
s8    func_801F4914(s32 x, s32 y, s32 offset, s32 current);
void  func_801F49D4(void);
void  func_801F4A0C(void);
s32   func_801F4A18(s32 entry_x, s32 entry_y);
void  func_801F4B00(void);
void  func_801F4B58(void);
void  func_801F4B60(void);
void  func_801F4B80(void);
void  func_801F4BC0(void);
s32   func_801F4C28(s32 handler_x, s32 handler_y);
void  func_801F4CD8(void);
void  func_801F4CDC(void);
void  func_801F4D14(void);
void  func_801F4D9C(void);
s32   func_801F4DF8(s32 handler_x, s32 handler_y);
void  func_801F4F00(void);
s8    func_801F4F60(s32 x, s32 y, s32 offset, s32 current);
void  func_801F4F9C(void);
s8    func_801F502C(s32 x, s32 y, s32 offset, s32 current);
void  func_801F50F0(void);
s8    func_801F5130(s32 x, s32 y, s32 offset, s32 current);
void  func_801F529C(void);
void  func_801F52C8(void);
void  func_801F532C(void);
s32   func_801F53A4(s32 entry_x, s32 entry_y);
void  func_801F53D4(void);
void  func_801F5608(void);
s8    func_801F5880(s32 x, s32 y, s32 offset, s32 current);
void  func_801F5918(void);
void  func_801F5E1C(void);
void  func_801F5E4C(void);
void  func_801F60C0(void);
void  func_801F6390(void);
void  func_801F6D00(void);
void  func_801F6DC0(void);
void  func_801F6DCC(void);
void  func_801F6E70(void);
void  func_801F6EA4(void);
void  func_801F6F38(void);
void  func_801F6F48(void);
void  func_801F6F68(void);
void  func_801F707C(void);
void  func_801F70B4(void);
void  func_801F70F0(void);
void  func_801F7174(void);
void  func_801F7198(void);
void  func_801F71C0(void);
void  func_801F729C(void);
void  func_801F735C(void);
void  func_801F73B8(void);
void  func_801F73BC(void);
void  func_801F73F8(void);
void  func_801F7440(void);
void  func_801F74EC(void);
void  func_801F7508(void);
void  func_801F7518(void);
void  func_801F75F8(void);
void  func_801F77A8(void);
void  func_801F77F8(void);
void  func_801F7928(void);
void  func_801F7A18(void);
void  func_801F7A84(void);
void  func_801F7A9C(void);
void  func_801F7AA8(void);
void  func_801F7BA8(void);
void  func_801F7D04(void);
void  func_801F7DF0(void);
void  func_801F82E4(void);
void  func_801F844C(void);
void  func_801F8488(void);
void  func_801F85FC(void);
void  func_801F8748(void);
void  func_801F87B4(void);
void  func_801F8A5C(void);
void  func_801F8D70(void);
void  func_801F95D4(void);
void  func_801F986C(void);
void  func_801F9DBC(void);

/* func_801B690C */
void Game_SetEntryFromWorldMapPoint(void);

/* func_801BBCCC */
void Area_FillWideWalkCells(s16 from_x, s16 from_y, s16 to_x, s16 to_y);

/* The blocked-cell probe, called through the retail caller's signature. */
#define AREA_CELL_BLOCKED(x, y) Area_CellIsBlocked((x), (y))

extern ScenarioHandlers g_Scenario00Handlers; /* 0x801FC9FC */
/* D_801FCA88 */
extern PORT(const) Callback g_Scenario00RunHandlers[SCENARIO_00_RUN_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario01Handlers; /* 0x801FE288 */
/* D_801FE364 */
extern PORT(const) Callback g_Scenario01RunHandlers[SCENARIO_01_RUN_HANDLER_COUNT];
/* D_801FE370 */
extern PORT(const) Callback g_Scenario01DispatchHandlers[SCENARIO_01_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario02Handlers; /* 0x801FE274 */
/* D_801FE370 */
extern PORT(const) Callback g_Scenario02RunHandlers[SCENARIO_02_RUN_HANDLER_COUNT];
/* D_801FE374 */
extern PORT(const) Callback g_Scenario02DispatchHandlers[SCENARIO_02_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario03Handlers; /* 0x801FCFC0 */
/* D_801FD03C */
extern PORT(const) Callback g_Scenario03RunHandlers[SCENARIO_03_RUN_HANDLER_COUNT];
/* D_801FD044 */
extern PORT(const) Callback g_Scenario03DispatchHandlers[SCENARIO_03_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario04Handlers; /* 0x801FA1F0 */
/* D_801FA234 */
extern PORT(const) Callback g_Scenario04RunHandlers[SCENARIO_04_RUN_HANDLER_COUNT];
/* D_801FA23C */
extern PORT(const) Callback g_Scenario04DispatchHandlers[SCENARIO_04_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario05Handlers; /* 0x801FD5C8 */
/* D_801FD67C */
extern PORT(const) Callback g_Scenario05RunHandlers[SCENARIO_05_RUN_HANDLER_COUNT];
/* D_801FD6A8 */
extern PORT(const) Callback g_Scenario05DispatchHandlers[SCENARIO_05_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario06Handlers; /* 0x801FE3C4 */
/* D_801FE49C */
extern PORT(const) Callback g_Scenario06RunHandlers[SCENARIO_06_RUN_HANDLER_COUNT];
/* D_801FE4C4 */
extern PORT(const) Callback g_Scenario06DispatchHandlers[SCENARIO_06_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario07Handlers; /* 0x801FDDFC */
/* D_801FDFAC */
extern PORT(const) Callback g_Scenario07RunHandlers[SCENARIO_07_RUN_HANDLER_COUNT];
/* D_801FDFB4 */
extern PORT(const) Callback g_Scenario07DispatchHandlers[SCENARIO_07_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario08Handlers; /* 0x801FE950 */
/* D_801FE9CC */
extern PORT(const) Callback g_Scenario08RunHandlers[SCENARIO_08_RUN_HANDLER_COUNT];
/* D_801FE9E8 */
extern PORT(const) Callback g_Scenario08DispatchHandlers[SCENARIO_08_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario09Handlers; /* 0x801FE3CC */
/* D_801FE4F4 */
extern PORT(const) Callback g_Scenario09RunHandlers[SCENARIO_09_RUN_HANDLER_COUNT];
/* D_801FE52C */
extern PORT(const) Callback g_Scenario09DispatchHandlers[SCENARIO_09_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario10Handlers; /* 0x801FE880 */
/* D_801FE9B0 */
extern PORT(const) Callback g_Scenario10RunHandlers[SCENARIO_10_RUN_HANDLER_COUNT];
/* D_801FE9C8 */
extern PORT(const) Callback g_Scenario10DispatchHandlers[SCENARIO_10_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario11Handlers; /* 0x801FAEDC */
/* D_801FAF60 */
extern PORT(const) Callback g_Scenario11RunHandlers[SCENARIO_11_RUN_HANDLER_COUNT];
/* D_801FAF84 */
extern PORT(const) Callback g_Scenario11DispatchHandlers[SCENARIO_11_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario12Handlers; /* 0x801FD1A4 */
/* D_801FD24C */
extern PORT(const) Callback g_Scenario12RunHandlers[SCENARIO_12_RUN_HANDLER_COUNT];
/* D_801FD274 */
extern PORT(const) Callback g_Scenario12DispatchHandlers[SCENARIO_12_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario13Handlers; /* 0x801FBF34 */
/* D_801FBFC8 */
extern PORT(const) Callback g_Scenario13RunHandlers[SCENARIO_13_RUN_HANDLER_COUNT];
/* D_801FBFE8 */
extern PORT(const) Callback g_Scenario13DispatchHandlers[SCENARIO_13_DISPATCH_HANDLER_COUNT];
/* D_801FC404 */
extern ScenarioHandlers g_Scenario14Handlers; /* 0x801FC404 */
/* D_801FC488 */
extern PORT(const) Callback g_Scenario14RunHandlers[SCENARIO_14_RUN_HANDLER_COUNT];
/* D_801FC4BC */
extern PORT(const) Callback g_Scenario14DispatchHandlers[SCENARIO_14_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario15Handlers; /* 0x801FE5F4 */
/* D_801FE724 */
extern PORT(const) Callback g_Scenario15RunHandlers[SCENARIO_15_RUN_HANDLER_COUNT];
/* D_801FE734 */
extern PORT(const) Callback g_Scenario15DispatchHandlers[SCENARIO_15_DISPATCH_HANDLER_COUNT];
extern ScenarioHandlers g_Scenario16Handlers; /* 0x801F8538 */
/* D_801F8570 */
extern PORT(const) Callback g_Scenario16RunHandlers[SCENARIO_16_RUN_HANDLER_COUNT];
/* D_801F8574 */
extern PORT(const) Callback g_Scenario16DispatchHandlers[SCENARIO_16_DISPATCH_HANDLER_COUNT];
/* D_801F9728 */
extern ScenarioHandlers g_Scenario17Handlers; /* 0x801F9728 */
/* D_801F9DC8 */
extern PORT(const) Callback g_Scenario17RunHandlers[SCENARIO_17_RUN_HANDLER_COUNT];
/* D_801F9DCC */
extern PORT(const) Callback g_Scenario17DispatchHandlers[SCENARIO_17_DISPATCH_HANDLER_COUNT];
/* D_801F6D58 */
extern ScenarioHandlers g_Scenario18Handlers; /* 0x801F6D58 */
/* D_801F6D80 */
extern PORT(const) Callback g_Scenario18RunHandlers[SCENARIO_18_RUN_HANDLER_COUNT];
/* D_801F6D84 */
extern PORT(const) Callback g_Scenario18DispatchHandlers[SCENARIO_18_DISPATCH_HANDLER_COUNT];
/* D_801F6DBC */
extern ScenarioHandlers g_Scenario19Handlers; /* 0x801F6DBC */
/* D_801F6DE4 */
extern PORT(const) Callback g_Scenario19RunHandlers[SCENARIO_19_RUN_HANDLER_COUNT];
/* D_801F6DE8 */
extern PORT(const) Callback g_Scenario19DispatchHandlers[SCENARIO_19_DISPATCH_HANDLER_COUNT];

#define AREA_DISPATCH_TIDAL_CAVES(on_tidal_caves, on_other)         \
    if (LOHU(g_GameArea.area_id) == AREA_ID_TIDAL_CAVES_ENTRANCE) { \
        (on_tidal_caves)();                                         \
        return;                                                     \
    }                                                               \
    (on_other)()

s32 func_801F4FA4(s32 x, s32 y);

#endif
