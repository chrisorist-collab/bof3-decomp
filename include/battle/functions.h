#ifndef BATTLE_FUNCTIONS_H
#define BATTLE_FUNCTIONS_H

#include "types.h"
#include "battle/records.h"
#include "game/game.h"

/* The battle overlays' functions that the battle, bmagic and boss images call, in address order. */

/* func_80097EB8 */
u8          Battle_AbilityAllowsAnyTarget(void);
/* func_8009AF7C */
u8          Battle_ReturnTrue(void);
/* func_800A2AE0 */
s16         Battle_SumElementDamage(u8 battler_index, u16 element_mask);
/* func_800A4458 */
void        Battle_ResetPartyStats(void);
/* func_800A9304 */
u8          Battle_CheckInfluenceTarget(u8 slot);
/* func_800A9610 */
void        Battle_ApplyDamageFlags(u8 target_mask, u16 damage_flags);
/* Stages the selection cell for the next battle step. */
/* func_800A9820 */
void        Battle_MarkDamaged(u8 target_mask);
/* func_800A9BD8 */
void        Battle_RescaleStats(u8 slot);
/* func_800AAA74 */
void        Battle_ApplyFormationStats(void);
/* func_800AAC88 */
void        Battle_QueueAction(s16 amount, u8 battler_index);
/* func_800AAEBC */
void        Battle_QueueActionEffect(s16 target_index, u8 battler_index);
/* func_800AB0B8 */
void        Battle_CommitCommand(s32 battler);
/* func_800AC704 */
s32         Battle_FindEnemySlotById(s32 enemy_id);
/* func_800AC754 */
Actor*      Battle_FindActorEntry(u8 entry_id);
/* func_800AC870 */
void        Battle_CopyActorEntry(s32 entry_id, PartyMember* source_record, s32 mode);
/* func_800AC934 */
void        Battle_ClearActorEntry(u8 entry_id);
/* func_800ACF80 */
extern void Battle_ClearEnemyBattlers(void);
/* func_800AD074 */
void        Battle_SetEnemyDefeated(u32 bit_index);
/* func_800AD26C */
void        Battle_RunGeneIcon(void);
/* func_800AEEC8 */
void        Battle_QueueModeEffect(s32 effect_mode, u8 target_slot);
/* func_800AEF98 */
void        Battle_SelectActiveBattlerScript(s32 step, s32 payload);
/* func_800AF2B4 */
void        Battle_MoveRangeToward(BattleRange* target, s32 step);
/* func_800AF4A0 */
s32         Battle_StepRangeTowardOffset(BattleRange* target, s32 step, s32 angle_offset);
/* func_800AF5FC */
s32         Battle_IsInRangeDepth(BattleRange* target, u32 extent);
/* func_800AF66C */
u32         Battle_IsInRange(BattleRange* range, u32 extent);
/* func_800AF6B8 */
u32         Battle_IsPointInRangeDepth(u32 axis_34_bound, u32 axis_38_bound, s32 packed_span, u32 extent);
/* func_800AF764 */
void        Battle_ProjectRange(void);
/* func_800AF814 */
void        Battle_FadePoisonedBattler(u32 battler_index);
/* func_800AF8F0 */
void        Battle_SetCellPaletteStp(PartyMember* member);
/* func_800AFC54 */
void        Battle_CopyPalette(void);
/* func_800AFC98 */
void        Battle_PlayActiveBattlerSE(s32 effect_0, s32 effect_1);
u8          Battle_SlotIsBlocked(u32 slot);
/* func_800AFD9C */
void        Battle_CenterCamera(void);
/* func_800AFF98 */
u8          Battle_SelectStepRule(void);
/* Single-owner boss overlay hooks called from battle/battle/15. */
/* func_800C1908 */
void        Boss_InstallBoss050Hooks(void);
/* func_800C19A8 */
void        Boss_RunAttackEffect(void);
/* func_800C1A94 */
void        Boss_InstallSample8Hooks(void);
/* func_800C1AB0 */
void        Boss_InstallSample10Hooks(void);
/* func_800C1B0C */
void        Boss_InstallBoss052Hooks(void);
/* func_800C1B68 */
void        Boss_InstallAmalgamHooks(void);
/* func_800C1C0C */
void        Boss_InstallMinerEngineerHooks(void);
/* func_800C1C70 */
void        Boss_InstallSample9Hooks(void);
/* func_800C1D70 */
void        Boss_InstallBoss033Hooks(void);
/* func_800C1E3C */
void        Boss_InstallNueCaveHooks(void);
/* func_800C1E50 */
void        Boss_InstallMoguHooks(void);
/* func_800C1F08 */
void        Boss_InstallSample1Hooks(void);
/* func_800C1F9C */
void        Boss_InstallTorastHooks(void);
/* func_800C1FB0 */
void        Boss_InstallEngineerForemanHooks(void);
/* func_800C200C */
void        Boss_InstallCaptureHooks(void);
/* func_800C2088 */
void        Boss_InstallKassenHooks(void);
/* func_800C20D8 */
void        Boss_InstallRescueHooks(void);
/* func_800C2280 */
void        Boss_InstallDoksenHooks(void);
/* func_800C234C */
void        Boss_InstallMinerForemanHooks(void);
/* func_800C23F8 */
void        Boss_InstallCawerHooks(void);
/* func_800C24A0 */
void        Boss_InstallBoss055Hooks(void);
/* func_800C26DC */
void        Boss_InstallPatrioHooks(void);
/* func_800C2710 */
void        Boss_InstallTraining2Hooks(void);
/* func_800C2B60 */
void        Boss_InstallZigDuelHooks(void);
/* func_801D1014 */
void        Battle_Update(void);
/* func_801D8270 */
extern void Battle_DrawEventPanelFrame(s32 x, s32 y);
/* func_801D9484 */
void        Battle_OpenPanel(void);
/* func_801D9DBC */
void        Battle_DrawTile(s16 x, s16 y, u8 template_index, u16 packed_color, u8 semi_trans);
/* func_801DAAE4 */
void        Battle_BuildTurnOrder(void);
/* func_801DD350 */
void        Effect_RotatePosition(PartyMember* work);
/* func_801DD59C */
s32         Battle_GivePartyExp(s32 exp_gain);
/* func_801DD7AC */
u8          Battle_GetCharacterSlot(s32 selector);
/* Battle_RequestScriptAsEnemyActor */
/* func_801E24F8 */
void        Battle_RequestScriptAsEnemyActor(u32 enemy_index, u32 script_index);
/* func_801E257C */
void        Battle_RequestScriptForEnemy(u32 enemy_index, u32 script_index);
/* func_801E29B4 */
/* func_800AC218 */
void        Battle_LoadEnemyBattler(u8 slot, u8 enemy_index);
/* The element argument that takes the attacker's weapon element. */
#define BATTLE_ELEMENT_FROM_WEAPON 0xFFFF

