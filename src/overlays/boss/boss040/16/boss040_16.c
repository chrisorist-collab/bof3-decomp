/* boss040: one source file; the bytes show no boundary inside this image. */
#include "boss040_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunHugeSlugScript(s32 mode);
static u8   Boss_RunSample2Event(u32 mode);
static void Boss_ChooseSample2Ending(void);
static void Boss_EndSample2Battle(void);
static u8   Boss_RunHugeSlugEvent(u32 mode);
static void Boss_ChooseHugeSlugEnding(void);
static void Boss_EndHugeSlugBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitSample2Script(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScripts, Boss_EnemyScriptMode, g_BossEnemySoundIds);
}

/* func_800C18AC */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* func_800C18E4 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18EC */
MATCH void Boss_Sample2ScriptIdle1(void) {
}

/* func_800C18F4 */
MATCH void Boss_Sample2ScriptIdle2(void) {
}

/* func_800C18FC */
MATCH void Boss_RunHugeSlugMode(void) {
    SYS_DISPATCH_TASK(g_BossHugeSlugModeHandlers, mode, g_Self);
}

/* func_800C1940 */
MATCH static void Boss_InitHugeSlugScript(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScripts, Boss_RunHugeSlugScript, g_BossEnemySoundIds);
}

/* func_800C19A4 */
MATCH static void Boss_RunHugeSlugScript(s32 mode) {
    g_BossHugeSlugScriptHandlers[(u8)mode]();
}

/* func_800C19DC */
MATCH void Boss_HugeSlugScriptIdle0(void) {
}

/* func_800C19E4 */
MATCH static void Boss_HugeSlugScriptIdle1(void) {
}

/* func_800C19EC */
MATCH void Boss_HugeSlugScriptIdle2(void) {
}

/* func_800C19F4 */
MATCH static void Boss_InstallSample2Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseSample2Ending, Boss_EndSample2Battle, Boss_RunSample2Event);
}

/* func_800C1A2C */
MATCH static u8 Boss_RunSample2Event(u32 mode) {
    return 0;
}

/* func_800C1A34 */
MATCH static void Boss_ChooseSample2Ending(void) {
    BOSS_CHOOSE_SCENARIO_ENDING(5);
}

/* func_800C1A80 */
MATCH static void Boss_EndSample2Battle(void) {
}

/* func_800C1A88 */
MATCH static void Boss_InstallHugeSlugHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseHugeSlugEnding, Boss_EndHugeSlugBattle, Boss_RunHugeSlugEvent);
}

/* func_800C1AC0 */
MATCH static u8 Boss_RunHugeSlugEvent(u32 mode) {
    return 0;
}

/* func_800C1AC8 */
MATCH static void Boss_ChooseHugeSlugEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 38;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1B14 */
MATCH static void Boss_EndHugeSlugBattle(void) {
}

/* D_800C1B1C */
u8 g_BossEnemyScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x01, 0x01, 0x02, 0x02, 0x04, 0x04,
                                                  0x03, 0x03, 0x01, 0x01, 0x00, 0x00};

/* D_800C1B28 */
u16 g_BossEnemySoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1B30 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitSample2Script,      Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1B60 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_Sample2ScriptIdle1,
                                                                  Boss_Sample2ScriptIdle2};

/* D_800C1B6C */
Callback g_BossHugeSlugModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitHugeSlugScript,     Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1B9C */
Callback g_BossHugeSlugScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_HugeSlugScriptIdle0, Boss_HugeSlugScriptIdle1,
                                                                 Boss_HugeSlugScriptIdle2};
