/* The damage rules: hit rolls, base damage, defense, scaling and poison damage. */
#include "battle_03.h"
#include "hooks/mods.h"

static u32 Battle_RollBaseDamage(u8 attacker_slot, u8 target_slot, u8 skip_reduction);
static u32 Battle_RollHitOnParty(s16 damage, u32 battler_index, u32 target_index);
static u32 Battle_RollHitOnEnemy(s16 damage, u8 attacker, u8 target);
static u32 Battle_CalcPartyDefense(void);
static u32 Battle_ScaleDamage(u32 unused, u8 battler_index, s32 damage_value);

/* func_801DBB78 */
MATCH u32 Battle_ApplyDamage(u8 attacker_slot, u8 target_slot) {
    s32 damage;

    if (BATTLER_IS_PLAYER(target_slot)) {
        g_Game.members[target_slot].u.turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
    } else {
        ENEMY_COMBATANT(target_slot).turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
    }
    damage = Battle_CalcDamage(attacker_slot, target_slot, BATTLE_ELEMENT_FROM_WEAPON);
    if (BATTLER_IS_PLAYER(target_slot)) {
        if (g_Game.members[target_slot].u.turn.damage_flags.value & BATTLER_DAMAGE_HURT_REACTION) {
            damage = g_Game.members[target_slot].chr.hp;
            Battle_QueueEvent(1, 0, 0, 30, s_BattleActionNames[9]);
            g_BattleMessageState = 1;
            g_Game.members[target_slot].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_HURT_REACTION;
        }
        if (damage > 0) {
            if (damage < g_Game.members[target_slot].chr.hp) {
                g_Game.members[target_slot].chr.hp -= damage;
            } else {
                if (damage - g_Game.members[target_slot].chr.hp < g_Game.members[target_slot].chr.willpower) {
                    if (!(g_Game.members[target_slot].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) &&
                        !(g_Game.members[target_slot].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                        g_Game.members[target_slot].u.turn.damage_flags.value |= BATTLER_DAMAGE_WILLPOWER_SURVIVED;
                    }
                }
                g_Game.members[target_slot].chr.hp = 0;
            }
        } else if (g_Game.members[target_slot].chr.hp - damage < g_Game.members[target_slot].chr.stats.max_hp) {
            g_Game.members[target_slot].chr.hp -= damage;
        } else {
            g_Game.members[target_slot].chr.hp = g_Game.members[target_slot].chr.stats.max_hp;
            g_Game.members[target_slot].u.turn.target_flags |= BATTLE_HIT_HP_MAX;
        }
    } else if (ENEMY_COMBATANT(target_slot).hp != 65535) {
        if ((ENEMY_COMBATANT(target_slot).turn.damage_flags.value & BATTLER_DAMAGE_HURT_REACTION) &&
            ENEMY_COMBATANT(target_slot).hp <= 32767) {
            damage = ENEMY_COMBATANT(target_slot).hp;
            Battle_QueueEvent(1, 0, 0, 30, s_BattleActionNames[9]);
            g_BattleMessageState = 1;
            ENEMY_COMBATANT(target_slot).turn.damage_flags.value &= ~BATTLER_DAMAGE_HURT_REACTION;
        }
        if (damage > 0) {
            if (damage < ENEMY_COMBATANT(target_slot).hp) {
                ENEMY_COMBATANT(target_slot).hp -= damage;
            } else {
                ENEMY_COMBATANT(target_slot).hp = 0;
            }
        } else if (ENEMY_COMBATANT(target_slot).hp - damage < ENEMY_COMBATANT(target_slot).stats.max_hp) {
            ENEMY_COMBATANT(target_slot).hp -= damage;
        } else {
            ENEMY_COMBATANT(target_slot).hp = ENEMY_COMBATANT(target_slot).stats.max_hp;
            ENEMY_COMBATANT(target_slot).turn.target_flags |= BATTLE_HIT_HP_MAX;
        }
    }
    if (attacker_slot < 3 && g_Game.members[attacker_slot].character_index == 5 && damage != 0) {
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_SLEEP_SHELLS &&
            !Battle_RollStatusHit(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_SLEEPING);
        }
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_FLASH_SHELLS &&
            !Battle_RollStatusHit(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_BLIND);
        }
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_GAS_SHELLS &&
            !Battle_RollStatusHit(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_CONFUSED);
        }
    }
    return (s16)damage;
}

