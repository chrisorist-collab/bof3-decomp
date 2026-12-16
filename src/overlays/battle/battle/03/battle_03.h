#ifndef OVERLAY_BATTLE_BATTLE_03_H
#define OVERLAY_BATTLE_BATTLE_03_H

/* The battle/battle/03 overlay's local declarations: the command, step and damage dispatch tables, its actor views and the prototypes its units share. The common records are in battle/records. */

#define FAKE_DECL_BGM_TRACKS_NONCONST
#include "overlays/battle/battle.h"
#include "menu/save_data.h"
#include "platform/platform.h"

/* retail addresses */

/* Battle state machine: the battle mode byte 0x801462E0 selects one of the six
 * handler words at 0x801D0C04, the step byte 0x801462E1 selects one
 * of the mode's step words, and the sub-step byte 0x801462E2 one of the four
 * entrance words at 0x801D0C1C. */
/* The per-frame passes func_801D1014 runs, in its order. */
/* The damage chain. */
/* The queued battle panel slots, and the size a drawn panel gets: its panel
 * width g_Battle.panel_widths plus this margin, or this margin alone for an empty panel. */
#define BATTLE_PANEL_SLOT_COUNT                5
#define BATTLE_PANEL_OFFSET_COUNT              8
#define BATTLE_PANEL_SCROLL_OFFSET_BYTES       12
#define BATTLE_CHARACTER_STEP_COUNT            12
#define BATTLE_DRAGON_FORM_STEP_COUNT          28
#define BATTLE_BATTLER_STEP_COUNT              16
#define BATTLE_POSE_ACTOR_CLUT_COUNT           12
#define BATTLE_POSE_ACTOR_SCRIPT_COUNT         16
#define BATTLE_PARTY_GAUGE_PANEL_COUNT         4
#define BATTLE_PANEL_SIZE                      0x10
#define BATTLE_COMMAND_BUTTON_COUNT            6
#define BATTLE_COMMAND_LABEL_COUNT             7
#define BATTLE_RANDOM_ABILITY_COUNT            32
#define BATTLE_DAMAGE_MULTIPLIER_COUNT         8
#define BATTLE_DROP_RATE_COUNT                 8
#define BATTLE_ICON_PALETTE_BYTES              7
#define BATTLE_PANEL_FRAME_PAD_BYTES           4
#define BATTLE_PANEL_TASK_STEP_COUNT           3
#define BATTLE_RESISTANCE_RATE_COUNT           8
#define BATTLE_AGILITY_TIER_COUNT              4
#define BATTLE_AGILITY_ROLL_COUNT              16
/* BATTLE_ENEMY_SLOT_COUNT lives in include/battle/records.h. */
#define BATTLE_TURN_RANK_MAX                   22
#define BATTLE_ENEMY_AI_HANDLER_COUNT          63
#define BATTLE_CORNER_TILE_UV_BYTES            16
#define BATTLE_WINDOW_SIZE_WORDS               34
#define BATTLE_EFFECT_SE_COUNT                 18
#define BATTLE_EVENT_SE_COUNT                  8
#define BATTLE_EVENT_SCRIPT_COUNT              1
#define BATTLE_EVENT_MESSAGE_ID_COUNT          10
#define BATTLE_TURN_PRIORITY_TIER_COUNT        6
#define BATTLE_CALC_STATS_SLOTS                2
#define BATTLE_FORMAT_STR_SIZE                 4
#define BATTLE_COLON_STR_SIZE                  2
#define BATTLE_BEVEL_SIDE_COUNT                2
#define BATTLE_DAMAGE_BAND_DIVISOR_BYTES       12
#define BATTLE_STATUS_RECOVERY_PENALTY_COUNT   8
#define BATTLE_STATUS_RECOVERY_CHANCE_COUNT    4
#define BATTLE_PANEL_Y_OFFSET_COUNT            20
#define BATTLE_CHARACTER_SPRITE_COUNT          0x28
#define BATTLE_DESERT_SCRIPT_BYTES             12
#define BATTLE_FULL_FORMATION_COUNT            6
#define BATTLE_PARTY_PANEL_X_COUNT             3
#define BATTLE_ENEMY_PANEL_STEP_COUNT          4
#define BATTLE_COMMAND_STEP_COUNT              5
#define BATTLE_COMMAND_PANEL_SUBSTEP_COUNT     3
#define BATTLE_RUN_COMMAND_SUBSTEP_COUNT       8
#define BATTLE_TURN_SETUP_STEP_COUNT           3
#define BATTLE_TURNS_STEP_COUNT                5
#define BATTLE_TURN_NEXT_SUBSTEP_COUNT         2
#define BATTLE_TURN_ACTION_SUBSTEP_COUNT       6
#define BATTLE_TURN_ESCAPE_STEP_COUNT          2
#define BATTLE_TURN_ABILITY_STEP_COUNT         3
#define BATTLE_TURN_ITEM_STEP_COUNT            3
#define BATTLE_TURN_EFFECT_SUBSTEP_COUNT       3
#define BATTLE_TURN_LEARN_SUBSTEP_COUNT        3
#define BATTLE_ROUND_END_STEP_COUNT            3
#define BATTLE_ROUND_END_BEGIN_SUBSTEP_COUNT   3
#define BATTLE_RESULT_STEP_COUNT               5
#define BATTLE_RESULT_FORM_END_SUBSTEP_COUNT   3
#define BATTLE_RESULT_VICTORY_SUBSTEP_COUNT    3
#define BATTLE_RESULT_DEFEAT_SUBSTEP_COUNT     3
#define BATTLE_RESULT_RELOAD_SUBSTEP_COUNT     5
#define BATTLE_RESULT_WRITE_BACK_SUBSTEP_COUNT 4
#define BATTLE_PARTY_MODE_COUNT                13
#define BATTLE_PARTY_IDLE_STEP_COUNT           2
#define BATTLE_PARTY_CHARACTER_STEP_COUNT      11
#define BATTLE_PARTY_DRAGON_FORM_CHAR_COUNT    1
#define BATTLE_TASK_STEP_COUNT                 2
#define BATTLE_PARTY_HIT_STEP_COUNT            6
#define BATTLE_PARTY_DAMAGE_STEP_COUNT         3
#define BATTLE_PARTY_RECOIL_STEP_COUNT         5
#define BATTLE_PARTY_KNOCKOUT_STEP_COUNT       7
#define BATTLE_PARTY_KNOCKOUT_PHASE_COUNT      2
#define BATTLE_PARTY_HP_CHANGE_STEP_COUNT      3
#define BATTLE_PARTY_CAST_STEP_COUNT           3
#define BATTLE_PARTY_ACTION_STEP_COUNT         5
#define BATTLE_PARTY_MODE10_STEP_COUNT         2
#define BATTLE_PARTY_ITEM_STEP_COUNT           2
#define BATTLE_PARTY_DRAGON_FORM_STEP_COUNT    3
#define BATTLE_UPDATE_ENEMIES_COUNT            1
#define BATTLE_ENEMY_ENTRANCE_STEP_COUNT       2
#define BATTLE_ENEMY_APPEAR_STEP_COUNT         2
#define BATTLE_ENEMY_ENTRY_MOVE_STEP_COUNT     2
#define BATTLE_ENEMY_IDLE_STEP_COUNT           2
#define BATTLE_ENEMY_STRIKE_STEP_COUNT         2
#define BATTLE_ENEMY_HIT_STEP_COUNT            6
#define BATTLE_ENEMY_DAMAGE_STEP_COUNT         3
#define BATTLE_ENEMY_RECOIL_STEP_COUNT         5
#define BATTLE_ENEMY_DEFEAT_STEP_COUNT         4
#define BATTLE_ENEMY_HP_CHANGE_STEP_COUNT      3
#define BATTLE_ENEMY_CAST_STEP_COUNT           3
#define BATTLE_ENEMY_ACTION_STEP_COUNT         3
#define BATTLE_ENEMY_ESCAPE_STEP_COUNT         3
#define BATTLE_LUI_BASE_SIZE                   1
/* Additional fixed-base tables and dispatch helpers. */
#define BATTLE_ENDING_BYTES                    ((volatile u8*)&g_Battle.phase)
/* D_80033A08 as a fixed address: retail indexes the window colour words as a literal (addu at,index,at). */
#define BATTLE_GLOBAL_BYTES_3A08               ((u8*)&g_AreaPaletteArena[1][4])
/* The same window color words read a halfword at a time: 32 per window style. */
#define BATTLE_WINDOW_COLORS                   ((u16*)BATTLE_GLOBAL_BYTES_3A08)
/* Party slot the entrance pass is on, and the entrance sub-step byte 0x801462E2. */
#define BATTLE_PARTY_CURSOR                    (g_Battle.selection)
#define BATTLE_ENTRANCE_STEP                   (g_Battle.phase.sub_step)

