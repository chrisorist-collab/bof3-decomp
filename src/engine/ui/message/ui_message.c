#include "engine/slus/slus.h"
#include "platform/seams.h"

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

/* Resolves the requested area resource into the shared handle pair. */
/* func_80150284 */
MATCH void UI_MessageRequest(s32 request_id) {
    u8* handle;

    handle                   = UI_MessageGetText(request_id & HALF_MASK);
    g_UIMessageState.entry   = handle;
    g_UIMessageState.cursor  = handle;
    g_UIMessageState.request = request_id;
    UI_MessageReset();
}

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
    return group + offset;
}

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
    *g_UIChoiceBobOffsetBytes     = 0;
    *g_UIChoiceBlinkOffsetBytes   = 0;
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

/* Rebuilds the two window cells from the packed halfwords g_MenuHeaderPanelX/D_80148336. */
/* func_801503E0 */
MATCH s32 UI_MessageUpdateLayout(void) {
    u16 confirm;

    /* g_MenuHeaderPanelX/D_80148336 stay address symbols: a g_UIPanelTasks[0].pos view changes the code. */
    g_UIMessageWindow.origin.x = (g_UIPanelTasks[0].pos.vx >> 4) + 10;
    g_UIMessageWindow.origin.y = (g_UIPanelTasks[0].pos.vy >> 4) + 6;
    UI_MessageDispatchState();
    UI_MessageDispatchChoiceMode();
    if ((g_UIWindowChannel & FRONTEND_FLAG_SELECTION) == 0) {
        UI_MessageDrawScript();
    }
    confirm = g_UIWindowChannel & FRONTEND_FLAG_CONFIRM;
    return confirm == 0;
}

#define MS_DELTA(from, to) ((s32)DECOMP_OFFSETOF(MessageState, to) - (s32)DECOMP_OFFSETOF(MessageState, from))

/* The window state block whose flags word sits at g_UIWindowChannel; the palette and glyph deltas follow, then the x/y cursor the script advances. */
typedef struct GameUITextState {
    volatile u16 flags; /* 0x00 */
    u8           pad_02[DECOMP_OFFSETOF(MessageState, phase) - DECOMP_OFFSETOF(MessageState, flags) - sizeof(u16)];
    u8           palette; /* 0x14 (32-bit) / 0x24 (64-bit) */
    u8           index;   /* 0x15 */
    s8           dx;      /* 0x16 */
    s8           dy;      /* 0x17 */
    u16          x;       /* 0x18 */
    u16          y;       /* 0x1A */
} GameUITextState;

