#include "engine/slus/slus.h"

#define UI_MESSAGE_BOX_END_STEP_COUNT 2

/* Runs the box end step that g_UIMessageStep selects: tick the timer, then confirm. */
/* func_80151844 */
MATCH void UI_MessageUpdateBoxEnd(void) {
    Callback table[UI_MESSAGE_BOX_END_STEP_COUNT] = {UI_MessageTickBoxEnd, UI_MessageConfirmWhenClosed};

    table[g_UIMessageState.step]();
}