/* The fixed panel-task argument table preserves the caller's whole argument
 * block for the selected entry; no lifted caller names those seven words yet,
 * so they keep the panel-task spelling and the selector pointer it also
 * receives. No generic entry carries this contract. */
typedef void (*BattlePanelTaskCallback)(void* panel_arg0, void* panel_arg1, void* panel_arg2, void* panel_arg3,
                                        void* panel_arg4, void* panel_arg5, void* panel_arg6, u8* selector);

/* The panel task's type byte (+0x02) selects one of these eight update
 * handlers; Battle_UpdatePanel copies the table and dispatches. */

/* The queued slot's effect_type (+0x05) selects one of these eight handlers in slot
 * mode 3 (`g_BattleEffectModeHandlers` row 3); Battle_RunBossEffect copies the
 * table and dispatches. */

/* The queued slot's effect_type (+0x05) selects one of these 110 handlers in slot
 * mode 1 (`g_BattleEffectModeHandlers` row 1); Battle_RunMagicEffect copies the
 * table and dispatches. */
typedef StepHandlers110 BattleMagicEffectStepHandlers;

ASSERT_PSX_SIZE(BattleMagicEffectStepHandlers, 0x1B8);

/* The eight random damage percentages Battle_CalcDamage copies to the stack. */
typedef struct DamageSpread {
    u8 percent[BATTLE_DAMAGE_MULTIPLIER_COUNT];
} DamageSpread;

ASSERT_SIZE(DamageSpread, 0x8);

/* The battle sub-step byte 0x801462E2 selects one of these four entrance
 * handlers, copied to the stack from 0x801D0C1C. */

/* The queued slot's mode (+0x06, stored by Battle_AllocEffect) selects one
 * of these four effect handlers, copied to the stack from 0x801D0CC0. */

/* Drop chance per EnemyDrop.rate, out of 256: 0, 0, 1, 3, 7, 31, 127, 255. */
typedef struct DropChances {
    u8 chance[BATTLE_DROP_RATE_COUNT];
} DropChances;

ASSERT_SIZE(DropChances, 0x8);

/* Sub-steps of Battle_RoundEndStatuses (g_Battle.phase.sub_step). */
typedef enum BattleRoundEndStep {
    BATTLE_ROUND_END_CHARGE_EXPIRE  = 0,  /* Battle_EndRound: resolve expired 3-turn charge/countdown */
    BATTLE_ROUND_END_WAIT_CHARGE    = 1,  /* wait for charge-expire panel/animation */
    BATTLE_ROUND_END_OVUM_HATCH     = 2,  /* hatch 5-turn Ovum (full HP/AP/willpower restore) */
    BATTLE_ROUND_END_PARTY_WAKE     = 3,  /* Battle_RecoverPartySleep */
    BATTLE_ROUND_END_ENEMY_WAKE     = 4,  /* Battle_RecoverEnemySleep */
    BATTLE_ROUND_END_PARTY_CLARITY  = 5,  /* Battle_RecoverPartyConfusion */
    BATTLE_ROUND_END_ENEMY_CLARITY  = 6,  /* Battle_RecoverEnemyConfusion */
    BATTLE_ROUND_END_POISON         = 7,  /* Battle_ApplyPartyPoison (party and enemies) */
    BATTLE_ROUND_END_WAIT_POISON    = 8,  /* wait for poison damage panel/animation */
    BATTLE_ROUND_END_REGEN          = 9,  /* Battle_ApplyTurnDamage (equipment/status HP regen and drain) */
    BATTLE_ROUND_END_WAIT_REGEN     = 10, /* wait for turn HP regen/drain animation */
    BATTLE_ROUND_END_DRAGON_AP      = 11, /* Battle_StepBattlers (dragon form AP upkeep / revert) */
    BATTLE_ROUND_END_WAIT_DRAGON_AP = 12, /* wait for dragon AP upkeep animation */
    BATTLE_ROUND_END_DONE           = 13, /* reset sub_step and advance battle phase step */
} BattleRoundEndStep;

/* One edge of a frame (Battle_DrawFrameBevel): the four vertices of its quad as offsets from the panel origin, in
 * the order setXY4 takes them. */
typedef struct BattleFrameBevel {
    Pos2 top_left;
    Pos2 top_right;
    Pos2 bottom_left;
    Pos2 bottom_right;
} BattleFrameBevel;

ASSERT_SIZE(BattleFrameBevel, 0x10);

/* The battle panel entries; BattlePanel is in battle/records.h. */
/* The battle mode byte 0x801462E0 selects one of these six handlers, copied to
 * the stack from 0x801D0C04. */

/* Seven-byte palette table copied from the icon CLUT source at 0x801D0C64. */
typedef struct BattleIconPalette {
    u8 bytes[BATTLE_ICON_PALETTE_BYTES];
} BattleIconPalette;

ASSERT_SIZE(BattleIconPalette, 0x7);

/* 8-byte panel frame record: origin of the frame drawn for one panel id. */
typedef struct BattlePanelFrame {
    s16 x;
    u16 y;
    u8  pad_04[BATTLE_PANEL_FRAME_PAD_BYTES];
} BattlePanelFrame;

ASSERT_SIZE(BattlePanelFrame, 0x8);

/* Ranked owner entries at 0x801EB550 (value at +0, battler index at +2). */
typedef struct BattleRank {
    s16 value;
    u16 index;
} BattleRank;

ASSERT_SIZE(BattleRank, 0x4);

/* The queued slot's effect_type (+0x05) selects one of these 19 handlers in slot mode
 * 0 (`g_BattleEffectModeHandlers` row 0); Battle_RunBattlerEffect copies the table
 * and dispatches. */
typedef StepHandlers19 BattleBattlerEffectStepHandlers;

ASSERT_PSX_SIZE(BattleBattlerEffectStepHandlers, 0x4C);

/* The form change effect's five step handlers, at 0x801D0F6C. */

/* The panel task forwarder Battle_DispatchPanelTaskStep calls the routine its selector names
 * with the caller's seven words. */
typedef struct {
    BattlePanelTaskCallback steps[BATTLE_PANEL_TASK_STEP_COUNT];
} BattlePanelTaskStepHandlers;

ASSERT_PSX_SIZE(BattlePanelTaskStepHandlers, 0x0C);

/* Overlay data and routines the sources use; names are the retail addresses. */
/* D_800B499C (defined in emi/battle/battle/15) */
extern u16* g_BattleDragonArchives[DRAGON_ARCHIVE_FORM_COUNT][DRAGON_ARCHIVE_FACING_COUNT];
/* D_80143F00 */
/* One-field views of the same records: the party records (stride 0x140) and the
 * enemy records (stride 0x118), each anchored at the field the retail symbol
 * names. */
/* FAKE: Battle_RoundEndStartRound and Battle_GetActionLock only match with the flags cell as its own volatile word. */
/* D_80145FB8 and g_BattlePanels are declared in game/state.h and battle/records.h. */
/* The active record's 0x118 result cells. */
FAKE_ALIAS_DECL(volatile u8 D_801463BA);
FAKE_ALIAS_DECL(u32 D_801463D0);
/* The units that must reload the cell after every store read it volatile. */
/* g_BattlePanels declared in battle/records.h. */
/* UI state byte of the 0x8014837A bundle the entrance sequence writes; the
 * battle/battle/15 and etc/shop/00 targets declare their own. */
