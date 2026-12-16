#ifndef BATTLE_HANDLERS_H
#define BATTLE_HANDLERS_H

#include "common/callback.h"

/* The moments of a boss encounter at which battle/battle/03 calls the boss overlay's g_Battle.boss_event_hook. */
typedef enum BossEvent {
    BOSS_EVENT_RESTART_BEGIN,  /* the battle restarts */
    BOSS_EVENT_ACTION_START,   /* a chosen action begins */
    BOSS_EVENT_TURN_END,       /* the turn's hand-off wait is over; the hook may keep it pending */
    BOSS_EVENT_TICK,           /* every frame of a running battle mode */
    BOSS_EVENT_EFFECTS_LOADED, /* the battle effect overlay finished loading */
    BOSS_EVENT_RESTART_END,    /* the restart message is up */
    BOSS_EVENT_BATTLE_RESET,   /* the battle state is reset */
    BOSS_EVENT_COUNT
} BossEvent;

/* Mode argument passed to EnemyBattler.script_handler (g_Boss*ScriptHandlers[3]). */
typedef enum BossScriptHook {
    BOSS_SCRIPT_CHOOSE = 0, /* after target selection, before committing the command */
    BOSS_SCRIPT_HIT    = 1, /* after applying damage or a queued hit */
    BOSS_SCRIPT_TICK   = 2, /* every frame while the enemy battler is past init */
    BOSS_SCRIPT_COUNT  = 3,
} BossScriptHook;

/* The hook's reply to BOSS_EVENT_TURN_END while the boss still runs its own event. */
#define BOSS_EVENT_PENDING 0xFF

typedef u8 (*BossEventCallback)(u32 event);

/* func_800AC844 */
void Battle_ShowActorEntry(u8 entry_id);
/* func_800ACFF4 */
void Battle_ClearActor(void);
/* func_801DDED8 */
void Battle_EndVictory(void);
/* func_801DDF00 */
void Battle_EndDefeat(void);
/* func_801DDF28 */
void Battle_EndToArea(void);
void Battle_ClearSlotPending(u32 slot);
/* func_801E2314 */
void Battle_RequestEnemyScript(u32 script_index);
/* func_801E30F8 */
u8   Battle_IsEnemyBlocked(void);
/* func_801E3160 */
u8   Battle_IsEnemyBlockedOnce(void);
/* func_801E54EC */
void Battle_DefeatEnemy(void);
/* func_801E567C */
void Battle_ResetEnemyTurn(void);
/* func_801E5704 */
void Battle_TriggerCritical(void);
/* Battle_DrawBlackScreen */
#endif
