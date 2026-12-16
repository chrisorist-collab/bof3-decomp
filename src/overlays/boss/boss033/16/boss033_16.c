/* boss033: one source file; the bytes show no boundary inside this image. */
#include "boss033_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18E4 */
MATCH static void Boss_SpawnDiveEffect(void) {
    u32      slot;
    s32      enemy;
    Battler* dest;
    Battler* src;

    slot  = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 6);
    dest  = (Battler*)&g_BattleEffects[slot & BYTE_MASK];
    enemy = g_Battle.active_battler;
    enemy -= 3;
    src                                            = (Battler*)&g_BattleEnemyBattlers[enemy];
    *dest                                          = *src;
    g_BattleEffects[slot & BYTE_MASK].slot_mode    = 3;
    g_BattleEffects[slot & BYTE_MASK].effect_type  = 6;
    g_BattleEffects[slot & BYTE_MASK].header.mode  = 0;
    g_BattleEffects[slot & BYTE_MASK].header.step  = 0;
    g_BattleEffects[slot & BYTE_MASK].sub.vars     = 0;
    g_BattleEffects[slot & BYTE_MASK].pick.vars    = 0;
    g_BattleEffects[slot & BYTE_MASK].param.timer  = slot;
    g_BattleEffects[slot & BYTE_MASK].target.party = SELF(PartyMember);
    SELF(PartyMember)->arg.count                   = slot;
    SELF(PartyMember)->timer                       = 16;
    SELF(PartyMember)->header.flags |= 0x40;
    SELF(PartyMember)->header.step++;
}

/* func_800C1A58 */
MATCH static void Boss_PlayDiveSounds(void) {
    u8 timer;

    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (!(timer & BYTE_MASK)) {
        Battle_PlayEnemySE(*g_BattleCurrentEnemy->sound_ids);
        Battle_PlayEnemySE((*g_BattleCurrentEnemy->sound_ids + 4) & HALF_MASK);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_800C1AF8 */
MATCH static void Boss_EndDiveAttack(void) {
    u16* flags;

    if ((SELF(Actor)->header.flags & ACTOR_FLAG_HIDDEN) == 0) {
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
        Battle_TriggerCritical();
        Battle_ResetEnemyTurn();
    }
}

/* func_800C1B50 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1B58 */
MATCH static void Boss_RunRetreatStep(void) {
    SYS_DISPATCH_TASK(g_BossRetreatStepHandlers, step, g_Self);
}

/* func_800C1B9C */
MATCH static void Boss_StartFleeAnim(void) {
    Script_Select(0);
    SELF(Actor)->header.step++;
}

/* func_800C1BD4 */
MATCH static void Boss_EndFleeAnim(void) {
    u8* record;
    u8* flags;
    s32 index;

    Script_AnimStepOnce();
    index  = (u8)Battle_FindActorByEntry(0);
    record = &g_Actors[index].interaction_flags;
    if (!Actor_DispatchMovement(record, 0, -0xE, 0x40, -0x400, 0xFF, 0)) {
        Battle_ClearSlotPending(SELF(Actor)->vars[2]);
        flags = &g_Battle.outcome.result;
        *flags |= BATTLE_RESULT_VICTORY;
        g_Battle.outcome.reward_exp += g_BattleCurrentEnemy->exp;
        Battle_ClearActor();
    }
}

/* func_800C1CA4 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1CDC */
MATCH static void Boss_TriggerRetreat(void) {
    if (g_BattleCurrentEnemy->hp == 65535) {
        g_Battle.action_type = 3;
        SELF(Actor)->vars[1] = 0;
    }
}

/* func_800C1D14 */
MATCH static void Boss_CheckRetreatHP(void) {
    EnemyBattler* enemy = g_BattleCurrentEnemy;
    volatile u8*  flag;
    s32           remaining;

    remaining = enemy->hp - enemy->turn.hp_change;
    if ((enemy->stats.max_hp >> 2) < remaining) {
        return;
    }
    flag = &g_Battle.boss_flags;
    *flag |= 0x1;
    enemy->hp = 65535;
}

/* func_800C1D68 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
/* func_800C1D70 */
MATCH void Boss_InstallBoss033Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseBattleEnding, Boss_EndBattle, Boss_RunBattleEvent);
}

/* func_800C1DA8 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1DB0 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if (LOWU(g_Battle.outcome.result) & 0x6) {
        Battle_ClearActorEntry(0U);
        g_ScenarioState.sub_step = 8;
        g_AreaScrollTargetX      = g_Game.members[0].pos.x.fixed;
        g_AreaScrollTargetY      = g_Game.members[0].pos.y.fixed;
        Battle_EndVictory();
        return;
    }
    Battle_EndDefeat();
}

/* func_800C1E24 */
MATCH static void Boss_EndBattle(void) {
}