/* D_801D0C04 */
extern ModeHandlers6     g_BattleModeHandlers;
/* D_801D0C1C */
extern StepHandlers4     g_BattleEntrances;
/* g_BattleIconPalette */
extern BattleIconPalette g_BattleIconPalette;
/* The overlay head keeps these in .data, so their definitions are non-const. */
/* D_801D0C6C */
extern char              g_BattleSlashFormat[BATTLE_FORMAT_STR_SIZE];
/* D_801D0C70 */
extern char              g_BattleColonFormat[BATTLE_COLON_STR_SIZE];
/* D_801D0C74 */
extern char              g_BattleFormat4d[BATTLE_FORMAT_STR_SIZE];
/* D_801D0C78 */
extern s8                g_BattleFormat3d[BATTLE_FORMAT_STR_SIZE];
/* g_BattleDamageSpread */
extern DamageSpread      g_BattleDamageSpread;

/* D_801D0C84 */

extern StepHandlers5                   g_BattleEvents;
/* D_801D0C98 */
extern u8                              s_BattleSEIds[BATTLE_EVENT_SE_COUNT];
extern DropChances                     g_BattleDropChances;
/* D_801D0CC0 */
extern ModeHandlers4                   g_BattleEffectModeHandlers;
/* D_801D0CD0 */
extern BattleBattlerEffectStepHandlers g_BattleBattlerEffectStepHandlers;
/* D_801D0D1C */
extern BattleMagicEffectStepHandlers   g_BattleMagicEffectStepHandlers;
/* D_801D0ED4 */
extern StepHandlers8                   g_BattleBossEffectStepHandlers;
/* D_801D0EF4 */
extern StepHandlers5                   g_BattleDamageNumberStepHandlers;
/* D_801D0F20 */
extern StepHandlers3                   g_BattleScreenFlashStepHandlers;
/* D_801D0F2C */
extern StepHandlers3                   g_BattleScreenFadeStepHandlers;
/* D_801D0F38 */
extern StepHandlers3                   g_BattleScreenEffectModeStepHandlers;
/* D_801D0F44 */
extern StepHandlers5                   g_BattleAilmentActorStepHandlers;
/* D_801D0F58 */
extern StepHandlers5                   g_BattleAilmentModeStepHandlers;
/* D_801D0F6C */
extern StepHandlers5                   g_BattleFormChangeStepHandlers;
/* D_801D0F80 */
extern ModeHandlers8                   g_BattlePanelModeHandlers;
/* D_801D0FA0 */
extern StepHandlers3                   g_BattlePartyPanelStepHandlers;
/* D_801D0FAC */
extern StepHandlers3                   g_BattleMenuRowsPanelStepHandlers;
/* D_801D0FB8 */
extern StepHandlers3                   g_BattleCommandLabelStepHandlers;
/* D_801D0FC4 */
extern StepHandlers3                   g_BattleEventMessageStepHandlers;
/* The panel's four state handlers; Battle_UpdateEnemyPanel copies them to the stack
 * before the indexed call. */
/* D_801D0FD0 */
extern Callback                        g_BattleEnemyPanelStepHandlers[BATTLE_ENEMY_PANEL_STEP_COUNT];
/* D_801D0FE0 */
extern StepHandlers3                   g_BattleMemberPanelStepHandlers;
/* D_801D0FEC */
extern BattlePanelTaskStepHandlers     g_BattlePanelTaskForwarders;
/* D_801D0FF8 */
extern StepHandlers3                   g_BattleEventPanelStepHandlers;
/* D_801D1004 */
extern StepHandlers4                   g_BattleMessagePanelStepHandlers;
/* D_801EABB8 */
extern Callback                        g_BattleCommandStepHandlers[BATTLE_COMMAND_STEP_COUNT];
/* D_801EABCC */
extern u16                             g_BattleCommandButtons[BATTLE_COMMAND_BUTTON_COUNT];
/* D_801EABD8 */
extern Callback                        g_BattleCommandPanelSubStepHandlers[BATTLE_COMMAND_PANEL_SUBSTEP_COUNT];
/* D_801EABE4 */
extern Callback                        g_BattleRunCommandSubStepHandlers[BATTLE_RUN_COMMAND_SUBSTEP_COUNT];
/* D_801EAC04 */
extern Callback                        g_BattleTurnSetupStepHandlers[BATTLE_TURN_SETUP_STEP_COUNT];
/* D_801EAC10 */
extern Callback                        g_BattleTurnsStepHandlers[BATTLE_TURNS_STEP_COUNT];
/* D_801EAC24 */
extern Callback                        g_BattleTurnNextSubStepHandlers[BATTLE_TURN_NEXT_SUBSTEP_COUNT];
/* D_801EAC2C */
extern Callback                        g_BattleTurnActionSubStepHandlers[BATTLE_TURN_ACTION_SUBSTEP_COUNT];
/* D_801EAC44 */
extern Callback                        g_BattleTurnEscapeStepHandlers[BATTLE_TURN_ESCAPE_STEP_COUNT];
/* D_801EAC4C */
extern Callback                        g_BattleTurnAbilityStepHandlers[BATTLE_TURN_ABILITY_STEP_COUNT];
/* D_801EAC58 */
extern volatile u8                     g_BattleRecallAbilities[BATTLE_RANDOM_ABILITY_COUNT];
/* D_801EAC78 */
extern volatile u8                     g_BattleMagicShuffleAbilities[BATTLE_RANDOM_ABILITY_COUNT];
/* D_801EAC98 */
extern Callback                        g_BattleTurnItemStepHandlers[BATTLE_TURN_ITEM_STEP_COUNT];
/* D_801EACA4 */
extern Callback                        g_BattleTurnEffectSubStepHandlers[BATTLE_TURN_EFFECT_SUBSTEP_COUNT];
/* D_801EACB0 */
extern Callback                        g_BattleTurnLearnSubStepHandlers[BATTLE_TURN_LEARN_SUBSTEP_COUNT];
/* D_801EACBC */
extern Callback                        g_BattleRoundEndStepHandlers[BATTLE_ROUND_END_STEP_COUNT];
/* D_801EACC8 */
extern Callback                        g_BattleRoundEndBeginSubStepHandlers[BATTLE_ROUND_END_BEGIN_SUBSTEP_COUNT];
/* D_801EACD4 */
extern Callback                        g_BattleResultStepHandlers[BATTLE_RESULT_STEP_COUNT];
/* D_801EACE8 */
extern Callback                        g_BattleResultFormEndSubStepHandlers[BATTLE_RESULT_FORM_END_SUBSTEP_COUNT];
/* D_801EACF4 */
extern Callback                        g_BattleResultVictorySubStepHandlers[BATTLE_RESULT_VICTORY_SUBSTEP_COUNT];
/* D_801EAD00 */
extern Callback                        g_BattleResultDefeatSubStepHandlers[BATTLE_RESULT_DEFEAT_SUBSTEP_COUNT];
/* D_801EAD0C */
extern Callback                        g_BattleResultReloadSubStepHandlers[BATTLE_RESULT_RELOAD_SUBSTEP_COUNT];
/* D_801EAD20 */
extern Callback                        g_BattleResultWriteBackSubStepHandlers[BATTLE_RESULT_WRITE_BACK_SUBSTEP_COUNT];
extern BattleFrameBevel g_BattleFrameBevels[BATTLE_BEVEL_COUNT / BATTLE_BEVEL_SIDE_COUNT][BATTLE_BEVEL_SIDE_COUNT];
/* D_801EAE50 */
extern u16              g_BattleWindowSizes[BATTLE_WINDOW_SIZE_WORDS];
/* D_801EAE52 */
extern u16              g_BattleWindowHeights[BATTLE_WINDOW_SIZE_WORDS - 1];
/* D_801EAE94 */
extern Vec2U8           s_BattlePanelOffsets[BATTLE_PANEL_OFFSET_COUNT];
/* D_801EAEA4 */
extern s8               g_BattlePanelScrollOffsetsX
    [BATTLE_PANEL_SCROLL_OFFSET_BYTES]; /* panel x offsets: [0] for types 0 and 3, [2] otherwise */
