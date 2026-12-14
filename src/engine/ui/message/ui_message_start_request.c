#include "engine/slus/slus.h"
#include "hooks/text.h"

/* Initializes the record header bytes and resolves the halfword at SLUS_LOAD_ADDRESS indexed by g_UIMessageRequest into the two record pointers. */
/* func_801514D0 */
MATCH void UI_MessageStartRequest(void) {
    s32 entry;

    entry                  = *MEM_PTR(u16, SLUS_LOAD_ADDRESS + g_UIMessageState.request * 2);
    g_UIMessageState.count = 8;
    g_UIMessageState.state = 1;
    g_UIMessageState.index = 0;
    g_UIMessageState.step  = 0;
    entry += SLUS_LOAD_ADDRESS;
    g_UIMessageScript       = MEM_PTR(u8, entry);
    g_UIMessageState.cursor = MEM_PTR(u8, entry);
    HOOK_TextObserve(g_UIMessageScript, HOOK_TEXT_DIALOGUE, 0, g_UIMessageState.request);
}
