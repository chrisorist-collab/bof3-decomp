#include "battle_03.h"

/* Battle/03's retail .data, 0x801EABB8..0x801ED9D0, in address order.
 * The dispatch tables name their in-overlay targets; a target outside this
 * overlay (the exe and the boss overlay at 0x800C0000) stays an address
 * literal.  The runtime work areas are all zero in the retail image and stay
 * explicitly initialised so they keep their place in .data.  A span that no
 * declared type describes is one s_gap container; its interior D_ names stay
 * address-named views that the linker pins. */

#define BATTLE_ALIGN_PAD_BYTES         4
#define BATTLE_PANEL_HEADER_GAP_BYTES  12
#define BATTLE_ENEMY_STEP_GAP_BYTES    16
#define BATTLE_STAT_TEMPLATE_GAP_BYTES 0x14
#define BATTLE_MESSAGE_SLOT_GAP_BYTES  0x14

/* In-overlay dispatch targets (split assembly units). */

/* 0x801EABB8 */
/* D_801EABB8 */
PORT(const)
Callback g_BattleCommandStepHandlers[BATTLE_COMMAND_STEP_COUNT] = {
    Battle_StartCommands,      Battle_NextCommandMember, Battle_ReadCommandMenu,
    Battle_UpdateCommandPanel, Battle_RunCommand,
};

/* 0x801EABCC */
/* D_801EABCC */
u16 g_BattleCommandButtons[BATTLE_COMMAND_BUTTON_COUNT] = {
    PADLup, PADLdown, PADLleft, PADLright, PADL1, PADR1,
};

/* 0x801EABD8 */
/* D_801EABD8 */
PORT(const)
Callback g_BattleCommandPanelSubStepHandlers[BATTLE_COMMAND_PANEL_SUBSTEP_COUNT] = {
    Battle_ShrinkCommandPanel,
    Battle_DrawEntrances,
    Battle_GrowCommandPanel,
};

/* 0x801EABE4 */
/* D_801EABE4 */
PORT(const)
Callback g_BattleRunCommandSubStepHandlers[BATTLE_RUN_COMMAND_SUBSTEP_COUNT] = {
    Battle_UpdateAttackCommand, Battle_UpdateAbilityCommand, Battle_UpdateItemCommand, Battle_UpdateExamineCommand,
    Battle_StartDefend,         Battle_ArmCommands,          Battle_RunEscapeCommand,  Battle_UpdateGeneStep,
};

/* 0x801EAC04 */
/* D_801EAC04 */
PORT(const)
Callback g_BattleTurnSetupStepHandlers[BATTLE_TURN_SETUP_STEP_COUNT] = {
    Battle_TurnSetupBegin,
    Battle_TurnSetupEnemyMessages,
    Battle_TurnSetupWait,
};

/* 0x801EAC10 */
/* D_801EAC10 */
PORT(const)
Callback g_BattleTurnsStepHandlers[BATTLE_TURNS_STEP_COUNT] = {
    Battle_RunTurnNext, Battle_RunTurnAction, Battle_RunTurnEffect, Battle_RunTurnLearn, Battle_TurnEnd,
};

/* 0x801EAC24 */
/* D_801EAC24 */
PORT(const)
Callback g_BattleTurnNextSubStepHandlers[BATTLE_TURN_NEXT_SUBSTEP_COUNT] = {
    Battle_TurnNextPick,
    Battle_TurnNextStart,
};

/* 0x801EAC2C */
/* D_801EAC2C */
PORT(const)
Callback g_BattleTurnActionSubStepHandlers[BATTLE_TURN_ACTION_SUBSTEP_COUNT] = {
    Battle_TurnActionPass,      Battle_TurnActionAttack,     Battle_TurnActionPass,
    Battle_RunTurnActionEscape, Battle_RunTurnActionAbility, Battle_RunTurnActionItem,
};

/* 0x801EAC44 */
/* D_801EAC44 */
PORT(const)
Callback g_BattleTurnEscapeStepHandlers[BATTLE_TURN_ESCAPE_STEP_COUNT] = {
    Battle_TurnEscapeStart,
    Battle_TurnEscapeWait,
};

/* 0x801EAC4C */
/* D_801EAC4C */
PORT(const)
Callback g_BattleTurnAbilityStepHandlers[BATTLE_TURN_ABILITY_STEP_COUNT] = {
    Battle_SelectAbility,
    Battle_TurnAbilityLoad,
    Battle_TurnAbilityStart,
};

/* 0x801EAC58: the abilities `Recall` (ability 36 in GAME.EMI) casts at random.
 * Battle_PickTarget (0x801D3844) picks a slot with RANDOM_MASK(0x1F) and makes that
 * ability the action's ability. 32 slots, one ability ID each; the repeated
 * Burn entry weights the pick. */