/* func_800C1E2C */
MATCH static void Boss_RunDiveEffectMode(void) {
    SYS_DISPATCH_TASK(g_BossDiveEffectModeHandlers, mode, g_Self);
}

/* func_800C1E70 */
MATCH static void Boss_UpdateDiveEffect(void) {
    g_BossDiveStepHandlers[SELF(Actor)->header.step]();
    if (SELF(Actor)->header.flags != 0) {
        Area_AddGridActor();
    }
}

/* func_800C1ED8 */
MATCH static void Boss_InitDiveEffect(void) {
    Actor* work;

    work          = SELF(Actor);
    work->gravity = work->pos.z.fixed + 0x4000000;
    Script_Select(2);
    SELF(Actor)->param.value = 0x10;
    SELF(Actor)->header.step++;
}

/* func_800C1F38 */
MATCH static void Boss_WaitDiveWindup(void) {
    if (Script_AnimStepOnce() != 0) {
        Script_Select(3);
        SELF(Actor)->header.step++;
    }
}

/* func_800C1F88 */
MATCH static void Boss_AscendDiveEffect(void) {
    Actor* work;
    u32    offset;
    u32    value;

    work = SELF(Actor);
    if (work->pos.z.fixed < work->gravity) {
        work->pos.z.fixed = work->pos.z.fixed + 0x01000000;
    } else {
        if (g_Battle.target_selector >= 3u) {
            work->pos.x.fixed = g_AreaScrollTargetX + ((s8*)g_BattleScrollDeltas)[g_Battle.scroll_dir * 2];
            offset            = g_Battle.scroll_dir * 2;
        } else {
            work->direction ^= 2u;
            value             = g_AreaScrollTargetX + ((s8*)g_BattleScrollDeltas)[(g_Battle.scroll_dir ^ 0x2) * 2];
            work              = SELF(Actor);
            work->pos.x.fixed = value;
            offset            = (g_Battle.scroll_dir ^ 0x2) * 2;
        }
        work->pos.y.fixed = g_AreaScrollTargetY + ((s8*)g_BattleScrollDeltas)[offset + 1];
        Script_Select(4);
        SELF(PartyMember)->header.step++;
    }
    Script_AnimStepOnce();
}

/* Copies the battle work record into a queued slot and arms the active actor. */
/* func_800C20CC */
MATCH static void Boss_StepDiveCharge(void) {
    u8*          type;
    PartyMember* work;
    Battler*     slot;
    u32          index;

    index = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 6);
    if ((index & BYTE_MASK) != GAME_NONE) {
        slot                                            = (Battler*)&g_BattleEffects[index & BYTE_MASK];
        *slot                                           = *SELF(Battler);
        g_BattleEffects[index & BYTE_MASK].slot_mode    = 3;
        g_BattleEffects[index & BYTE_MASK].effect_type  = 6;
        g_BattleEffects[index & BYTE_MASK].header.mode  = 1;
        g_BattleEffects[index & BYTE_MASK].header.step  = 0;
        g_BattleEffects[index & BYTE_MASK].sub.vars     = 0;
        g_BattleEffects[index & BYTE_MASK].pick.vars    = 0;
        g_BattleEffects[index & BYTE_MASK].header.flags = g_BattleEffects[index & BYTE_MASK].header.flags & 0xBF;
        work                                            = SELF(PartyMember);
        g_BattleEffects[index & BYTE_MASK].target.party = work;
        g_BattleEffects[index & BYTE_MASK].param.timer  = work->param.timer;
        work                                            = SELF(PartyMember);
        if (work->param.timer != 0) {
            work->param.timer--;
        }
    }
    type = (u8*)&g_Battle.target_selector;
    if (*type < 3) {
        Battle_MoveRangeToward((BattleRange*)&g_Game.members[*type], 0x50);
        if (Battle_IsInRangeDepth((BattleRange*)&g_Game.members[*type], 0x10000) != 0) {
            Script_Select(5);
            Battle_MarkDamaged(*type);
            SELF(PartyMember)->header.step++;
        }
    } else {
        Battle_MoveRangeToward((BattleRange*)&ENEMY_COMBATANT(*type), 0x50);
        if (Battle_IsInRangeDepth((BattleRange*)&ENEMY_COMBATANT(*type), 0x10000) != 0) {
            Script_Select(5);
            Battle_MarkDamaged(*type);
            SELF(PartyMember)->header.step++;
        }
    }
    Script_AnimStepOnce();
}

