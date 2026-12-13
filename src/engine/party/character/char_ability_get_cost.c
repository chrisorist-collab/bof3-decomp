#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* Rescales the ability byte from the g_Abilities rows for the character record character_index selects (0xA4-byte g_Characters rows, or 0x140-byte D_80145F04 rows with mode): flag 0x1A in +0x12/+0x13 halves it (rounded up), flag 0x19 scales it by three rounded up to a quarter, else unchanged. */
/* func_80166A10 */
MATCH s32 Char_AbilityGetCost(u8 character_index, u8 ability_type, u8 mode) {
    Character* record;
    u16        cost;

    if (mode == 0) {
        record = &g_SaveData.characters[character_index];
    } else {
#ifdef AVOID_UB
        /* Battle_StartAction calls Char_AbilityGetCost(enemy.slot, action, 1) with slot >= 3;
         * enemies have no Character/accessories and retail reads past g_Game.members[3]. */
        if (character_index >= ARRAY_COUNT(g_Game.members)) {
            return HOOK_VALUE(HOOK_AP_COST, ((Ability*)g_Abilities)[ability_type].cost, character_index, ability_type);
        }
#endif
        record = &g_Game.members[character_index].chr;
    }

    /* kept: the volatile table read changes the retail register schedule. */
    cost = ((Ability*)g_Abilities)[ability_type].cost;

    if ((record->equip.accessories[0] == ACCESSORY_SPIRIT_RING) ||
        (record->equip.accessories[1] == ACCESSORY_SPIRIT_RING)) {
        cost = (cost + 1) >> 1;
    } else if ((record->equip.accessories[0] == ACCESSORY_SHAMANS_RING) ||
               (record->equip.accessories[1] == ACCESSORY_SHAMANS_RING)) {
        cost = 3 * cost;
        if ((cost & 0x3) != 0) {
            cost = (cost >> 2) + 1;
        } else {
            cost = cost >> 2;
        }
    }
    return HOOK_VALUE(HOOK_AP_COST, (u8)cost, character_index, ability_type);
}