/* D_801EAC58 */
volatile u8 g_BattleRecallAbilities[BATTLE_RANDOM_ABILITY_COUNT] = {
    ABILITY_BURN,     ABILITY_BURN,    ABILITY_BURN,      ABILITY_BURN, ABILITY_BURN,   ABILITY_BURN,
    ABILITY_BURN,     ABILITY_BURN,    ABILITY_BURN,      ABILITY_BURN, ABILITY_BURN,   ABILITY_BURN,
    ABILITY_BURN,     ABILITY_BURN,    ABILITY_BURN,      ABILITY_BURN, ABILITY_FLARE,  ABILITY_FLARE,
    ABILITY_FROST,    ABILITY_FROST,   ABILITY_CYCLONE,   ABILITY_JOLT, ABILITY_SIMOON, ABILITY_FIREBLAST,
    ABILITY_ICEBLAST, ABILITY_TYPHOON, ABILITY_LIGHTNING, ABILITY_HEAL, ABILITY_PURIFY, ABILITY_PROTECT,
    ABILITY_SPEED,    ABILITY_MIGHT,
};

/* 0x801EAC78: the abilities `MagicShuffle` (37) and `Trump` (140) cast at
 * random. Battle_PickTarget (0x801D3844) picks a slot with RANDOM_MASK(0x1F) and
 * makes that ability the action's ability. 32 slots, one ability ID each; the
 * repeated Burn entry weights the pick. */
/* D_801EAC78 */
volatile u8 g_BattleMagicShuffleAbilities[BATTLE_RANDOM_ABILITY_COUNT] = {
    ABILITY_BURN,       ABILITY_BURN,     ABILITY_BURN,    ABILITY_BURN,      ABILITY_BURN,     ABILITY_BURN,
    ABILITY_BURN,       ABILITY_BURN,     ABILITY_FLARE,   ABILITY_FLARE,     ABILITY_FROST,    ABILITY_FROST,
    ABILITY_CYCLONE,    ABILITY_JOLT,     ABILITY_SIMOON,  ABILITY_FIREBLAST, ABILITY_ICEBLAST, ABILITY_TYPHOON,
    ABILITY_LIGHTNING,  ABILITY_QUAKE,    ABILITY_DEATH,   ABILITY_INFERNO,   ABILITY_BLIZZARD, ABILITY_HEAL,
    ABILITY_REJUVENATE, ABILITY_PURIFY,   ABILITY_PROTECT, ABILITY_SPEED,     ABILITY_MIGHT,    ABILITY_SLEEP,
    ABILITY_CONFUSE,    ABILITY_EBONFIRE,
};

/* 0x801EAC98 */
/* D_801EAC98 */
PORT(const)
Callback g_BattleTurnItemStepHandlers[BATTLE_TURN_ITEM_STEP_COUNT] = {
    Battle_TurnItemName,
    Battle_TurnItemLoad,
    Battle_TurnItemStart,
};

/* 0x801EACA4 */
/* D_801EACA4 */
PORT(const)
Callback g_BattleTurnEffectSubStepHandlers[BATTLE_TURN_EFFECT_SUBSTEP_COUNT] = {
    Battle_TurnEffectPlay,
    Battle_TurnEffectKeyOff,
    Battle_EndEffectLoad,
};

/* 0x801EACB0 */
/* D_801EACB0 */
PORT(const)
Callback g_BattleTurnLearnSubStepHandlers[BATTLE_TURN_LEARN_SUBSTEP_COUNT] = {
    Battle_TurnLearnTest,
    Battle_TurnLearnMessage,
    Battle_TurnEnemyMessages,
};

/* 0x801EACBC */
/* D_801EACBC */
PORT(const)
Callback g_BattleRoundEndStepHandlers[BATTLE_ROUND_END_STEP_COUNT] = {
    Battle_RunRoundEndBegin,
    Battle_RoundEndStatuses,
    Battle_WaitVoiceSlots,
};

/* 0x801EACC8 */
/* D_801EACC8 */
PORT(const)
Callback g_BattleRoundEndBeginSubStepHandlers[BATTLE_ROUND_END_BEGIN_SUBSTEP_COUNT] = {
    Battle_RoundEndStartRound,
    Battle_RoundEndAdvance,
    Battle_WaitVoiceSlots,
};

/* 0x801EACD4 */
/* D_801EACD4 */
PORT(const)
Callback g_BattleResultStepHandlers[BATTLE_RESULT_STEP_COUNT] = {
    Battle_RunResultFormEnd, Battle_RunResultVictory,   Battle_RunResultDefeat,
    Battle_RunResultReload,  Battle_RunResultWriteBack,
};

/* 0x801EACE8 */
/* D_801EACE8 */
PORT(const)
Callback g_BattleResultFormEndSubStepHandlers[BATTLE_RESULT_FORM_END_SUBSTEP_COUNT] = {
    Battle_ResultFormEndBegin,
    Battle_ResultFormEndSpawn,
    Battle_LoadEndOverlay,
};

/* 0x801EACF4 */
/* D_801EACF4 */
PORT(const)
Callback g_BattleResultVictorySubStepHandlers[BATTLE_RESULT_VICTORY_SUBSTEP_COUNT] = {
    Battle_ResultVictoryStart,
    Battle_ResultVictoryWait,
    func_801EEC58,
};

/* 0x801EAD00 */
/* D_801EAD00 */
PORT(const)
Callback g_BattleResultDefeatSubStepHandlers[BATTLE_RESULT_DEFEAT_SUBSTEP_COUNT] = {
    Battle_ResultDefeatStart,
    Battle_ResultDefeatWait,
    func_801EEC04,
};

/* 0x801EAD0C */
/* D_801EAD0C */
PORT(const)
Callback g_BattleResultReloadSubStepHandlers[BATTLE_RESULT_RELOAD_SUBSTEP_COUNT] = {
    Battle_ResultFormEndBegin, Battle_ResultFormEndSpawn, Battle_ReloadPartySprites,
    Battle_ReloadAreaAudio,    Battle_WaitAreaReload,
};

