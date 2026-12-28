/* The result of a hit: the screen shake, the death touch, the damage flags and the damaged mark. */
#include "battle_15.h"
#include "hooks/online.h"

#include "shared/Effect_ShakeScreen.inc.c"

/* Rolls the death touch of weapons 0x1B, 0x3F and 0x44: each unblocked target with death resistance under 6
 * gets damage flag 0x100 at 1 in 12; returns whether any target did. */
/* func_800A8F58 */
MATCH s32 Battle_RollDeathTouch(void) {
    s32 count;
    u8  i;
    s32 weapon;

    count  = 0;
    weapon = g_Game.current->chr.equip.weapon;
    if (weapon != WEAPON_DEATH_CLAWS) {
        if (weapon < 0x40) {
            if (weapon != WEAPON_HIDDEN_DAGGER) {
                return 0;
            }
        } else if (weapon != WEAPON_LIFESTEALER) {
            return 0;
        }
    }
    if (g_Battle.target_selector & BATTLE_TARGET_BOTH_SIDES) {
        if (g_Battle.target_selector & BATTLE_TARGET_PARTY_SIDE) {
            for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                if (!(Battle_SlotIsBlocked(i) & BYTE_MASK)) {
                    if (g_Game.members[i].chr.stats.resistances[RES_INDEX_DEATH] < 6) {
                        if (RANDOM_MOD(12) == 0) {
                            count += 1;
                            g_Game.members[i].u.turn.damage_flags.value |= BATTLER_DAMAGE_HURT_REACTION;
                        }
                    }
                }
            }
        } else {
            for (i = 3; i < 11; i++) {
                if (!(Battle_SlotIsBlocked(i) & BYTE_MASK)) {
                    if (ENEMY_COMBATANT(i).stats.resistances[RES_INDEX_DEATH] < 6) {
                        if (RANDOM_MOD(12) == 0) {
                            count += 1;
                            ENEMY_COMBATANT(i).turn.damage_flags.value |= BATTLER_DAMAGE_HURT_REACTION;
                        }
                    }
                }
            }
        }
        if ((u8)count != 0) {
            return 1;
        }
    } else if (g_Battle.target_selector < 3) {
        if (!(Battle_SlotIsBlocked(g_Battle.target_selector) & BYTE_MASK) &&
            (g_Game.members[g_Battle.target_selector].chr.stats.resistances[RES_INDEX_DEATH] < 6)) {
            if (RANDOM_MOD(12) == 0) {
                g_Game.members[g_Battle.target_selector].u.turn.damage_flags.value |= BATTLER_DAMAGE_HURT_REACTION;
                return 1;
            }
        }
    } else {
        if (!(Battle_SlotIsBlocked(g_Battle.target_selector) & BYTE_MASK) &&
            (ENEMY_COMBATANT(g_Battle.target_selector).stats.resistances[RES_INDEX_DEATH] < 6)) {
            if (RANDOM_MOD(12) == 0) {
                ENEMY_COMBATANT(g_Battle.target_selector).turn.damage_flags.value |= BATTLER_DAMAGE_HURT_REACTION;
                return 1;
            }
        }
    }
    return 0;
}

/* Row field outside this target's include chain: the enemy action id halfword
 * at +0x74 of the 0x118-byte rows indexed by (slot - 3). */

/* Non-volatile alias for the selection-type byte at 0x80146375. Reading it
 * through the target's volatile g_Battle.action_type makes the compiler materialize
 * the zero-extension of every byte load (`andi rX,rX,0xFF`), which retail does
 * not carry; this distinct, non-volatile symbol keeps the retail `lbu` shape.
 * FAKE: non-volatile alias of g_Battle.action_type (same idiom as Battle_ActionHasElement).
 */

/* Non-volatile alias for the result byte at 0x80146384, used by the slot store
 * only. FAKE: the volatile store keeps retail's `li v0,1` out of the `bnez`
 * delay slot (pure C best 98.10%, scheduling at +0x168); the alias reaches
 * 100%.
 */

/* Enemy row view anchored at the status halfword (+0x82) of the 0x118-byte rows. */

/* Influence: while BATTLE_STATE_INFLUENCE is set and g_Battle.influence_target
 * is neither blocked nor the battler itself, a party member, or an enemy that is
 * confused, charging or below 2 intelligence, takes the Influence target: the
 * selector gets it and the function returns false. An enemy's all-target ability
 * takes its side mask and an ability without a target choice takes the enemy
 * itself; those, and every other case, return true and the caller picks the
 * target.
 */
