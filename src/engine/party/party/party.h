#ifndef OVERLAY_PARTY_PARTY_H
#define OVERLAY_PARTY_PARTY_H

#include "types.h"

/* Arms the current actor for a semi-transparent fade-in from black (paired with Area_StepFadeIn). */
#define ACTOR_BEGIN_FADE_IN()            \
    Actor_SetSemiTransparent();          \
    SELF(Actor)->tint.delta.r   = -0x80; \
    SELF(Actor)->tint.delta.g   = -0x80; \
    SELF(Actor)->tint.delta.b   = -0x80; \
    SELF(Actor)->tint.rgb.flags = 1

/* func_801BDB7C */
u8          Party_CountOrder(u8 order);
/* The executable's character, item and party functions, in address order. */
/* func_8015C100 */
extern void Party_BattlersHide(void);
/* func_801664A0 */
u8          Party_CountAbilities(u8 character_index, u8 ability_type, u8 mode);
/* func_8016663C */
bool        Party_SpendZenny(u32 amount, s32 unused);
/* func_8016666C */
s32         Party_AddZenny(s32 amount, s32 skip_earned);
/* func_801C1254 */
void        Party_MemberLoadSprite(s32 character_id, s32 party_slot);
/* func_801C1400 */
void        Party_BattlersBuild(u32 order);
/* Party_LoadPalettes */
/* func_801C1630 */
void        Party_LoadPalettes(void);
/* func_801C187C */
s32         Party_MemberJoin(s32 char_id);
/* Party_MemberRemove */
/* func_801C1ABC */
void        Party_MemberRemove(s32 character_id);
/* Party_TickConfusion */
/* func_801C3598 */
void        Party_TickConfusion(void);
/* func_80166AE4: type table for (source slot, group, table type) */
u8*         Party_GetAbilities(u32 formation_index, u32 ability_type, u32 mode);
/* func_80166CEC */
void        Party_BattlersClearState(s32 character_index);

void Party_BattlersShow(void);
void Party_BattlersReset(void);
void Party_BattlersClearActive(void);
/* func_801B55C0 */
bool Party_CanSwitchLeader(void);
void Party_MemberSwap(u32 slot_a, u32 slot_b, u32 skip_state);
void Party_BattlersSwapRows(s32 slot_a, s32 slot_b, s32 skip_state);
/* func_801B00F8 */
void Party_UpdateLeader(void);
/* func_801B69C0 */
void Party_UpdateMoveStep(void);
/* func_801B6A04 */
void Party_ScriptWalkUpdate(void);
/* func_801B6AB0 */
void Party_ScriptWalkAlign(void);
/* func_801B6BC8 */
void Party_ScriptWalkRead(void);
/* func_801B6F1C */
void Party_ScriptWalkMove(void);
/* func_801B6FDC */
void Party_ScriptWalkWaitMessage(void);
/* func_801B7024 */
void Party_ScriptWalkFadeOut(void);
/* func_801B707C */
void Party_ScriptWalkFadeIn(void);
/* func_801B70D4 */
void Party_AttachRun(void);
/* func_801B726C */
void Party_FadeInUpdate(void);
/* func_801B72B0 */
void Party_FadeInStart(void);
/* func_801B7344 */
void Party_FadeInWait(void);
/* func_801B73B0 */
void Party_JumpUpdate(void);
/* func_801B73F4 */
void Party_JumpStart(void);
/* func_801B744C */
void Party_JumpLaunch(void);
/* func_801B7658 */
void Party_JumpTravel(void);
/* func_801B76F4 */
void Party_JumpFall(void);
/* func_801B781C */
void Party_JumpLand(void);
/* func_801B78B4 */
void Party_LadderTransitUpdate(void);
/* func_801B790C */
void Party_LadderUpRun(void);
/* func_801B7950 */
void Party_LadderUpGrab(void);
/* func_801B7988 */
void Party_LadderUpLeave(void);
/* func_801B79F8 */
void Party_LadderUpEnter(void);
/* func_801B7B54 */
void Party_LadderUpClimb(void);
/* func_801B7C10 */
void Party_LadderUpDismount(void);
/* func_801B7C58 */
void Party_LadderUpExitBegin(void);
/* func_801B7CA0 */
void Party_LadderUpExit(void);
/* func_801B7D00 */
void Party_LadderDownUpdate(void);
/* func_801B7D44 */
void Party_LadderDownApproachBegin(void);
/* func_801B7D84 */
void Party_LadderDownApproach(void);
/* func_801B7DC0 */
void Party_LadderDownTurn(void);
/* func_801B7DFC */
void Party_LadderDownTurnWait(void);
/* func_801B7E38 */
void Party_LadderDownLower(void);
/* func_801B7E74 */
void Party_LadderDownLeave(void);
/* func_801B7EF0 */
void Party_LadderDownEnter(void);
/* func_801B7FE0 */
void Party_LadderDownDescend(void);
/* func_801B80B4 */
void Party_LadderDownDismount(void);
/* func_801B81EC */
void Party_LadderWaitFadeIn(void);
/* func_801B8234 */
void Party_WalkTransitUpdate(void);
/* func_801B828C */
void Party_WalkExitBegin(void);
/* func_801B830C */
void Party_WalkExit(void);
/* func_801B8394 */
void Party_WalkEnterBegin(void);
/* func_801B8578 */
void Party_WalkEnterFadeWait(void);
/* func_801B85C0 */
void Party_WalkEnter(void);
/* func_801B870C */
void Party_CellWalkUpdate(void);
/* func_801B876C */
void Party_CellWalkStart(void);
/* func_801B87B8 */
void Party_CellWalkMove(void);
/* func_801B9048 */
void Party_FallThroughUpdate(void);
/* func_801B90A0 */
void Party_FallThroughStart(void);
/* func_801B9100 */
void Party_FallThroughSpin(void);
/* func_801B91CC */
void Party_FloorDamageRun(void);
/* func_801B9210 */
void Party_FloorDamageStart(void);
/* func_801B9478 */
void Party_FloorDamageBlink(void);
/* func_801BBE48 */
void Party_UpdateFollower(void);
/* func_801C2AAC */
s32  Party_StartCellWalk(void);
/* func_801C2B4C */
s32  Party_StartFallThrough(void);
/* func_801C2E34 */
void Party_FloorDamageApply(u8 damage_index);
/* func_801C308C */
void Party_FlashDamage(s32 color_index);