/* D_801EAEB0 */
extern volatile u32     g_BattleCommandLabels[BATTLE_COMMAND_LABEL_COUNT * 2]; /* command captions */
/* D_801EAEE8 */
extern BattlePanelFrame g_BattleCommandFrames[BATTLE_COMMAND_LABEL_COUNT];
/* D_801EAF27 */
extern u8               g_BattlePartyPanelX[BATTLE_PARTY_PANEL_X_COUNT];
/* D_801EAF2C */
extern volatile u8      g_BattleCornerTileUVs[BATTLE_CORNER_TILE_UV_BYTES];
/* D_801EAF2D */
extern volatile u8      g_BattleCornerTileVs[BATTLE_CORNER_TILE_UV_BYTES - 1];
/* D_801EAF2E */
extern volatile u8      g_BattleCornerTileDUs[BATTLE_CORNER_TILE_UV_BYTES - 2];
/* D_801EAF2F */
extern volatile u8      g_BattleCornerTileDVs[BATTLE_CORNER_TILE_UV_BYTES - 3];
/* D_801EAF48 */
extern volatile s8
    g_BattleEnemyAgilityRolls[BATTLE_AGILITY_TIER_COUNT]
                             [BATTLE_AGILITY_ROLL_COUNT]; /* the enemy turn-order agility roll per level rank */
/* D_801EAF94 */
extern u8
    s_BattleDamageBandDivisors[BATTLE_DAMAGE_BAND_DIVISOR_BYTES]; /* nine damage divisor bytes, then three pad bytes */
/* D_801EAFA0 */
extern s32 g_BattleDamageMultipliers[BATTLE_DAMAGE_MULTIPLIER_COUNT]; /* melee damage multipliers */
/* D_801EAFC0 */
extern s16 g_BattleResistanceRates[BATTLE_RESISTANCE_RATE_COUNT]; /* elemental resistance multipliers */
/* D_801EAFD0 */
extern u16
    g_BattleEffectSEIds[BATTLE_EFFECT_SE_COUNT]; /* sound effect id triplets per battle effect and script section */
/* D_801EAFF4 */
extern u8 s_BattleStatusRecoveryPenalties[BATTLE_STATUS_RECOVERY_PENALTY_COUNT];
/* D_801EAFFC */
extern u8 s_BattleStatusRecoveryChances[BATTLE_STATUS_RECOVERY_CHANCE_COUNT];
/* D_801EB09C */
extern volatile u16
    g_BattleEventMessageIds[BATTLE_EVENT_SCRIPT_COUNT]
                           [BATTLE_EVENT_MESSAGE_ID_COUNT]; /* Event-script records (10 halfwords each) in high RAM. */
/* g_BattlePanelOffsets + 1: Battle_TurnAbilityLoad only, the sum changes its bytes */
/* D_801EB0B1 */
extern s8       g_BattlePanelOffsetsY[COMBATANT_COUNT * BATTLE_SCROLL_DIR_COUNT * sizeof(Offset2S8) - 1];
/* D_801EB108 */
extern u8       s_BattlePanelYOffsets[BATTLE_PANEL_Y_OFFSET_COUNT];
/* D_801EB120 */
extern Callback g_BattlePartyModeHandlers[BATTLE_PARTY_MODE_COUNT];
extern Callback g_BattlePartyMode3StepHandlers[BATTLE_PARTY_IDLE_STEP_COUNT];
/* D_801EB15C */
extern Callback g_BattlePartyCharacterStepHandlers
    [BATTLE_PARTY_CHARACTER_STEP_COUNT]; /* Local-state dispatch tables in high RAM. */
/* D_801EB188 */
extern Callback g_BattlePartyDragonFormCharacterHandlers[BATTLE_PARTY_DRAGON_FORM_CHAR_COUNT];
/* D_801EB18C */
extern u8       s_BattleCharacterSprites[BATTLE_CHARACTER_SPRITE_COUNT];
/* D_801EB1B4 */
extern Callback g_BattleTaskStepHandlers[BATTLE_TASK_STEP_COUNT];
/* D_801EB1BC */
extern Callback g_BattlePartyHitStepHandlers[BATTLE_PARTY_HIT_STEP_COUNT];
/* D_801EB1D4 */
extern Callback g_BattlePartyDamageStepHandlers[BATTLE_PARTY_DAMAGE_STEP_COUNT];
/* D_801EB1E0 */
extern Callback g_BattlePartyRecoilStepHandlers[BATTLE_PARTY_RECOIL_STEP_COUNT];
/* D_801EB1F4 */
extern Callback g_BattlePartyKnockoutStepHandlers[BATTLE_PARTY_KNOCKOUT_STEP_COUNT];
/* D_801EB210 */
extern Callback g_BattlePartyKnockoutPhaseHandlers[BATTLE_PARTY_KNOCKOUT_PHASE_COUNT];
/* D_801EB218 */
extern Callback g_BattlePartyHPChangeStepHandlers[BATTLE_PARTY_HP_CHANGE_STEP_COUNT];
/* D_801EB224 */
extern Callback g_BattlePartyCastStepHandlers[BATTLE_PARTY_CAST_STEP_COUNT];
/* D_801EB230 */
extern u8       g_BattleCharacterStepIds[BATTLE_CHARACTER_STEP_COUNT];
/* D_801EB23C */
extern u8       g_BattleDragonFormStepIds[BATTLE_DRAGON_FORM_STEP_COUNT];
/* D_801EB258 */
extern Callback g_BattlePartyActionStepHandlers[BATTLE_PARTY_ACTION_STEP_COUNT];
/* D_801EB26C */
extern Callback g_BattlePartyMode10StepHandlers[BATTLE_PARTY_MODE10_STEP_COUNT];
/* D_801EB274 */
extern Callback g_BattlePartyItemStepHandlers[BATTLE_PARTY_ITEM_STEP_COUNT];
/* D_801EB27C */
extern Callback g_BattlePartyDragonFormStepHandlers[BATTLE_PARTY_DRAGON_FORM_STEP_COUNT];
/* D_801EB288 */
extern u8       g_BattleDesertScript[BATTLE_DESERT_SCRIPT_BYTES];
/* D_801EB294 */
extern Callback g_BattleUpdateEnemiesHandlers[BATTLE_UPDATE_ENEMIES_COUNT];
/* D_801EB298 */
extern Callback g_BattleEnemyAIHandlers[BATTLE_ENEMY_AI_HANDLER_COUNT];
#define BATTLE_PARTIAL_FORMATION_COUNT 3
#define BATTLE_TWO_TARGET_COUNT        2

/* Formation target weights for a two-member living party. */
typedef struct BattlePartialTargetWeights {
    u8 weights[BATTLE_TWO_TARGET_COUNT];
} BattlePartialTargetWeights;

ASSERT_SIZE(BattlePartialTargetWeights, BATTLE_TWO_TARGET_COUNT);

/* Party formation weights: one byte per slot in the formation, two slots per
 * formation in the first table and three in the second (Battle_PickFormationTarget). */