/* Walks the message script at g_UIMessageScript, drawing each glyph through func_8014F800 until D_801490B9 characters were drawn. */
/* func_80150470 */
MATCH void UI_MessageDrawScript(void) {
    u8*              p;
    u8*              saved;
    u8*              base;
    u16*             cursor;
    GameUITextState* state;
    u8               flags;
    u8               count;
    u8               color;
    u8               drawn;

    flags                    = 0;
    saved                    = NULL;
    count                    = 0;
    drawn                    = 0;
    base                     = (u8*)&g_UIMessageState.entry;
    p                        = *(u8**)base;
    g_UIMessageWindow.text.x = g_UIMessageWindow.origin.x;
    g_UIMessageWindow.text.y = g_UIMessageWindow.origin.y;
    color                    = UI_TEXT_NORMAL;
    if (g_UIMessageState.index != 0) {
        cursor = (u16*)(base + MS_DELTA(entry, window.text.x));
        state  = (GameUITextState*)(base + MS_DELTA(entry, flags));
        do {
            if (flags & TEXT_STREAM_IN_SUB) {
                if (--count == 0) {
                    p = saved + 1;
                    flags &= ~TEXT_STREAM_IN_SUB;
                }
            }
            switch (*p) {
                case STRING_SE:
                case STRING_BOX:
                case STRING_STYLE:
                case STRING_CHOICE:
                    p++;
                    break;
                case STRING_END:
                    if (flags & TEXT_STREAM_IN_SUB) {
                        p = saved++;
                        flags &= ~TEXT_STREAM_IN_SUB;
                    }
                    break;
                case STRING_NEWLINE:
                    cursor[0] = cursor[2];
                    cursor[1] += TEXT_DIALOGUE_LINE_HEIGHT;
                    break;
                case STRING_VAR:
                    flags |= TEXT_STREAM_IN_SUB;
                    p++;
                    saved = p;
                    count = TEXT_VARIABLE_LENGTH + 1;
                    p     = Seam_TextVarCursor(&g_TextVariables[0][0], *p, TEXT_VARIABLE_SLOTS, TEXT_VARIABLE_SHIFT);
                    break;
                case STRING_GOTO:
                    flags |= TEXT_STREAM_IN_SUB;
                    saved = p;
                    count = CHARACTER_NAME_LENGTH + 1;
                    p     = (u8*)&g_CharNameStreamBase +
                            g_CharSlot[g_Game.members[0].chr.character_id] * PARTY_RECORD_STRIDE;
                    break;
                case STRING_INSERT:
                    flags |= TEXT_STREAM_IN_SUB;
                    p++;
                    saved = p;
                    count = CHARACTER_NAME_LENGTH + 1;
                    p     = (u8*)&g_CharNameStreamBase + *p * PARTY_RECORD_STRIDE;
                    break;
                case STRING_COLOR:
                    p++;
                    color = *p;
                    break;
                case STRING_NOCOLOR:
                    color = UI_TEXT_NORMAL;
                    break;
                case STRING_LINK:
                    flags |= TEXT_STREAM_IN_SUB;
                    p++;
                    saved = p;
                    count = TEXT_LINK_MAX_LENGTH + 1;
                    {
                        u8 index;

                        index = *p;
                        p     = MEM_PTR(u8, g_TextArenaLinkOffset + SLUS_LOAD_ADDRESS);
                        p += *(u16*)((index << 1) + (uptr)p);
                    }
                    break;
                case STRING_PAGE:
                case STRING_NOP:
                case STRING_GAP:
                case STRING_STYLE_ALT:
                case STRING_WAIT:
                case STRING_BOXEND:
                    break;
                case STRING_OFFSET:
                    flags |= TEXT_STREAM_ANIMATED;
                    break;
                case STRING_CURSOR:
                    flags &= ~TEXT_STREAM_ANIMATED;
                    break;
                default:
                    if (*p == STRING_BACKSPACE && cursor[0] == cursor[2]) {
                        cursor[0] -= TEXT_GLYPH_WIDTH;
                    }
                    /* The flagged path offsets the state cursor by its deltas; the other reads the cursor signed and its palette from the byte before it. */
                    if (flags & TEXT_STREAM_ANIMATED) {
                        if (state->flags & FRONTEND_FLAG_REQUEST_PENDING) {
                            UI_TextDrawGlyph(color, p);
                        } else {
                            UI_TextDraw(state->x + state->dx, state->y + state->dy,
                                        (color + state->palette * 0x10) & BYTE_MASK, 1, p);
                        }
                    } else {
                        UI_TextDraw(((s16*)cursor)[0], ((s16*)cursor)[1],
                                    (color + ((u8*)cursor)[MS_DELTA(window.text.x, phase)] * 0x10) & BYTE_MASK, 1, p);
                    }
                    if (*p == STRING_SKIP || *p == STRING_SKIP_ALT || *p == STRING_NUM) {
                        p++;
                    }
                    drawn++;
                    cursor[0] += TEXT_GLYPH_WIDTH;
                    break;
            }
            p++;
        } while (g_UIMessageState.index != (drawn & BYTE_MASK));
    }
}

/* Copies the eight-entry table at g_UIMessageStateStepHandlers to the stack and dispatches the entry selected by the selection byte g_UIMessageState. */
/* func_801507BC */
MATCH void UI_MessageDispatchState(void) {
    StepHandlers8 handlers;

    handlers = g_UIMessageStateStepHandlers;
    handlers.steps[g_UIMessageState.state]();
}

/* Host GCC UBSan checks alignment of the un-offset u8* base before adding MS_DELTA; access the aligned member directly on host. */
#define CHAN_CURSOR(base) (FAKE(*(u8**)((base) + MS_DELTA(flags, cursor))) PORT(g_UIMessageState.cursor))
#define CHAN_RETURN(base) (FAKE(*(u8**)((base) + MS_DELTA(flags, return_cursor))) PORT(g_UIMessageState.return_cursor))
#define MS_CURSOR_AT(base, fld) (FAKE(*(u8**)((base) + MS_DELTA(fld, cursor))) PORT(g_UIMessageState.cursor))
#define CHAN_FLAGS(base)        (*(u16*)(base))
#define CHAN_STATE(base)        ((base)[MS_DELTA(flags, state)])
/* the halfword at a byte offset from a script or channel byte pointer */
#define HALF_AT(base, off)      (*(u16*)((base) + (off)))

