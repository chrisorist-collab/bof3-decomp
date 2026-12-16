/* boss050: one source file; the bytes show no boundary inside this image. */
#include "boss050_16.h"
#include "menu/save_data.h"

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
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C18F0 */
MATCH static void Boss_EnemyScriptIdle0(void) {
}

/* func_800C18F8 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1900 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
/* func_800C1908 */
MATCH void Boss_InstallBoss050Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseBattleEnding, Boss_EndBattle, Boss_RunBattleEvent);
}

/* func_800C1940 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1948 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 0x10;
        Battle_EndVictory();
        g_SaveData.snd_bgm_id = 0x8C;
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C19A0 */
MATCH static void Boss_EndBattle(void) {
}

/* func_800C19A8 */
MATCH void Boss_RunAttackEffect(void) {
    Callback steps[BOSS_SUB_STEP_COUNT];

    memcpy(steps, g_BossAttackEffectStepHandlers, sizeof(steps));
    steps[SELF(Actor)->header.mode]();
}

/* func_800C1A08 */
MATCH void Boss_StartAttackEffect(void) {
    PartyMember* saved;

    saved = (SELF(PartyMember));
    SELF_SET(g_BattleActiveEffect->target.party);
    Battle_PlayEnemySE((*g_BattleCurrentEnemy->sound_ids + 4) & HALF_MASK);
    Script_Select(2U);
    SELF_SET(saved);
    saved->header.mode += 1;
}

/* func_800C1A84 */
MATCH void Boss_StepAttackEffect(void) {
    PartyMember* saved;

    saved = SELF(PartyMember);
    SELF_SET((g_BattleActiveEffect->target.bytes));
    if (Script_AnimStepOnce() & BYTE_MASK) {
        saved->header.mode++;
    }
    SELF_SET(saved);
}

/* D_800C1B34 */
u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]     = {0x00, 0x00, 0x01, 0x01, 0x04, 0x04,
                                                      0x03, 0x03, 0x00, 0x00, 0x00, 0x00};
/* D_800C1B40 */
u16 g_BossEnemyActions[BOSS050_ENEMY_ACTION_COUNT] = {0x0600, 0x0600, 0x0602, 0xFFFF, 0x0601, 0};
/* D_800C1B4C */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitEnemyAction,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* Shared code, placed here for link order. */
#include "shared/Effect_PlayOnce.inc.c"

/* D_800C1B7C */
PORT(const)
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_EnemyScriptIdle0, Boss_DoNothing,
                                                                  Boss_EnemyScriptIdle2};
