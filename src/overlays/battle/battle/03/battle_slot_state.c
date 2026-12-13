/* The turn cursor, the stat and rate scaling and the pending state of the battle slots. */
#include "battle_03.h"
#include "hooks/mods.h"

/* func_801DDFEC */
MATCH void Battle_RestoreQueuedItem(u32 battler_index) {
    u32 index;
    u32 battler;
    u32 substate;

    if ((battler_index & BYTE_MASK) >= 3u) {
        return;
    }
    index = g_Battle.turn_cursor - 1u;
    /* enter the scan at its bound test */
    goto check;
    for (;;) {
    body:
        battler = g_Battle.turn_order[index & BYTE_MASK];
        if (battler == (battler_index & BYTE_MASK)) {
            if (g_Game.members[battler].u.turn.command.type != BATTLE_COMMAND_ITEM) {
                return;
            }
            substate = g_Game.members[battler].u.turn.command.id;
            if ((substate >> 8) != 0u) {
                return;
            }
            Battle_RestoreItem(g_Game.members[battler].u.turn.choice, substate);
            return;
        }
        index += 1u;
    check:
        if ((index & BYTE_MASK) < g_Battle.turn_count) {
            /* next ranked owner */
            goto body;
        }
        return;
    }
}

/* func_801DE0AC */
MATCH s16 Battle_ScaleStat(s32 stat, s32 percent) {
    s32 scaled;

    scaled = (stat * percent) / PERCENT_FULL;
    if (scaled >= HOOK_VALUE(HOOK_LIMIT_STAT, 999) + 1) {
        scaled = HOOK_VALUE(HOOK_LIMIT_STAT, 999);
    }
    CLAMP_MIN(scaled, 0);
    return scaled;
}

/* func_801DE0F8 */
MATCH s16 Battle_ScaleByPercent(s32 base, s32 percent) {
    s32 scaled;

    scaled = (base * percent) / PERCENT_FULL;
    if (scaled >= HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999) + 1) {
        scaled = HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999);
    }
    CLAMP_MIN(scaled, 0);
    return scaled;
}

/* func_801DE144 */
MATCH s16 Battle_ScaleRate(s32 base, s32 percent) {
    s32 scaled;

    scaled = (base * percent) / PERCENT_FULL;
    if (scaled >= 101) {
        scaled = 100;
    }
    CLAMP_MIN(scaled, 0);
    return scaled;
}

/* func_801DE190 */
MATCH void Battle_SetSlotPending(u32 slot) {
    u16* pending_bits = &g_Battle.pending_slot_flags;

    *pending_bits |= BIT(slot);
}

/* func_801DE1B0 */
MATCH void Battle_ClearSlotPending(u32 slot) {
    u16* pending_bits = &g_Battle.pending_slot_flags;

    *pending_bits &= ~(1u << slot);
}

/* Arms a queued action for every live battler: copies the battler's work
 * record into the next free queued slot and seeds the slot's handler-index bytes.
 */
/* func_801DE1D4 */
MATCH void Battle_StartBattlerGhosts(void) {
    u8  index;
    u32 slot;
    s32 enemy;

    for (index = 0; index < COMBATANT_COUNT; index++) {
        if (index < 3) {
            if (!ACTOR_IN_USE(g_Game.members[index])) {
                continue;
            }
            if (g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_OWN_MODE) {
                continue;
            }
            slot                                       = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 7);
            *(Battler*)&g_BattleEffects[(u8)slot]      = *(Battler*)&g_Game.members[index];
            (&g_BattleEffects[(u8)slot])->target.party = &g_Game.members[index];
            SELF_SET(&g_Game.members[index]);
        } else {
            if (Battle_SlotIsBlocked(index)) {
                continue;
            }
            enemy = index - 3;
            if (g_BattleEnemyBattlers[enemy].turn.action_flags.value & BATTLER_ACTION_OWN_MODE) {
                continue;
            }
            slot                                       = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 7);
            *(Battler*)&g_BattleEffects[(u8)slot]      = *(Battler*)&g_BattleEnemyBattlers[enemy];
            (&g_BattleEffects[(u8)slot])->target.enemy = &ENEMY_COMBATANT(index);
            SELF_SET(&ENEMY_COMBATANT(index));
        }
        (&g_BattleEffects[(u8)slot])->effect_type    = 7;
        (&g_BattleEffects[(u8)slot])->slot_mode      = 0;
        (&g_BattleEffects[(u8)slot])->header.mode    = 0;
        (&g_BattleEffects[(u8)slot])->header.step    = 0;
        (&g_BattleEffects[(u8)slot])->action_step    = 3;
        (&g_BattleEffects[(u8)slot])->tint.rgb.flags = 0;
        (&g_BattleEffects[(u8)slot])->tint.rgb.r     = 0;
        (&g_BattleEffects[(u8)slot])->tint.rgb.b     = 0;
        (&g_BattleEffects[(u8)slot])->tint.rgb.g     = 0;
    }
}
