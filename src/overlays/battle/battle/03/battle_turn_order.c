/* The turn order: who can act, the order of a round and the target stepping. */
#include "battle_03.h"

static u32 Battle_FindLevelThreshold(u8 compare_value, u32 side);
static u8  Battle_IsBattlerAble(u32 battler_index);
static u8  Battle_IsPartyAgilityHigh(u32 battler_index, u32 average_threshold, u32 max_threshold);
static u8  Battle_IsEnemyAgilityHigh(u32 battler_index, u32 average_threshold, u32 max_threshold);

/* func_801DAAE4 */
MATCH void Battle_BuildTurnOrder(void) {
    BattleRank held;
    u16        total;
    u16        maximum;
    u16        agility;
    u8         index;
    u8         count;
    u8         rank;
    u8         enemy_rank;
    s32        mode;
    u8*        ability_mode;

    total   = 0;
    maximum = 0;
    for (count = 0; count < PARTY_SLOT_COUNT; count++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (g_Game.members[count].u.turn.action_flags.volatile_value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(count)) {
                agility = g_Game.members[count].chr.stats.agility;
                total += agility;
                if (maximum < agility) {
                    maximum = agility;
                }
            }
        }
    }

    for (count = (u8)total >> 8, index = 0; index < PARTY_SLOT_COUNT; index++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (g_Game.members[index].u.turn.action_flags.volatile_value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(index)) {
                g_BattleTurnRanks[count].index = index;
                g_BattleTurnRanks[count].value = 0;
                if (g_Game.members[index].u.turn.command.type == BATTLE_COMMAND_ABILITY) {
                    ability_mode = (u8*)&g_Abilities[g_Game.members[index].u.turn.command.id].type;
                    mode         = *ability_mode;
                    switch (mode) {
                        case 0:
                            g_BattleTurnRanks[count].value = 4;
                            break;
                        case 1:
                        case 3:
                            g_BattleTurnRanks[count].value = 2;
                            break;
                    }
                }
                if (g_Game.members[index].u.turn.command.type == BATTLE_COMMAND_ITEM) {
                    g_BattleTurnRanks[count].value = 1;
                }
                rank = Battle_FindLevelThreshold(g_Game.members[index].chr.level, 1);
                g_BattleTurnRanks[count].value =
                    (s16)(g_BattleTurnRanks[count].value * g_BattleTurnPriorityMultipliers[rank]) / PERCENT_FULL;
                g_BattleTurnRanks[count].value += g_Game.members[index].chr.stats.agility;
                count++;
            }
        }
    }

    for (index = 3; index < 11; index++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (g_BattleEnemyBattlers[index - 3].turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(index)) {
                enemy_rank                     = Battle_FindLevelThreshold(g_BattleEnemyBattlers[index - 3].level, 0);
                g_BattleTurnRanks[count].value = g_BattleEnemyBattlers[index - 3].stats.agility +
                                                 g_BattleEnemyAgilityRolls[enemy_rank][RANDOM_MASK(0xF)];
                g_BattleTurnRanks[count].index = index;
                count++;
            }
        }
    }

    g_Battle.turn_count = count;
    if (count >= 2) {
        for (index = 0; index < g_Battle.turn_count - 1; index++) {
            for (count = index + 1; count < g_Battle.turn_count; count++) {
                if (g_BattleTurnRanks[index].value < g_BattleTurnRanks[count].value) {
                    held                     = g_BattleTurnRanks[index];
                    g_BattleTurnRanks[index] = g_BattleTurnRanks[count];
                    g_BattleTurnRanks[count] = held;
                }
            }
        }
    }

    for (count = 0; count < 11; count++) {
        g_Battle.turn_order[count] = GAME_NONE;
    }
    for (count = 0; count < g_Battle.turn_count; count++) {
        g_Battle.turn_order[count] = g_BattleTurnRanks[count].index;
    }
    g_Battle.turn_cursor = 0;
}

/* computes average/max thresholds for eligible enemy and local
 * battlers, then marks the battlers that pass each threshold pair with the
 * shared `0x8000` state bit.
 */
