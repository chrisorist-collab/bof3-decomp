/* boss031: one source file; the bytes show no boundary inside this image. */
#include "boss031_13.h"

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
MATCH static void Boss_StartDeath(void) {
    EnemyBattler* work;

    Script_Request(1);
    SELF(Actor)->mirror = 1;
    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    work = g_BattleCurrentEnemy;
    work->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_IDLE);
    SELF(Actor)->header.step = 0;
    SELF(Actor)->vars[0]     = 0;
}

/* func_800C1978 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C19B0 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C19B8 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C19C0 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A00 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1A08 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 0x14;
        Battle_EndVictory();
    } else {
        g_Battle.outcome.options &= ~BATTLE_OPT_KEEP_BGM;
        Battle_EndDefeat();
    }
}

/* func_800C1A6C */
MATCH static void Boss_EndBattle(void) {
    Actor* entry;

    Battle_ShowActorEntry(0);
    entry          = Battle_FindActorEntry(0);
    g_CurrentActor = entry;
    SELF_SET(entry);
    Script_Select(1);
    SELF(Actor)->mirror = 1;
}

/* D_800C1AB8 */
u8       g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]  = {0x80, 0x00, 0x82, 0x02, 0x83, 0x03,
                                                        0x82, 0x02, 0x80, 0x00, 0x00, 0x00};
/* D_800C1AC4 */
u16      g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0600, 0x0601, 0x0602, 0x0602};
/* D_800C1ACC */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitEnemyScript,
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
/* D_800C1AFC */
Callback g_BossStepHandlers[BOSS_STEP_COUNT]         = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                        Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                        Boss_StartDeath,        Battle_EnemyRunHPChange};

/* D_800C1B14 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
