/* The usable abilities: healing and curing, and the ability use dispatch. */
#include "start_08.h"
#include "hooks/online.h"

/* func_801E7934 */
MATCH s32 Menu_Ability_RestoreHPByInt20(s32 character_index, s32 target_index, s32 record_index) {
    s32 intelligence;
    u16 amount;
    u8  updated;
    s32 outcome;

    intelligence = g_SaveData.characters[character_index & BYTE_MASK].stats.intelligence;
    amount       = (intelligence + 0x64) / 5;
    updated      = Char_HPRestore(target_index & BYTE_MASK, amount, record_index & BYTE_MASK) & BYTE_MASK;
    outcome      = 4;
    if (updated) {
        outcome = 1;
    }
    return outcome;
}

/* func_801E79A8 */
MATCH s32 Menu_Ability_RestoreHPByInt40(s32 character_index, s32 quarter_limit, s32 record_index) {
    s32        result;
    u16        restore_hp;
    Character* rec;

    rec        = &g_SaveData.characters[character_index & BYTE_MASK];
    restore_hp = (rec->stats.intelligence + 0x64) * 0x28 / PERCENT_FULL;

    if (Char_HPRestore(quarter_limit & BYTE_MASK, restore_hp & HALF_MASK, record_index & BYTE_MASK) & BYTE_MASK) {
        result = 1;
    } else {
        result = 4;
    }

    return result;
}

/* func_801E7A28 */
MATCH s32 Menu_Ability_RestoreHPFull(s32 caster_index, s32 target_index, s32 use_battle_record) {
    s32 result;

    if (Char_HPRestore(target_index & BYTE_MASK, 0, use_battle_record & BYTE_MASK) & BYTE_MASK) {
        result = 1;
    } else {
        result = 4;
    }

    return result;
}

/* func_801E7A60 */
MATCH s32 Menu_Ability_RestoreHPByInt40Party(s32 character_index, s32 intelligence_step, s32 slot_count) {
    u8  index;
    u8  updated;
    u16 amount;
    s32 result;

    updated = 0;
    index   = 0;
    for (; index < Party_CountOrder(PARTY_ORDER_FIELD); index++) {
        amount =
            (((g_SaveData.characters[character_index & BYTE_MASK].stats.intelligence + 0x64) * 0x28) / PERCENT_FULL);
        updated |= Char_HPRestore(g_Game.members[index].character_index, amount, slot_count & BYTE_MASK);
    }
    result = 4;
    if (updated) {
        result = 1;
    }
    return result;
}

/* func_801E7B48 */
MATCH s32 Menu_Ability_RestoreHPByInt120Party(s32 caster_index, s32 target_index, s32 use_battle_record) {
    u32 index;
    u8  count;
    s32 i;
    s32 found;
    s32 use_battle_copy;
    s32 result;

    use_battle_copy = use_battle_record;
    found           = 0;
    i               = 0;
    for (;;) {
        count = Party_CountOrder(PARTY_ORDER_FIELD);
        index = i & BYTE_MASK;
        if (index >= count) {
            break;
        }
        i++;
        found |= Char_HPRestore(
            g_Game.members[index].character_index,
            ((g_SaveData.characters[caster_index & BYTE_MASK].stats.intelligence + 0x64) * 0x78 / PERCENT_FULL) &
                HALF_MASK,
            use_battle_copy & BYTE_MASK);
    }
    result = 4;
    if (found & BYTE_MASK) {
        result = 1;
    }
    return result;
}

/* func_801E7C38 */
MATCH s32 Menu_Ability_CurePoison(s32 caster_index, s32 target_index, s32 use_battle_record) {
    s32 result;

    if (Char_ClearStatus(target_index & BYTE_MASK, STATUS_POISONED, use_battle_record & BYTE_MASK) & BYTE_MASK) {
        result = 1;
    } else {
        result = 4;
    }

    return result;
}

/* func_801E7C70 */
MATCH s32 Menu_Ability_NoEffect(s32 unused_caster, s32 unused_target, s32 unused_record) {
    return 4;
}

/* func_801E7C78 */
MATCH s32 Menu_Ability_CureConfusionPoison(s32 caster_index, s32 target_index, s32 use_battle_record) {
    s32 result;

    if (Char_ClearStatus(target_index & BYTE_MASK, 0xA0U, use_battle_record & BYTE_MASK) & BYTE_MASK) {
        result = 1;
    } else {
        result = 4;
    }

    return result;
}

/* func_801E7CB0 */
MATCH s32 Menu_Ability_RestoreHPFullCureConfusionPoison(s32 caster_index, s32 target_index, s32 use_battle_record) {
    s32 result;
    u8  target;
    u8  use_battle;

    target     = target_index;
    use_battle = use_battle_record;
    result     = Char_HPRestore(target, 0, use_battle);
    result |= Char_ClearStatus(target, STATUS_CONFUSED | STATUS_POISONED, use_battle);
    result &= BYTE_MASK;
    if (result == 0) {
        return 4;
    }
    return 1;
}

/* The 0xA4-byte rows of g_Characters are Character records (include/game/character.h); the 0x140-byte rows of D_80145F04 carry the same AP halfword at +0x16. */

/* func_801E7D20 */
MATCH s32 Menu_Ability_Use(s32 character_index, s32 target_index, s32 ability_id, s32 use_battle_record) {
    Character* record;
    s32        character;
    u8         ability;
    s32        cost;

    if (use_battle_record & BYTE_MASK) {
        record = &g_Game.members[character_index & BYTE_MASK].chr;
    } else {
        record = &g_SaveData.characters[character_index & BYTE_MASK];
    }

    ability = ability_id;
    cost    = Char_AbilityGetCost(character_index & BYTE_MASK, ability, 0) & BYTE_MASK;
    if (record->ap < (u32)cost) {
        return 0;
    }

    if ((u32)((ability_id - ABILITY_HEAL) & BYTE_MASK) < 6) {
        cost = ability_id - 0x45;
    } else if ((u32)((ability_id + 0x52) & BYTE_MASK) < 6) {
        cost = ability_id + 0x53;
    } else if (ability == ABILITY_REMEDY || ability == ABILITY_REMEDY_SKILL) {
        cost = 8;
    } else if (ability == ABILITY_NOTING_80) {
        cost = 7;
    } else {
        cost = (ability == ABILITY_CURE) ? 9 : 0;
    }

    character = character_index & BYTE_MASK;
    ability =
        g_MenuAbilityUseHandlers[cost & BYTE_MASK](character, target_index & BYTE_MASK, use_battle_record & BYTE_MASK);
    if ((ability & BYTE_MASK) == 1 || (ability & BYTE_MASK) == 5) {
        record->ap -= Char_AbilityGetCost(character, ability_id & BYTE_MASK, 0) & BYTE_MASK;
        if(!use_battle_record)HOOK_ONLINE_FIELD_MUTATION();
    }

    return ability & BYTE_MASK;
}

/* func_801E7EB4 */
MATCH s32 Menu_Item_CannotUse(s32 unused_character, s32 unused_record) {
    return 2;
}

/* func_801E7EBC */
MATCH s32 Menu_Item_RestoreHP20(s32 character_index, s32 record_index) {
    return (Char_HPRestore(character_index & BYTE_MASK, 20, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}