/* func_801DB058 */
MATCH u8 Battle_FlagPreemptiveTurns(void) {
    u16 local_hits;
    u16 total;
    u16 maximum;
    u8  count;
    u32 index;

    local_hits = 0u;
    total      = 0u;
    maximum    = 0u;
    count      = 0u;
    index      = 3u;
    while ((u8)index < 11u) {
        if (Battle_IsBattlerAble((u8)index) != 0u) {
            u32 slot;
            u16 value;

            slot  = (u8)index - 3u;
            value = g_BattleEnemyBattlers[slot].stats.agility;
            total += value;
            CLAMP_MIN(maximum, value);
            count += 1u;
        }
        index += 1u;
    }

    if (total != 0u) {
        total = total / count;
    }

    count = 0u;
    index = 0u;
    while ((u8)index < 3u) {
        if ((Battle_CanBattlerAct((u8)index) != 0u) && (Battle_IsPartyAgilityHigh((u8)index, total, maximum) != 0u)) {
            g_Game.members[(u8)index].u.turn.action_flags.value |= BATTLER_ACTION_PREEMPTIVE_TURN;
            count += 1u;
        }
        index += 1u;
    }

    if (count != 0u) {
        local_hits += 1u;
    }

    total   = 0u;
    maximum = 0u;
    count   = 0u;
    index   = 0u;
    while ((u8)index < 3u) {
        if (Battle_IsBattlerAble((u8)index) != 0u) {
            u16 value;

            value = g_Game.members[(u8)index].chr.stats.agility;
            total += value;
            CLAMP_MIN(maximum, value);
            count += 1u;
        }
        index += 1u;
    }

    if (total != 0u) {
        total = total / count;
    }

    index = 3u;
    while ((u8)index < 11u) {
        if ((Battle_CanBattlerAct((u8)index) != 0u) && (Battle_IsEnemyAgilityHigh((u8)index, total, maximum) != 0u)) {
            u32 slot;

            slot = (u8)index - 3u;
            g_BattleEnemyBattlers[slot].turn.action_flags.value |= BATTLER_ACTION_PREEMPTIVE_TURN;
        }
        index += 1u;
    }

    return local_hits;
}

/* func_801DB2F8 */
MATCH static u8 Battle_IsBattlerAble(u32 battler_index) {
    u32 index;
    u32 subindex;
    u32 offset;

    index = battler_index & BYTE_MASK;
    if (index < 3u) {
        offset = index * sizeof(PartyMember);
        if (!ACTOR_IN_USE(g_Game.members[index])) {
            return false;
        }
        if (HAS_STATUS(g_Game.members[index], 0x4944u)) {
            return false;
        }
    } else {
        subindex = (battler_index - 3u) & BYTE_MASK;
        offset   = subindex * sizeof(EnemyBattler);
        if ((g_BattleEnemyBattlers[subindex].header.flags & 0x1u) == 0u) {
            return false;
        }
        if ((g_BattleEnemyBattlers[subindex].status &
             (STATUS_PARALYZED | STATUS_SLEEPING | STATUS_PETRIFIED | STATUS_KO)) != 0u) {
            return false;
        }
    }
    return true;
}

/* func_801DB3A0 */
MATCH static u8 Battle_IsPartyAgilityHigh(u32 battler_index, u32 average_threshold, u32 max_threshold) {
    s32 threshold;

    threshold = average_threshold & HALF_MASK;
    battler_index &= BYTE_MASK;
    if ((threshold << 1) <= g_Game.members[battler_index].chr.stats.agility) {
        if (g_Game.members[battler_index].chr.stats.agility >= (max_threshold & HALF_MASK)) {
            return 1;
        }
    }
    return 0;
}

/* func_801DB3E4 */
MATCH static u8 Battle_IsEnemyAgilityHigh(u32 battler_index, u32 average_threshold, u32 max_threshold) {
    s32 threshold;

    threshold     = average_threshold & HALF_MASK;
    battler_index = (battler_index & BYTE_MASK) - 3u;
    if ((threshold << 1) <= g_BattleEnemyBattlers[battler_index].stats.agility) {
        if (g_BattleEnemyBattlers[battler_index].stats.agility >= (max_threshold & HALF_MASK)) {
            return 1;
        }
    }
    return 0;
}