/* D_801EB394 */
extern BattlePartialTargetWeights s_BattlePartialPartyTargetWeights[BATTLE_PARTIAL_FORMATION_COUNT];
/* D_801EB39C */
extern u8               s_BattleFullPartyTargetWeights[BATTLE_FULL_FORMATION_COUNT][BATTLE_PARTY_CHARACTERS_COUNT];
/* D_801EB3B0 */
extern Callback         g_BattleEnemyModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_801EB3E4 */
extern Callback         g_BattleEnemyEntranceStepHandlers[BATTLE_ENEMY_ENTRANCE_STEP_COUNT];
/* D_801EB3EC */
extern Callback         g_BattleEnemyAppearStepHandlers[BATTLE_ENEMY_APPEAR_STEP_COUNT];
/* D_801EB3F4 */
extern Callback         g_BattleEnemyEntryMoveStepHandlers[BATTLE_ENEMY_ENTRY_MOVE_STEP_COUNT];
/* D_801EB3FC */
extern Callback         g_BattleEnemyMode3StepHandlers[BATTLE_ENEMY_IDLE_STEP_COUNT];
/* D_801EB404 */
extern Callback         g_BattleEnemyStrikeStepHandlers[BATTLE_ENEMY_STRIKE_STEP_COUNT];
/* D_801EB40C */
extern Callback         g_BattleEnemyHitStepHandlers[BATTLE_ENEMY_HIT_STEP_COUNT];
/* D_801EB424 */
extern Callback         g_BattleEnemyDamageStepHandlers[BATTLE_ENEMY_DAMAGE_STEP_COUNT];
/* D_801EB430 */
extern Callback         g_BattleEnemyRecoilStepHandlers[BATTLE_ENEMY_RECOIL_STEP_COUNT];
/* D_801EB444 */
extern Callback         g_BattleEnemyDefeatStepHandlers[BATTLE_ENEMY_DEFEAT_STEP_COUNT];
/* D_801EB454 */
extern Callback         g_BattleEnemyHPChangeStepHandlers[BATTLE_ENEMY_HP_CHANGE_STEP_COUNT];
/* D_801EB460 */
extern Callback         g_BattleEnemyCastStepHandlers[BATTLE_ENEMY_CAST_STEP_COUNT];
/* D_801EB46C */
extern Callback         g_BattleEnemyActionStepHandlers[BATTLE_ENEMY_ACTION_STEP_COUNT];
/* D_801EB478 */
extern Callback         g_BattleEnemyEscapeStepHandlers[BATTLE_ENEMY_ESCAPE_STEP_COUNT];
/* D_801EB494 */
extern u8               s_BattleBattlerStepIds[BATTLE_BATTLER_STEP_COUNT];
/* Effect-type tables: the offset the effect starts at, and the cue byte per
 * type and step (Battle_StartPoseActor). */
/* D_801EB4A4 */
extern u8               g_BattlePoseActorCluts[BATTLE_POSE_ACTOR_CLUT_COUNT];
/* D_801EB4B0 */
extern u8               g_BattlePoseActorScripts[BATTLE_POSE_ACTOR_SCRIPT_COUNT];
/* D_801EB4C0 */
extern u8               g_BattlePartyGaugePanelX[BATTLE_PARTY_GAUGE_PANEL_COUNT];
/* D_801EB4C8 */
extern u16              g_BattleSavedFormAP;
/* D_801EB4CC */
extern u16              g_BattleSavedFormStatus;
/* D_801EB4D0 */
extern s32              g_BattleSavedFormDamageFlags;
/* D_801EB4D4 */
extern u32              g_BattleSavedFormActionFlags;
/* D_801EB4DC */
extern BattleEventSlot* g_BattleCurrentEvent;
/* D_801EB550 */
extern BattleRank       g_BattleTurnRanks[BATTLE_TURN_RANK_MAX];
/* D_801EBF20 */
extern PartyMember      s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT]; /* Alternate local work entries. */
/* D_801EBF04 */
extern u8               g_BattleMessageReadIndex;
/* D_801EC2E0 */
extern BattleEffect* volatile g_BattleActiveEffect;
/* D_801EC2E4 */
extern u8 g_BattleMessageActive;
/* kept: the overlays disagree on the sign of the defense word here, and Battle_PartyDamageStart's evasion update moves its code through the typed member. */
extern u8 D_801EC303;