/* func_800A9304 */
MATCH u8 Battle_CheckInfluenceTarget(u8 slot) {
    s32 index;
    u8  action;

    if (!(g_Battle.flags & BATTLE_STATE_INFLUENCE)) {
        return true;
    }
    if (Battle_SlotIsBlocked(g_Battle.influence_target)) {
        return true;
    }
    if (g_Battle.influence_target == slot) {
        return true;
    }
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        /* shared exit: the panel copies the current selection */
        goto copy_selection;
    }
    index = slot - BATTLE_PARTY_CHARACTERS_COUNT;
    if (g_BattleEnemyBattlers[index].stats.intelligence < 2 ||
        (g_BattleEnemyBattlers[index].status & STATUS_CONFUSED) ||
        (g_BattleEnemyBattlers[index].turn.action_flags.value & BATTLER_ACTION_CHARGING)) {
        if (g_Battle.action_type == BATTLE_ACTION_ABILITY) {
            action = g_Abilities[ENEMY_COMBATANT(slot).turn.command.id].targeting_flags;
            if (action & ABILITY_TARGET_FLAG_ALL) {
                if (!(action & ABILITY_TARGET_FLAG_BOTH_SIDES)) {
                    if (g_Battle.influence_target >= BATTLE_PARTY_CHARACTERS_COUNT) {
                        g_Battle.target_selector = BATTLE_TARGET_PARTY_SIDE;
                    } else {
                        g_Battle.target_selector = BATTLE_TARGET_ENEMY_SIDE;
                    }
                } else {
                    g_Battle.target_selector = BATTLE_TARGET_BOTH_SIDES;
                }
                return true;
            }
            if (!(action & ABILITY_TARGET_FLAG_SELECT)) {
                g_Battle.target_selector = slot;
                return true;
            }
        }
    } else {
        /* shared exit: the panel copies the current selection */
        return true;
    }

copy_selection:
    g_Battle.target_selector = g_Battle.influence_target;
    return false;
}

/* func_800A94A8 */
MATCH u8 Battle_PickRandomLivingSlot(void) {
    u8  choices[BATTLE_ENEMY_SLOT_COUNT];
    u8  count;
    u8  slot;
    s32 random_value;

    count = 0u;
    for (slot = 0u; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0u) {
            choices[count] = slot;
            count += 1u;
        }
    }

    PORT(if (count == 0u) { return GAME_NONE; })
    random_value = rand();

    return choices[random_value % count];
}

/* func_800A955C */
MATCH u8 Battle_PickRandomEnemySlot(void) {
    u8  choices[BATTLE_ENEMY_SLOT_COUNT];
    u8  count;
    u8  slot;
    s32 random_value;

    count = 0u;
    for (slot = 3u; slot < 11u; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0u) {
            choices[count] = slot;
            count += 1u;
        }
    }

    PORT(if (count == 0u) { return GAME_NONE; })
    random_value = rand();

    return choices[random_value % count];
}

/* func_800A9610 */
MATCH void Battle_ApplyDamageFlags(u8 target_mask, u16 damage_flags) {
    s32 i;
    u8  slot;
    s32 battler_slot;
    s32 player_flags;
    s32 enemy_flags;

    if (target_mask & 0xC0) {
        if (target_mask & 0x80) {
            i            = 0;
            player_flags = damage_flags;
            do {
                slot = i & BYTE_MASK;
                if (!Battle_SlotIsBlocked(slot)) {
                    s32 member_offset;

                    member_offset                    = slot * sizeof(PartyMember);
                    g_PartyLeaderMode[member_offset] = 0xB;
                    g_Game.members[slot].u.turn.damage_flags.volatile_value |= player_flags;
                    Battle_SetSlotPending(slot);
                }
                i++;
            } while ((u32)(i & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT);
        }
        if (target_mask & 0x40) {
            i           = BATTLE_PARTY_CHARACTERS_COUNT;
            enemy_flags = damage_flags;
            do {
                slot = i & BYTE_MASK;
                if (!Battle_SlotIsBlocked(slot)) {
                    ENEMY_COMBATANT(slot).header.mode = BATTLE_ENEMY_MODE_REACT;
                    ENEMY_COMBATANT(slot).turn.damage_flags.value |= enemy_flags;
                    Battle_SetSlotPending(slot);
                }
                i++;
            } while ((u32)(i & BYTE_MASK) < COMBATANT_COUNT);
        }
    } else {
        slot = target_mask & BYTE_MASK;
        if (!Battle_SlotIsBlocked(slot)) {
            if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
                s32 member_offset;

                battler_slot                     = slot;
                member_offset                    = battler_slot * sizeof(PartyMember);
                g_PartyLeaderMode[member_offset] = 0xB;
                g_Game.members[battler_slot].u.turn.damage_flags.volatile_value |= damage_flags;
                Battle_SetSlotPending(battler_slot);
            } else {
                battler_slot                              = slot;
                ENEMY_COMBATANT(battler_slot).header.mode = BATTLE_ENEMY_MODE_REACT;
                ENEMY_COMBATANT(battler_slot).turn.damage_flags.value |= damage_flags;
                Battle_SetSlotPending(battler_slot);
            }
        }
    }
}

