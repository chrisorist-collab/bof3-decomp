/* The effects of the usable items: healing, curing, reviving and stat boosts. */
#include "start_08.h"
#include "hooks/mods.h"

static inline Character* Menu_PickPartyRecord(s32 character_index, s32 record_index) {
    if ((record_index & BYTE_MASK) == 0) {
        return &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        return &g_Game.members[character_index & BYTE_MASK].chr;
    }
}

/* func_801E7EF0 */
MATCH s32 Menu_Item_RestoreHP40(s32 character_index, s32 record_index) {
    return (Char_HPRestore(character_index & BYTE_MASK, 40, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E7F24 */
MATCH s32 Menu_Item_RestoreHP100(s32 character_index, s32 record_index) {
    return (Char_HPRestore(character_index & BYTE_MASK, 100, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E7F58 */
MATCH s32 Menu_Item_RestoreHPFull(s32 character_index, s32 record_index) {
    return (Char_HPRestore(character_index & BYTE_MASK, 0, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* Glyph tables and the per-record meter step used by the prompt loop. */

/* func_801E7F8C */
MATCH s32 Menu_Item_RestoreHP100Party(s32 slot_count, s32 record_index) {
    u8  i;
    s32 result;

    result = 0;
    for (i = 0; i < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK); i++) {
        result |=
            Char_HPRestore(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][i]], 100, record_index & BYTE_MASK);
    }
    return -((result & BYTE_MASK) == 0) & 0x3;
}

/* func_801E8020 */
MATCH s32 Menu_Item_RestoreAP20(s32 character_index, s32 record_index) {
    return (Char_APRestore(character_index & BYTE_MASK, 20, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8054 */
MATCH s32 Menu_Item_RestoreAP100(s32 character_index, s32 record_index) {
    return (Char_APRestore(character_index & BYTE_MASK, 100, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8088 */
MATCH s32 Menu_Item_RestoreHP5CureStatusChance(s32 character_index, s32 record_index) {
    s32        mode;
    s32        index;
    s32        restored;
    s32        restored_byte;
    Character* record;

    index    = character_index & BYTE_MASK;
    mode     = record_index & BYTE_MASK;
    restored = Char_HPRestore(index, 5, mode);
    if (mode == 0) {
        record = &g_SaveData.characters[index];
    } else {
        record = &g_Game.members[index].chr;
    }
    if (record->status & (STATUS_POISONED | STATUS_CONFUSED)) {
        restored |= 1;
        if ((RANDOM_PERCENT()) < 0x1E) {
            Char_ClearStatus(character_index & BYTE_MASK, 0xA0U, record_index & BYTE_MASK);
        }
        restored_byte = restored & BYTE_MASK;
    } else {
        restored_byte = restored & BYTE_MASK;
    }
    return -(restored_byte == 0) & 0x3;
}

/* func_801E81A0 */
MATCH s32 Item_CurePoison(s32 character_index, s32 record_index) {
    return (Char_ClearStatus(character_index, STATUS_POISONED, record_index) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E81D4 */
MATCH s32 Item_CureBlind(s32 character_index, s32 record_index) {
    return (Char_ClearStatus(character_index, STATUS_BLIND, record_index) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8208 */
MATCH s32 Menu_Item_CurePetrify(s32 character_index, s32 use_battle_copy) {
    return (Char_ClearStatus(character_index, STATUS_PETRIFIED, use_battle_copy) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E823C */
MATCH s32 Menu_Item_CureConfusionPoison(s32 character_index, s32 use_battle_copy) {
    return (Char_ClearStatus(character_index, STATUS_CONFUSED | STATUS_POISONED, use_battle_copy) & BYTE_MASK) == 0 ? 3
                                                                                                                    : 0;
}

/* func_801E8270 */
MATCH s32 Item_Revive(s32 character_index, s32 record_index) {
    Character* rec;

    if ((record_index & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    rec->hp = 1;
    return -((Char_ClearStatus(character_index & BYTE_MASK, STATUS_KO, record_index & BYTE_MASK) & BYTE_MASK) == 0) &
           0x3;
}

/* func_801E82F8 */
MATCH s32 Menu_Item_RestoreHPFullCureStatusParty(s32 first_index, s32 last_index) {
    u8 flags;
    u8 id;
    u8 i;
    u8 last;

    last  = last_index;
    flags = 0;
    for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        id = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][i]];
        flags |= Char_ClearStatus(id, STATUS_CONFUSED | STATUS_POISONED, last);
        flags |= Char_HPRestore(id, 0, last);
    }
    return (flags & BYTE_MASK) == 0 ? 3 : 0;
}

#define ITEM_ADD_STAT_BODY(add_stat, field)                               \
    Character* rec = Menu_PickPartyRecord(character_index, record_index); \
    u8         a   = add_stat(&rec->base.field, 1);                       \
    u8         b   = add_stat(&rec->stats.field, 1);                      \
    if ((a != 0) || (b != 0)) {                                           \
        return 0;                                                         \
    }                                                                     \
    return 4

/* func_801E83AC */
MATCH s32 Item_AddMaxHP(s32 character_index, s32 record_index) {
    ITEM_ADD_STAT_BODY(Char_AddCappedStat, max_hp);
}

/* func_801E8448 */
MATCH s32 Item_AddMaxAP(s32 character_index, s32 record_index) {
    ITEM_ADD_STAT_BODY(Char_AddCappedStat, max_ap);
}

/* func_801E84E4 */
MATCH s32 Item_AddPower(s32 character_index, s32 record_index) {
    ITEM_ADD_STAT_BODY(Char_AddStat, power);
}

/* func_801E8580 */
MATCH s32 Item_AddDefense(s32 character_index, s32 record_index) {
    ITEM_ADD_STAT_BODY(Char_AddStat, defense);
}

/* func_801E861C */
MATCH s32 Item_AddAgility(s32 character_index, s32 record_index) {
    ITEM_ADD_STAT_BODY(Char_AddStat, agility);
}

/* func_801E86B8 */
MATCH s32 Item_AddIntelligence(s32 character_index, s32 record_index) {
    ITEM_ADD_STAT_BODY(Char_AddStat, intelligence);
}

#undef ITEM_ADD_STAT_BODY

/* func_801E8754 */
MATCH s32 Item_AddWillpower(s32 character_index, s32 record_index) {
    Character* rec;
    u8         a;
    u8         b;

    if ((record_index & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    a = Char_AddWillpower((&rec->base.willpower), 1);
    b = Char_AddWillpower((&rec->stats.willpower), 1);
    if ((a != 0) || (b != 0)) {
        return 0;
    }
    return 4;
}

/* First shop record table; the fade helper lives in the EXE overlay. */

/* func_801E87F0 */
MATCH s32 Menu_Item_AddFatigueFullHP(s32 record_index, s32 use_battle_record) {
    Character* rec;
    u16        current;
    u16        limit;

    if ((use_battle_record & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[record_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[record_index & BYTE_MASK].chr;
    }
    limit   = rec->stats.max_hp;
    current = rec->hp;
    if (current == limit) {
        return 3;
    }
    if (rec->fatigue < 9) {
        rec->fatigue = (rec->fatigue + 1);
        Char_RebuildStats(rec);
        rec->hp = rec->stats.max_hp;
    } else if (current < limit) {
        rec->hp = limit;
    } else {
        return 3;
    }
    return 0;
}

/* func_801E88AC */
MATCH s32 Menu_Item_RestoreHP1(s32 character_index, s32 record_index) {
    return (Char_HPRestore(character_index & BYTE_MASK, 1, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E88E0 */
MATCH s32 Menu_Item_RestoreAP5(s32 character_index, s32 record_index) {
    return (Char_APRestore(character_index & BYTE_MASK, 5, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8914 */
MATCH s32 Menu_Item_RestoreHP80(s32 character_index, s32 record_index) {
    return (Char_HPRestore(character_index & BYTE_MASK, 80, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8948 */
MATCH s32 Menu_Item_RestoreHP80Party(s32 slot_count, s32 record_index) {
    u8  i;
    s32 changed;

    changed = 0;
    for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        changed |=
            Char_HPRestore(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][i]], 80, record_index & BYTE_MASK);
    }
    return (changed & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E89DC */
MATCH s32 Menu_Item_RestoreHP240Party(s32 slot_count, s32 record_index) {
    u8  i;
    s32 changed;

    changed = 0;
    for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        changed |=
            Char_HPRestore(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][i]], 240, record_index & BYTE_MASK);
    }
    return (changed & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8A70 */
MATCH s32 Item_CurePoisonParty(s32 slot_count, s32 record_index) {
    u8  i;
    s32 changed;

    changed = 0;
    for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        changed |=
            Char_ClearStatus(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][i]], STATUS_POISONED, record_index);
    }
    return (changed & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8B04 */
MATCH s32 Menu_Item_RestoreAP40(s32 character_index, s32 record_index) {
    return (Char_APRestore(character_index & BYTE_MASK, 40, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8B38 */
MATCH s32 Menu_Item_RestoreAP5Alt(s32 character_index, s32 record_index) {
    return (Char_APRestore(character_index & BYTE_MASK, 5, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8B6C */
MATCH s32 Menu_Item_RestoreHP5(s32 character_index, s32 record_index) {
    return (Char_HPRestore(character_index & BYTE_MASK, 5, record_index & BYTE_MASK) & BYTE_MASK) == 0 ? 3 : 0;
}

/* func_801E8BA0 */
MATCH s32 Menu_Item_UseFaerieTiara(s32 unused_character, s32 unused_record) {
    s32  bit_index;
    u8*  counter_byte;
    u8*  bitset;
    u8*  counter_address;
    u16* global_counter;

    Item_Add(ITEM_CATEGORY_ITEM, ITEM_FAERIE_TIARA, 1, 0);
    bit_index       = GAME_NONE;
    bitset          = g_SaveData.scene_event_flags;
    counter_address = &g_MenuWarpAreaId;
    /* FAKE: keep pointer in register. */
    FAKE_BARRIER();
    counter_byte = counter_address;
    /* FAKE: keep saved pointer live. */
    FAKE_BARRIER();
    global_counter      = &g_GameEntrySubstate;
    g_MenuStep.sub_step = 0xA;
    *counter_byte       = 0xB9;
    *global_counter += 1;
    do {
        if (SYS_TestFlag(bitset, bit_index) != 0) {
            break;
        }
        bit_index -= 1;
        *counter_byte -= 1;
    } while (bit_index >= 246);
    g_SaveData.return_point.x       = g_Game.members[0].pos.x.fixed;
    g_SaveData.return_point.y       = g_Game.members[0].pos.y.fixed;
    g_SaveData.return_point.area_id = g_GameArea.area_id;
    return 0;
}

/* func_801E8C88 */
MATCH s32 Menu_Item_SetDesertReserve(s32 unused_character, s32 unused_record) {
    g_SaveData.desert.reserve = 0xF0;
    return 0;
}

/* func_801E8C9C */
MATCH s32 Menu_Item_Use(u8 save_slot, u8 item_id, u8 record_value) {
    if (g_Items[item_id].flags == 0) {
        return 2;
    }
    (void)HOOK_EVENT(HOOK_ITEM_USE, HOOK_USER_FIELD, save_slot, ITEM_CATEGORY_ITEM, item_id);
    return g_MenuItemUseHandlers[g_SaveRecordTypeCommands[item_id]](save_slot, record_value) & BYTE_MASK;
}