/* func_8009BBE8 */
/* func_8009BFC4 */
void        Battle_RunEnemyEvents(void);
/* func_8009D198 */
void        Battle_ApplyQueuedHit(void);
/* func_800A31E0 */
void        Battle_AddStatus(u8 battler_index, u16 status_mask);
/* func_800A36F0 */
u16         Battle_CureStatus(u8 battler_index, u16 status_mask);
/* func_800A3DF8 */
u8          Battle_RollStatusHit(u8 battler_index, u8 selection_type);
/* func_800A8F58 */
s32         Battle_RollDeathTouch(void);
/* func_800AA368 */
s32         Battle_PickLearner(void);
/* func_800AB910 */
void        Battle_StartHitEffect(void);
/* func_800ABBA4 */
s32         Battle_InitEncounter(void);
/* func_800AC964 */
void        Battle_PlaceEnemyPanels(void);
void        Battle_StartActionEffect(s32 battler_index, PartyMember* work_ptr);
/* func_800AE1F8 */
/* defined by the battle/battle/15 chain */
/* D_80145FB4 declared in game/state.h. */
/* func_800AE260 */
void        func_800C1804(void);
void        func_800C1810(void);
void        func_800C181C(void);
void        func_800C18FC(void);
void        func_800C19B4(void);
void        func_800C19BC(void);
void        func_800C1A34(void);
void        func_800C1A54(void);
void        func_800C1AA8(void);
void        func_800C1B40(void);
void        func_800C1B6C(void);
void        func_800C1B84(void);
void        func_800C1BEC(void);
void        func_800C1C58(void);
void        func_800C1C98(void);
void        func_800C1CC4(void);
void        func_800C1CD8(void);
void        func_800C1D30(void);
void        func_800C1D54(void);
void        func_800C1D88(void);
void        func_800C1DB0(void);
void        func_800C1DC4(void);
void        func_800C1E2C(void);
void        func_800C1EA0(void);
void        func_800C1EB0(void);
void        func_800C26D4(void);
void        func_800C2FF4(void);
/* func_801D11D8 */
void        Battle_DispatchStep(void);
extern void Battle_OpenPanels(void);
/* func_801D1AB4 */
void        Battle_WaitForUI(void);
/* func_801D1AE8 */
void        Battle_InitPanels(void);
/* func_801D1B94 */
void        Battle_EnterIntro(void);
/* func_801D1C54 */
extern void Battle_UpdateCommands(void);
/* func_801D1C90 */
extern void Battle_StartCommands(void);
/* func_801D1D10 */
extern void Battle_NextCommandMember(void);
/* func_801D1E8C */
extern void Battle_ReadCommandMenu(void);
/* func_801D22AC */
extern void Battle_UpdateCommandPanel(void);
/* func_801D22E8 */
extern void Battle_ShrinkCommandPanel(void);
/* func_801D238C */
extern void Battle_DrawEntrances(void);
/* func_801D2480 */
extern void Battle_GrowCommandPanel(void);
/* func_801D24D4 */
extern void Battle_RunCommand(void);
/* func_801D251C */
extern void Battle_StartDefend(void);
/* func_801D25A0 */
extern void Battle_ArmCommands(void);
/* func_801D2740 */
extern void Battle_UpdateTurnSetup(void);
/* func_801D277C */
extern void Battle_TurnSetupBegin(void);
/* func_801D28E8 */
extern void Battle_TurnSetupEnemyMessages(void);
/* func_801D2A24 */
extern void Battle_TurnSetupWait(void);
/* func_801D2AA8 */
extern void Battle_UpdateTurns(void);
/* func_801D2B1C */
extern void Battle_RunTurnNext(void);
/* func_801D2B58 */
extern void Battle_TurnNextPick(void);
/* func_801D2FC0 */
extern void Battle_TurnNextStart(void);
/* func_801D3014 */
extern void Battle_RunTurnAction(void);
/* func_801D3050 */
extern void Battle_TurnActionPass(void);
/* func_801D3168 */
extern void Battle_TurnActionAttack(void);
/* func_801D31C0 */
extern void Battle_RunTurnActionEscape(void);
/* func_801D31FC */
extern void Battle_TurnEscapeStart(void);
/* func_801D3280 */
extern void Battle_TurnEscapeWait(void);
/* func_801D32C8 */
extern void Battle_RunTurnActionAbility(void);
/* func_801D3304 */
extern void Battle_SelectAbility(void);
/* func_801D3624 */
extern void Battle_TurnAbilityLoad(void);
/* func_801D39BC */
extern void Battle_TurnAbilityStart(void);
/* func_801D3A28 */
extern void Battle_RunTurnActionItem(void);
/* func_801D3A64 */
extern void Battle_TurnItemName(void);
/* func_801D3BB4 */
extern void Battle_TurnItemLoad(void);
/* func_801D3C1C */
extern void Battle_TurnItemStart(void);
/* func_801D3C88 */
extern void Battle_RunTurnEffect(void);
/* func_801D3CC4 */
extern void Battle_TurnEffectPlay(void);
/* func_801D3E80 */
extern void Battle_TurnEffectKeyOff(void);
/* func_801D3F6C */
extern void Battle_EndEffectLoad(void);
/* func_801D3FEC */
extern void Battle_RunTurnLearn(void);
/* func_801D4028 */
extern void Battle_TurnLearnTest(void);
/* func_801D409C */
extern void Battle_TurnLearnMessage(void);
/* func_801D42B4 */
extern void Battle_TurnEnemyMessages(void);
/* func_801D43EC */
extern void Battle_TurnEnd(void);
/* func_801D4850 */
void        Battle_ResetFocusCounter(void);
/* func_801D4AFC */
extern void Battle_RunRoundEndBegin(void);
/* func_801D4B38 */
extern void Battle_RoundEndStartRound(void);
/* func_801D5008 */
extern void Battle_RoundEndAdvance(void);
/* func_801D5024 */
extern void Battle_RoundEndStatuses(void);
/* func_801D656C */
extern void Battle_WaitVoiceSlots(void);
/* func_801D6774 */
extern void Battle_UpdateResult(void);
/* func_801D67B0 */
extern void Battle_RunResultFormEnd(void);
/* func_801D67EC */
extern void Battle_ResultFormEndBegin(void);
/* func_801D6818 */
extern void Battle_ResultFormEndSpawn(void);
/* func_801D6A14 */
extern void Battle_LoadEndOverlay(void);
/* func_801D6C84 */
extern void Battle_RunResultVictory(void);
/* func_801D6CC0 */
extern void Battle_ResultVictoryStart(void);
/* func_801D6D90 */
extern void Battle_ResultVictoryWait(void);
/* func_801D6DE4 */
extern void Battle_RunResultDefeat(void);
/* func_801D6E20 */
extern void Battle_ResultDefeatStart(void);
/* func_801D6EAC */
extern void Battle_ResultDefeatWait(void);
/* func_801D6EEC */
extern void Battle_RunResultReload(void);
extern void Battle_ReloadPartySprites(void);
extern void Battle_ReloadAreaAudio(void);
/* func_801D716C */
extern void Battle_WaitAreaReload(void);
/* func_801D71A4 */
extern void Battle_RunResultWriteBack(void);
extern void Battle_ReloadFieldText(void);
extern void Battle_ReloadMusicBank(void);
/* func_801D7350 */
extern void Battle_WriteBackParty(void);
/* func_801D74D4 */
extern void Battle_ResultWaitWindow(void);
void        Battle_DrawPartyPanel(s16 x, s16 y);
/* func_801D7A40 */
void        Battle_DrawPanels(s16 x, s16 y);
/* func_801D7EB0 */
void        Battle_DrawMessagePanelFrame(s32 x, s32 y);
/* func_801D8450 */
void        Battle_DrawCommandLabel(u32 panel_index);
/* func_801D8690 */
void        Battle_DrawEnemyPanel(s16 x, s16 y, s32 slot);
void        Battle_DrawEnemyNamePanel(s32 x, s32 y, s32 slot);
/* func_801D8DF8 */
void        Battle_DrawMemberPanel(s16 x, s16 y, u8 index);
/* func_801D9304 */
void        Battle_OpenPartyPanel(u8 index);
/* func_801D9388 */
void        Battle_OpenMenuPanel(u8 index);
/* func_801D93E4 */
void        Battle_OpenCommandLabelPanel(u8 mode);
/* func_801D9428 */
void        Battle_OpenEventMessagePanel(u8 index);
/* func_801D94D4 */
void        Battle_DrawSmallNumber(s32 x, u32 y, s32 clut_index, s32 text_value);
/* func_801D9684 */
void        Battle_DrawNumber(s16 x, s16 y, u8 palette, u16 value);
/* func_801D9804 */
void        Battle_DrawDamageLabel(s32 x, s32 y, s32 palette, s32 label);
/* func_801D9900 */
void        Battle_DrawDimOverlay(void);
/* func_801D99AC */
void        Battle_DrawFadeTile(s16 x, s16 y, u8 size_index);
void        Battle_DrawWindowTile(s16 x, s16 y, u8 template_index, u8 shade);
/* func_801D9E9C */
void        Battle_DrawGaugeBar(s32 x, s32 y, s32 width, s32 cap_width, u8 variant);
/* func_801DA078 */
void        Battle_DrawStatLabel(s32 x, s32 y, s32 label);
/* func_801DA408 */
void        Battle_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
/* func_801DA4B4 */
void        Battle_DrawBlendedLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
/* func_801DA69C */
u8          Battle_IsFirstEnemyName(u32 enemy_index);
void        Battle_BuildCommandOrder(void);
u8          Battle_FlagPreemptiveTurns(void);
/* func_801DB494 */
void        Battle_ClearTurnRecords(void);
u8          Battle_CanBattlerCommand(u32 battler_index);
/* func_801DB9E4 */
u8          Battle_CanBattlerAct(u32 battler_index);
/* func_801DBB78 */
u32         Battle_ApplyDamage(u8 attacker_slot, u8 target_slot);
/* func_801DCEF8 */
void        Battle_SetPoisonDamage(u32 battler_index);
/* func_801DD08C */
void        Battle_CopyCharactersToMembers(void);
/* func_801DD29C */
void        Battle_QueueAttackCommands(void);
/* func_801DD3CC */
void        Battle_RotateEscapeVelocity(PartyMember* work);
u8          Battle_CanPartyReprisal(void);
/* func_801DD800 */
void        Battle_UpdateBlink(void);
/* func_801DD8AC */
void        Battle_SaveMemberStats(u32 battler_index);
void        Battle_SpawnActorEffects(void);
/* func_801DDCB4 */
u8          Battle_RollStatusRecovery(u32 battler_index);
u8          Battle_RestoreItem(u32 counter_index, u32 packed_value);
/* func_801DE1D4 */
void        Battle_StartBattlerGhosts(void);
/* func_801DE43C */
void        Battle_UpdateEvents(void);
/* func_801DE60C */
void        Battle_SetSlotEvent(u32 slot, u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload);
/* func_801DE690 */
void        Battle_EventNoOp(void);
/* func_801DE698 */
extern void Battle_RunMessageEvent(void);
/* func_801DE754 */
extern void Battle_RunBannerEvent(void);
/* func_801DE7FC */
void        Battle_EventEndNoOp(void);
/* func_801DE804 */
void        Battle_ClearEventSlots(void);
/* func_801DE8C0 */
/* func_801DE92C */
u8          Battle_HasPendingMessages(void);
void        Battle_SetTextEnemyName(u32 enemy_index);
void        Battle_PlayVictorySE(void);
/* func_801DEBC4 */
void        Battle_QueueScriptMessage(u32 script_index, u32 event_index);
/* func_801DECE0 */
void        Battle_UpdateParty(void);
/* func_801DED54 */
void        Battle_UpdatePartyActors(void);
/* func_801DEF0C */
void        Battle_PartyModeInit(void);
/* func_801DEFDC */
extern void Battle_PartyDoNothing(void);
/* func_801DF3B8 */
extern void Battle_PartyStartStance(void);
extern void Battle_PartyRunIdle(void);
/* func_801DF768 */
extern void Battle_PartyStartTargetFlash(void);
/* func_801DF7EC */
extern void Battle_PartyRunTargetFlash(void);
/* func_801DF8AC */
void        Battle_PartyRunCharacterStep(void);
void        Battle_PartyStartCharacterAnim(void);
/* func_801DFA1C */
extern void Battle_PartyRunTaskStep(void);
/* func_801DFA60 */
extern void Battle_PartyPlayStrikeSEAfterAnim(void);
/* func_801DFB64 */
extern void Battle_PartyEndStrike(void);
/* func_801DFBDC */
extern void Battle_PartyRunHit(void);
/* func_801DFC20 */
void        Battle_PartyEnterHitStep(void);
/* func_801DFC70 */
extern void Battle_PartyRunDamage(void);
extern void Battle_PartyDamageStart(void);
void        Battle_PartyWaitHitAnim(void);
extern void Battle_PartyDamageEnd(void);
/* func_801E046C */
void        Battle_PartyRunRecoil(void);
extern void Battle_PartyRecoilStart(void);
extern void Battle_PartyRecoilSlide(void);
extern void Battle_PartyRecoilApply(void);
extern void Battle_PartyRecoilWaitAnim(void);
/* func_801E0744 */
extern void Battle_PartyRunKnockout(void);
extern void Battle_PartyKnockoutStart(void);
/* func_801E0B64 */
void        Battle_RebuildPartyStats(void);
/* func_801E0F0C */
extern void Battle_PartySurviveWithOneHP(void);
/* func_801E1050 */
extern void Battle_PartyEnterMode3(void);
extern void Battle_PartyKnockoutBreakGear(void);
/* func_801E1298 */
void        Battle_PartyRunKnockoutPhase(void);
extern void Battle_PartyKnockoutFormEnd(void);
extern void Battle_PartyKnockoutRelease(void);
/* func_801E1450 */
void        Battle_PartyRunHPChange(void);
/* func_801E1494 */
extern void Battle_PartyApplyHPChange(void);
/* func_801E15CC */
extern void Battle_PartyEndHPChange(void);
/* func_801E1670 */
void        Battle_PartyRunCast(void);
/* func_801E16B4 */
extern void Battle_PartyStartCast(void);
/* func_801E1888 */
extern void Battle_PartyPlayCastSE(void);
/* func_801E1938 */
extern void Battle_PartyAdvanceMode(void);
/* func_801E1990 */
extern void Battle_PartyRunAction(void);
/* func_801E19DC */
extern void Battle_PartyWaitAnimNextStep(void);
/* func_801E1A14 */
extern void Battle_PartyPayCommandAP(void);
/* func_801E1ADC */
extern void Battle_PartyActionIdle(void);
/* func_801E1AE4 */
extern void Battle_PartyStepAnim(void);
extern void Battle_PartySetBlocked(void);
/* func_801E1B5C */
extern void Battle_PartyModeIdle(void);
/* func_801E1B64 */
void        Battle_PartyRunMode10(void);
/* func_801E1BA8 */
extern void Battle_PartySpawnBattlerEffect(void);
/* func_801E1C58 */
extern void Battle_PartyEnterMode2(void);
/* func_801E1C78 */
extern void Battle_PartyReact(void);
/* func_801E1CD8 */
void        Battle_PartyRunItem(void);
extern void Battle_PartyStartItemAnim(void);
/* func_801E1D88 */
extern void Battle_PartyEnterAction(void);
/* func_801E1E7C */
void        Battle_PartyRunDragonFormStep(void);
extern void Battle_PartyStartFormEffect(void);
/* func_801E2024 */
extern void Battle_PartyPlayStrikeSE(void);
extern void Battle_PartyEndFormEffect(void);
/* func_801E2170 */
void        Battle_UpdateEnemies(void);
/* func_801E2284 */
void        Battle_UpdateEnemyActors(void);
void        Battle_ChooseEnemyAction(u8 battler);
/* func_801E30F8 */
u8          Battle_IsEnemyBlocked(void);
/* func_801E3160 */
u8          Battle_IsEnemyBlockedOnce(void);
/* func_801E31C8 */
void        Battle_DispatchEnemyMode(void);
/* func_801E320C */
extern void Battle_EnemyModeInit(void);
/* func_801E32AC */
extern void Battle_EnemyRunEntrance(void);
/* func_801E32F0 */
extern void Battle_EnemyRunAppear(void);
/* func_801E3334 */
extern void Battle_EnemyStartAppear(void);
/* func_801E3398 */
extern void Battle_EnemyGrowIn(void);
/* func_801E3438 */
extern void Battle_EnemyRunEntryStep(void);
/* func_801E347C */
extern void Battle_EnemyStartEntryMove(void);
/* func_801E352C */
extern void Battle_EnemyRunEntryMove(void);
/* func_801E383C */
extern void Battle_EnemyStartTargetFlash(void);
/* func_801E38C0 */
extern void Battle_EnemyRunTargetFlash(void);
/* func_801E3A44 */
extern void Battle_EnemyPlayStrikeSEAfterAnim(void);
/* func_801E3B04 */
extern void Battle_EnemyEndStrike(void);
extern void Battle_EnemyDamageStart(void);
/* func_801E4104 */
extern void Battle_EnemyNextSubStepAfterAnim(void);
extern void Battle_EnemyDamageEnd(void);
extern void Battle_EnemyRecoilStart(void);
extern void Battle_EnemyRecoilSlide(void);
extern void Battle_EnemyRecoilApply(void);
extern void Battle_EnemyRecoilWaitAnim(void);
/* func_801E4760 */
extern void Battle_EnemyRunDefeat(void);
/* func_801E47A4 */
extern void Battle_EnemyStartDefeatEffect(void);
/* func_801E47E0 */
void        Battle_EnemyGrowDefeat(void);
/* func_801E483C */
extern void Battle_EnemyFlashDefeat(void);
/* func_801E48D4 */
extern void Battle_EnemyShrinkDefeat(void);
/* func_801E4928 */
void        Battle_EnemyRunHPChange(void);
/* func_801E496C */
extern void Battle_EnemyApplyHPChange(void);
/* func_801E4A50 */
extern void Battle_EnemyEndHPChange(void);
/* func_801E4B2C */
extern void Battle_EnemyStartCast(void);
/* func_801E4C7C */
extern void Battle_EnemyPlayCastSE(void);
/* func_801E4D34 */
extern void Battle_EnemyAdvanceMode(void);
/* func_801E4DD8 */
extern void Battle_EnemyWaitAnimNextStep(void);
/* func_801E4E10 */
extern void Battle_EnemyPayCommandAP(void);
/* func_801E4ECC */
extern void Battle_EnemyWaitAction(void);
/* func_801E4FA8 */
extern void Battle_EnemyStartEscape(void);
/* func_801E50C0 */
extern void Battle_EnemyRunEscape(void);
/* func_801E51DC */
extern void Battle_EnemyEndEscape(void);
/* func_801E5768 */
void        Battle_RunDesertDefeat(void);
/* func_801E57C8 */
void        Battle_EndDesertDefeat(void);
/* func_801E5824 */
void        Battle_UpdateEffects(void);
/* func_801E5AEC */
extern void Battle_EffectIdle(void);
/* Battle_RunBattlerEffect */
void        Battle_RunBattlerEffect(void);
/* Battle_RunMagicEffect */
extern void Battle_RunMagicEffect(void);
/* Battle_RunBossEffect */
extern void Battle_RunBossEffect(void);
/* func_801E5CA4 */
extern void Battle_UpdateDamageNumber(void);
/* func_801E5E2C */
extern void Battle_StartDamageNumber(void);
/* func_801E6088 */
extern void Battle_HoldDamageNumber(void);
/* func_801E60DC */
extern void Battle_RiseDamageNumber(void);
/* func_801E6154 */
extern void Battle_BounceDamageNumber(void);
/* func_801E61F0 */
extern void Battle_EndDamageNumber(void);
/* func_801E63C0 */
extern void Battle_UpdateScreenFlash(void);
/* func_801E6420 */
extern void Battle_StartScreenFlash(void);
/* func_801E64B4 */
extern void Battle_RaiseScreenFlash(void);
/* func_801E65F8 */
extern void Battle_LowerScreenFlash(void);
/* Battle_UpdatePoseActor */
extern void Battle_UpdatePoseActor(void);
/* func_801E6930 */
extern void Battle_UpdateScreenFade(void);
/* func_801E6990 */
extern void Battle_StartScreenFade(void);
/* func_801E69C0 */
extern void Battle_RaiseScreenFade(void);
/* func_801E6A54 */
extern void Battle_HoldScreenFade(void);
/* func_801E6AA0 */
extern void Battle_DispatchScreenEffectMode(void);
/* func_801E6B28 */
extern void Battle_StartScreenEffect(void);
extern void Battle_ScreenFlashWaitAnim(void);
extern void Battle_ScreenFlashCountdown(void);
/* func_801E6C84 */
void        Battle_UpdateAilmentActor(void);
/* func_801E6D28 */
extern void Battle_WaitAilment(void);
/* func_801E6E54 */
extern void Battle_StartAilmentActor(void);
/* func_801E6FA0 */
extern void Battle_RestartAilmentActor(void);
/* func_801E6FB0 */
extern void Battle_RunAilmentActor(void);
/* func_801E71EC */
extern void Battle_WaitAilmentEffect(void);
/* Battle_UpdateBattlerGhost */
void        Battle_UpdateBattlerGhost(void);
/* func_801E74B8 */
void        Battle_DispatchAilmentMode(void);
extern void Battle_GhostStart(void);
extern void Battle_GhostWait(void);
extern void Battle_GhostLoad(void);
extern void Battle_GhostApply(void);
extern void Battle_GhostGrow(void);
/* func_801E7818 */
void        Battle_UpdateFormChange(void);
/* func_801E7888 */
extern void Battle_StartFormChange(void);
/* func_801E78F0 */
extern void Battle_WaitFormChange(void);
/* func_801E7948 */
extern void Battle_StartCharacterLoad(void);
/* func_801E7BA0 */
void        Battle_RebuildFormBattler(void);
/* func_801E8558 */
extern void Battle_EndFormChange(void);
/* func_801E862C */
void        Battle_UpdateFormRestore(void);
/* func_801E8DD8 */
void        Battle_PlaceAilmentActor(void);
/* func_801E8FA8 */
u8          Battle_NextAilment(void);
/* func_801E90FC */
extern void Battle_UpdatePartyPanel(void);
/* func_801E915C */
void        Battle_SlideInPartyPanel(void);
/* func_801E91CC */
void        Battle_HoldPartyPanel(void);
/* func_801E91FC */
extern void Battle_UpdateMenuRowsPanel(void);
/* func_801E927C */
extern void Battle_DrawMenuPanels(void);
/* func_801E9390 */
extern void Battle_AnimatePanels(void);
/* func_801E943C */
extern void Battle_UpdateCommandLabelPanel(void);
/* func_801E949C */
void        Battle_DrawCommandLabelPanel(void);
/* func_801E94D0 */
extern void Battle_UpdateEventMessagePanel(void);
/* func_801E9530 */
extern void Battle_EventMessageIdle(void);
/* func_801E9538 */
extern void Battle_DrawEventPanelMessage(void);
/* func_801E960C */
extern void Battle_UpdateEnemyPanel(void);
/* func_801E97A8 */
extern void Battle_StartEnemyPanel(void);
/* func_801E9910 */
extern void Battle_ShowEnemyPanel(void);
/* func_801E99AC */
extern void Battle_PlaceEnemyPanel(void);
/* func_801E9B18 */
extern void Battle_UpdateMemberPanel(void);
/* func_801E9CA8 */
extern void Battle_SetPanelGauges(void);
/* func_801E9F18 */
extern void Battle_ShowMemberPanel(void);
/* func_801E9FDC */
extern void Battle_MovePanel(void);
void Battle_StepGaugeScale(u8* scale, s16* max_value, s16* last_max, s16* value, s16* target, u8* delta, s16* steps,
                           s8* direction);
