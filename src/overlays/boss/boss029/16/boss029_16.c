/* boss029: one source file; the bytes show no boundary inside this image. */
#include "boss029_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
#include "overlays/boss/shared/Boss_InitEnemyScript.inc.c"

/* func_800C18A0 */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C18D8 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C18E0 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C18E8 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1928 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1930 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 0x1C;
        Battle_EndVictory();
        g_SaveData.snd_bgm_id = 0x62;
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1988 */
MATCH static void Boss_EndBattle(void) {
    Battle_ClearActorEntry(0);
}

/* D_800C19A8 */
u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]  = {0x00, 0x80, 0x01, 0x81, 0x02, 0x82,
                                                   0x01, 0x81, 0x00, 0x80, 0x00, 0x00};
/* D_800C19B4 */
u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0600, 0x0600, 0xFFFF, 0xFFFF};
/* D_800C19BC */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitEnemyScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C19EC */
PORT(const)
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
