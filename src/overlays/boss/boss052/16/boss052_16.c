/* boss052: one source file; the bytes show no boundary inside this image. */
#include "boss052_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1810 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1854 */
MATCH static void Boss_InitEnemyAction(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}

/* func_800C18B8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18FC */
MATCH void Boss_StartDeath(void) {
    Script_Request(3);
    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    g_BattleCurrentEnemy->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_IDLE);
    SELF(Actor)->header.step = 0;
    SELF(Actor)->vars[0]     = 0;
}

/* func_800C1984 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C19BC */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C19C4 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* On the task's mode-7 step-1 event, arms the active enemy's next action: copies the enemy's work record into a fresh battle-effect slot and seeds the slot's handler bytes. */
/* func_800C19CC */
MATCH static void Boss_SpawnCastOverlay(void) {
    PartyMember* task;
    Battler*     slot;
    Battler*     row;
    u32          effect_slot;
    s32          offset;
    s32          enemy;

    task = SELF(PartyMember);
    if (task->header.mode != BATTLE_ENEMY_MODE_CAST || task->header.step != 1 || task->arg.count != 0) {
        return;
    }

    effect_slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 4);
    offset      = (effect_slot & BYTE_MASK) * sizeof(BattleEffect);
    enemy       = g_Battle.active_battler;
    slot        = (Battler*)((u8*)g_BattleEffects + offset);
    row   = (Battler*)((u8*)g_BattleEnemyBattlers + (enemy - BATTLE_PARTY_CHARACTERS_COUNT) * sizeof(EnemyBattler));
    *slot = *row;
    g_BattleEffects[effect_slot & BYTE_MASK].header.mode = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].header.step = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].slot_mode   = 3;
    g_BattleEffects[effect_slot & BYTE_MASK].effect_type = 4;
    g_BattleEffects[effect_slot & BYTE_MASK].arg.count   = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].action_step = 3;
}

/* Shared code, placed here for link order. */
/* func_800C1B0C */
MATCH void Boss_InstallBoss052Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseBattleEnding, Boss_EndBattle, Boss_RunBattleEvent);
}

/* func_800C1B44 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1B4C */
MATCH static void Boss_ChooseBattleEnding(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        BOSS_SEND_PARTY_TO_ENDING_POSE(0)
        BOSS_SEND_PARTY_TO_ENDING_POSE(1)
        BOSS_SEND_PARTY_TO_ENDING_POSE(2)
        g_ScenarioState.sub_step = 0x1A;
        Battle_EndVictory();
        return;
    }
    Battle_EndDefeat();
}

/* func_800C1D14 */
MATCH static void Boss_EndBattle(void) {
    Actor* entry;

    Battle_ShowActorEntry(0);
    entry          = Battle_FindActorEntry(0);
    g_CurrentActor = entry;
    SELF_SET(entry);
    Script_Select(5);
}

/* func_800C1D54 */
MATCH static void Boss_RunCastOverlayMode(void) {
    SYS_DISPATCH_TASK(g_BossCastOverlayModeHandlers, mode, g_Self);
}

#include "overlays/boss/shared/Boss_UpdateSubStep.inc.c"

/* func_800C1DF8 */
MATCH void Boss_InitCastOverlay(void) {
    u8 type;

    SELF(Actor)->param.value = 0;
    type                     = g_BattleEnemyBattlers[0].type;
    SELF(Actor)->timer       = ENCOUNTER_ENEMIES[type].script_args[2];
    Script_Select(4);
    Script_AnimStepLoop();
    Area_AddActor();
    SELF(Actor)->header.step++;
}

/* func_800C1E7C */
MATCH void Boss_StepCastOverlay(void) {
    Actor* work;
    u8     delay;

    work  = SELF(Actor);
    delay = work->timer;
    if (delay != 0xFF) {
        if (delay == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 3));
            SELF(Actor)->timer = 255;
        } else {
            work->timer = delay - 1;
        }
    }
    Script_AnimStepLoop();
    Area_AddActor();
    if (g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) {
        SELF(Actor)->header.step++;
    }
}

/* func_800C1F1C */
MATCH void Boss_ResetEffect(void) {
    Effect_Reset();
}

/* D_800C1F3C */
u8       g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]  = {0x00, 0x00, 0x02, 0x02, 0x05, 0x05,
                                                        0x03, 0x03, 0x00, 0x00, 0x00, 0x00};
/* D_800C1F48 */
u16      g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0601, 0xFFFF, 0x0602, 0xFFFF};
/* D_800C1F50 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitEnemyAction,
                                                        Battle_EnemyDoNothing,
                                                        Battle_EnemyRequestStance,
                                                        Battle_EnemyUpdateIdle,
                                                        Battle_EnemyModeStartAction,
                                                        Battle_EnemyUpdateStrike,
                                                        Boss_RunStep,
                                                        Battle_EnemyUpdateCast,
                                                        Battle_EnemyUpdateAction,
                                                        Battle_EnemyRunEscapeStep,
                                                        Battle_EnemyDoNothing,
                                                        Battle_EnemyReact};
/* D_800C1F80 */
Callback g_BossStepHandlers[BOSS_STEP_COUNT]         = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                        Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                        Boss_StartDeath,        Battle_EnemyRunHPChange};

/* D_800C1F98 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_SpawnCastOverlay};
/* D_800C1FA4 */
Callback g_BossCastOverlayModeHandlers[BOSS_SINGLE_STEP_COUNT] = {Boss_UpdateSubStep};