/* func_801DB434 */
MATCH static u32 Battle_FindLevelThreshold(u8 compare_value, u32 side) {
    const volatile u8* base;
    const volatile u8* thresholds;
    u8                 index;

    index = 0u;
    side &= BYTE_MASK;
    base       = g_BattleLevelThresholds;
    thresholds = base + side * BATTLE_LEVEL_THRESHOLD_COUNT;
    while (index < BATTLE_LEVEL_THRESHOLD_COUNT) {
        if (compare_value < thresholds[index]) {
            return index;
        }
        index += 1u;
    }
    return BATTLE_LEVEL_THRESHOLD_COUNT PORT(-1u);
}

/* clears one local/enemy ranking scratch set across all battlers.
 */
/* func_801DB494 */
MATCH void Battle_ClearTurnRecords(void) {
    u8 index;

    index = 0u;
    while (index < 3u) {
        g_Game.members[index].u.turn.command.type       = BATTLE_COMMAND_EXAMINE;
        g_Game.members[index].u.turn.damage_flags.value = 0u;
        index += 1u;
    }

    index = 0u;
    while (index < 8u) {
        g_BattleEnemyBattlers[index].turn.command.type       = BATTLE_COMMAND_EXAMINE;
        g_BattleEnemyBattlers[index].turn.damage_flags.value = 0u;
        index += 1u;
    }
}

/* func_801DB524 */
MATCH u8 Battle_SlotIsBlocked(u32 slot) {
    u32 index;
    u32 subindex;
    u32 offset;

    index = slot & BYTE_MASK;
    if (index < 3u) {
        offset = index * sizeof(PartyMember);
        if ((g_Game.members[index].header.flags & PARTY_MEMBER_FLAG_OCCUPIED) == 0) {
            return true;
        }
        if (HAS_STATUS(g_Game.members[index], STATUS_KO)) {
            return true;
        }
    } else {
        subindex = (slot - 3u) & BYTE_MASK;
        offset   = subindex * sizeof(EnemyBattler);
        if ((g_BattleEnemyBattlers[subindex].header.flags & 0x1u) == 0u) {
            return true;
        }
        if ((g_BattleEnemyBattlers[subindex].status & STATUS_KO) != 0u) {
            return true;
        }
    }
    return false;
}

/* func_801DB5CC */
MATCH u32 Battle_TargetNext(u32 start_slot) {
    u8 i;
    u8 slot;

    if ((u8)start_slot < 3) {
        i = start_slot;
        do {
            slot = i;
            if (Battle_SlotIsBlocked(slot) == 0) {
                return slot;
            }
            i++;
        } while (i < 3);
        for (i = 0; i < (u8)start_slot; i++) {
            slot = i;
            if (Battle_SlotIsBlocked(slot) == 0) {
                return slot;
            }
        }
    } else {
        i = start_slot;
        if ((u8)start_slot < 11) {
            do {
                slot = i;
                if (Battle_SlotIsBlocked(slot) == 0) {
                    return slot;
                }
                i++;
            } while (i < 11);
        }
        for (i = 3; i < (u8)start_slot; i++) {
            slot = i;
            if (Battle_SlotIsBlocked(slot) == 0) {
                return slot;
            }
        }
    }
    return 0xFF;
}

/* func_801DB6F4 */
MATCH u8 Battle_TargetPrev(u8 slot) {
    s8 index;
    s8 wrap;
    u8 candidate;

    if (BATTLER_IS_PLAYER(slot)) {
        for (index = slot; index >= 0; index--) {
            candidate = index;
            if (!Battle_SlotIsBlocked(candidate)) {
                return candidate;
            }
        }
        wrap = slot;
        for (index = 2; wrap < index; index--) {
            candidate = index;
            if (!Battle_SlotIsBlocked(candidate)) {
                return candidate;
            }
        }
        return 0xFF;
    }
    for (index = slot; index >= 3; index--) {
        candidate = index;
        if (!Battle_SlotIsBlocked(candidate)) {
            return candidate;
        }
    }
    wrap = slot;
    for (index = 10; wrap < index; index--) {
        candidate = index;
        if (!Battle_SlotIsBlocked(candidate)) {
            return candidate;
        }
    }
    return 0xFF;
}