/* 0x801EAD20 */
/* D_801EAD20 */
PORT(const)
Callback g_BattleResultWriteBackSubStepHandlers[BATTLE_RESULT_WRITE_BACK_SUBSTEP_COUNT] = {
    Battle_ReloadFieldText,
    Battle_ReloadMusicBank,
    Battle_WriteBackParty,
    Battle_ResultWaitWindow,
};

/* 0x801EAD30 */
/* clang-format off */
/* D_801EAD30 */
BattleFrameBevel g_BattleFrameBevels[BATTLE_BEVEL_COUNT / BATTLE_BEVEL_SIDE_COUNT][BATTLE_BEVEL_SIDE_COUNT] = {
    {{{2, 0}, {103, 0}, {0, 2}, {105, 2}}, {{1, 0}, {104, 0}, {3, 2}, {102, 2}}},
    {{{2, 0}, {74, 0}, {0, 2}, {76, 2}}, {{1, 0}, {75, 0}, {3, 2}, {73, 2}}},
    {{{2, 0}, {70, 0}, {0, 2}, {72, 2}}, {{1, 0}, {71, 0}, {3, 2}, {69, 2}}},
    {{{2, 0}, {102, 0}, {0, 2}, {104, 2}}, {{1, 0}, {103, 0}, {3, 2}, {101, 2}}},
    {{{2, 0}, {278, 0}, {0, 2}, {280, 2}}, {{1, 0}, {279, 0}, {3, 2}, {277, 2}}},
    {{{2, 0}, {38, 0}, {0, 2}, {40, 2}}, {{1, 0}, {39, 0}, {3, 2}, {37, 2}}},
    {{{2, 0}, {94, 0}, {0, 2}, {96, 2}}, {{1, 0}, {95, 0}, {3, 2}, {93, 2}}},
    {{{2, 0}, {188, 0}, {0, 2}, {190, 2}}, {{1, 0}, {189, 0}, {3, 2}, {187, 2}}},
    {{{2, 0}, {282, 0}, {0, 2}, {284, 2}}, {{1, 0}, {283, 0}, {3, 2}, {281, 2}}},
};
/* clang-format on */

/* 0x801EAE50 */
/* D_801EAE50 */
u16 g_BattleWindowSizes[BATTLE_WINDOW_SIZE_WORDS] = {
    0x0069, 0x000C, 0x0014, 0x0006, 0x0069, 0x000E, 0x0118, 0x000F, 0x0118, 0x00B4, 0x0028, 0x000F,
    0x0048, 0x000F, 0x0000, 0x0000, 0x004C, 0x0011, 0x0038, 0x0006, 0x0068, 0x000F, 0x0141, 0x00F1,
    0x0069, 0x0003, 0x0015, 0x0006, 0x0060, 0x0016, 0x00BE, 0x0016, 0x011C, 0x0016,
};

/* 0x801EAE94 */
/* D_801EAE94 */
Vec2U8 s_BattlePanelOffsets[BATTLE_PANEL_OFFSET_COUNT] = {
    {0x10, 0x10},
    {0x10, 0x00},
    {0x10, 0x20},
    {0x00, 0x10},
    {0x20, 0x10},
    {0x00, 0x00},
    {0x20, 0x00},
    {0x00, 0x00},
};

/* D_801EAEA4 */
s8 g_BattlePanelScrollOffsetsX[BATTLE_PANEL_SCROLL_OFFSET_BYTES] = {
    0x15, 0x12, -0x60, 0x3A, 0x5D, 0x00, -0x45, 0x00, 0x19, 0x01, 0x00, 0x00,
};

/* 0x801EAEB0 */
/* D_801EAEB0 */
volatile u32 g_BattleCommandLabels[BATTLE_COMMAND_LABEL_COUNT * 2] = {
    0x006B7441, 0x00000000, 0x006C6241, 0x00000000, 0x00657355, 0x00000000, 0x00617845,
    0x00000000, 0x00666544, 0x00000000, 0x00676843, 0x00000000, 0x00637345, 0x00000000,
};

/* 0x801EAEE8 */
/* D_801EAEE8 */
BattlePanelFrame g_BattleCommandFrames[BATTLE_COMMAND_LABEL_COUNT] = {
    {108, 122, {0x97, 0x00, 0x76, 0x00}},
    {140, 62,  {0x9F, 0x00, 0x54, 0x00}},
    {140, 142, {0x9F, 0x00, 0x8B, 0x00}},
    {88,  101, {0x85, 0x00, 0x6F, 0x00}},
    {191, 101, {0xBA, 0x00, 0x6F, 0x00}},
    {88,  70,  {0x82, 0x00, 0x52, 0x00}},
    {191, 70,  {0xBC, 0x00, 0x52, 0x00}},
};

/* 0x801EAF20 */
static u8 s_gap_801EAF20[BATTLE_PANEL_HEADER_GAP_BYTES] = {
    0x0B, 0x03, 0x09, 0x00, 0x06, 0x01, 0x05, 0x00, 0x70, 0x41, 0x12, 0x00,
};