void Party_RunFrame(void);
s32  Party_MemberAdd(u8 character_id);

/* step values of g_PartyCellWalkStepHandlers: one per handler. */
typedef enum PartyCellWalkStep {
    PARTY_CELL_WALK_STEP_START = 0,
    PARTY_CELL_WALK_STEP_MOVE  = 1,
} PartyCellWalkStep;

/* step values of g_PartyFadeInStepHandlers: one per handler. */
typedef enum PartyFadeInStep {
    PARTY_FADE_IN_STEP_START = 0,
    PARTY_FADE_IN_STEP_WAIT  = 1,
} PartyFadeInStep;

/* step values of g_PartyFallThroughStepHandlers: one per handler. */
typedef enum PartyFallThroughStep {
    PARTY_FALL_THROUGH_STEP_START = 0,
    PARTY_FALL_THROUGH_STEP_SPIN  = 1,
} PartyFallThroughStep;

/* step values of g_PartyFloorDamageStepHandlers: one per handler. */
typedef enum PartyFloorDamageStep {
    PARTY_FLOOR_DAMAGE_STEP_START = 0,
    PARTY_FLOOR_DAMAGE_STEP_BLINK = 1,
} PartyFloorDamageStep;

/* step values of g_PartyFollowerStepHandlers: one per handler. */
typedef enum PartyFollowerStep {
    PARTY_FOLLOWER_STEP_WALK             = 0,
    PARTY_FOLLOWER_STEP_IDLE_ACTOR_TIMER = 1,
} PartyFollowerStep;

/* step values of g_PartyLadderDownStepHandlers: one per handler. */
typedef enum PartyLadderDownStep {
    PARTY_LADDER_DOWN_STEP_APPROACH_BEGIN = 0,
    PARTY_LADDER_DOWN_STEP_APPROACH       = 1,
    PARTY_LADDER_DOWN_STEP_TURN           = 2,
    PARTY_LADDER_DOWN_STEP_TURN_WAIT      = 3,
    PARTY_LADDER_DOWN_STEP_LOWER          = 4,
    PARTY_LADDER_DOWN_STEP_LEAVE          = 5,
    PARTY_LADDER_DOWN_STEP_ENTER          = 6,
    PARTY_LADDER_DOWN_STEP_WAIT_FADE_IN   = 7,
    PARTY_LADDER_DOWN_STEP_DESCEND        = 8,
    PARTY_LADDER_DOWN_STEP_DISMOUNT       = 9,
} PartyLadderDownStep;

/* step values of g_PartyLadderUpStepHandlers: one per handler. */
typedef enum PartyLadderUpStep {
    PARTY_LADDER_UP_STEP_GRAB         = 0,
    PARTY_LADDER_UP_STEP_LEAVE        = 1,
    PARTY_LADDER_UP_STEP_ENTER        = 2,
    PARTY_LADDER_UP_STEP_WAIT_FADE_IN = 3,
    PARTY_LADDER_UP_STEP_CLIMB        = 4,
    PARTY_LADDER_UP_STEP_DISMOUNT     = 5,
    PARTY_LADDER_UP_STEP_EXIT_BEGIN   = 6,
    PARTY_LADDER_UP_STEP_EXIT         = 7,
} PartyLadderUpStep;

/* step values of g_PartyScriptWalkStepHandlers: one per handler. */
typedef enum PartyScriptWalkStep {
    PARTY_SCRIPT_WALK_STEP_ALIGN        = 0,
    PARTY_SCRIPT_WALK_STEP_READ         = 1,
    PARTY_SCRIPT_WALK_STEP_MOVE         = 2,
    PARTY_SCRIPT_WALK_STEP_WAIT_MESSAGE = 3,
    PARTY_SCRIPT_WALK_STEP_FADE_OUT     = 4,
    PARTY_SCRIPT_WALK_STEP_FADE_IN      = 5,
} PartyScriptWalkStep;

/* step values of g_PartyWalkTransitStepHandlers: one per handler. */
typedef enum PartyWalkTransitStep {
    PARTY_WALK_TRANSIT_STEP_EXIT_BEGIN      = 0,
    PARTY_WALK_TRANSIT_STEP_EXIT            = 1,
    PARTY_WALK_TRANSIT_STEP_ENTER_BEGIN     = 2,
    PARTY_WALK_TRANSIT_STEP_ENTER_FADE_WAIT = 3,
    PARTY_WALK_TRANSIT_STEP_ENTER           = 4,
} PartyWalkTransitStep;

#endif
