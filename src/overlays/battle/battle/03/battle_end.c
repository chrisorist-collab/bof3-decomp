/* The end of a battle: victory, defeat and the return to the area. */
#include "battle_03.h"
#include "hooks/mods.h"
#include "hooks/gameplay.h"

/* func_801DDE7C */
MATCH u8 Battle_RestoreItem(u32 counter_index, u32 packed_value) {
    u32   table_index;
    char* counter_table;
    char* value_table;
    char* counter_ptr;
    char  counter;

    table_index   = (packed_value >> 8) & BYTE_MASK;
    counter_table = (char*)g_ItemCategoryCounts[table_index];
    counter_ptr   = counter_table + (counter_index & BYTE_MASK);
    counter       = *counter_ptr;
    /* Unequipping gear can reuse a row vacated by a queued item. */
    if (HOOK_FIX_BATTLE_ITEM_ROLLBACK() && counter != 0 &&
        g_ItemCategoryIds[table_index][counter_index & BYTE_MASK] != (packed_value & BYTE_MASK)) {
        return DECOMP_RESTORE_DISPLACED_ITEM(table_index, packed_value & BYTE_MASK);
    }
    if (counter == 'c') {
        return 1u;
    }
    *counter_ptr                           = counter + 1;
    value_table                            = (char*)g_ItemCategoryIds[table_index];
    value_table[counter_index & BYTE_MASK] = packed_value;
    return 0u;
}

/* func_801DDED8 */
MATCH void Battle_EndVictory(void) {
    (void)HOOK_EVENT(HOOK_BATTLE_END, 1);
    Battle_SetEnding(1);
}

/* func_801DDF00 */
MATCH void Battle_EndDefeat(void) {
    (void)HOOK_EVENT(HOOK_BATTLE_END, 2);
    Battle_SetEnding(2);
}

/* func_801DDF28 */
MATCH void Battle_EndToArea(void) {
    (void)HOOK_EVENT(HOOK_BATTLE_END, 3);
    Battle_SetEnding(3);
}

/* func_801DDF50 */
MATCH u8 Battle_PlayVoiceLine(u16 entry_id, u32 table_index) {
    u32* table;
    u32* entry;
    u32  id;

    table = (u32*)g_BattleVoiceLists[table_index & BYTE_MASK];
    if (table == (u32*)0) {
        /* no table for this type */
        goto no_match;
    }
    entry = table;
    if (*entry == 0xFFFFFFFFu) {
        /* empty table */
        goto no_match;
    }
    id = entry_id & BYTE_MASK;
    while ((*entry != 0xFFFFFFFFu) && (*(u16*)((u8*)entry + 2) != id)) {
        entry += 1;
    }
    if (*entry != 0xFFFFFFFFu) {
        /* matched entry: submit its effect id */
        goto call_effect;
    }

no_match:
    return 1u;

call_effect:
    SND_XAStartStream((*entry & HALF_MASK) + 0x1000u, 1u);
    return 0u;
}