/* computes one hit's damage: the element id defaults to the attacker's weapon,
 * then the weapon-vs-enemy-type doubling, status reactions, the random spread and the
 * +/-9999 clamp.
 */
/* func_801DC044 */
MATCH s16 Battle_CalcDamage(u8 attacker_slot, u8 target_slot, u16 element_id) {
    DamageSpread spread;
    s16          damage;
    u16          status;
    u8           flags;
    u16*         power;

    spread = g_BattleDamageSpread;
    if (element_id == BATTLE_ELEMENT_FROM_WEAPON) {
        if (BATTLER_IS_PLAYER(attacker_slot)) {
            g_ScratchPad.cells.halves[0] = g_Weapons[g_Game.members[attacker_slot].chr.equip.weapon].element;
        } else {
            g_ScratchPad.cells.halves[0] = 0;
        }
    } else {
        g_ScratchPad.cells.halves[0] = element_id;
    }
    if (BATTLER_IS_PLAYER(attacker_slot)) {
        if (g_Game.members[attacker_slot].u.turn.action_flags.value & BATTLER_ACTION_POWER_BOOST) {
            power = &g_BattleCalcStats[1].power;
            *power += (*power * g_Game.members[attacker_slot].focus_counter) >> 1;
            g_Game.members[attacker_slot].focus_counter = 0;
            g_Game.members[attacker_slot].u.turn.action_flags.value &= ~BATTLER_ACTION_POWER_BOOST;
        }
    } else if (ENEMY_COMBATANT(attacker_slot).turn.action_flags.value & BATTLER_ACTION_POWER_BOOST) {
        power                                        = &g_BattleCalcStats[1].power;
        *power                                       = (*power * ENEMY_COMBATANT(attacker_slot).focus_counter) >> 1;
        ENEMY_COMBATANT(attacker_slot).focus_counter = 0;
        ENEMY_COMBATANT(attacker_slot).turn.action_flags.value &= ~BATTLER_ACTION_POWER_BOOST;
    }
    damage = Battle_RollBaseDamage(attacker_slot, target_slot, 0);
    if (BATTLER_IS_PLAYER(attacker_slot) && !BATTLER_IS_PLAYER(target_slot)) {
        if ((g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DEMONSBANE ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_HOLY_AVENGER ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_ARIES_SPEAR) &&
            ENEMY_COMBATANT(target_slot).enemy_id.byte.family == ENEMY_FAMILY_DEMON) {
            damage *= 2;
        }
        if ((g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGON_BLADE ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGON_SPEAR ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGONFANG) &&
            ENEMY_COMBATANT(target_slot).enemy_id.byte.family == ENEMY_FAMILY_DRAGON) {
            damage *= 2;
        }
    }
    if (BATTLER_IS_PLAYER(target_slot)) {
        status = g_Game.members[target_slot].chr.status;
        flags  = g_Game.members[target_slot].u.turn.damage_flags.value;
    } else {
        status = ENEMY_COMBATANT(target_slot).status;
        flags  = ENEMY_COMBATANT(target_slot).turn.damage_flags.value;
    }
    if (status & (STATUS_PARALYZED | STATUS_CONFUSED | STATUS_SLEEPING)) {
        if (status & STATUS_SLEEPING) {
            g_Battle.wake_cure_flags |= STATUS_SLEEPING;
            if (BATTLER_IS_PLAYER(target_slot)) {
                Battle_CureStatus(g_Game.members[target_slot].slot, STATUS_SLEEPING);
                g_Game.members[target_slot].u.turn.counter = 0;
            } else {
                Battle_CureStatus(ENEMY_COMBATANT(target_slot).slot, STATUS_SLEEPING);
                ENEMY_COMBATANT(target_slot).turn.counter = 0;
            }
            if (damage == 0) {
                damage = 1;
            }
        }
        if (status & STATUS_CONFUSED) {
            g_Battle.wake_cure_flags |= STATUS_CONFUSED;
            if (BATTLER_IS_PLAYER(target_slot)) {
                Battle_CureStatus(g_Game.members[target_slot].slot, STATUS_CONFUSED);
                g_Game.members[target_slot].u.turn.counter = 0;
            } else {
                Battle_CureStatus(ENEMY_COMBATANT(target_slot).slot, STATUS_CONFUSED);
                ENEMY_COMBATANT(target_slot).turn.counter = 0;
            }
            if (damage == 0) {
                damage = 1;
            }
        }
        if ((status & STATUS_PARALYZED) && damage == 0) {
            damage = 1;
        }
    } else if (BATTLER_IS_PLAYER(target_slot)) {
        damage = Battle_RollHitOnParty(damage, attacker_slot, target_slot);
    } else {
        damage = Battle_RollHitOnEnemy(damage, attacker_slot, target_slot);
    }
    if (flags & 0x2) {
        damage = (damage * spread.percent[RANDOM_MOD(8)]) / PERCENT_FULL;
    }
    if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
        damage = damage * 2 + (s16)Battle_RollBaseDamage(attacker_slot, target_slot, 1) / 4;
    }
    if (BATTLER_IS_PLAYER(target_slot) && g_SaveData.party.formation == 2) {
        damage -= damage >> 2;
    }
    if (status & STATUS_POISONED) {
        damage -= damage >> 2;
    }
    if ((status & (STATUS_CONFUSED | STATUS_SLEEPING)) && damage == 0) {
        damage = 1;
    }
    if ((g_Battle.flags & BATTLE_STATE_CRITICAL) && damage == 0) {
        damage = 1;
    }
    if (BATTLER_IS_PLAYER(target_slot)) {
        if (g_Game.members[target_slot].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            damage = 0;
        }
    } else if (ENEMY_COMBATANT(target_slot).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
        damage = 0;
    }
    damage = HOOK_VALUE(HOOK_DAMAGE, damage, attacker_slot, target_slot, element_id);
    if (damage >= HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999) + 1) {
        damage = HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999);
    }
    CLAMP_MIN(damage, -HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999));
    return damage;
}

