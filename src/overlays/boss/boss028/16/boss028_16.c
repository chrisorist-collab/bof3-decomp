/* boss028: one source file; the bytes show no boundary inside this image. */
#include "boss028_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
#include "overlays/boss/shared/Boss_InitEnemyScript.inc.c"

/* func_800C18A0 */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18E4 */
MATCH static void Boss_StartDropAttack(void) {
    SELF(PartyMember)->arg.vars = ENCOUNTER_ENEMIES[g_BattleCurrentEnemy->type].script_args[2];
    Battle_RequestEnemyScript(2);
    SELF(PartyMember)->header.step++;
}

/* func_800C1950 */
MATCH void Boss_SpawnDropEffect(void) {
    u8 timer;
    u8 index;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!timer) {
        Battle_PlayEnemySE(*g_BattleCurrentEnemy->sound_ids);
    }
    if (Battle_IsEnemyBlocked() != 0) {
        index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 2) & BYTE_MASK;
        g_BattleEffects[index].header.mode  = 0;
        g_BattleEffects[index].target.party = SELF(PartyMember);
        SELF(Actor)->header.step += 1;
    }
}

/* func_800C1A08 */
MATCH static void Boss_DropStepIdle2(void) {
}

/* func_800C1A10 */
MATCH static void Boss_RunDropHitStep(void) {
    SYS_DISPATCH_TASK(g_BossDropHitStepHandlers, step, g_Self);
}

/* func_800C1A54 */
MATCH void Boss_ApplyPartyHit(void) {
    u8* selector = (u8*)&g_Battle.target_selector;

    Script_Select(2);
    *selector = 0x80;
    Battle_MarkDamaged(0x80);
    SELF(Actor)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RaiseEffectPlaying.inc.c"

/* func_800C1AF0 */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1B28 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1B30 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C1B38 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1B78 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1B80 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 30;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1BCC */
MATCH static void Boss_EndBattle(void) {
    Battle_ClearActorEntry(0);
}

/* func_800C1BEC */
MATCH static void Boss_RunDropEffectMode(void) {
    SYS_DISPATCH_TASK(g_BossDropEffectModeHandlers, mode, g_Self);
}

/* func_800C1C30 */
MATCH static void Boss_UpdateDropEffect(void) {
    g_BossDropStepHandlers[SELF(Actor)->header.step]();
    if (SELF(Actor)->header.flags & 0x1) {
        Area_AddGridActor();
    }
}

/* Moves the boss028 party member beside the effect battler and starts its effect. */
/* func_800C1C9C */
MATCH static void Boss_InitDropEffect(void) {
    PartyMember* party;
    PartyMember* battler;
    u32          slot;

    SELF(PartyMember)->active_flags = 0;
    SELF(PartyMember)->mirror       = 0;
    SELF(PartyMember)->scale_flag   = 0;
    SELF(PartyMember)->draw_layer   = 2;
    Area_SceneSelectRecord(0x15C);
    Script_Select(4);
    party                              = SELF(PartyMember);
    battler                            = g_BattleEffectBattler;
    COORD_INT(party->pos.x)            = COORD_INT(battler->pos.x) + 7;
    party->pos.y.fixed                 = battler->pos.y.fixed;
    COORD_INT(party->pos.z)            = COORD_INT(battler->pos.z) + 0x1000;
    party->vars[5]                     = -0x20;
    party->vars[2]                     = 0;
    party->arg.count                   = 6;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 2) & BYTE_MASK;
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    SELF(PartyMember)->header.step += 1;
}

/* func_800C1D90 */
MATCH static void Boss_FallDropEffect(void) {
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    /* At +0x44 retail adds 0x200 to the result instead of sign-extending it. */
    if (COORD_INT(SELF(PartyMember)->pos.z) <
        FAKE_CALL_WORD2(Area_HeightSample)(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed) + 0x200) {
        COORD_INT(SELF(PartyMember)->pos.z) =
            FAKE_CALL_WORD2(Area_HeightSample)(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed) + 0x200;
        SELF(PartyMember)->vars[2] = 0;
        SELF(PartyMember)->vars[5] = 0x40;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_ENEMY, 0));
        if (SELF(PartyMember)->arg.count != 0) {
            SELF(PartyMember)->arg.count--;
            SELF(PartyMember)->header.step += 1;
        } else {
            SELF(PartyMember)->header.step += 2;
        }
    }
}

