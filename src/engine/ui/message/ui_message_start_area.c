#include "engine/slus/slus.h"

/* func_80150224 */
MATCH void UI_MessageStartArea(s32 message_index) {
    u32 handle;

    handle = *MEM_PTR(u16, SLUS_LOAD_ADDRESS + (s16)message_index * 2);
    handle += SLUS_LOAD_ADDRESS;
    g_UIMessageScript       = MEM_PTR(u8, handle);
    g_UIMessageState.cursor = MEM_PTR(u8, handle);
    UI_MessageReset();
    g_UIMessageState.request = message_index;
}
