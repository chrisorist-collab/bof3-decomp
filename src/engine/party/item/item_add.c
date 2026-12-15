#include "engine/slus/slus.h"
#include "hooks/mods.h"
#include "platform/item.h"

/* Adds value to the matching key slot, capping at 99; inserts a new slot and flags scratch on success. */
/* func_801650B4 */
MATCH bool Item_Add(s32 category, u8 item_id, s32 amount, s32 unused) {
    u8  key;
    u8  count = amount;
    u8  limit;
    u8* keys;
    u8* vals;
    u32 i;
    u8  current;

    key = (item_id & BYTE_MASK);
    if (key == 0) {
        return false;
    }
    if (count == 0) {
        return false;
    }
    limit                       = HOOK_VALUE(HOOK_LIMIT_ITEM, ITEM_STACK_MAX);
    g_ScratchPad.cells.bytes[0] = 0;
    keys                        = g_ItemCategoryIds[category & BYTE_MASK];
    vals                        = g_ItemCategoryCounts[category & BYTE_MASK];
    Psx_VitalItemAddOrContinue((category & BYTE_MASK) == ITEM_CATEGORY_VITAL, vals, key, &g_ScratchPad.cells.bytes[0],
                               Item_VitalHas, Item_VitalAdd);
    i = 0;
    do {
        if (*keys == key) {
            current = *vals;
            if ((current + count) <= limit) {
                *vals = (current + count);
                return true;
            }
            *vals = limit;
            return false;
        }
        keys++;
        i++;
        vals++;
    } while ((i & BYTE_MASK) < INV_SLOTS_PER_CATEGORY);
    i    = 0;
    keys = g_ItemCategoryIds[category & BYTE_MASK];
    vals = g_ItemCategoryCounts[category & BYTE_MASK];
    do {
        if ((*keys == 0) || (*vals == 0)) {
            *keys                       = item_id;
            *vals                       = count;
            g_ScratchPad.cells.bytes[0] = 1;
            return true;
        }
        keys++;
        i++;
        vals++;
    } while ((i & BYTE_MASK) < INV_SLOTS_PER_CATEGORY);
    return false;
}
