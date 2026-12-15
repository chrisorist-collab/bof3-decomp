#include "engine/slus/slus.h"
#include "platform/item.h"

/* Subtracts count from the slot of item_id in the category rows; clears the slot when it reaches zero. */
/* func_801665A0 */
MATCH u8 Item_Remove(s32 category, u8 item_id, s32 count, s32 unused) {
    u8* ids;
    u8* qtys;
    u32 index;
    u8  qty;
    if (item_id == ITEM_NOTHING)
        return false;
    if ((count & BYTE_MASK) == 0)
        return false;
    ids  = g_ItemCategoryIds[category & BYTE_MASK];
    qtys = g_ItemCategoryCounts[category & BYTE_MASK];
    Psx_VitalItemRemoveOrContinue((category & BYTE_MASK) == ITEM_CATEGORY_VITAL, qtys, item_id, Item_VitalRemove);
    index = 0;
    while ((index & BYTE_MASK) < INV_SLOTS_PER_CATEGORY) {
        if (*ids == item_id) {
            qty = *qtys;
            if (qty >= (u32)(count & BYTE_MASK)) {
                *qtys -= count;
                if (*qtys == 0)
                    *ids = 0;
                return true;
            }
            return false;
        }
        ids++;
        qtys++;
        index++;
    }
    return false;
}