/* One hit's damage, defined by the battle/battle/03 overlay at this address. */
/* func_801DC044 */
s16  Battle_CalcDamage(u8 attacker_slot, u8 target_slot, u16 element_id);
void Battle_PlayEffectSE(u32 effect_index);
/* func_801DDAB4 */
void Battle_StartStatusFade(u32 status);
/* func_801DDF50 */
u8   Battle_PlayVoiceLine(u16 entry_id, u32 table_index);
/* func_801DE0AC */
s16  Battle_ScaleStat(s32 stat, s32 percent);
void Battle_SetSlotPending(u32 slot);
void Battle_EnemyRequestStance(void);
void Battle_EnemyUpdateIdle(void);
void Battle_EnemyModeStartAction(void);
void Battle_EnemyUpdateStrike(void);
void Battle_EnemyUpdateHit(void);
void Battle_EnemyEnterStep1(void);
void Battle_EnemyUpdateDamage(void);
void Battle_EnemyUpdateRecoil(void);
void Battle_EnemyUpdateCast(void);
void Battle_EnemyUpdateAction(void);
void Battle_EnemyRunEscapeStep(void);
/* func_801E5288 */
void Battle_EnemyReact(void);
void Battle_EnemyDoNothing(void);
/* func_801E52F0 */
void Battle_PlayEnemySE(u16 se_id);

/* The slot mode Battle_AllocEffect stores; Battle_UpdateEffects indexes g_BattleEffectModeHandlers with it. */
typedef enum BattleEffectMode {
    BATTLE_EFFECT_MODE_BATTLER, /* Battle_RunBattlerEffect */
    BATTLE_EFFECT_MODE_MAGIC,   /* Battle_RunMagicEffect */
    BATTLE_EFFECT_MODE_ACTION,  /* Battle_RunActionEffect */
    BATTLE_EFFECT_MODE_BOSS,    /* Battle_RunBossEffect */
} BattleEffectMode;

/* func_801E590C */
u32         Battle_AllocEffect(BattleEffectMode mode, u32 effect_type);
/* func_801E5988 */
void        Effect_Reset(void);
/* func_801E5A38 */
extern void Battle_ClearEffectSlots(void);

/* func_801DD14C */
void Battle_CancelTurn(u8 battler_index);
/* func_801DDFEC */
void Battle_RestoreQueuedItem(u32 battler_index);
/* func_801DE560 */
void Battle_QueueEvent(u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload);
/* func_801DE8C0 */
void Battle_AddMessage(u8 index, u8 record_type, u8* text);

#endif
