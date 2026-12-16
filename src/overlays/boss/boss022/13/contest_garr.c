/* boss022: one source file; the bytes show no boundary inside this image. */
#include "boss022_13.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_GarrInitEnemyScript(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, g_BossGarrEnemyScript, Boss_EnemyScriptMode, g_BossGarrEnemyActions);
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_ENTRANCE);
    Area_SceneSelectRecord(0x153);
    SELF(Actor)->mirror = 0;
    Script_Select(0);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EndEntrance.inc.c"

/* func_800C18F4 */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C1938 */
MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C19B8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C19F0 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C19F8 */
MATCH static void Boss_GarrScriptIdle1(void) {
}

/* func_800C1A00 */
MATCH static void Boss_GarrScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A40 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1A48 */
MATCH static void Boss_ChooseBattleEnding(void) {
    g_ScriptVars[0]       = 0xC;
    g_BattlePartyOrder    = 3;
    g_SaveData.snd_bgm_id = 0x6A;
    g_BattlePartyOrder    = 3;
    g_Battle.outcome.result |= BATTLE_RESULT_NO_BGM;
    g_Battle.outcome.options &= ~BATTLE_OPT_KEEP_BGM;
    Battle_EndToArea();
}

/* func_800C1ABC */
MATCH static void Boss_EndBattle(void) {
    Battle_ShowActorEntry(0);
    SELF_SET(Battle_FindActorEntry(0));
    Area_SceneSelectRecord(0xAA);
    SELF(Actor)->mirror     = 0;
    SELF(Actor)->scale_flag = 0;
    Script_Select(6);
}

/* D_800C1B18 */
u8       g_BossGarrEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]  = {0x01, 0x81, 0x02, 0x82, 0x03, 0x83,
                                                            0x02, 0x82, 0x01, 0x81, 0x00, 0x00};
/* D_800C1B24 */
u16      g_BossGarrEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0600, 0x0601, 0x0602, 0xFFFF};
/* D_800C1B2C */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT]     = {Boss_GarrInitEnemyScript,
                                                            Boss_EndEntrance,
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
/* D_800C1B5C */
Callback g_BossStepHandlers[BOSS_STEP_COUNT]             = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                            Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                            Boss_EndDefeat,         Battle_EnemyRunHPChange};

/* D_800C1B74 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_GarrScriptIdle1,
                                                                  Boss_GarrScriptIdle2};