/* func_800C2310 */
MATCH static void Boss_StartDiveReturn(void) {
    volatile u8* battler;
    PartyMember* member;
    u8           index;
    s32          delta_x;
    s32          delta_y;
    s32          delta_z;

    if ((Script_AnimStepOnce() & BYTE_MASK) != 0) {
        battler = &g_Battle.active_battler;
        index   = *battler;
        member  = SELF(PartyMember);
        delta_x = g_BattleEnemyBattlers[index - 3].pos.x.fixed - member->pos.x.fixed;
        if (delta_x < 0) {
            delta_x += 0xF;
        }
        member->vars[0] = delta_x >> 4;
        delta_y         = g_BattleEnemyBattlers[*battler - 3].pos.y.fixed - member->pos.y.fixed;
        if (delta_y < 0) {
            delta_y += 0xF;
        }
        member->vars[1] = delta_y >> 4;
        member->vars[2] = 0x40;
        member->vars[5] = -8;
        delta_z         = g_BattleEnemyBattlers[*battler - 3].pos.z.fixed - member->pos.z.fixed;
        if (delta_z < 0) {
            delta_z += 0xF;
        }
        member->vars[3] = delta_z >> 4;
        member->header.step++;
        Script_AnimStepOnce();
    }
}

/* func_800C244C */
MATCH static void Boss_ArcDiveReturn(void) {
    PartyMember* member;

    member = SELF(PartyMember);
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    COORD_INT(member->pos.z) += member->vars[2];
    member->pos.z.fixed += member->vars[3];
    member->vars[2] += member->vars[5];
    if (member->vars[2] == -0x40) {
        member->header.step++;
    }
    Script_AnimStepOnce();
}

/* func_800C24DC */
MATCH static void Boss_EndDiveEffect(void) {
    PartyMember* saved;
    s32          index;

    index                                     = g_Battle.active_battler - 3;
    g_BattleEnemyBattlers[index].header.flags = g_BattleEnemyBattlers[index].header.flags & 0xBF;
    saved                                     = (SELF(PartyMember));
    SELF_SET(g_BattleEffectBattler);
    Script_Select(0U);
    SELF_SET(saved);
    Effect_Reset();
}

/* func_800C256C */
MATCH static void Boss_UpdateAfterimage(void) {
    g_BossAfterimageStepHandlers[SELF(Actor)->header.step]();
    if (SELF(Actor)->header.flags != 0) {
        Area_AddGridActor();
    }
}

/* func_800C25D4 */
MATCH static void Boss_InitAfterimage(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    work                 = SELF(PartyMember);
    work->tint.rgb.flags = 3u;
    work                 = SELF(PartyMember);
    work->tint.rgb.r     = -(work->param.timer * 16);
    work                 = SELF(PartyMember);
    work->tint.rgb.b     = -(work->param.timer * 16);
    work                 = SELF(PartyMember);
    work->tint.rgb.g     = -(work->param.timer * 16);
    work                 = SELF(PartyMember);
    work->arg.count      = 8u;
    work                 = SELF(PartyMember);
    work->header.step++;
    Script_AnimStepOnce();
}

/* D_800C2744 */
BossEnemyScriptByte g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]     = {0x80, 0x00, 0x86, 0x06, 0x81, 0x01,
                                                                      0x86, 0x06, 0x80, 0x00, 0x00, 0x00};
/* D_800C2750 */
u16                 g_BossEnemyActions[BOSS033_ENEMY_ACTION_COUNT] = {0x0602, 0x0605, 0x0600, 0x0601, 0x0604, 0};
/* D_800C275C */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitEnemyScript,      Battle_EnemyDoNothing,  Battle_EnemyRequestStance,
    Battle_EnemyUpdateIdle,    Boss_RunStep,           Boss_DoNothing,
    Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,
    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,  Battle_EnemyReact};

/* Shared code, placed here for link order. */
#include "shared/Effect_ShakeScreen.inc.c"

/* D_800C278C */
PORT(const)
Callback g_BossStepHandlers[BOSS_STEP_COUNT] = {Boss_SpawnDiveEffect, Boss_PlayDiveSounds, Boss_EndDiveAttack};
/* D_800C2798 */
PORT(const) Callback g_BossRetreatStepHandlers[BOSS_PAIR_STEP_COUNT] = {Boss_StartFleeAnim, Boss_EndFleeAnim};
/* D_800C27A0 */
PORT(const)
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_TriggerRetreat, Boss_CheckRetreatHP,
                                                                  Boss_EnemyScriptIdle2};
/* D_800C27AC */
PORT(const)
Callback g_BossDiveEffectModeHandlers[BOSS_PAIR_STEP_COUNT] = {Boss_UpdateDiveEffect, Boss_UpdateAfterimage};
/* D_800C27B4 */
PORT(const)
Callback g_BossDiveStepHandlers[BOSS033_DIVE_STEP_COUNT] = {
    Boss_InitDiveEffect,  Boss_WaitDiveWindup, Boss_AscendDiveEffect, Boss_StepDiveCharge,
    Boss_StartDiveReturn, Boss_ArcDiveReturn,  Boss_EndDiveEffect};
/* D_800C27D0 */
PORT(const) Callback g_BossAfterimageStepHandlers[BOSS_PAIR_STEP_COUNT] = {Boss_InitAfterimage, Effect_ShakeScreen};
