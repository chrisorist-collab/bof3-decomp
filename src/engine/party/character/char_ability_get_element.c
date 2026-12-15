#include "engine/slus/slus.h"

/* Returns the 1-based index of the first set bit in the low nine bits of the 0x14-stride g_AbilityTraits entry, or 0 when none is set. */
/* func_801660DC */
MATCH s32 Char_AbilityGetElement(s32 ability_id) {
    s32 flags;
    u32 mask;
    u8  index;
    u16 result;

    flags = ((BattleSelectionType*)g_AbilityTraits)[ability_id & BYTE_MASK].mask;
    if ((flags & ELEM_ALL) == 0) {
        return 0;
    }
    mask  = 1;
    index = 1;
    for (;;) {
        if (flags & mask) {
            return index;
        }
        index += 1;
        if (index >= 10) {
            break;
        }
        mask <<= 1;
    }
    result = index;
    return result;
}
