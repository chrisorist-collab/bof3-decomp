/* boss014: one source file; the bytes show no boundary inside this image. */
#include "boss014_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunSample8Script(s32 mode);
static u8   Boss_RunRockyEvent(u32 mode);
static void Boss_ChooseRockyEnding(void);
static void Boss_EndRockyBattle(void);
static u8   Boss_RunSample8Event(u32 mode);
static void Boss_ChooseSample8Ending(void);
static void Boss_EndSample8Battle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitRockyScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScripts, Boss_EnemyScriptMode, g_BossEnemyActions);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C18D8 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18E0 */
MATCH static void Boss_RockyScriptIdle1(void) {
}

/* func_800C18E8 */
MATCH static void Boss_RockyScriptIdle2(void) {
}

/* func_800C18F0 */
MATCH void Boss_RunSample8Mode(void) {
    SYS_DISPATCH_TASK(g_BossSample8ModeHandlers, mode, g_Self);
}

/* func_800C1934 */
MATCH static void Boss_InitSample8Script(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScripts, Boss_RunSample8Script, &g_BossEnemyActions[4]);
}

/* func_800C1998 */
MATCH static void Boss_RunSample8Script(s32 mode) {
    g_BossSample8ScriptHandlers[(u8)mode]();
}

/* func_800C19D0 */
MATCH static void Boss_Sample8ScriptIdle0(void) {
}

/* func_800C19D8 */
MATCH static void Boss_Sample8ScriptIdle1(void) {
}

/* func_800C19E0 */
MATCH static void Boss_Sample8ScriptIdle2(void) {
}

/* func_800C19E8 */
MATCH static void Boss_InstallRockyHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseRockyEnding, Boss_EndRockyBattle, Boss_RunRockyEvent);
}

/* func_800C1A20 */
MATCH static u8 Boss_RunRockyEvent(u32 mode) {
    return 0;
}

/* func_800C1A28 */
MATCH static void Boss_ChooseRockyEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x0C;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1A74 */
MATCH static void Boss_EndRockyBattle(void) {
    Battle_ClearActorEntry(0);
}

/* func_800C1A94 */
MATCH void Boss_InstallSample8Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseSample8Ending, Boss_EndSample8Battle, Boss_RunSample8Event);
}

/* func_800C1ACC */
MATCH static u8 Boss_RunSample8Event(u32 mode) {
    return 0;
}

/* func_800C1AD4 */
MATCH static void Boss_ChooseSample8Ending(void) {
    BOSS_CHOOSE_SCENARIO_ENDING(5);
}

/* func_800C1B20 */
MATCH static void Boss_EndSample8Battle(void) {
}

/* D_800C1B28 */
u8 g_BossEnemyScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x02, 0x82, 0x03, 0x83, 0x04, 0x84,
                                                  0x03, 0x83, 0x02, 0x82, 0x00, 0x00};

/* D_800C1B34 */
u16 g_BossEnemyActions[BOSS014_ENEMY_ACTION_COUNT] = {0x0600, 0x0600, 0xFFFF, 0x0601, 0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C1B44 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitRockyScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1B74 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_RockyScriptIdle1,
                                                                  Boss_RockyScriptIdle2};

/* D_800C1B80 */
Callback g_BossSample8ModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitSample8Script,      Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1BB0 */
Callback g_BossSample8ScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_Sample8ScriptIdle0, Boss_Sample8ScriptIdle1,
                                                                Boss_Sample8ScriptIdle2};
