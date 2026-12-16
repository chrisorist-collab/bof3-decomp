/* boss037: one source file; the bytes show no boundary inside this image. */
#include "boss037_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

#include "overlays/boss/shared/Boss_InitEnemy.inc.c"

/* func_800C18AC */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* func_800C18E4 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C18EC */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C18F4 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1934 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C193C */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 28;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1988 */
MATCH static void Boss_EndBattle(void) {
}

/* D_800C1990 */
u8       g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]  = {0x00, 0x00, 0x02, 0x02, 0x03, 0x03,
                                                        0x01, 0x01, 0x00, 0x00, 0x00, 0x00};
/* D_800C199C */
u16      g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0601, 0x0600, 0x0602, 0xFFFF};
/* D_800C19A4 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitEnemy,
                                                        Battle_EnemyDoNothing,
                                                        Battle_EnemyRequestStance,
                                                        Battle_EnemyUpdateIdle,
                                                        Battle_EnemyModeStartAction,
                                                        Battle_EnemyUpdateStrike,
                                                        Battle_EnemyUpdateHit,
                                                        Battle_EnemyUpdateCast,
                                                        Battle_EnemyUpdateAction,
                                                        Battle_EnemyRunEscapeStep,
                                                        Battle_EnemyDoNothing,
                                                        Battle_EnemyReact};

/* D_800C19D4 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