/* func_801EA530 */
void Battle_DrainGaugeBar(u8* active_flag, void* unused_a, void* unused_b, void* unused_c, s16* share, u8* budget,
                          s16* counter, u8* clear_flag);
/* func_801EA59C */
void Battle_FillGaugeBar(u8* counter, s16* budget_max, void* unused_a, void* unused_b, s16* share, u8* budget,
                         s16* step, u8* clear_flag);
/* func_801EA650 */
void Battle_UpdateEventPanel(void);
/* func_801EA728 */
extern void        Battle_SlideInEventPanel(void);
/* func_801EA76C */
extern void        Battle_EventPanelHold(void);
/* func_801EA774 */
extern void        Battle_SlideOutEventPanel(void);
/* func_801EA7DC */
void               Battle_UpdateMessagePanel(void);
/* func_801EA848 */
extern void        Battle_WaitMessage(void);
/* func_801EA894 */
extern void        Battle_SlideInMessagePanel(void);
/* func_801EA8F4 */
extern void        Battle_HoldMessagePanel(void);
/* func_801EA9FC */
extern void        Battle_SlideOutMessagePanel(void);
/* func_801EAB64 */
extern void        Battle_DoNothing(void);
extern volatile u8 D_801F0000[BATTLE_LUI_BASE_SIZE];
/* Under TARGET_PSX, g_BattleMessageWriteIndex and g_BattleMessageReadIndex share the D_801F0000 lui base
 * in Battle_HasPendingMessages and Battle_AdvanceMessage; on host, read the
 * symbols directly without OOB negative indexing. */
