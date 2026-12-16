/* boss017: one source file; the bytes show no boundary inside this image. */
#include "boss017_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    Script_AnimStepLoop();
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18E4 */
MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1964 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C199C */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C19A4 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C19AC */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* func_800C19B4 */
MATCH static void Boss_UnusedStub0(void) {
}

/* func_800C19BC */
MATCH static void Boss_UnusedStub1(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C19FC */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1A04 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x14;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1A50 */
MATCH static void Boss_EndBattle(void) {
    Battle_ShowActorEntry(0);
}

/* D_800C1AF4 */

u8 g_BossEnemyScript[BOSS017_ENEMY_SCRIPT_COUNT] = {
    0x81, 0x01, 0x82, 0x02, 0x83, 0x03, 0x84, 0x04, 0x81, 0x01, 0x00, 0x00, 0x81, 0x01, 0x82, 0x02, 0x83, 0x03,
    0x82, 0x02, 0x81, 0x01, 0x00, 0x00, 0x81, 0x01, 0x82, 0x02, 0x83, 0x03, 0x82, 0x02, 0x81, 0x01, 0x00, 0x00};
/* D_800C1A94 */
u16      g_BossEnemyActions[BOSS017_ENEMY_ACTION_COUNT]        = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
                                                                  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};
/* D_800C1AAC */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT]           = {Boss_InitEnemyScript,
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
/* D_800C1ADC */
Callback g_BossStepHandlers[BOSS_STEP_COUNT]                   = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                                  Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                                  Boss_EndDefeat,         Battle_EnemyRunHPChange};
/* D_800C1AF4 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
