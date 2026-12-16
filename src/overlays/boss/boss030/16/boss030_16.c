/* boss030: one source file; the bytes show no boundary inside this image. */
#include "boss030_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunScyllaCharybdisScript(s32 mode);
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
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C18D8 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18E0 */
MATCH void Boss_GisshanScriptIdle1(void) {
}

/* func_800C18E8 */
MATCH void Boss_GisshanScriptIdle2(void) {
}

/* func_800C18F0 */
MATCH void Boss_RunScyllaCharybdisMode(void) {
    SYS_DISPATCH_TASK(g_BossScyllaCharybdisModeHandlers, mode, g_Self);
}

/* func_800C1934 */
MATCH static void Boss_InitScyllaCharybdisScript(void) {
    Boss_StartEnemyScript(g_BossScyllaCharybdisScripts, Boss_RunScyllaCharybdisScript, g_BossScyllaCharybdisSoundIds);
}

/* func_800C198C */
MATCH static void Boss_RunScyllaCharybdisScript(s32 mode) {
    g_BossScyllaCharybdisScriptHandlers[(u8)mode]();
}

/* func_800C19C4 */
MATCH static void Boss_ScyllaCharybdisScriptIdle0(void) {
}

/* func_800C19CC */
MATCH static void Boss_ScyllaCharybdisScriptIdle1(void) {
}

/* func_800C19D4 */
MATCH static void Boss_ScyllaCharybdisScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A14 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1A1C */
MATCH static void Boss_ChooseBattleEnding(void) {
    u8* visit_count;

    if BATTLE_IS_VICTORY () {
        visit_count = &g_ScriptVars[0];
        (*visit_count)++;
        g_ScenarioState.sub_step = 0xC;
        Battle_EndVictory();
        g_SaveData.snd_bgm_id = 0x5A;
    } else {
        Battle_EndDefeat();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EndBattleSet2.inc.c"

/* D_800C1AB4 */
u8 g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT] = {0x05, 0x85, 0x03, 0x83, 0x04, 0x84,
                                                 0x02, 0x82, 0x00, 0x80, 0x00, 0x00};

/* D_800C1AC0 */
u8 g_BossScyllaCharybdisScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x80, 0x00, 0x82, 0x02, 0x83, 0x03,
                                                            0x82, 0x02, 0x80, 0x00, 0x00, 0x00};

/* D_800C1ACC */
u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1AD4 */
u16 g_BossScyllaCharybdisSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1ADC */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitEnemyScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1B0C */
PORT(const)
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_GisshanScriptIdle1,
                                                                  Boss_GisshanScriptIdle2};

/* D_800C1B18 */
PORT(const)
Callback g_BossScyllaCharybdisModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitScyllaCharybdisScript, Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction,    Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,       Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1B48 */
PORT(const)
Callback g_BossScyllaCharybdisScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {
    Boss_ScyllaCharybdisScriptIdle0, Boss_ScyllaCharybdisScriptIdle1, Boss_ScyllaCharybdisScriptIdle2};
