#include "engine/slus/slus.h"

#define UI_MESSAGE_END_STEP_COUNT 2

/* Runs the message end step that g_UIMessageStep selects: wait for input, then confirm. */
/* func_80150E48 */
MATCH void UI_MessageUpdateEnd(void) {
    Callback table[UI_MESSAGE_END_STEP_COUNT] = {UI_MessageWaitEndInput, UI_MessageConfirmWhenClosed};

    table[g_UIMessageState.step]();
}

/* On a pad press or an advance or latch request, moves the message panel and the step on and sets FRONTEND_FLAG_SELECTION. */
/* func_80150E98 */
MATCH void UI_MessageWaitEndInput(void) {
    u8  panel_state;
    u8  step;
    u16 window_flags;

    if ((g_PadStates[0].pressed != 0) ||
        ((LOW(g_UIMessageState.flags) & (FRONTEND_FLAG_ADVANCE_REQUEST | FRONTEND_FLAG_MODE_LATCH)) != 0)) {
        panel_state  = g_UIPanelTasks[0].state;
        /* FAKE: g_UIMessageStep is a one-byte scalar elsewhere; this unit reads it as an array element. */
        step         = g_UIMessageState.step;
        window_flags = g_UIMessageState.flags;
        panel_state += 1;
        step += 1;
        window_flags |= FRONTEND_FLAG_SELECTION;
        g_UIPanelTasks[0].state = panel_state;
        g_UIMessageState.step   = step;
        g_UIMessageState.flags  = window_flags;
    }
}

/* Sets FRONTEND_FLAG_CONFIRM once the message panel is closed. */
/* func_80150F08 */
MATCH void UI_MessageConfirmWhenClosed(void) {
    if (g_UIPanelTasks[0].state == 4) {
        volatile u16* window_flags = &g_UIMessageState.flags;
        *window_flags |= FRONTEND_FLAG_CONFIRM;
    }
}