/* func_801DC73C */
MATCH static u32 Battle_RollHitOnParty(s16 damage, u32 battler_index, u32 target_index) {
    u16 blind;
    /* Using target_index directly saves a2 instead of a0 at +0x10. */
    u32 index = target_index;
    s32 threshold;

    if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
        return damage;
    }

    battler_index &= BYTE_MASK;
    if (BATTLER_IS_PLAYER(battler_index)) {
        blind = g_Game.members[battler_index].chr.status & STATUS_BLIND;
    test_blind:
        /* Retail jumps back here from the enemy load. Joining the tests changes beqz to bnez at +0x78. */
        if (!blind) {
            goto evasion;
        }
        if (!RANDOM_MASK(2)) {
            goto evasion;
        }
        goto miss;
    } else {
        blind = ENEMY_COMBATANT(battler_index).status & STATUS_BLIND;
        goto test_blind;
    }

evasion:
    threshold = g_BattleCalcStats[0].evasion;
    if (threshold < RANDOM_PERCENT()) {
        return damage;
    }

miss:
    g_Game.members[index & BYTE_MASK].u.turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
    return 0u;
}

/* lets the damage through, or blocks it and clears bit 0x10 of the target's flags,
 * by the attacker's status 0x8 roll, the target's 0x4 roll and the battler's accuracy roll.
 */
/* func_801DC894 */
MATCH static u32 Battle_RollHitOnEnemy(s16 damage, u8 attacker, u8 target) {
    u8 threshold;

    if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
        return damage;
    }
    if (BATTLER_IS_PLAYER(attacker)) {
        if (HAS_STATUS(g_Game.members[attacker], STATUS_BLIND) && RANDOM_MASK(2)) {
            ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
            return 0;
        }
    } else if ((ENEMY_COMBATANT(attacker).status & STATUS_BLIND) && RANDOM_MASK(2)) {
        ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
        return 0;
    }
    if (attacker < 3 && (g_Game.members[attacker].u.turn.action_flags.value & BATTLER_ACTION_ALWAYS_HITS)) {
        return damage;
    }
    if ((ENEMY_COMBATANT(target).event_flags & ENEMY_EVENT_EVADE) && (RANDOM_MASK(2))) {
        ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
        return 0;
    }
    if (!BATTLER_IS_PLAYER(attacker)) {
        return damage;
    }
    threshold = g_BattleCalcStats[1].accuracy;
    if (RANDOM_PERCENT() < threshold) {
        return damage;
    }
    ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
    return 0;
}