/* 0x801EAF2C */
/* D_801EAF2C */
volatile u8 g_BattleCornerTileUVs[BATTLE_CORNER_TILE_UV_BYTES] = {
    0x34, 0xF4, 0x04, 0x04, 0x37, 0xF4, 0xFC, 0x04, 0x34, 0xF7, 0x04, 0xFC, 0x37, 0xF7, 0xFC, 0xFC,
};

/* 0x801EAF3C */
/* D_801EAF3C */
u16 g_BattleTurnPriorityMultipliers[BATTLE_TURN_PRIORITY_TIER_COUNT] = {
    0x0064, 0x007D, 0x0096, 0x00C8, 0x00FA, 0x0000,
};

/* 0x801EAF48 */
/* D_801EAF48 */
volatile s8 g_BattleEnemyAgilityRolls[BATTLE_AGILITY_TIER_COUNT][BATTLE_AGILITY_ROLL_COUNT] = {
    {4,  2, 2, 2, 0, 0, 0, 0, 0, 0, -1, -1, -1, -2, -2, -4 },
    {6,  3, 3, 3, 0, 0, 0, 0, 0, 0, -2, -2, -2, -3, -3, -6 },
    {8,  4, 4, 4, 0, 0, 0, 0, 0, 0, -3, -3, -3, -4, -4, -8 },
    {10, 5, 5, 5, 0, 0, 0, 0, 0, 0, -4, -4, -4, -5, -5, -10},
};

/* 0x801EAF88 */
/* D_801EAF88 */
volatile u8 g_BattleLevelThresholds[BATTLE_SIDE_COUNT * BATTLE_LEVEL_THRESHOLD_COUNT] = {
    0x10, 0x24, 0x40, 0x63, 0x63, 0x63, 0x08, 0x10, 0x20, 0x30, 0x63, 0x63,
};

/* 0x801EAF94 */
/* D_801EAF94 */
u8 s_BattleDamageBandDivisors[BATTLE_DAMAGE_BAND_DIVISOR_BYTES] = {
    0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x12, 0x14, 0x00, 0x00, 0x00,
};

/* 0x801EAFA0 */
/* D_801EAFA0 */
s32 g_BattleDamageMultipliers[BATTLE_DAMAGE_MULTIPLIER_COUNT] = {
    218, 230, 243, 256, 269, 282, 294, 307,
};

/* 0x801EAFC0 */
/* D_801EAFC0 */
s16 g_BattleResistanceRates[BATTLE_RESISTANCE_RATE_COUNT] = {
    300, 200, 200, 150, 125, 100, 50, 0,
};

/* 0x801EAFD0 */
/* D_801EAFD0 */
u16 g_BattleEffectSEIds[BATTLE_EFFECT_SE_COUNT] = {
    0x0300, 0x0400, 0x0500, 0x0301, 0x0401, 0x0501, 0x0302, 0x0402, 0x0502,
    0x0303, 0x0403, 0x0503, 0x0304, 0x0404, 0x0504, 0x0305, 0x0405, 0x0505,
};

/* 0x801EAFF4 */
/* D_801EAFF4 */
u8 s_BattleStatusRecoveryPenalties[BATTLE_STATUS_RECOVERY_PENALTY_COUNT] = {
    0xC8, 0x96, 0x64, 0x4B, 0x32, 0x19, 0x00, 0x00,
};

/* 0x801EAFFC */
/* D_801EAFFC */
u8 s_BattleStatusRecoveryChances[BATTLE_STATUS_RECOVERY_CHANCE_COUNT] = {
    0x19,
    0x32,
    0x4B,
    0x00,
};

/* 0x801EB000 */
/* D_801EB000 */
u8 s_BattleActionNames[BATTLE_ACTION_NAME_COUNT][BATTLE_ACTION_NAME_LENGTH] = {
    "Attack",
    T_SP T_NUM "\x1B" T_NUM "\x1C",
    "Examine",
    T_SP T_NUM "\x1F" T_NUM "\x20",
    "Defend",
    "Charge",
    "Reprisal",
    "Critical",
    "Lucky" T_SP "Strike",
    "Instant" T_SP "Kill",
    "Escape",
    "Counter",
};

/* 0x801EB09C */
/* D_801EB09C */
volatile u16 g_BattleEventMessageIds[BATTLE_EVENT_SCRIPT_COUNT][BATTLE_EVENT_MESSAGE_ID_COUNT] = {
    {0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E, 0x001F, 0x0020, 0x0021, 0x0022},
};

/* 0x801EB0B0 */
/* D_801EB0B0 */
Offset2S8 g_BattlePanelOffsets[COMBATANT_COUNT][BATTLE_SCROLL_DIR_COUNT] = {
    {{4, -16},  {-4, -16}, {-4, -16}, {4, -16} },
    {{0, -16},  {0, -16},  {0, -12},  {0, -12} },
    {{0, -25},  {0, -25},  {0, -25},  {0, -25} },
    {{0, -16},  {0, -16},  {4, -16},  {-4, -16}},
    {{0, -30},  {0, -30},  {0, -30},  {0, -30} },
    {{4, -16},  {-4, -16}, {4, -16},  {-4, -16}},
    {{4, -6},   {0, -6},   {0, -6},   {0, -6}  },
    {{-8, -20}, {8, -20},  {-2, -12}, {2, -12} },
    {{4, -22},  {-4, -22}, {0, -22},  {0, -22} },
    {{4, -16},  {0, -16},  {0, -16},  {0, -16} },
    {{0, -18},  {0, -18},  {0, -18},  {0, -18} },
};