#define BATTLE_HAS_PENDING_MESSAGES_BODY()                                                               \
    FAKE(s16 target_offset = 0xC328u; s16 index_offset = 0xBF04u; u8 target = D_801F0000[target_offset]; \
         u8 index = D_801F0000[index_offset]; return index != target)                                    \
    PORT(return g_BattleMessageReadIndex != g_BattleMessageWriteIndex)
#define BATTLE_ADVANCE_MESSAGE_BODY()                                                                                  \
    FAKE(u8* const base = ((u8*)&D_801F0000); s16 target_offset = 0xC328u; s16 index_offset = 0xBF04u;                 \
         u8 index = base[index_offset]; u8 target = base[target_offset]; index = (index + 1u) & 0xFu;                  \
         base[index_offset]                                                    = index; return (target ^ index) == 0u) \
    PORT(u8 index = (g_BattleMessageReadIndex + 1u) & 0xFu; u8 target = g_BattleMessageWriteIndex;                     \
         g_BattleMessageReadIndex                                     = index; return (target ^ index) == 0u)
/* The effect entry points this overlay calls by their fixed address. */
void func_801EEEC8(void);

/* Drain 0x2000 from the battle work counter; at zero set flags bit 6 and
 * advance the spad step. */
static inline void Battle_DrainWorkCounter(void) {
    PartyMember* work;

    work = g_BattleEffectBattler;
    if (work->scale.x != 0) {
        work->scale.x -= 0x2000;
    } else {
        work->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(PartyMember)->header.mode++;
    }
}

/* Advance the work coordinates and run the overlay tail update. */
static inline void Battle_AdvanceCoords(u8 (*tail_update)(void)) {
    PartyMember* member;
    u8           timer;

    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 0) {
        SELF(PartyMember)->timer = 4;
        SELF(PartyMember)->sub.sub_step += 1;
    }
    member = SELF(PartyMember);
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    tail_update();
}

/* Seed the battle mode tuple with five and the selected element. */
static inline void Battle_SetEnding(u32 value) {
    s32 ending_third;
    u32 ending_second;
    s32 ending_first;

    ending_third                       = 2;
    ending_first                       = 0;
    BATTLE_ENDING_BYTES[ending_first]  = 5u;
    ending_second                      = 1;
    BATTLE_ENDING_BYTES[ending_second] = value;
    BATTLE_ENDING_BYTES[ending_third]  = 0u;
}

#endif
