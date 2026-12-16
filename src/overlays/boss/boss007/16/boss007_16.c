/* boss007: one source file; the bytes show no boundary inside this image. */
#include "boss007_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunOperatorScript(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1820 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1864 */
MATCH static void Boss_InitWorkerScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}

/* func_800C18BC */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C18F4 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18FC */
MATCH void Boss_WorkerScriptIdle1(void) {
}

/* func_800C1904 */
MATCH static void Boss_WorkerScriptIdle2(void) {
}

/* func_800C190C */
MATCH static void Boss_RunOperatorMode(void) {
    SYS_DISPATCH_TASK(g_BossOperatorModeHandlers, mode, g_Self);
}

/* func_800C1950 */
MATCH void Boss_InitOperatorScript(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, g_BossOperatorScripts, Boss_RunOperatorScript, g_BossOperatorSoundIds);
    SELF(Actor)->direction = FACING_UP_LEFT;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    Script_AnimStepLoop();
}

/* func_800C19B4 */
MATCH static void Boss_RunOperatorScript(s32 mode) {
    g_BossOperatorScriptHandlers[(u8)mode]();
}

/* func_800C19EC */
MATCH void Boss_OperatorScriptIdle0(void) {
}

/* func_800C19F4 */
MATCH static void Boss_ClearHitDamage(void) {
    ((BattleTurn*)g_Battle.active_turn)->hp_change = 0;
}

/* func_800C1A04 */
MATCH void Boss_OperatorScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A44 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    u8* text;
    u8* message_state;

    switch ((u8)mode) {
        case BOSS_EVENT_RESTART_BEGIN:
            if ((g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) && (g_Battle.target_selector == 0)) {
                g_BattleBossFlags |= 1;
            }
            break;
        case BOSS_EVENT_ACTION_START:
            if (g_Battle.active_battler != 0) {
                break;
            }
            if (g_Battle.action_type != BATTLE_ACTION_ABILITY) {
                break;
            }
            if (g_Battle.action->ability_id != ABILITY_WHELP_BREATH) {
                break;
            }
            text = (u8*)&g_TextVariable14;
            g_BattleResult |= 4;
            g_Game.members[0].u.turn.action_flags.value &= ~BATTLER_ACTION_DRAGON_FORM;
            SYS_CopyString(text, (u8*)&g_Abilities[ABILITY_WHELP_BREATH], 0xC);
            Battle_QueueEvent(1, 1, 0, 0x1E, text);
            message_state  = (u8*)&g_BattleMessageState;
            *message_state = 1;
            SELF_SET(&g_Game.members[0]);
            Script_Select(0x2C);
            g_BattleSelection   = 0x3C;
            g_Battle.phase.mode = BATTLE_MODE_ROUND_END;
            g_Battle.phase.step = 2;
            break;
        case BOSS_EVENT_TURN_END:
            if (g_BattleResult & 4) {
                g_BattleSelection--;
                if ((u8)g_BattleSelection != 0) {
                    return BOSS_EVENT_PENDING;
                }
            }
            break;
        case BOSS_EVENT_TICK:
            if (g_Game.members[0].chr.hp == 0) {
                g_Game.members[0].u.turn.action_flags.volatile_value &= ~BATTLER_ACTION_DRAGON_FORM;
            }
            break;
        case BOSS_EVENT_EFFECTS_LOADED:
            break;
        case BOSS_EVENT_RESTART_END:
            if (g_BattleBossFlags & 1) {
                g_Game.members[0].u.turn.command.type   = BATTLE_ACTION_ABILITY;
                g_Battle.action_type                    = BATTLE_ACTION_ABILITY;
                g_Game.members[0].u.turn.command.target = BATTLE_TARGET_ENEMY_SIDE;
                g_Battle.target_selector                = BATTLE_TARGET_ENEMY_SIDE;
                g_Game.members[0].u.turn.command.id     = ABILITY_WHELP_BREATH;
            }
            break;
        case BOSS_EVENT_BATTLE_RESET:
            g_Game.members[0].u.turn.action_flags.value |= BATTLER_ACTION_DRAGON_FORM;
            break;
    }
    return 0;
}

/* func_800C1CB4 */
MATCH static void Boss_ChooseBattleEnding(void) {
    u8* result;

    result = &g_BattleResult;
    if (*result & BATTLE_RESULT_DEFEAT) {
        g_Game.battle_order      = 6;
        g_ScenarioState.step     = 6;
        g_ScenarioState.sub_step = 50;
    } else {
        g_Game.battle_order = 2;
        g_AreaDrawFlags     = 0;
        *result |= BATTLE_RESULT_NO_BGM;
        g_SaveData.snd_bgm_id = 4;
        g_ScenarioState.sub_step++;
    }
    Battle_EndToArea();
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EndBattle.inc.c"

/* D_800C1D78 */
u8 g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT] = {0x01, 0x88, 0x01, 0x87, 0x01, 0x89,
                                                 0x01, 0x83, 0x01, 0x88, 0x00, 0x00};

/* D_800C1D84 */
u8 g_BossOperatorScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
                                                     0x01, 0x01, 0x01, 0x01, 0x00, 0x00};

/* D_800C1D90 */
u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1D98 */
u16 g_BossOperatorSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1DA0 */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitWorkerScript,       Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1DD0 */
PORT(const)
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_WorkerScriptIdle1,
                                                                  Boss_WorkerScriptIdle2};

/* D_800C1DDC */
PORT(const)
Callback g_BossOperatorModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitOperatorScript,     Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1E0C */
PORT(const)
Callback g_BossOperatorScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_OperatorScriptIdle0, Boss_ClearHitDamage,
                                                                 Boss_OperatorScriptIdle2};