/* 0x801EB108 */
/* D_801EB108 */
u8 s_BattlePanelYOffsets[BATTLE_PANEL_Y_OFFSET_COUNT] = {
    0x18, 0x18, 0x20, 0x1C, 0x34, 0x34, 0x1C, 0x1C, 0x2E, 0x2E,
    0x26, 0x26, 0x14, 0x14, 0x28, 0x20, 0x28, 0x26, 0x00, 0x00,
};

/* 0x801EB11C */
static u8 s_gap_801EB11C[BATTLE_ALIGN_PAD_BYTES] = {0};

/* 0x801EB120 */
/* D_801EB120 */
PORT(const)
Callback g_BattlePartyModeHandlers[BATTLE_PARTY_MODE_COUNT] = {
    Battle_PartyModeInit,         Battle_PartyDoNothing,   Battle_PartyStartStance, Battle_PartyRunIdle,
    Battle_PartyRunCharacterStep, Battle_PartyRunTaskStep, Battle_PartyRunHit,      Battle_PartyRunCast,
    Battle_PartyRunAction,        Battle_PartyModeIdle,    Battle_PartyRunMode10,   Battle_PartyReact,
    Battle_PartyRunItem,
};

/* D_801EB154 */
PORT(const)
Callback g_BattlePartyMode3StepHandlers[BATTLE_PARTY_IDLE_STEP_COUNT] = {
    Battle_PartyStartTargetFlash,
    Battle_PartyRunTargetFlash,
};

/* 0x801EB15C */
/* D_801EB15C */
PORT(const)
Callback g_BattlePartyCharacterStepHandlers[BATTLE_PARTY_CHARACTER_STEP_COUNT] = {
    Battle_PartyStartCharacterAnim, Battle_PartyStartCharacterAnim, Battle_PartyStartCharacterAnim,
    Battle_PartyStartCharacterAnim, Battle_PartyStartCharacterAnim, Battle_PartyStartCharacterAnim,
    Battle_PartyStartCharacterAnim, Battle_PartyStartCharacterAnim, Battle_PartyStartCharacterAnim,
    Battle_PartyStartCharacterAnim, Battle_PartyStartCharacterAnim,
};

/* 0x801EB188 */
/* D_801EB188 */
PORT(const)
Callback g_BattlePartyDragonFormCharacterHandlers[BATTLE_PARTY_DRAGON_FORM_CHAR_COUNT] = {
    Battle_PartyRunDragonFormStep,
};

/* 0x801EB18C */
/* D_801EB18C */
u8 s_BattleCharacterSprites[BATTLE_CHARACTER_SPRITE_COUNT] = {
    0x0D, 0x26, 0x19, 0x0A, 0x0A, 0x04, 0x23, 0x12, 0x0B, 0x0A, 0x20, 0x00, 0x21, 0x16,
    0x10, 0x13, 0x12, 0x16, 0x21, 0x12, 0x12, 0x21, 0x00, 0x08, 0x10, 0x13, 0x11, 0x0D,
    0x0D, 0x11, 0x11, 0x00, 0x00, 0x0F, 0x0F, 0x0C, 0x0C, 0x00, 0x00, 0x00,
};

/* 0x801EB1B4 */
/* D_801EB1B4 */
PORT(const)
Callback g_BattleTaskStepHandlers[BATTLE_TASK_STEP_COUNT] = {
    Battle_PartyPlayStrikeSEAfterAnim,
    Battle_PartyEndStrike,
};

/* 0x801EB1BC */
/* D_801EB1BC */
PORT(const)
Callback g_BattlePartyHitStepHandlers[BATTLE_PARTY_HIT_STEP_COUNT] = {
    Battle_PartyEnterHitStep, Battle_PartyRunDamage,   Battle_PartyEnterHitStep,
    Battle_PartyRunRecoil,    Battle_PartyRunKnockout, Battle_PartyRunHPChange,
};

/* 0x801EB1D4 */
/* D_801EB1D4 */
PORT(const)
Callback g_BattlePartyDamageStepHandlers[BATTLE_PARTY_DAMAGE_STEP_COUNT] = {
    Battle_PartyDamageStart,
    Battle_PartyWaitHitAnim,
    Battle_PartyDamageEnd,
};

/* 0x801EB1E0 */
/* D_801EB1E0 */
PORT(const)
Callback g_BattlePartyRecoilStepHandlers[BATTLE_PARTY_RECOIL_STEP_COUNT] = {
    Battle_PartyRecoilStart,    Battle_PartyRecoilSlide, Battle_PartyRecoilApply,
    Battle_PartyRecoilWaitAnim, Battle_PartyDamageEnd,
};

/* 0x801EB1F4 */
/* D_801EB1F4 */
PORT(const)
Callback g_BattlePartyKnockoutStepHandlers[BATTLE_PARTY_KNOCKOUT_STEP_COUNT] = {
    Battle_PartyKnockoutStart,     Battle_PartySurviveWithOneHP, Battle_PartyEnterMode3,
    Battle_PartyKnockoutBreakGear, Battle_PartyRunKnockoutPhase, Battle_PartyKnockoutBreakGear,
    Battle_PartyKnockoutBreakGear,
};

