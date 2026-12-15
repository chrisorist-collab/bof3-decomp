/* The vital item has, add and remove. */
#include "engine/slus/slus.h"

/* Scans the 0x20-byte table g_SaveData.vital_item_ids for (item_id & 0xFF), returning 1 on a hit and 0 otherwise. */
/* func_80166140 */
MATCH bool Item_VitalHas(s32 item_id) {
    u8* entry;
    u32 index;

    entry = g_SaveData.vital_item_ids;
    index = 0;
    while ((index & BYTE_MASK) < INV_VITAL_ITEM_SLOTS) {
        if ((item_id & BYTE_MASK) == *entry) {
            return true;
        }
        index += 1;
        entry += 1;
    }
    return false;
}

/* Stores item_id in the first empty slot of the 0x20-byte table at g_SaveData.vital_item_ids, returning 1, or 0 when the table is full. */
/* func_80166180 */
MATCH s32 Item_VitalAdd(u8 item_id) {
    u8* entry;
    u32 index;

    entry = g_SaveData.vital_item_ids;
    index = 0;
    while ((index & BYTE_MASK) < INV_VITAL_ITEM_SLOTS) {
        if (*entry == 0) {
            *entry = item_id;
            return 1;
        }
        index += 1;
        entry += 1;
    }
    return 0;
}

/* Scans the 32-entry table g_SaveData.vital_item_ids for the low byte of item_id, clears the matching entry, and reports whether one was found. */
/* func_801661C4 */
MATCH s32 Item_VitalRemove(s32 item_id) {
    u8* entry;
    u32 index;

    entry = g_SaveData.vital_item_ids;
    index = 0;
    while ((index & BYTE_MASK) < INV_VITAL_ITEM_SLOTS) {
        if (*entry == (item_id & BYTE_MASK)) {
            *entry = 0;
            return 1;
        }
        index += 1;
        entry += 1;
    }
    return 0;
}