/* marks battlers as damaged: bit 0x80 of the target_mask loops over
 * the three player rows, bit 0x40 over the eleven enemy rows, and a target_mask
 * without bits 0xC0 marks only the one indexed battler.
 */
/* func_800A9820 */
MATCH void Battle_MarkDamaged(u8 target_mask) {
    s32 i;
    u8  index;
    PORT(if (HOOK_ONLINE_RT_MARK_DAMAGED(target_mask)) return;)

    if (target_mask & 0xC0) {
        if (target_mask & 0x80) {
            for (i = 0; (u32)(i & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                index = i & BYTE_MASK;
                if ((Battle_SlotIsBlocked(index) & BYTE_MASK) == 0) {
                    g_Game.members[index].u.turn.damage_flags.value |= BATTLER_DAMAGE_TAKEN;
                }
            }
        }
        if (target_mask & 0x40) {
            for (i = 3; (u32)(i & BYTE_MASK) < COMBATANT_COUNT; i++) {
                index = i & BYTE_MASK;
                if ((Battle_SlotIsBlocked(index) & BYTE_MASK) == 0) {
                    ENEMY_COMBATANT(index).turn.damage_flags.value |= BATTLER_DAMAGE_TAKEN;
                }
            }
        }
    } else {
        index = target_mask & BYTE_MASK;
        if (index < 3U) {
            g_Game.members[index].u.turn.damage_flags.value |= BATTLER_DAMAGE_TAKEN;
            return;
        }
        ENEMY_COMBATANT(index).turn.damage_flags.value |= BATTLER_DAMAGE_TAKEN;
    }
}

/* scans the three local battler slots (0x140 stride) and enemy slots 3-10 (0x118 stride) for an entry with
 * its +0x00 flag and damage-status nibble 0xF0 both set; returns 1 if one exists, else 0.
 */
/* func_800A99AC */
MATCH s32 Battle_AnyDamagePending(void) {
    u8 i;

    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (ACTOR_IN_USE(g_Game.members[i]) &&
            (g_Game.members[i].u.turn.damage_flags.value &
             (BATTLER_DAMAGE_UNK_4 | BATTLER_DAMAGE_UNK_5 | BATTLER_DAMAGE_TAKEN | BATTLER_DAMAGE_NUMBER)) != 0u) {
            return 1;
        }
    }

    for (i = 3; i < COMBATANT_COUNT; i++) {
        u32 index = (i - 3);

        if ((g_BattleEnemyBattlers[index].header.flags & 0x1u) != 0u &&
            (g_BattleEnemyBattlers[index].turn.damage_flags.value &
             (BATTLER_DAMAGE_UNK_4 | BATTLER_DAMAGE_UNK_5 | BATTLER_DAMAGE_TAKEN | BATTLER_DAMAGE_NUMBER)) != 0u) {
            return 1;
        }
    }

    return 0;
}

/* func_800A9A84 */
MATCH s32 Battle_CanUseAbilityOnTarget(void) {
    u32 id;

    id = g_Battle.action->ability_id;
    if (g_Abilities[id].targeting_flags & ABILITY_TARGET_FLAG_ALL) {
        return 0;
    }
    if (Battle_SlotIsBlocked(g_Battle.target_selector)) {
        if (id == 0x4C) {
            return 0;
        }
        if (id == 0x4D) {
            return 0;
        }
        if (id == 0xB4) {
            return 0;
        }
        return id != 0xB5;
    }
    if (id == 0x4C) {
        return 1;
    }
    if (id == 0x4D) {
        return 1;
    }
    if (id != 0xB4) {
        return id == 0xB5;
    }
    return 1;
}

/* func_800A9B44 */
MATCH s32 Battle_CanUseItemOnTarget(void) {
    u16 packed;
    u32 value;

    packed = g_Battle.action->ability_id;
    value  = packed;
    if ((Item_GetFlags(value >> 8, packed & BYTE_MASK) & ITEM_STORY_ITEM) != 0) {
        return 0;
    }
    if ((Battle_SlotIsBlocked(g_Battle.target_selector) & BYTE_MASK) != 0) {
        if (value == 0xE || value == 0x128) {
            return 0;
        }
        return 1;
    }
    if (value == 0xE) {
        return 1;
    }
    return value == 0x128;
}