/* Runs the channel script at the cursor until an opcode ends the step: 0 returns or ends the step in state 2, 2 ends it in state 3, 3/4/7/8 call a sub-script (with its return cursor kept), 0xA queues a cue, 0xB ends the step in state 1, 0xF/0x14/0x16 load per-channel fields, 0x10/0x11 toggle bit 0x10. */
/* func_8015083C */
MATCH void UI_MessageRunScript(void) {
    u8   loop;
    u8*  chan;
    u8*  s2;
    u8*  s3;
    u8*  s4;
    u8** s5;
    u8   count;
    s32  v;
    u16  flags;
    u8*  p;
    u8*  step_cursor;
    u8*  pair_cursor;
    u8*  entry_cursor;
    u32  base_off;
    u8*  base8;
    u8   entry;
    u8   hi;
    s32  block;
    u8*  next7;
    u8*  next4;
    s32  idx;
    u16  timer_flags;
    s32  opcode;

    loop = 1;
    chan = (u8*)&g_UIMessageState.flags;
    s5   = &g_UIMessageState.cursor;
    s4   = &g_UIMessageState.count;
    s2   = &g_UIMessageState.window.step_id;
    s3   = &g_UIMessageState.choice_mode;
    do {
        flags = CHAN_FLAGS(chan);
        if (flags & FRONTEND_FLAG_TIMER_ACTIVE) {
            if (--chan[MS_DELTA(flags, return_count)] == 0) {
                CHAN_FLAGS(chan)  = flags & ~FRONTEND_FLAG_TIMER_ACTIVE;
                CHAN_CURSOR(chan) = CHAN_RETURN(chan) + 1;
            }
        }
        opcode = *g_UIMessageState.cursor;
        switch (opcode) {
            case STRING_NEWLINE:
            case STRING_NOCOLOR:
            case STRING_NOP:
            case STRING_OFFSET:
            case STRING_CURSOR:
                break;
            case STRING_SENTINEL:
                CHAN_FLAGS(chan) |= FRONTEND_FLAG_FORCE_STEP;
                break;
            case STRING_SE:
                *s5 += 1;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, *g_UIMessageState.cursor));
                break;
            case STRING_END:
                if (CHAN_FLAGS(chan) & FRONTEND_FLAG_TIMER_ACTIVE) {
                    CHAN_FLAGS(chan) &= ~FRONTEND_FLAG_TIMER_ACTIVE;
                    CHAN_CURSOR(chan) = CHAN_RETURN(chan);
                } else {
                    loop             = 0;
                    CHAN_STATE(chan) = MESSAGE_STATE_END;
                }
                break;
            case STRING_BOXEND:
                step_cursor                = MS_CURSOR_AT(s4, count);
                loop                       = 0;
                MS_CURSOR_AT(s4, count)    = step_cursor + 1;
                s4[0]                      = step_cursor[1];
                s4[MS_DELTA(count, state)] = MESSAGE_STATE_BOX_END;
                break;
            case STRING_GAP:
                loop                       = 0;
                s4[MS_DELTA(count, state)] = MESSAGE_STATE_WAIT_TIMER;
                s4[0] += 8;
                break;
            case STRING_PAGE:
                g_UIMessageState.state = MESSAGE_STATE_PAGE;
                loop                   = 0;
                break;
            case STRING_CHOICE:
                pair_cursor                      = MS_CURSOR_AT(s2, window.step_id);
                MS_CURSOR_AT(s2, window.step_id) = pair_cursor + 1;
                count                            = pair_cursor[1];
                MS_CURSOR_AT(s2, window.step_id) = pair_cursor + 3;
                p                                = g_UIMessageState.cursor;
                s2[0]                            = count;
                s2[2]                            = (*p & 0xF) - 1;
                loop                             = 0;
                hi                               = *p >> 4;
                s2[1]                            = hi;
                if (hi == 0) {
                    s2[MS_DELTA(window.step_id, state)] = MESSAGE_STATE_SCROLL_CHOICE;
                } else {
                    s2[MS_DELTA(window.step_id, state)] = MESSAGE_STATE_CHOICE;
                }
                break;
            case STRING_VAR:
                loop              = 0;
                next7             = CHAN_CURSOR(chan) + 1;
                CHAN_CURSOR(chan) = next7;
                CHAN_FLAGS(chan) |= FRONTEND_FLAG_TIMER_ACTIVE;
                CHAN_RETURN(chan)                   = next7;
                block                               = *g_UIMessageState.cursor;
                chan[MS_DELTA(flags, return_count)] = TEXT_VARIABLE_LENGTH + 1;
                CHAN_CURSOR(chan) =
                    Seam_TextVarCursor(&g_TextVariables[0][0], block, TEXT_VARIABLE_SLOTS, TEXT_VARIABLE_SHIFT);
                break;
            case STRING_GOTO:
                CHAN_FLAGS(chan) |= FRONTEND_FLAG_TIMER_ACTIVE;
                CHAN_RETURN(chan)                   = CHAN_CURSOR(chan);
                idx                                 = g_CharSlot[g_Game.members[0].chr.character_id];
                loop                                = 0;
                chan[MS_DELTA(flags, return_count)] = CHARACTER_NAME_LENGTH + 1;
                CHAN_CURSOR(chan)                   = (u8*)&g_CharNameStreamBase + idx * PARTY_RECORD_STRIDE;
                break;
            case STRING_INSERT:
                loop              = 0;
                next4             = CHAN_CURSOR(chan) + 1;
                CHAN_CURSOR(chan) = next4;
                CHAN_FLAGS(chan) |= FRONTEND_FLAG_TIMER_ACTIVE;
                CHAN_RETURN(chan)                   = next4;
                idx                                 = *g_UIMessageState.cursor;
                chan[MS_DELTA(flags, return_count)] = CHARACTER_NAME_LENGTH + 1;
                CHAN_CURSOR(chan)                   = (u8*)&g_CharNameStreamBase + idx * PARTY_RECORD_STRIDE;
                break;
            case STRING_STYLE:
                entry_cursor                                           = MS_CURSOR_AT(s3, choice_mode);
                MS_CURSOR_AT(s3, choice_mode)                          = entry_cursor + 1;
                p                                                      = g_UIMessageState.cursor;
                entry                                                  = g_UIMessageChoiceMotions[entry_cursor[1]].mode;
                s3[MS_DELTA(choice_mode, choice_step)]                 = 0;
                s3[MS_DELTA(choice_mode, step)]                        = 0;
                s3[0]                                                  = entry;
                HALF_AT(s3, MS_DELTA(choice_mode, choice_timer))       = g_UIMessageChoiceMotions[*p].timer;
                HALF_AT(s3, MS_DELTA(choice_mode, window.cue_counter)) = (s8)g_UIMessageChoiceMotions[*p].scroll_delta;
                break;
            case STRING_COLOR:
            case STRING_BOX:
                *s5 += 1;
                break;
            case STRING_LINK:
                timer_flags = CHAN_FLAGS(chan);
                p           = CHAN_CURSOR(chan);
                base_off    = g_TextArenaLinkOffset;
                FAKE_BARRIER();
                timer_flags |= FRONTEND_FLAG_TIMER_ACTIVE;
                p += 1;
                CHAN_FLAGS(chan)                    = timer_flags;
                CHAN_CURSOR(chan)                   = p;
                CHAN_RETURN(chan)                   = p;
                v                                   = *g_UIMessageState.cursor;
                base8                               = MEM_PTR(u8, base_off + SLUS_LOAD_ADDRESS);
                CHAN_CURSOR(chan)                   = base8;
                CHAN_CURSOR(chan)                   = base8 + HALF_AT(g_UIMessageState.cursor, v * 2);
                chan[MS_DELTA(flags, return_count)] = TEXT_LINK_MAX_LENGTH + 1;
                break;
            case STRING_STYLE_ALT:
            case STRING_WAIT:
                CHAN_FLAGS(chan) ^= FRONTEND_FLAG_NO_INPUT_WAIT;
                break;
            case STRING_SKIP:
            case STRING_SKIP_ALT:
            case STRING_NUM:
                *s5 += 1;
                /* fallthrough */
            default:
                if (!(CHAN_FLAGS(chan) & FRONTEND_FLAG_NO_INPUT_WAIT)) {
                    if (g_PadStates[0].held & g_InputMasks[MESSAGE_INPUT_SPEED_UP]) {
                        chan[MS_DELTA(flags, count)] = g_UIMessageSpeedDelays[g_SaveData.message_speed];
                    } else {
                        chan[MS_DELTA(flags, count)] = g_UIMessageSpeedDelays[g_SaveData.message_speed + 1];
                    }
                    if (CHAN_FLAGS(chan) & FRONTEND_FLAG_FORCE_STEP) {
                        chan[MS_DELTA(flags, count)] = 3;
                    }
                    if (chan[MS_DELTA(flags, count)] == 0) {
                        CHAN_STATE(chan) = MESSAGE_STATE_RUN_SCRIPT;
                    } else {
                        CHAN_STATE(chan) = MESSAGE_STATE_WAIT_TIMER;
                    }
                    loop = 0;
                }
                g_UIMessageState.index += 1;
                break;
        }
        if (CHAN_FLAGS(chan) & FRONTEND_FLAG_NO_INPUT_WAIT) {
            loop = 1;
        }
        CHAN_CURSOR(chan) += 1;
    } while (loop);
}