/* reports whether one battler slot is selectable: checks its group (local below three, enemy otherwise)
 * against that group's flag byte, gate halfword and stage word, and accepts only when the selection byte is neither
 * the slot's own group nor 3.
 */
/* func_801DB844 */
MATCH u8 Battle_CanBattlerCommand(u32 battler_index) {
    u8  index;
    u32 offset;
    u8  group;

    index = battler_index & BYTE_MASK;
    if (index < 3u) {
        offset = index * sizeof(PartyMember);
        if (!ACTOR_IN_USE(g_Game.members[index])) {
            return false;
        }
        if (HAS_STATUS(g_Game.members[index], 0x4964u)) {
            return false;
        }
        if (g_Battle.action_lock != 0u &&
            (g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u) {
            return false;
        }
        if ((g_Game.members[index].u.turn.action_flags.value &
             (BATTLER_ACTION_DRAGON_FORM_QUEUED | BATTLER_ACTION_CHARGING | BATTLER_ACTION_DRAGON_FORM_BERSERK)) !=
            0u) {
            return false;
        }
        group = 2u;
        if (g_Battle.outcome.surprise != group && g_Battle.outcome.surprise != 3u) {
            return true;
        }
    } else {
        index  = (battler_index - 3u) & BYTE_MASK;
        offset = index * sizeof(EnemyBattler);
        if ((g_BattleEnemyBattlers[index].header.flags & 0x1u) == 0u) {
            return false;
        }
        if ((g_BattleEnemyBattlers[index].status &
             (STATUS_PARALYZED | STATUS_CONFUSED | STATUS_SLEEPING | STATUS_PETRIFIED | STATUS_KO)) != 0u) {
            return false;
        }
        if (g_Battle.action_lock != 0u &&
            (g_BattleEnemyBattlers[index].turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u) {
            return false;
        }
        if ((g_BattleEnemyBattlers[index].turn.action_flags.value & BATTLER_ACTION_CHARGING) != 0u) {
            return false;
        }
        group = 1u;
        if (g_Battle.outcome.surprise != group && g_Battle.outcome.surprise != 3u) {
            return true;
        }
    }
    return false;
}

/* reports whether battler_index's work record (local below 3, enemy otherwise) is available and not
 * suppressed and the mode byte equals neither the record's own mode (2 local, 1 enemy) nor 3. FAKE: the mode byte is
 * copied per arm into a word temporary: each arm re-reads the global and hands the value plus the arm's mode constant
 * to one shared comparison, which keeps the re-read in the arm and the constant in a register at the merged tail.
 */
/* func_801DB9E4 */
MATCH u8 Battle_CanBattlerAct(u32 battler_index) {
    u8  index;
    u8  mode;
    u32 value;

    index = battler_index;
    if (index < 3u) {
        if (ACTOR_IN_USE(g_Game.members[index]) && !HAS_STATUS(g_Game.members[index], 0x4944u) &&
            (g_Battle.action_lock == 0u ||
             (g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) != 0u)) {
            value = g_Battle.outcome.surprise;
            mode  = 2u;
        } else {
            return false;
        }
    } else {
        index = (battler_index - 3u);
        if ((g_BattleEnemyBattlers[index].header.flags & 0x1u) != 0u &&
            (g_BattleEnemyBattlers[index].status &
             (STATUS_PARALYZED | STATUS_SLEEPING | STATUS_PETRIFIED | STATUS_KO)) == 0u &&
            (g_Battle.action_lock == 0u ||
             (g_BattleEnemyBattlers[index].turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) != 0u)) {
            value = g_Battle.outcome.surprise;
            mode  = 1u;
        } else {
            return false;
        }
    }
    if (value == mode || value == 3u) {
        return false;
    }
    return true;
}

/* func_801DBB20 */
MATCH static PartyMember* Battle_FindPartyMember(u8 selector) {
    u8 i;

    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (g_Game.members[i].chr.character_id == selector) {
            return &g_Game.members[i];
        }
    }

    return NULL;
}
