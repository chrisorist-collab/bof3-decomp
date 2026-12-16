#include "engine/slus/slus.h"

#define UI_MESSAGE_CHOICE_STEP_COUNT 2

/* Dispatches the handler the pending step byte g_UIMessageChoiceStep selects through the two-entry table stored on the stack, then counts the pending halfword g_UIMessageChoiceTimer down unless it is 0xFFFF, and clears g_UIMessageChoiceMode when the count reaches zero. */
/* func_8015196C */
MATCH void UI_MessageUpdateChoice(void) {
    Callback table[UI_MESSAGE_CHOICE_STEP_COUNT] = {UI_MessageNextChoice, UI_MessagePrevChoice};

    table[g_UIMessageState.choice_step]();
    if (g_UIMessageState.choice_timer != 0xFFFFu) {
        g_UIMessageState.choice_timer -= 1;
    }
    if (g_UIMessageState.choice_timer == 0) {
        g_UIMessageState.choice_mode = 0;
    }
}