/* Decrements g_UIMessageStateTimer and clears g_UIMessageState when it reaches zero. */
/* func_80150E14 */
MATCH void UI_MessageTickChoiceTimer(void) {
    u8 frames_left;

    frames_left            = g_UIMessageState.count - 1;
    g_UIMessageState.count = frames_left;
    if ((frames_left & BYTE_MASK) == 0) {
        g_UIMessageState.state = 0;
    }
}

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

/* Runs the choice step that g_UIMessageStep selects from g_UIMessageChoiceStateStepHandlers. */
/* func_801510DC */
MATCH void UI_MessageRunChoice(void) {
    StepHandlers8 handlers;

    handlers = g_UIMessageChoiceStateStepHandlers;
    handlers.steps[g_UIMessageState.step]();
}

/* Opens the choice panel, starts the message panel closing and steps on. */
/* func_8015115C */
MATCH void UI_MessageOpenChoice(void) {
    u8 next_step;

    g_UIMessageWindow.selection_index = 0;
    UI_PanelOpenTask(1, 0);
    next_step               = g_UIMessageStep;
    next_step               = next_step + 1;
    g_UIPanelTasks[1].mode  = 1;
    g_UIPanelTasks[0].state = 3;
    g_UIWindowChannel |= FRONTEND_FLAG_SELECTION;
    g_UIMessageStep = next_step;
}