/* 0x801EB210 */
/* D_801EB210 */
PORT(const)
Callback g_BattlePartyKnockoutPhaseHandlers[BATTLE_PARTY_KNOCKOUT_PHASE_COUNT] = {
    Battle_PartyKnockoutFormEnd,
    Battle_PartyKnockoutRelease,
};

/* 0x801EB218 */
/* D_801EB218 */
PORT(const)
Callback g_BattlePartyHPChangeStepHandlers[BATTLE_PARTY_HP_CHANGE_STEP_COUNT] = {
    Battle_PartyApplyHPChange,
    Battle_PartyWaitHitAnim,
    Battle_PartyEndHPChange,
};

/* 0x801EB224 */
/* D_801EB224 */
PORT(const)
Callback g_BattlePartyCastStepHandlers[BATTLE_PARTY_CAST_STEP_COUNT] = {
    Battle_PartyStartCast,
    Battle_PartyPlayCastSE,
    Battle_PartyAdvanceMode,
};

/* 0x801EB230 */
/* D_801EB230 */
u8 g_BattleCharacterStepIds[BATTLE_CHARACTER_STEP_COUNT] = {
    0x09, 0x19, 0x11, 0x0B, 0x18, 0x01, 0x30, 0x03, 0x25, 0x00, 0x21, 0x00,
};

/* D_801EB23C */
u8 g_BattleDragonFormStepIds[BATTLE_DRAGON_FORM_STEP_COUNT] = {
    0x21, 0x16, 0x14, 0x1F, 0x03, 0x16, 0x21, 0x03, 0x03, 0x21, 0x00, 0x16, 0x14, 0x1F,
    0x0D, 0x17, 0x17, 0x11, 0x11, 0x00, 0x00, 0x30, 0x30, 0x12, 0x12, 0x00, 0x00, 0x00,
};

/* 0x801EB258 */
/* D_801EB258 */
PORT(const)
Callback g_BattlePartyActionStepHandlers[BATTLE_PARTY_ACTION_STEP_COUNT] = {
    Battle_PartyWaitAnimNextStep, Battle_PartyPayCommandAP, Battle_PartyActionIdle,
    Battle_PartyStepAnim,         Battle_PartySetBlocked,
};

/* 0x801EB26C */
/* D_801EB26C */
PORT(const)
Callback g_BattlePartyMode10StepHandlers[BATTLE_PARTY_MODE10_STEP_COUNT] = {
    Battle_PartySpawnBattlerEffect,
    Battle_PartyEnterMode2,
};

/* 0x801EB274 */
/* D_801EB274 */
PORT(const)
Callback g_BattlePartyItemStepHandlers[BATTLE_PARTY_ITEM_STEP_COUNT] = {
    Battle_PartyStartItemAnim,
    Battle_PartyEnterAction,
};

/* 0x801EB27C */
/* D_801EB27C */
PORT(const)
Callback g_BattlePartyDragonFormStepHandlers[BATTLE_PARTY_DRAGON_FORM_STEP_COUNT] = {
    Battle_PartyStartFormEffect,
    Battle_PartyPlayStrikeSE,
    Battle_PartyEndFormEffect,
};

/* 0x801EB288 */
u8 g_BattleDesertScript[BATTLE_DESERT_SCRIPT_BYTES] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01, 0x00, 0x00,
};

/* 0x801EB294 */
/* D_801EB294 */
PORT(const)
Callback g_BattleUpdateEnemiesHandlers[BATTLE_UPDATE_ENEMIES_COUNT] = {
    Battle_DispatchEnemyMode,
};

/* 0x801EB298 */
/* D_801EB298 */
PORT(const)
Callback g_BattleEnemyAIHandlers[BATTLE_ENEMY_AI_HANDLER_COUNT] = {
    0,
    func_800C1804,
    func_800C1AA8,
    func_800C1860,
    func_800C1820,
    func_800C190C,
    func_800C1820,
    func_800C1B40,
    func_800C1804,
    func_800C1CD8,
    func_800C1DC4,
    func_800C1EB0,
    func_800C1804,
    func_800C181C,
    func_800C1A34,
    func_800C1804,
    func_800C1804,
    func_800C1CC4,
    func_800C1804,
    func_800C19B4,
    func_800C19BC,
    func_800C184C,
    func_800C19E8,
    func_800C1B84,
    func_800C181C,
    func_800C19E4,
    func_800C1CD8,
    func_800C1804,
    func_800C1804,
    func_800C1804,
    func_800C1850,
    func_800C1B6C,
    func_800C1D88,
    func_800C1804,
    func_800C1804,
    func_800C1804,
    func_800C18F0,
    func_800C1804,
    func_800C1804,
    func_800C1804,
    func_800C181C,
    func_800C181C,
    func_800C1950,
    func_800C1810,
    func_800C1804,
    func_800C1804,
    func_800C1C58,
    func_800C1804,
    func_800C1DB0,
    func_800C1804,
    func_800C1C98,
    func_800C193C,
    func_800C1804,
    func_800C18F0,
    func_800C1A54,
    func_800C18F0,
    func_800C18FC,
    func_800C1810,
    func_800C1814,
    func_800C1810,
    func_800C18FC,
    func_800C1838,
    func_800C1864,
};