/* func_801DCAD8 */
MATCH static u32 Battle_RollBaseDamage(u8 attacker_slot, u8 target_slot, u8 skip_reduction) {
    s32 damage;
    s32 band;

    if (attacker_slot < PARTY_SLOT_COUNT) {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - g_BattleCalcStats[0].defense;
        else
            damage = base;
        if (damage < 0)
            damage = 0;
        damage += RANDOM_MASK(1);
    } else if (target_slot < PARTY_SLOT_COUNT) {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - (Battle_CalcPartyDefense() & HALF_MASK);
        else
            damage = base;
        if (damage < 0)
            damage = 0;
        band = damage / -5;
        if (damage >= -4)
            band = 0;
        if (damage < -0x33)
            band = 8;
        damage <<= 8;
        damage += (ENEMY_COMBATANT(attacker_slot).level << 8) * (((RANDOM_MOD(2)) + 2) << 8) /
                  (s_BattleDamageBandDivisors[band & BYTE_MASK] << 8);
        damage >>= 8;
        damage += RANDOM_MASK(1);
    } else {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - g_BattleCalcStats[0].defense;
        else
            damage = base;
        if (damage < 0)
            damage = 0;
        damage += RANDOM_MASK(1);
    }
    return (s16)(Battle_ScaleDamage(attacker_slot, target_slot, damage));
}

/* func_801DCCB0 */
MATCH static u32 Battle_CalcPartyDefense(void) {
    u32 total;
    u32 i;
    u32 sum;
    u16 half;

    total = 0;
    i     = 0;
    if (g_Battle.party_count != 0u) {
        do {
            total += g_Game.members[i & BYTE_MASK].chr.stats.defense;
            i = i + 1u;
        } while ((i & BYTE_MASK) < g_Battle.party_count);
    }
    half = total;
    sum  = half / g_Battle.party_count;
    return (sum + g_BattleCalcStats[0].defense) >> 1u;
}

/* func_801DCD50 */
MATCH static u32 Battle_ScaleDamage(u32 unused, u8 battler_index, s32 damage_value) {
    s32  value;
    s32  damage;
    u32  slot;
    s16* scratch;
    u16  elements;
    s16  element;

    damage = damage_value << 8;
    value  = (0x100 - ((damage / 0x3E800) << 17)) >> 8;
    CLAMP_MIN(value, 0xCD);
    scratch  = g_ScratchPad.cells.halves;
    damage   = ((damage * value) >> 8) * g_BattleDamageMultipliers[RANDOM_MASK(7u)] >> 8;
    elements = *scratch;
    if (elements & (ELEM_FIRE | ELEM_FROST | ELEM_ELECTRIC | ELEM_EARTH | ELEM_WIND)) {
        element = Battle_SumElementDamage(battler_index, elements);
        damage  = (damage * element) / PERCENT_FULL;
    }
    if ((*scratch & ELEM_HOLY) != 0u) {
        if (BATTLER_IS_PLAYER(battler_index)) {
            damage = (damage *
                      g_BattleResistanceRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_HOLY]]) /
                     PERCENT_FULL;
        } else {
            slot   = battler_index - BATTLE_PARTY_CHARACTERS_COUNT;
            damage = (damage * g_BattleResistanceRates[g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_HOLY]]) /
                     PERCENT_FULL;
        }
    }

    if ((damage & BYTE_MASK) >= 0x80) {
        damage += 256;
    }
    return ((damage << 8) >> 16);
}

/* func_801DCEF8 */
MATCH void Battle_SetPoisonDamage(u32 battler_index) {
    s32 damage;

    battler_index &= BYTE_MASK;
    if (BATTLER_IS_PLAYER(battler_index)) {
        if (HAS_STATUS(g_Game.members[battler_index], STATUS_POISONED)) {
            damage                                         = (g_Game.members[battler_index].chr.hp + 5) / 10;
            g_Game.members[battler_index].u.turn.hp_change = damage;
        }
    } else {
        if ((ENEMY_COMBATANT(battler_index).status & STATUS_POISONED) != 0u) {
            damage                                        = (ENEMY_COMBATANT(battler_index).hp + 5) / 10;
            ENEMY_COMBATANT(battler_index).turn.hp_change = damage;
        }
    }
}

/* func_801DCFD0 */
MATCH static void Battle_CopyMembersToCharacters(void) {
    u8 index;

    /* Using g_Game.party_size hoists its address into v1 instead of v0 at +0x0. */
    for (index = 0; index < g_PartySize; index++) {
        g_SaveData.characters[g_Game.members[index].character_index] = g_Game.members[index].chr;
    }
}

/* func_801DD08C */
MATCH void Battle_CopyCharactersToMembers(void) {
    u8 index;

    for (index = 0; index < g_Battle.party_count; index++) {
        g_Game.members[index].chr = g_SaveData.characters[g_Game.members[index].character_index];
    }
}
