/* boss038: one source file; the bytes show no boundary inside this image. */
#include "boss038_16.h"
#include "menu/save_data.h"

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

static void Boss_RunAmmoniteScript(s32 index);
static void Boss_RunSample6Script(s32 mode);
static void Boss_ChooseAmmoniteEnding(void);
static void Boss_EndAmmoniteBattle(void);
static u8   Boss_RunAmmoniteEvent(u32 mode);
static u8   Boss_RunSample6Event(u32 mode);
static void Boss_ChooseSample6Ending(void);
static void Boss_EndSample6Battle(void);

/* func_800C1848 */
MATCH static void Boss_InitAmmoniteScript(void) {
    g_BattleCurrentEnemy->script         = g_BossEnemyScript;
    g_BattleCurrentEnemy->script_handler = Boss_RunAmmoniteScript;
    g_BattleCurrentEnemy->sound_ids      = g_BossEnemyActions;
    g_BattleCurrentEnemy->turn.action_flags.value |= BATTLER_ACTION_OWN_MODE;
    SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
    Script_AnimStepLoop();
    if (SYS_TestFlag(g_SceneFlags, 2) != 0) {
        Battle_LoadEnemyBattler((g_BattleCurrentEnemy->slot - 3) & BYTE_MASK,
                                Battle_FindEnemySlotById(ENEMY_ID_AMMONITE_ALT) & BYTE_MASK);
    }
}

/* func_800C18EC */
MATCH static void Boss_RunAmmoniteScript(s32 index) {
    g_BossAmmoniteScriptHandlers[(u8)index]();
}

/* func_800C1924 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C192C */
MATCH static void Boss_AmmoniteScriptIdle1(void) {
}

/* func_800C1934 */
MATCH static void Boss_AmmoniteScriptIdle2(void) {
}

/* func_800C193C */
MATCH void Boss_RunSample6Mode(void) {
    SYS_DISPATCH_TASK(g_BossSample6ModeHandlers, mode, g_Self);
}

/* func_800C1980 */
MATCH static void Boss_InitSample6Script(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScript, Boss_RunSample6Script, g_BossEnemyActions);
}

/* func_800C19E4 */
MATCH static void Boss_RunSample6Script(s32 mode) {
    g_BossSample6ScriptHandlers[(u8)mode]();
}

/* func_800C1A1C */
MATCH static void Boss_Sample6ScriptIdle0(void) {
}

/* func_800C1A24 */
MATCH static void Boss_Sample6ScriptIdle1(void) {
}

/* func_800C1A2C */
MATCH static void Boss_Sample6ScriptIdle2(void) {
}

/* func_800C1A34 */
MATCH void Boss_InstallAmmoniteHooks(void) {
    g_Battle.choose_ending_hook = Boss_ChooseAmmoniteEnding;
    g_Battle.end_hook           = Boss_EndAmmoniteBattle;
    g_Battle.boss_event_hook    = Boss_RunAmmoniteEvent;
    g_Battle.target_selector    = BATTLE_TARGET_ENEMY_SIDE;
    SELF_SET(&g_BattleEnemyBattlers[7]);
    Battle_CenterCamera();
    g_AreaScrollTargetCoordX.fixed = g_AreaEncounterPlacement.origin.x.fixed +
                                     (SELF(PartyMember)->pos.x.fixed - g_AreaEncounterPlacement.origin.x.fixed) / 2;
    g_AreaScrollTargetCoordY.fixed = g_AreaEncounterPlacement.origin.y.fixed +
                                     (SELF(PartyMember)->pos.y.fixed - g_AreaEncounterPlacement.origin.y.fixed) / 2;
    g_AreaCameraSpeed              = 0x20;
}

/* func_800C1B08 */
MATCH static u8 Boss_RunAmmoniteEvent(u32 mode) {
    return 0;
}

/* func_800C1B10 */
MATCH static void Boss_ChooseAmmoniteEnding(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        g_ScriptVars[0]          = 5;
        g_ScenarioState.sub_step = 0x20;
        g_SaveData.snd_bgm_id    = 0x77;
        Battle_EndVictory();
        return;
    }
    Battle_EndDefeat();
}

/* func_800C1B74 */
MATCH static void Boss_EndAmmoniteBattle(void) {
}

/* func_800C1B7C */
MATCH static void Boss_InstallSample6Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseSample6Ending, Boss_EndSample6Battle, Boss_RunSample6Event);
}

/* func_800C1BB4 */
MATCH static u8 Boss_RunSample6Event(u32 mode) {
    return 0;
}

/* func_800C1BBC */
MATCH static void Boss_ChooseSample6Ending(void) {
    BOSS_CHOOSE_SCENARIO_ENDING(5);
}

/* func_800C1C08 */
MATCH static void Boss_EndSample6Battle(void) {
}

/* D_800C1C10 */
u8 g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT] = {0x00, 0x00, 0x01, 0x01, 0x02, 0x02,
                                                 0x03, 0x03, 0x00, 0x00, 0x00, 0x00};

/* D_800C1C1C */
u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0600, 0x0602, 0x0601, 0xFFFF};

/* D_800C1C24 */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitAmmoniteScript,     Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1C54 */
PORT(const)
Callback g_BossAmmoniteScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_AmmoniteScriptIdle1,
                                                                 Boss_AmmoniteScriptIdle2};

/* D_800C1C60 */
PORT(const)
Callback g_BossSample6ModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitSample6Script,      Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1C90 */
PORT(const)
Callback g_BossSample6ScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_Sample6ScriptIdle0, Boss_Sample6ScriptIdle1,
                                                                Boss_Sample6ScriptIdle2};
