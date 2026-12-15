#include "engine/slus/slus.h"

/* Resets the front-end selection state: clears the area request handshake, keeps only the pending bit of the flags word, consumes one byte from a type-12 resource stream, then requests menu 0 mode 0 and arms the front-end entry. */
/* func_80150304 */
MATCH void UI_MessageReset(void) {
    u8*           base;
    MessageState* msg;
    u8*           cursor;
    u8            value;
    u8*           stream;

    base = (u8*)&g_UIMessageState + DECOMP_OFFSETOF(MessageState, flags);
    /* FAKE: opaque base anchored at +0x04 keeps one register for the -4..0x2A MessageState accesses (match.h operand fake-match helper). */
    FAKE_OPAQUE(base);
    msg                           = (MessageState*)(base - DECOMP_OFFSETOF(MessageState, flags));
    msg->state                    = MESSAGE_STATE_RUN_SCRIPT;
    g_UIMessageState.step         = 0;
    g_UIMessageState.choice_mode  = 0;
    g_UIMessageState.choice_step  = 0;
    *D_801490BA                   = 0;
    *D_801490BB                   = 0;
    g_UIMessageState.choice_timer = 0;
    stream                        = g_UIMessageState.cursor;
    msg->flags &= FRONTEND_FLAG_ADVANCE_REQUEST;
    if (*stream == STRING_BOX) {
        cursor               = msg->cursor;
        msg->cursor          = cursor + 1;
        value                = cursor[1];
        msg->cursor          = cursor + 2;
        msg->panel_placement = value;
    } else {
        g_UIPanelPlacement = 0;
    }
    g_UIMessageState.count        = 0;
    g_UIMessageState.index        = 0;
    g_UIMessageWindow.cue_counter = 0;
    g_UIMessageState.phase        = 0;
    UI_PanelOpenTask(0U, 0U);
    g_UIPanelTasks[0].layer = 2;
}
