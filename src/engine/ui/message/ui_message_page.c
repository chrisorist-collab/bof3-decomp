#include "engine/slus/slus.h"

#define UI_MESSAGE_PAGE_STEP_COUNT 2

/* Runs the page step that g_UIMessageStep selects: wait for input, then the phase ticker. */
/* func_80150F3C */
MATCH void UI_MessageUpdatePage(void) {
    Callback table[UI_MESSAGE_PAGE_STEP_COUNT] = {UI_MessageWaitInput, UI_MessagePhaseEnd};

    table[g_UIMessageState.step]();
}

/* Draws the wait marker and steps on at a pad press or an advance request. */
/* func_80150F8C */
MATCH void UI_MessageWaitInput(void) {
    if (g_PadStates[0].pressed != 0 || (g_UIMessageState.flags & FRONTEND_FLAG_ADVANCE_REQUEST) != 0) {
        g_UIMessageState.phase = 0;
        g_UIMessageState.step++;
    }
    /* FAKE: retail reads D_8014833A as u8. */
    UI_MessageDrawWaitMarker((g_UIMessageWindow.origin.x + ((*(u8*)g_BattleOwners) >> 1) - TEXT_DIALOGUE_LINE_HEIGHT),
                             (g_UIMessageWindow.cue_counter + (g_UIMessageWindow.text.y + TEXT_GLYPH_HEIGHT)));
}

/* At phase 7 it calls UI_MessageStartRequest for state 4 or 5, otherwise resets the cursor, state and count fields and masks the +0x04 flags with 0xFFF3. */
/* func_8015102C */
MATCH void UI_MessagePhaseEnd(void) {
    u8  one;
    u8  count;
    u8  phase;
    u16 flags;
    u8* cursor;

    count                  = g_UIMessageState.count;
    g_UIMessageState.count = count + 0xFF;
    if (count != 0) {
        return;
    }
    one                    = 1;
    g_UIMessageState.count = one;
    phase                  = g_UIMessageState.phase + 1;
    g_UIMessageState.phase = phase;
    if ((phase & BYTE_MASK) == 7) {
        if ((g_UIMessageState.state == MESSAGE_STATE_CHOICE) ||
            (g_UIMessageState.state == MESSAGE_STATE_SCROLL_CHOICE)) {
            UI_MessageStartRequest();
        } else {
            g_UIMessageState.step               = 0;
            g_UIMessageState.state              = one;
            cursor                              = g_UIMessageState.cursor;
            g_UIMessageState.count              = 8;
            g_UIMessageState.window.cue_counter = 0;
            g_UIMessageState.index              = 0;
            g_UIMessageState.phase              = 0;
            g_UIMessageState.entry              = cursor;
            g_UIMessageState.flags &= ~(FRONTEND_FLAG_SELECTION | FRONTEND_FLAG_REQUEST_PENDING);
        }
    }
}
