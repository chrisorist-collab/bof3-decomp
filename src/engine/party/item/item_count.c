/* The item counts. */
#include "engine/slus/slus.h"
#include "platform/item.h"

/* Counts how many of one item_id the party holds. */
/* func_8016628C */
MATCH s32 Item_Count(u8 category, s32 item, u8 mode) {
    u8         item_id = item;
    u8*        ids;
    u8*        qtys;
    Character* record;
    u8         count;
    u8         i;

    if (mode == 0) {
        ids  = g_ItemCategoryIds[category];
        qtys = g_ItemCategoryCounts[category];
        Psx_VitalItemCountOrContinue(category == ITEM_CATEGORY_VITAL, qtys, item_id, Item_VitalHas);
        for (i = 0; i < INV_SLOTS_PER_CATEGORY; i++) {
            if (item_id == *ids)
                return *qtys;
            ids++;
            qtys++;
        }
        return 0;
    }
    count = 0;
    for (i = 0; i < CHAR_INDEX_COUNT; i++) {
        record = &g_SaveData.characters[i];
        if (record->party_flags & 0x1) {
            switch (category) {
                case ITEM_CATEGORY_ITEM:
                default:
                    break;
                case ITEM_CATEGORY_WEAPON:
                    if (record->equip.weapon == item_id)
                        count++;
                    break;
                case ITEM_CATEGORY_ARMOR:
                    if (record->equip.shield == item_id)
                        count++;
                    if (record->equip.helmet == item_id)
                        count++;
                    if (record->equip.armor == item_id)
                        count++;
                    break;
                case ITEM_CATEGORY_ACCESSORY:
                    if (record->equip.accessories[0] == item_id)
                        count++;
                    if (record->equip.accessories[1] == item_id)
                        count++;
                    break;
            }
        }
    }
    if (category == ITEM_CATEGORY_ACCESSORY) {
        if (g_SaveData.fishing_equipment.rod_id == item_id)
            count++;
        if (g_SaveData.fishing_equipment.lure_id == item_id)
            count += g_SaveData.fishing_equipment.lure_count;
    }
    return count;
}

/* Counts the non-zero bytes of the selected inventory record slot. */
/* func_80166438 */
MATCH u8 Item_CountHeld(u32 category) {
    u8* p;
    u8  count;
    u8  index;
    u8  limit;

    count = 0;
    p     = g_ItemCategoryIds[category & BYTE_MASK];
    if ((category & BYTE_MASK) < ITEM_STANDARD_CATEGORY_COUNT) {
        limit = INV_SLOTS_PER_CATEGORY;
    } else {
        limit = INV_VITAL_ITEM_SLOTS;
    }
    index = 0;
    if (limit != 0) {
        do {
            if (*p != 0) {
                count += 1;
            }
            index += 1;
            p += 1;
        } while (index < limit);
    }
    return count;
}
