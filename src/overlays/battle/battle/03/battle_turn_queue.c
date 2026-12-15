/* The turn queue: cancelling and inserting a turn. */
#include "battle_03.h"

/* Rotate one signed work pair according to the mode byte. */
static inline void Battle_RotateWorkPair(PartyMember* work, s32 index_a, s32 index_b) {
    enum {
        ROTATE_NONE,
        ROTATE_90,
        ROTATE_180,
        ROTATE_270
    };

    s32 a;
    s32 b;
    s32 facing = work->facing;

    switch (facing) {
        case ROTATE_NONE:
            return;
        case ROTATE_90:
            a = -work->vars[index_b];
            b = work->vars[index_a];
            break;
        case ROTATE_180:
            a = -work->vars[index_a];
            b = -work->vars[index_b];
            break;
        case ROTATE_270:
            /* Inlining the swap here adds a jump and changes the branch at +0x14. */
            goto rotate_270;
        default:
            return;
    }
    work->vars[index_a] = a;
    work->vars[index_b] = b;
    return;
rotate_270:
    b                   = work->vars[index_a];
    work->vars[index_a] = work->vars[index_b];
    work->vars[index_b] = -b;
}

/* clears the small local/enemy action scratch flags for one battler
 * and removes it from the ranked owner list if present.
 */
/* func_801DD14C */
MATCH void Battle_CancelTurn(u8 battler_index) {
    u8 index;

    if (BATTLER_IS_PLAYER(battler_index)) {
        g_Game.members[battler_index].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_DEFENDING;
        g_Game.members[battler_index].u.turn.command.type = BATTLE_COMMAND_EXAMINE;
        g_Game.members[battler_index].u.turn.action_flags.value &= ~BATTLER_ACTION_ABILITY_ALT_POSE;
    } else {
        u32 damage_flags                                       = ENEMY_COMBATANT(battler_index).turn.damage_flags.value;
        ENEMY_COMBATANT(battler_index).turn.command.type       = BATTLE_COMMAND_EXAMINE;
        ENEMY_COMBATANT(battler_index).turn.damage_flags.value = damage_flags & ~BATTLER_DAMAGE_DEFENDING;
    }

    index = 0u;
    while (index < g_Battle.turn_count) {
        if (battler_index == g_Battle.turn_order[index]) {
            g_Battle.turn_order[index] = GAME_NONE;
        }
        index += 1u;
    }
}

/* func_801DD26C */
MATCH void Battle_InsertTurnFirst(s8 battler) {
    g_Battle.turn_order[--g_Battle.turn_cursor] = battler;
}

/* func_801DD29C */
MATCH void Battle_QueueAttackCommands(void) {
    /* Direct member_index adds a second base and moves the branch target at +0x14. */
    s8* cursor = (s8*)&g_Battle + DECOMP_OFFSETOF(BattleState, command_count);

    enum {
        MEMBER_DISTANCE = DECOMP_OFFSETOF(BattleState, command_count) - DECOMP_OFFSETOF(BattleState, member_index)
    };

    if (*cursor < BATTLE_PARTY_CHARACTERS_COUNT) {
        s8* count = cursor;

        while (*count < BATTLE_PARTY_CHARACTERS_COUNT) {
            u8 member = g_Battle.command_order[*count];
            if (member == GAME_NONE) {
                break;
            }
            count[-MEMBER_DISTANCE]                      = member;
            g_Game.members[member].u.turn.command.type   = BATTLE_COMMAND_ATTACK;
            member                                       = count[-MEMBER_DISTANCE];
            g_Game.members[member].u.turn.command.target = BATTLE_PARTY_CHARACTERS_COUNT;
            (*count)++;
        }
    }
}

/* func_801DD350 */
MATCH void Effect_RotatePosition(PartyMember* work) {
    Battle_RotateWorkPair(work, 0, 1);
}

/* func_801DD3CC */
MATCH void Battle_RotateEscapeVelocity(PartyMember* work) {
    Battle_RotateWorkPair(work, 3, 4);
}

/* func_801DD448 */
MATCH u8 Battle_CanPartyReprisal(void) {
    PartyMember* work;
    u8           threshold;

    if (g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) {
        g_Battle.flags &= ~BATTLE_STATE_REPRISAL_PENDING;
        return 0u;
    }

    work = g_Game.current;
    if ((work->u.turn.damage_flags.value & BATTLER_DAMAGE_EXAMINING) != 0u) {
        return 0u;
    }
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        return 0u;
    }
    if (HAS_STATUS(*work, STATUS_PARALYZED | STATUS_CONFUSED | STATUS_SLEEPING | STATUS_EGG | STATUS_KO)) {
        return 0u;
    }
    if ((g_Battle.action_type == BATTLE_ACTION_ABILITY) && (g_Battle.action_id == ABILITY_TIMED_BLOW)) {
        return 0u;
    }

    if ((g_Battle.action_lock != 0u) &&
        ((g_Game.current->u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u)) {
        return 0u;
    }

    work = g_Game.current;
    if ((work->u.turn.damage_flags.value & BATTLER_DAMAGE_REPRISAL) == 0u) {
        threshold = work->chr.stats.reprisal_chance;
        return (RANDOM_PERCENT()) < threshold;
    }
    return 1u;
}