/* 0x801EB394 */
/* D_801EB394 */
BattlePartialTargetWeights s_BattlePartialPartyTargetWeights[BATTLE_PARTIAL_FORMATION_COUNT] = {
    {{0x09, 0x07}},
    {{0x0C, 0x04}},
    {{0x08, 0x08}},
};

/* 0x801EB39C */
/* D_801EB39C */
u8 s_BattleFullPartyTargetWeights[BATTLE_FULL_FORMATION_COUNT][BATTLE_PARTY_CHARACTERS_COUNT] = {
    {0x06, 0x06, 0x04},
    {0x0A, 0x03, 0x03},
    {0x06, 0x05, 0x05},
    {0x08, 0x05, 0x03},
    {0x06, 0x06, 0x04},
    {0x08, 0x05, 0x03},
};

/* 0x801EB3B0 */
/* D_801EB3B0 */
PORT(const)
Callback g_BattleEnemyModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Battle_EnemyModeInit,        Battle_EnemyRunEntrance,   Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact,
};

/* 0x801EB3E0 */
static u8 s_gap_801EB3E0[BATTLE_ALIGN_PAD_BYTES] = {0};

/* 0x801EB3E4 */
/* D_801EB3E4 */
PORT(const)
Callback g_BattleEnemyEntranceStepHandlers[BATTLE_ENEMY_ENTRANCE_STEP_COUNT] = {
    Battle_EnemyRunAppear,
    Battle_EnemyRunEntryStep,
};

/* 0x801EB3EC */
/* D_801EB3EC */
PORT(const)
Callback g_BattleEnemyAppearStepHandlers[BATTLE_ENEMY_APPEAR_STEP_COUNT] = {
    Battle_EnemyStartAppear,
    Battle_EnemyGrowIn,
};

/* 0x801EB3F4 */
/* D_801EB3F4 */
PORT(const)
Callback g_BattleEnemyEntryMoveStepHandlers[BATTLE_ENEMY_ENTRY_MOVE_STEP_COUNT] = {
    Battle_EnemyStartEntryMove,
    Battle_EnemyRunEntryMove,
};

/* 0x801EB3FC */
/* D_801EB3FC */
PORT(const)
Callback g_BattleEnemyMode3StepHandlers[BATTLE_ENEMY_IDLE_STEP_COUNT] = {
    Battle_EnemyStartTargetFlash,
    Battle_EnemyRunTargetFlash,
};

/* 0x801EB404 */
/* D_801EB404 */
PORT(const)
Callback g_BattleEnemyStrikeStepHandlers[BATTLE_ENEMY_STRIKE_STEP_COUNT] = {
    Battle_EnemyPlayStrikeSEAfterAnim,
    Battle_EnemyEndStrike,
};

/* 0x801EB40C */
/* D_801EB40C */
PORT(const)
Callback g_BattleEnemyHitStepHandlers[BATTLE_ENEMY_HIT_STEP_COUNT] = {
    Battle_EnemyEnterStep1,   Battle_EnemyUpdateDamage, Battle_EnemyEnterStep1,
    Battle_EnemyUpdateRecoil, Battle_EnemyRunDefeat,    Battle_EnemyRunHPChange,
};

/* 0x801EB424 */
/* D_801EB424 */
PORT(const)
Callback g_BattleEnemyDamageStepHandlers[BATTLE_ENEMY_DAMAGE_STEP_COUNT] = {
    Battle_EnemyDamageStart,
    Battle_EnemyNextSubStepAfterAnim,
    Battle_EnemyDamageEnd,
};

/* 0x801EB430 */
/* D_801EB430 */
PORT(const)
Callback g_BattleEnemyRecoilStepHandlers[BATTLE_ENEMY_RECOIL_STEP_COUNT] = {
    Battle_EnemyRecoilStart,    Battle_EnemyRecoilSlide, Battle_EnemyRecoilApply,
    Battle_EnemyRecoilWaitAnim, Battle_EnemyDamageEnd,
};

/* 0x801EB444 */
/* D_801EB444 */
PORT(const)
Callback g_BattleEnemyDefeatStepHandlers[BATTLE_ENEMY_DEFEAT_STEP_COUNT] = {
    Battle_EnemyStartDefeatEffect,
    Battle_EnemyGrowDefeat,
    Battle_EnemyFlashDefeat,
    Battle_EnemyShrinkDefeat,
};

/* 0x801EB454 */
/* D_801EB454 */
PORT(const)
Callback g_BattleEnemyHPChangeStepHandlers[BATTLE_ENEMY_HP_CHANGE_STEP_COUNT] = {
    Battle_EnemyApplyHPChange,
    Battle_EnemyNextSubStepAfterAnim,
    Battle_EnemyEndHPChange,
};

/* 0x801EB460 */
/* D_801EB460 */
PORT(const)
Callback g_BattleEnemyCastStepHandlers[BATTLE_ENEMY_CAST_STEP_COUNT] = {
    Battle_EnemyStartCast,
    Battle_EnemyPlayCastSE,
    Battle_EnemyAdvanceMode,
};

/* 0x801EB46C */
/* D_801EB46C */
PORT(const)
Callback g_BattleEnemyActionStepHandlers[BATTLE_ENEMY_ACTION_STEP_COUNT] = {
    Battle_EnemyWaitAnimNextStep,
    Battle_EnemyPayCommandAP,
    Battle_EnemyWaitAction,
};