/* Steps on once the choice panel is open and the message panel is closed. */
/* func_801511C8 */
MATCH void UI_MessageWaitChoiceReady(void) {
    if ((g_UIPanelTasks[1].state == 2) && (g_UIPanelTasks[0].state == 4)) {
        /* FAKE: retail addresses g_UIMessageStep as an array element; the scalar spelling folds the address. */
        g_UIMessageState.step += 1;
    }
}

/* Otherwise repeat-decoded input moves the choice cursor, wrapping at zero through D_801490C6. */
/* func_80151210 */
MATCH void UI_MessageUpdateChoiceInput(void) {
    s32 action;

    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        u8* step;

        g_UIPanelTasks[1].state = 3;
        g_UIPanelTasks[0].state = 1;
        step                    = &g_UIMessageState.step;
        *step                   = *step + 1;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        u8* step;

        step  = &g_UIMessageState.step;
        *step = *step + 2;
        return;
    }
    action = INPUT_GetRepeatedButtons(g_PadStates[0].pressed);
    if ((action & PADLup) != 0) {
        u8* index;

        index  = (u8*)&g_UIMessageWindow.selection_index;
        *index = *index - 1;
        if ((s8)*index < 0) {
            *index = g_UIMessageWindow.last_row;
        }
    }
    if ((action & PADLdown) != 0) {
        u8* index;

        index  = (u8*)&g_UIMessageWindow.selection_index;
        *index = *index + 1;
        if (g_UIMessageWindow.last_row < (s8)*index) {
            *index = 0;
        }
    }
}

/* func_80151334 */
/* Clears the message step and toggles the selection flag of the window channel while the panel task is in state 2. */
/* func_80151334 */
MATCH void UI_MessageToggleChoiceWindow(void) {
    if (g_UIPanelTasks[0].state == 2) {
        g_UIMessageState.step = 0;
        g_UIMessageState.flags ^= FRONTEND_FLAG_SELECTION;
    }
}

