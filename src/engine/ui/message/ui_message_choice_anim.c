#include "engine/slus/slus.h"

#define UI_MESSAGE_RAMP_STEP_COUNT  2
#define UI_MESSAGE_SHIFT_STEP_COUNT 2

enum {
    CHOICE_TIMER_DISABLED = 0xFFFF,
    CHOICE_RAMP_STEP      = 2,
    CHOICE_BOB_LIMIT      = 3,
    CHOICE_BLINK_LIMIT    = -10,
    CHOICE_HOLD_FRAMES    = 15,
    CHOICE_STEP_FRAMES    = 3,
};

/* Runs the ramp handler that the choice step selects, then counts the choice timer down unless it is 0xFFFF. */
/* func_80151A98 */
MATCH void UI_MessageChoiceRampUpdate(void) {
    Callback table[UI_MESSAGE_RAMP_STEP_COUNT] = {UI_MessageChoiceRampBegin, UI_MessageChoiceRampStep};

    table[g_UIMessageState.choice_step]();
    if (g_UIMessageState.choice_timer != CHOICE_TIMER_DISABLED) {
        g_UIMessageState.choice_timer -= 1;
    }
}

/* Raises the request-pending flag and, with no request pending, arms the choice timer and moves to the ramp step. */
/* func_80151B08 */
MATCH void UI_MessageChoiceRampBegin(void) {
    u16* counter = (u16*)&g_UIMessageState.flags;

    *counter |= FRONTEND_FLAG_REQUEST_PENDING;
    if (g_UIMessageState.choice_timer == 0) {
        g_UIMessageState.choice_timer = 1;
        g_UIMessageState.choice_step  = g_UIMessageState.choice_step + 1;
    }
}

/* Moves the cue counter by 2 (down in choice mode 2, up otherwise) until it crosses zero, then clears the mode and the pending flag. */
/* func_80151B50 */
MATCH void UI_MessageChoiceRampStep(void) {
    s16 ramp;

    if (g_UIMessageChoiceTimer == 0) {
        if (g_UIMessageChoiceMode == 2) {
            ramp                  = g_UIMessageCueCounter - CHOICE_RAMP_STEP;
            g_UIMessageCueCounter = ramp;
            if (ramp < 0) {
                g_UIMessageCueCounter = 0;
                g_UIMessageChoiceMode = 0;
                g_UIWindowChannel &= ~FRONTEND_FLAG_REQUEST_PENDING;
            }
        } else {
            ramp                  = g_UIMessageCueCounter + CHOICE_RAMP_STEP;
            g_UIMessageCueCounter = ramp;
            if (ramp > 0) {
                g_UIMessageCueCounter = 0;
                g_UIMessageChoiceMode = 0;
                g_UIWindowChannel &= ~FRONTEND_FLAG_REQUEST_PENDING;
            }
        }
        g_UIMessageChoiceTimer = 1;
    }
}

/* Steps the menu cursor bob and its blink timer. */
/* func_80151C00 */
MATCH void UI_MessageChoiceBob(void) {
    s8  pos;
    u16 timer;
    u8* step = &g_UIMessageChoiceStep;

    if (*step != 0) {
        if (g_UIChoiceBobOffset == CHOICE_BOB_LIMIT) {
            *step -= 1;
            return;
        }
        pos = g_UIChoiceBobOffset + 1;
    } else {
        if (g_UIChoiceBobOffset == -CHOICE_BOB_LIMIT) {
            *step += 1;
            return;
        }
        pos = g_UIChoiceBobOffset - 1;
    }
    /* FAKE: the loop keeps the retail pos register and store order. */
    do {
        g_UIChoiceBobOffset = pos;
    } while (0);
    if (g_UIMessageWindow.cue_timer == 0) {
        g_UIChoiceBlinkOffset += (u8)g_UIMessageWindow.cue_counter;
        switch ((s8)g_UIChoiceBlinkOffset) {
            case 0:
                g_UIMessageWindow.cue_timer = CHOICE_HOLD_FRAMES;
                /* FAKE: the barrier keeps the timer load below the cue_timer store. */
                FAKE_BARRIER();
                timer                         = g_UIMessageChoiceTimer;
                g_UIMessageWindow.cue_counter = -1;
                if (timer != CHOICE_TIMER_DISABLED) {
                    /* FAKE: 0xFFFF keeps retail's addu; the u16 store wraps it to timer - 1. */
                    g_UIMessageChoiceTimer = timer + 0xFFFF;
                    if (timer == 0) {
                        g_UIMessageChoiceMode = 0;
                        g_UIChoiceBlinkOffset = 0;
                        g_UIChoiceBobOffset   = 0;
                    }
                }
                break;
            case CHOICE_BLINK_LIMIT:
                g_UIMessageWindow.cue_timer   = CHOICE_HOLD_FRAMES;
                g_UIMessageWindow.cue_counter = 1;
                break;
            default:
                g_UIMessageWindow.cue_timer = CHOICE_STEP_FRAMES;
                break;
        }
    } else {
        g_UIMessageWindow.cue_timer--;
    }
}

/* Runs the shift handler that the choice step selects. */
/* func_80151D3C */
MATCH void UI_MessageChoiceShiftUpdate(void) {
    Callback table[UI_MESSAGE_SHIFT_STEP_COUNT] = {UI_MessageChoiceShiftBegin, UI_MessageChoiceShiftStep};

    table[g_UIMessageState.choice_step]();
}

/* Shifts the cue counter left by four, copies the choice timer beside it and moves to the shift step. */
/* func_80151D8C */
MATCH void UI_MessageChoiceShiftBegin(void) {
    u16* counter;
    u16  shifted;
    u8   next;

    counter               = (u16*)&g_UIMessageCueCounter;
    next                  = g_UIMessageChoiceStep + 1;
    shifted               = *counter << 4;
    *counter              = shifted;
    g_UIMessageCueTimer   = g_UIMessageChoiceTimer;
    g_UIMessageChoiceStep = next;
}

/* Advances the second cue word by the counter and the carry byte by its high byte; once the byte is non-negative it clears it and the choice mode. */
/* func_80151DCC */
MATCH void UI_MessageChoiceShiftStep(void) {
    u8* bb;
    s16 delta;
    u8  value;

    bb                  = &g_UIChoiceBlinkOffset;
    value               = bb[0] + (g_UIMessageCueTimer >> 8);
    delta               = g_UIMessageCueCounter;
    bb[0]               = value;
    g_UIMessageCueTimer = g_UIMessageCueTimer + delta;
    if ((s8)value >= 0) {
        bb[0]                 = 0;
        g_UIMessageChoiceMode = 0;
    }
}