/* func_800C1E80 */
MATCH static void Boss_BounceDropEffect(void) {
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    /* At +0x44 retail adds 0x400 to the result instead of sign-extending it. */
    if (COORD_INT(SELF(PartyMember)->pos.z) >
        FAKE_CALL_WORD2(Area_HeightSample)(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed) + 0x400) {
        COORD_INT(SELF(PartyMember)->pos.z) =
            FAKE_CALL_WORD2(Area_HeightSample)(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed) + 0x400;
        SELF(PartyMember)->vars[2] = 0;
        SELF(PartyMember)->vars[5] = -0x40;
        SELF(PartyMember)->header.step--;
    }
}

/* func_800C1F2C */
MATCH static void Boss_RiseDropEffect(void) {
    PartyMember* task;

    task = SELF(PartyMember);
    COORD_INT(task->pos.z) += task->vars[2];
    task->vars[2] += task->vars[5];
    /* At +0x48 retail adds 0x1000 to the result instead of sign-extending it. */
    if (COORD_INT(task->pos.z) > FAKE_CALL_WORD2(Area_HeightSample)(task->pos.x.fixed, task->pos.y.fixed) + 0x1000) {
        g_BattleEffectBattler->header.mode = BATTLE_ENEMY_MODE_STRIKE;
        g_BattleEffectBattler->header.step = 0;
        Effect_Reset();
    }
}

/* func_800C1FB8 */
MATCH static void Boss_UpdateDropShadow(void) {
    g_BossShadowStepHandlers[SELF(Actor)->header.step]();
    if (SELF(Actor)->header.flags & 0x1) {
        Area_AddGridActor();
    }
}

/* func_800C2024 */
MATCH static void Boss_InitDropShadow(void) {
    s32 y;

    SELF(PartyMember)->active_flags = 0;
    SELF(PartyMember)->mirror       = 0;
    SELF(PartyMember)->scale_flag   = 0;
    SELF(PartyMember)->draw_layer   = 5;
    Area_SceneSelectRecord(0x15C);
    Script_Select(6U);
    SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed;
    y                                   = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.y.fixed      = y;
    COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(SELF(PartyMember)->pos.x.fixed, y);
    SELF(PartyMember)->header.step += 1;
}

/* func_800C20C8 */
MATCH static void Boss_LoopDropShadow(void) {
    if (!ACTOR_IN_USE(*g_BattleEffectBattler)) {
        SELF(Actor)->header.step++;
    }
    Script_AnimStepLoop();
}

/* func_800C2120 */
MATCH static void Boss_ResetEffect(void) {
    Effect_Reset();
}

/* D_800C2140 */
u8       g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]  = {0x00, 0x80, 0x01, 0x81, 0x03, 0x83,
                                                        0x00, 0x80, 0x00, 0x80, 0x00, 0x00};
/* D_800C214C */
u16      g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0601, 0xFFFF, 0xFFFF, 0xFFFF};
/* D_800C2154 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitEnemyScript,      Battle_EnemyDoNothing,  Battle_EnemyRequestStance,
    Battle_EnemyUpdateIdle,    Boss_RunStep,           Boss_RunDropHitStep,
    Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,
    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,  Battle_EnemyReact};

/* D_800C2184 */
Callback g_BossStepHandlers[BOSS_STEP_COUNT] = {Boss_StartDropAttack, Boss_SpawnDropEffect, Boss_DropStepIdle2};
/* D_800C2190 */
Callback g_BossDropHitStepHandlers[BOSS_PAIR_STEP_COUNT]       = {Boss_ApplyPartyHit, Boss_RaiseEffectPlaying};
/* D_800C2198 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};

/* D_800C21A4 */
Callback g_BossDropEffectModeHandlers[BOSS_PAIR_STEP_COUNT] = {Boss_UpdateDropEffect, Boss_UpdateDropShadow};

/* D_800C21AC */
Callback g_BossDropStepHandlers[BOSS028_DROP_STEP_COUNT] = {Boss_InitDropEffect, Boss_FallDropEffect,
                                                            Boss_BounceDropEffect, Boss_RiseDropEffect};

/* D_800C21BC */
Callback g_BossShadowStepHandlers[BOSS_SUB_STEP_COUNT] = {Boss_InitDropShadow, Boss_LoopDropShadow, Boss_ResetEffect};
