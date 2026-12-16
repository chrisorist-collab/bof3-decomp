#ifndef BOSS_FAMILY_H
#define BOSS_FAMILY_H

#include "game.h"
#include "battle/functions.h"
#include "platform/platform.h"

void Battle_CancelTurn(u8 battler_index);

typedef u8 BossEnemyScriptByte;

enum {
    BOSS_SINGLE_STEP_COUNT  = 1,
    BOSS_PAIR_STEP_COUNT    = 2,
    BOSS_SUB_STEP_COUNT     = 3,
    BOSS_SCRIPT_MODE_COUNT  = 3,
    BOSS_ENEMY_ACTION_COUNT = 4,
    BOSS_ENEMY_SOUND_COUNT  = 4,
    BOSS_HIT_STEP_COUNT     = 6,
    BOSS_ENEMY_SCRIPT_COUNT = 12,
};

extern u8 g_BossEnemyScripts[BOSS_ENEMY_SCRIPT_COUNT];

/* Point the current boss enemy at its script, mode handler and sound id table, then start task mode 2. */
static inline void Boss_StartEnemyScript(u8* script, EnemyScriptCallback handler, u16* sound_ids) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, script, handler, sound_ids);
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    Script_AnimStepLoop();
}

/* Boss_StartEnemyScript for a boss whose handler also runs the combatant's action. */
static inline void Boss_StartEnemyScriptAction(u8* script, EnemyScriptCallback handler, u16* sound_ids) {
    EnemyBattler* work;

    work                 = g_BattleCurrentEnemy;
    work->script         = script;
    work->script_handler = handler;
    work->turn.action_flags.value |= BATTLER_ACTION_OWN_MODE;
    work->sound_ids = sound_ids;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    Script_AnimStepLoop();
}

/* Install a boss encounter's ending, battle-end and battle-event hooks. */
#define BOSS_INSTALL_HOOKS(choose_ending, end_battle, run_event) \
    g_Battle.choose_ending_hook = (choose_ending);               \
    g_Battle.end_hook           = (end_battle);                  \
    g_Battle.boss_event_hook    = (run_event)

/* Choose a boss battle ending that advances g_ScenarioState.sub_step on victory. */
#define BOSS_CHOOSE_SCENARIO_ENDING(next_sub_step)         \
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) { \
        g_ScenarioState.sub_step = (next_sub_step);        \
        Battle_EndVictory();                               \
    } else {                                               \
        Battle_EndDefeat();                                \
    }

/* Choose a boss battle ending that stores `next_script_val` in g_ScriptVars[0] on victory. */
#define BOSS_CHOOSE_SCRIPT_ENDING(next_script_val)         \
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) { \
        g_ScriptVars[0] = (next_script_val);               \
        Battle_EndVictory();                               \
    } else {                                               \
        Battle_EndDefeat();                                \
    }

/* The ending hooks of both sets send each live party battler into its ending pose. */
#define BOSS_SEND_PARTY_TO_ENDING_POSE(n)                                                             \
    if (g_Game.members[n].header.flags & 1) {                                                         \
        Battle_CancelTurn(g_Game.members[n].slot);                                                    \
        SELF_SET(&g_Game.members[n]);                                                                 \
        if (g_Game.members[n].chr.status & STATUS_KO) {                                               \
            Script_Switch(g_Game.members[n].facing + 0x1C, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0x1800); \
        } else {                                                                                      \
            Script_Switch(g_Game.members[n].facing + 4, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0x1800);    \
        }                                                                                             \
    }

/* Finishes the boss's defeat. */
#define BOSS_END_DEFEAT()                                                 \
    do {                                                                  \
        EnemyBattler* work;                                               \
                                                                          \
        Script_AnimStepOnce();                                            \
        Battle_DefeatEnemy();                                             \
        work = g_BattleCurrentEnemy;                                      \
        work->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP; \
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;                  \
        ACTOR_SET_MODE(BATTLE_ENEMY_MODE_IDLE);                           \
        SELF(Actor)->header.step = 0;                                     \
        SELF(Actor)->vars[0]     = 0;                                     \
    } while (0)

void Battle_EnemyRunHPChange(void);

#ifndef BOSS_STEP_COUNT
  #define BOSS_STEP_COUNT BOSS_HIT_STEP_COUNT
#endif

extern PORT(const) Callback g_BossStepHandlers[BOSS_STEP_COUNT];
extern PORT(const) Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT];
extern BattleEffect* g_BattleActiveEffect;
extern PORT(const) Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT];
extern PORT(const) Callback g_BossHitStepHandlers[BOSS_HIT_STEP_COUNT];
extern PORT(const) Callback g_BossSubStepHandlers[BOSS_SUB_STEP_COUNT];

#endif
