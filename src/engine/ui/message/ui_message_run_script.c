#include "engine/slus/slus.h"

#define MS_DELTA(from, to) ((s32)DECOMP_OFFSETOF(MessageState, to) - (s32)DECOMP_OFFSETOF(MessageState, from))
/* Host GCC UBSan checks alignment of the un-offset u8* base before adding MS_DELTA; access the aligned member directly on host. */
#define CHAN_CURSOR(base)  (FAKE(*(u8**)((base) + MS_DELTA(flags, cursor))) PORT(g_UIMessageState.cursor))
#define CHAN_RETURN(base)  (FAKE(*(u8**)((base) + MS_DELTA(flags, return_cursor))) PORT(g_UIMessageState.return_cursor))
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
                CHAN_CURSOR(chan) = ((u8*)&g_TextVariables[0][0] - 1) + (block << TEXT_VARIABLE_SHIFT);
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
