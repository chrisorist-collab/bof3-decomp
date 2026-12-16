#ifndef OVERLAY_BOSS_BOSS004_13_H
#define OVERLAY_BOSS_BOSS004_13_H

/* The boss/boss004/13 overlay: one unit per object of the retail link (docs/units.md). */

#define BOSS_STEP_COUNT BOSS_SUB_STEP_COUNT
#include "overlays/boss/boss.h"

#define BOSS004_RODATA_PAD_BYTES 4

/* The scratchpad work area is a PartyMember record in this image. */

extern u8  g_BossCharredScripts[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];
extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss004+13.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

/* Every change must verify every member. */
#define BOSS_RUN_BATTLE_EVENT_BODY(mode)                                                               \
    switch ((mode) & BYTE_MASK) {                                                                      \
        case BOSS_EVENT_ACTION_START:                                                                  \
            if (g_Battle.active_battler != 0) {                                                        \
                break;                                                                                 \
            }                                                                                          \
            if (g_Battle.action_type != BATTLE_ACTION_ABILITY) {                                       \
                break;                                                                                 \
            }                                                                                          \
            if (g_Battle.action->ability_id != ABILITY_WHELP_BREATH) {                                 \
                break;                                                                                 \
            }                                                                                          \
            g_BattleEnemyBattlers[0].hp           = 1;                                                 \
            g_BattleEnemyBattlers[0].stats.max_hp = 1;                                                 \
            g_BattleEnemyBattlers[1].hp           = 1;                                                 \
            g_BattleEnemyBattlers[1].stats.max_hp = 1;                                                 \
            g_Game.members[0].u.turn.action_flags.value &= ~BATTLER_ACTION_DRAGON_FORM;                \
            break;                                                                                     \
        case BOSS_EVENT_RESTART_BEGIN:                                                                 \
            if ((g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) && (g_Battle.target_selector == 0)) { \
                g_BattleBossFlags |= 1;                                                                \
            }                                                                                          \
            break;                                                                                     \
        case BOSS_EVENT_TURN_END:                                                                      \
        case BOSS_EVENT_EFFECTS_LOADED:                                                                \
            break;                                                                                     \
        case BOSS_EVENT_RESTART_END:                                                                   \
            if (g_Battle.boss_flags & 1) {                                                             \
                g_Game.members[0].u.turn.command.type   = BATTLE_COMMAND_ABILITY;                      \
                g_Battle.action_type                    = BATTLE_ACTION_ABILITY;                       \
                g_Game.members[0].u.turn.command.target = BATTLE_TARGET_ENEMY_SIDE;                    \
                g_Battle.target_selector                = BATTLE_TARGET_ENEMY_SIDE;                    \
                g_Game.members[0].u.turn.command.id     = ABILITY_WHELP_BREATH;                        \
            }                                                                                          \
            break;                                                                                     \
        case BOSS_EVENT_BATTLE_RESET:                                                                  \
            g_Game.members[0].u.turn.action_flags.value |= BATTLER_ACTION_DRAGON_FORM;                 \
            break;                                                                                     \
        case BOSS_EVENT_TICK:                                                                          \
            if (g_Game.members[0].chr.hp == 0) {                                                       \
                g_Game.members[0].u.turn.action_flags.value &= ~BATTLER_ACTION_DRAGON_FORM;            \
            }                                                                                          \
            break;                                                                                     \
    }                                                                                                  \
    return 0

/* Routes a miner-boss defeat back to scenario sub-step 0x32, or advances sub-step on victory.
 * Kept as a bare macro: both static inline and do/while(0) add 4 bytes of branch code under GCC 2.7.2. */
#define BOSS_CHOOSE_MINER_ENDING()                              \
    if (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) {       \
        g_Game.battle_order = 7;                                \
        g_Battle.outcome.options |= BATTLE_OPT_RUN_SCENE_PARTY; \
        Battle_EndToArea();                                     \
        g_ScenarioState.sub_step = 0x32;                        \
    } else {                                                    \
        u8* step;                                               \
                                                                \
        step = &g_ScenarioState.sub_step;                       \
        (*step)++;                                              \
        Battle_EndToArea();                                     \
    }

/* Restores a pair of miner boss field actors (`entry0`, `entry1`) from enemy slots 0 and 1 with `mirror` facing. */
#define BOSS_END_PAIR_BATTLE(entry0, entry1, mirror_val)                       \
    if (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) {                      \
        Battle_ShowActorEntry(entry0);                                         \
        Battle_ShowActorEntry(entry1);                                         \
        return;                                                                \
    }                                                                          \
    Battle_ShowActorEntry(entry0);                                             \
    Battle_CopyActorEntry(entry0, (PartyMember*)g_BattleEnemyBattlers, 1);     \
    SELF_SET(Battle_FindActorEntry(entry0));                                   \
    Area_SceneSelectRecord(0x5F);                                              \
    SELF(PartyMember)->scale_flag = 0;                                         \
    SELF(PartyMember)->mirror     = (mirror_val);                              \
    Script_Select(1);                                                          \
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[0].script_pc;       \
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[0].frame_cells;     \
    Battle_ShowActorEntry(entry1);                                             \
    Battle_CopyActorEntry(entry1, (PartyMember*)&g_BattleEnemyBattlers[1], 1); \
    SELF_SET(Battle_FindActorEntry(entry1));                                   \
    Area_SceneSelectRecord(0x5F);                                              \
    SELF(PartyMember)->scale_flag = 0;                                         \
    SELF(PartyMember)->mirror     = (mirror_val);                              \
    Script_Select(1);                                                          \
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[1].script_pc;       \
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[1].frame_cells

#endif
