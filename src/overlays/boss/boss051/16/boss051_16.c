/* boss051: one source file; the bytes show no boundary inside this image. */
#include "boss051_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1814 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

#include "overlays/boss/shared/Boss_SetEnemyScript.inc.c"

/* func_800C18BC */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C1900 */
MATCH static void Boss_SpawnStrikeEffect(void) {
    u8           slot;
    PartyMember* work;

    SELF(PartyMember)->arg.vars        = ENCOUNTER_ENEMIES[g_BattleCurrentEnemy->type].script_args[2];
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 7);
    work                               = SELF(PartyMember);
    g_BattleEffects[slot].target.party = work;
    work->header.step++;
}

/* func_800C1984 */
MATCH static void Boss_StrikeStepIdle1(void) {
}

/* func_800C198C */
MATCH static void Boss_EndStrikeHit(void) {
    if (g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) {
        Battle_TriggerCritical();
        Battle_ResetEnemyTurn();
    }
}

/* func_800C19C4 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C19FC */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1A04 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C1A0C */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A4C */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1A54 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 15;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1AA0 */
MATCH static void Boss_EndBattle(void) {
}

/* func_800C1AA8 */
MATCH void Boss_RunStrikeEffect(void) {
    Callback steps[BOSS051_STRIKE_EFFECT_STEP_COUNT];

    memcpy(steps, g_BossStrikeEffectStepHandlers, sizeof(steps));
    steps[SELF(PartyMember)->header.mode]();
}

/* func_800C1B14 */
MATCH void Boss_InitStrikeEffect(void) {
    PartyMember* saved;
    PartyMember* battler;
    PartyMember* work;
    u8           type;

    SELF(PartyMember)->header.mode += 1;
    type                        = g_BattleEnemyBattlers[0].type;
    SELF(PartyMember)->arg.vars = ENCOUNTER_ENEMIES[type].script_args[2];
    SELF(PartyMember)->timer    = 45;

    battler = g_BattleEffectBattler;
    saved   = SELF(PartyMember);
    SELF_SET(battler);
    battler->active_flags |= 0x80;

    work             = SELF(PartyMember);
    work->draw_layer = 2;
    work->screen_x.value += 0x30;
    work->screen_y.value -= 0x10;

    Script_Select(2);
    SELF_SET(saved);
}

/* func_800C1BF0 */
MATCH void Boss_StepStrikeEffect(void) {
    PartyMember* battler;
    s32          value;
    u8           value2;
    u8           value3;

    battler = SELF(PartyMember);
    SELF_SET(g_BattleEffectBattler);
    Script_AnimStepOnce();
    SELF_SET(battler);
    value2 = battler->arg.count;
    value  = value2 & BYTE_MASK;
    if (value != 0xFF) {
        if (value == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 1));
            SELF(PartyMember)->arg.count = 0xFF;
        } else {
            battler->arg.count = value2 - 1;
        }
    }
    value3 = SELF(PartyMember)->timer;
    if (value3 == 0) {
        g_BattleEffectBattler->header.mode = BATTLE_ENEMY_MODE_STRIKE;
        g_BattleEffectBattler->header.step = 0;
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->header.mode += 1;
        return;
    }
    SELF(PartyMember)->timer = value3 - 1;
}

/* func_800C1CE4 */
MATCH void Boss_EndStrikeEffect(void) {
    PartyMember* saved;

    saved = SELF(PartyMember);
    SELF_SET(g_BattleEffectBattler);
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Script_Select(0);
        SELF(Actor)->active_flags &= 0x7F;
        SELF(Actor)->draw_layer = 4;
        saved->header.mode++;
    }
    SELF_SET(saved);
}

/* D_800C1DB0 */
u8       g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]  = {0x00, 0x00, 0x01, 0x01, 0x03, 0x03,
                                                        0x01, 0x01, 0x00, 0x00, 0x00, 0x00};
/* D_800C1DBC */
u16      g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0601, 0x0600, 0x0602, 0xFFFF};
/* D_800C1DC4 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_SetEnemyScript,       Battle_EnemyDoNothing,  Battle_EnemyRequestStance,
    Battle_EnemyUpdateIdle,    Boss_RunStep,           Boss_EndStrikeHit,
    Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,
    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,  Battle_EnemyReact};

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* D_800C1DF4 */
Callback g_BossStepHandlers[BOSS_STEP_COUNT]                   = {Boss_SpawnStrikeEffect, Boss_StrikeStepIdle1};
/* D_800C1DFC */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
