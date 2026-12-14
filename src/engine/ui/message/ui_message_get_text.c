#include "engine/slus/slus.h"
#include "hooks/text.h"

/* Returns the string a resource id selects. */
/* func_801502D0 */
MATCH u8* UI_MessageGetText(u32 resource_id) {
    u8*           base;
    volatile u32* entry;
    u8*           group;
    u16           offset;

    base   = MEM_PTR(u8, RESOURCE_TABLE_BASE);
    entry  = (u32*)(base + (RESOURCE_ID_GROUP_WORD(resource_id)));
    group  = base + *entry;
    offset = *(u16*)(group + (RESOURCE_ID_INDEX(resource_id) * 2));
    HOOK_TextObserve(group + offset, HOOK_TEXT_SHARED, RESOURCE_ID_GROUP_WORD(resource_id) / 4,
                     RESOURCE_ID_INDEX(resource_id));
    return group + offset;
}