/* 0x801EB478 */
/* D_801EB478 */
PORT(const)
Callback g_BattleEnemyEscapeStepHandlers[BATTLE_ENEMY_ESCAPE_STEP_COUNT] = {
    Battle_EnemyStartEscape,
    Battle_EnemyRunEscape,
    Battle_EnemyEndEscape,
};

/* 0x801EB484 */
static u8 s_gap_801EB484[BATTLE_ENEMY_STEP_GAP_BYTES] = {
    0x00, 0x00, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* 0x801EB494 */
/* D_801EB494 */
u8 s_BattleBattlerStepIds[BATTLE_BATTLER_STEP_COUNT] = {
    0xFF, 0xFF, 0xFF, 0x05, 0x04, 0xFF, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

/* D_801EB4A4 */
u8 g_BattlePoseActorCluts[BATTLE_POSE_ACTOR_CLUT_COUNT] = {
    0x00, 0x01, 0x01, 0x02, 0x03, 0x04, 0x05, 0x05, 0x02, 0x00, 0x00, 0x00,
};

/* D_801EB4B0 */
u8 g_BattlePoseActorScripts[BATTLE_POSE_ACTOR_SCRIPT_COUNT] = {
    0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x07, 0x08, 0x08,
};

/* D_801EB4C0 */
u8 g_BattlePartyGaugePanelX[BATTLE_PARTY_GAUGE_PANEL_COUNT] = {0x70, 0x41, 0x12, 0x00};

/* 0x801EB4C4 */
#define BATTLE_SAVED_FORM_PAD_BYTES 4
static u8 s_gap_801EB4C4[BATTLE_SAVED_FORM_PAD_BYTES] = {0};

/* D_801EB4C8 */
u16 g_BattleSavedFormAP = 0;

/* D_801EB4CC */
u16 g_BattleSavedFormStatus ALIGNED(4) = 0;

/* D_801EB4D0 */
s32 g_BattleSavedFormDamageFlags = 0;

/* D_801EB4D4 */
u32 g_BattleSavedFormActionFlags = 0;

/* 0x801EB4D8 */
/* D_801EB4D8 */
BattleTurn* g_BattleActorTurn = 0;

/* 0x801EB4DC */
/* D_801EB4DC */
BattleEventSlot* g_BattleCurrentEvent = 0;

/* 0x801EB4E0 */
/* D_801EB4E0 */
PartyMember* g_BattleEffectBattler = 0;

/* 0x801EB4E4 */
static u8     s_gap_801EB4E4[BATTLE_ALIGN_PAD_BYTES] = {0};
/* D_801EB4E8 */
EnemyBattler* g_BattleCurrentEnemy                   = 0;
static u8     s_gap_801EB4EC[BATTLE_ALIGN_PAD_BYTES] = {0};

/* D_801EB4F0 */
BattleEventSlot g_BattleEventSlots[BATTLE_EVENT_SLOT_COUNT] = {0};

/* 0x801EB550 */
/* D_801EB550 */
BattleRank g_BattleTurnRanks[BATTLE_TURN_RANK_MAX] = {0};

/* 0x801EB5A8 */
/* D_801EB5A8 */
u8 g_BattleEnemyMessageCount = 0;

/* 0x801EB5AC */
static u8 s_gap_801EB5AC[BATTLE_ALIGN_PAD_BYTES] = {0};

/* D_801EB5B0 */
BattleMessageSlot g_BattleMessages[BATTLE_MESSAGE_QUEUE_COUNT] = {0};

/* 0x801EB630 */
/* D_801EB630 */
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT] = {0};

/* 0x801EBEF0 */
static u8 s_gap_801EBEF0[BATTLE_STAT_TEMPLATE_GAP_BYTES] = {0};

/* 0x801EBF04 */
/* D_801EBF04 */
u8 g_BattleMessageReadIndex = 0;

/* 0x801EBF08 */
/* D_801EBF08 */
PartyMember* g_BattleMessageSlot = 0;

/* 0x801EBF0C */
static u8 s_gap_801EBF0C[BATTLE_MESSAGE_SLOT_GAP_BYTES] = {0};

/* 0x801EBF20 */
/* D_801EBF20 */
/* The party battler rows Battle_StartFormRestore copies into g_Game.members; Battle_IsDragonFormQueued and Battle_ResultFormEndSpawn read
 * their header.flags and turn.action_flags. */
/* D_801EBF20 */
PartyMember s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT] = {0};

/* 0x801EC2E0 */
/* D_801EC2E0 */
BattleEffect* volatile g_BattleActiveEffect          = NULL;
/* D_801EC2E4 */
u8        g_BattleMessageActive                      = 0;
/* D_801EC2E8 */
Stats     g_BattleCalcStats[BATTLE_CALC_STATS_SLOTS] = {0};
/* D_801EC328 */
u8        g_BattleMessageWriteIndex                  = 0;
static u8 s_gap_801EC32C[BATTLE_ALIGN_PAD_BYTES]     = {0};

/* 0x801EC330 */
/* D_801EC330 */
BattleEffect g_BattleEffects[BATTLE_EFFECT_COUNT] = {0};

/* 0x801ED9B0 */
/* D_801ED9B0 */
PanelOwner g_BattleEnemyMessages[BATTLE_ENEMY_MESSAGE_MAX] = {0};
