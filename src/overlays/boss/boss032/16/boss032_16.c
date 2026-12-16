/* boss032: one source file; the bytes show no boundary inside this image. */
#include "boss032_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitEnemyAction(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}

/* func_800C18AC */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18F0 */
MATCH void Boss_StartDeath(void) {
    Script_Request(0);
    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    g_BattleCurrentEnemy->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_IDLE);
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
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
    u8* result;

    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        BOSS_SEND_PARTY_TO_ENDING_POSE(0)
        BOSS_SEND_PARTY_TO_ENDING_POSE(1)
        BOSS_SEND_PARTY_TO_ENDING_POSE(2)
        result                   = &g_Battle.outcome.result;
        g_SaveData.snd_bgm_id    = 0x6B;
        g_ScenarioState.sub_step = 0xE;
        *result |= 8;
        Battle_EndVictory();
        return;
    }
    Battle_EndDefeat();
}

/* func_800C1BEC */
MATCH static void Boss_EndBattle(void) {
    Actor* entry;

    Battle_ShowActorEntry(0);
    entry          = Battle_FindActorEntry(0);
    g_CurrentActor = entry;
    SELF_SET(entry);
    Script_Select(0);
}

/* D_800C1C2C */
u8       g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]  = {0x00, 0x80, 0x02, 0x82, 0x04, 0x84,
                                                        0x01, 0x81, 0x00, 0x80, 0x00, 0x00};
/* D_800C1C38 */
u16      g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};
/* D_800C1C40 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitEnemyAction,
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
/* D_800C1C70 */
Callback g_BossStepHandlers[BOSS_STEP_COUNT]         = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                        Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                        Boss_StartDeath,        Battle_EnemyRunHPChange};

/* D_800C1C88 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