/* Dispatches the selection byte g_UIMessageWindow.step_id through the handler table at 0x34 of the current g_AreaLoads bank record (ids below 0x80) or UI_MessageDispatchStep, then sets owner mode 3: a pending area request latches mode 1 and advances g_UIMessageStep, a cleared one latches 7. */
/* func_8015136C */
MATCH void UI_MessageDispatchAnswerStep(void) {
    u8 id;

    id = g_UIMessageWindow.step_id;
    if (id < 0x80u) {
        ((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->steps[id]();
    } else {
        UI_MessageDispatchStep();
    }

    g_UIPanelTasks[1].state = 3;
    if (g_UIMessageState.request != MESSAGE_NONE) {
        g_UIPanelTasks[0].state = 1;
        g_UIMessageState.step   = g_UIMessageState.step + 1;
    } else {
        g_UIMessageState.step = 7;
    }
    g_UIMessageState.phase = 0;
}

/* When the owner mode byte the message panel state is 2, marks the shared record byte g_UIMessageStateTimer with 0x10, re-initialises the shared record through UI_MessageStartRequest, and toggles bit 2 of the shared selection word g_UIWindowChannel. */
/* func_8015142C */
MATCH void UI_MessageRestartRequest(void) {
    if (g_UIPanelTasks[0].state == 2) {
        g_UIMessageState.count = 0x10;
        UI_MessageStartRequest();
        g_UIMessageState.flags ^= FRONTEND_FLAG_SELECTION;
    }
}

/* Once the choice panel is closed, closes the message panel, sets the end state at its confirm step and sets FRONTEND_FLAG_MODE_LATCH. */
/* func_80151480 */
MATCH void UI_MessageEndAfterChoice(void) {
    volatile u16* window_flags;

    if (g_UIPanelTasks[1].state == 4) {
        g_UIPanelTasks[0].state = 4;
        g_UIMessageState.state  = 2;
        g_UIMessageState.step   = 1;
        window_flags            = &g_UIWindowChannel;
        *window_flags |= FRONTEND_FLAG_MODE_LATCH;
    }
}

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
}

/* Runs the scrolling choice step that g_UIMessageStep selects from g_UIMessageScrollStateStepHandlers. */
/* func_80151538 */
MATCH void UI_MessageUpdateScrollChoice(void) {
    StepHandlers6 handlers;

    handlers = g_UIMessageScrollStateStepHandlers;
    handlers.steps[g_UIMessageState.step]();
}

/* Closes the front-end panel. */
/* func_801515A8 */
MATCH void UI_MessageClosePanel(void) {
    u8 count;

    g_UIMessageWindow.selection_index = 0;
    UI_PanelOpenTask(1, 0);
    count                  = g_UIMessageStep;
    g_UIPanelTasks[1].mode = 2;
    g_UIMessageStep        = count + 1;
}

/* Steps on once the choice panel is open. */
/* func_801515F4 */
MATCH void UI_MessageWaitChoiceOpen(void) {
    if (g_UIPanelTasks[1].state == 2) {
        /* FAKE: retail addresses g_UIMessageStep as an array element; the scalar spelling folds the address. */
        g_UIMessageState.step += 1;
    }
}

/* Advances the front-end step counter while the pad holds the cue mask, then moves the choice cursor on repeat input. */
/* func_80151628 */
MATCH void UI_MessageScrollChoice(void) {
    volatile u16* pad;
    s32           action;
    s8            cursor;

    pad = &g_PadStates[0].pressed;
    if ((*pad & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        u8* step;

        step  = &g_UIMessageState.step;
        *step = *step + 1;
    }
    action = INPUT_REPEATED(*pad, (PADLup | PADLdown));
    if ((action & PADLup) != 0) {
        s8* index;

        index  = &g_UIMessageWindow.selection_index;
        cursor = *index - 1;
        *index = cursor;
        if (cursor < 0) {
            *index = g_UIMessageWindow.last_row;
        }
    }
    if ((action & PADLdown) != 0) {
        s8* index;

        index  = &g_UIMessageWindow.selection_index;
        cursor = *index + 1;
        *index = cursor;
        if (g_UIMessageWindow.last_row < cursor) {
            *index = 0;
        }
    }
}

/* Runs the step handler of g_UIMessageWindow.step_id (the area table below 0x80, else UI_MessageDispatchStep) and starts the choice panel closing. */
/* func_80151710 */
MATCH void UI_MessageUpdateStepCloseChoice(void) {
    u32                   step_id;
    u8                    next_step;
    PORT(const) Callback* handlers;

    step_id = g_UIMessageWindow.step_id;
    if (step_id < 128) {
        handlers = ((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->steps;
        handlers[step_id]();
    } else {
        UI_MessageDispatchStep();
    }
    next_step               = g_UIMessageStep;
    g_UIMessagePhase[0]     = 0;
    g_UIPanelTasks[1].state = 3;
    g_UIMessageStep         = next_step + 1;
}

/* The flag word is reached through the non-volatile MessageState view; the volatile g_UIWindowChannel spelling changes the load/store sequence. */
/* Once the choice panel is closed, ends the message when no request is pending, else steps on. */
/* func_801517AC */
MATCH void UI_MessageWaitChoiceClosed(void) {
    if (g_UIPanelTasks[1].state == 4) {
        if (g_UIMessageState.request == MESSAGE_NONE) {
            g_UIMessageState.state = 2;
            g_UIMessageState.step  = 0;
            g_UIMessageState.flags |= FRONTEND_FLAG_MODE_LATCH;
            return;
        }
        g_UIMessageState.step += 1;
    }
}

/* Returns the message state to script running once the message panel is open. */
/* func_80151820 */
MATCH void UI_MessageResumeScript(void) {
    if (g_UIPanelTasks[0].state == 2) {
        g_UIMessageState.state = MESSAGE_STATE_RUN_SCRIPT;
    }
}

#define UI_MESSAGE_BOX_END_STEP_COUNT 2

/* Runs the box end step that g_UIMessageStep selects: tick the timer, then confirm. */
/* func_80151844 */
MATCH void UI_MessageUpdateBoxEnd(void) {
    Callback table[UI_MESSAGE_BOX_END_STEP_COUNT] = {UI_MessageTickBoxEnd, UI_MessageConfirmWhenClosed};

    table[g_UIMessageState.step]();
}

/* Counts g_UIMessageStateTimer down, then moves the message panel and the step on and sets FRONTEND_FLAG_SELECTION. */
/* func_80151894 */
MATCH void UI_MessageTickBoxEnd(void) {
    u8  ticks;
    u8  panel_state;
    u8  next_step;
    s32 window_flags;
    u8  next_panel_state;

    ticks                    = g_UIMessageStateTimer[0];
    g_UIMessageStateTimer[0] = ticks + 0xFF;
    if (ticks == 0) {
        next_panel_state = g_UIPanelTasks[0].state + 1;
        next_step        = g_UIMessageStep + 1;
        panel_state      = next_panel_state;
        window_flags     = g_UIWindowChannel;
        window_flags |= FRONTEND_FLAG_SELECTION;
        g_UIPanelTasks[0].state = panel_state;
        g_UIMessageStep         = next_step;
        g_UIWindowChannel       = window_flags;
    }
}

/* Copies the six-entry table at g_UIMessageChoiceModeHandlers to the stack and dispatches the entry selected by the selection byte g_UIMessageChoiceMode. */
/* func_801518F4 */
MATCH void UI_MessageDispatchChoiceMode(void) {
    ModeHandlers6 handlers;

    handlers = g_UIMessageChoiceModeHandlers;
    handlers.modes[g_UIMessageState.choice_mode]();
}

/* The choice mode with no effect. */
/* func_80151964 */
MATCH void UI_MessageChoiceIdle(void) {
}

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

/* func_801519F8 */
MATCH void UI_MessageNextChoice(void) {
    s8 value;

    value = g_UIChoiceBobOffsetBytes[0];
    if (value == -2) {
        g_UIMessageChoiceStep = g_UIMessageChoiceStep + 1;
    } else {
        g_UIChoiceBobOffsetBytes[0] = value - 2;
    }
}

/* Decrements g_UIMessageChoiceStep when the D_801490BA countdown is 2, and steps the countdown up by two otherwise. */
/* func_80151A48 */
MATCH void UI_MessagePrevChoice(void) {
    s8 value;

    value = g_UIChoiceBobOffsetBytes[0];
    if (value == 2) {
        g_UIMessageChoiceStep = g_UIMessageChoiceStep - 1;
    } else {
        g_UIChoiceBobOffsetBytes[0] = value + 2;
    }
}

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
