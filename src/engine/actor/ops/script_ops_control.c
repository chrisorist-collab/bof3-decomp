#include "engine/game/00/game_00.h"

u32 D_80195D3C = 0;

/* func_801A9944 */
MATCH u8 Script_OpsRunControl(ScriptState* sub, ScriptStream target, u8 value) {
    u8*    target_bytes;
    u16    next_cursor_e7;
    u16    next_cursor_e8;
    u16    next_cursor_e0e3;
    u16    next_cursor_e2;
    u16    next_cursor;
    Actor* spad_work_ea;
    Actor* spad_work_e5;
    Actor* spad_work_eb;
    Actor* spad_work_ec;
    Actor* spad_work_ed;
    Actor* spad_work_ee;
    Actor* spad_work_e4;
    u8     high_byte;
    u8     state_flags;
    u8     opcode;
    u8     updated_flags;
    u8     low_byte;
    u8     selection;
    u8     result;
    u8*    target_entry_e9;
    u8*    target_entry_ea;
    /* FAKE: keep the E2 command pointer in the retail v1 register. */
    FAKE_REG(u8*, target_entry_e2, "v1");
    ScriptState* state;

    state        = sub;
    target_bytes = (u8*)target;
    opcode       = *(target_bytes + state->cursor);
    selection    = value;
    switch (opcode) {
        case ACTOR_SCRIPT_CONTROL_START_SELECTED:
            state->direction = SELF(Actor)->direction;
            Script_DispatchSelector(SCRIPT_ARG8(target_bytes, state, 1));
            state->message_id = SCRIPT_ARG8(target_bytes, state, 2);
            Actor_StartMessage(state);
            state->flags  = ((state->flags & ~ACTOR_INTERACTION_SCRIPT_REQUEST) | ACTOR_INTERACTION_SCRIPT_PENDING);
            state->cursor = (state->cursor + 2);
            return ACTOR_SCRIPT_NO_FACING;
        case ACTOR_SCRIPT_CONTROL_START_FACING_PARTY:
            state->direction = SELF(Actor)->direction;
            state->flags     = (state->flags | ACTOR_INTERACTION_MOVING);
            selection        = g_Game.members[0].facing ^ 0x4;
            Script_DispatchSelector(selection);
            goto next_step;
        case ACTOR_SCRIPT_CONTROL_START_DIRECTION:
            state->direction = (SELF(Actor)->direction & 0x7);
        next_step:
            next_cursor_e0e3  = state->cursor + 1;
            state->cursor     = next_cursor_e0e3;
            state->message_id = *(target_bytes + (next_cursor_e0e3 & HALF_MASK));
            Actor_StartMessage(state);
            state_flags   = state->flags;
            updated_flags = state_flags & ~ACTOR_INTERACTION_SCRIPT_REQUEST;
            state->flags  = updated_flags;
            if (SELF(Actor)->option_flags & ACTOR_OPT_NO_SCRIPT_START) {
                state->flags = (state_flags & ~(ACTOR_INTERACTION_SCRIPT_REQUEST | ACTOR_INTERACTION_SCRIPT_PENDING));
            } else {
                state->flags = (updated_flags | ACTOR_INTERACTION_SCRIPT_PENDING);
            }
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_SET_WAIT:
            target_entry_e2   = target_bytes + state->cursor;
            /* FAKE: retain the second 16-bit load at sub+0xA. */
            next_cursor_e2    = *FAKE_VOLATILE_PTR(u16, &state->cursor);
            high_byte         = target_entry_e2[1];
            low_byte          = target_entry_e2[2];
            next_cursor_e2    = (next_cursor_e2 + 2);
            state->cursor     = next_cursor_e2;
            state->message_id = (low_byte | (high_byte << 8));
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_CLEAR_ACTOR:
            SELF(Actor)->header.flags = 0;
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_END_SCRIPT:
            spad_work_e5 = SELF(Actor);
            g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            spad_work_e5->header.mode = spad_work_e5->vars[0];
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_SELECT_ROUTE:
            next_cursor_e7 = state->cursor + 1;
            state->cursor  = next_cursor_e7;
            Actor_DispatchMode(*(target_bytes + (next_cursor_e7 & HALF_MASK)));
            state->steps = 0;
            return ACTOR_SCRIPT_NO_FACING;
        case ACTOR_SCRIPT_CONTROL_RUN_ACTOR:
            target_entry_e9 = target_bytes + state->cursor;
            if ((Actor_DispatchMovement(state, (s8)SCRIPT_ARG8(target_bytes, state, 1),
                                        (s8)SCRIPT_ARG8(target_bytes, state, 2), SCRIPT_ARG16(target_bytes, state, 3),
                                        (s32)(s16)(target_entry_e9[6] | (target_entry_e9[5] << 8)),
                                        SCRIPT_ARG8(target_bytes, state, 7), SCRIPT_ARG8(target_bytes, state, 8))
                 << 0x18) != 0) {
                state->cursor = (state->cursor - 1);
                result        = ACTOR_SCRIPT_NO_FACING;
                if (Actor_GetOwner() == 2) {
                    return SELF(Actor)->direction;
                }
                return result;
            }
            next_cursor = state->cursor + 8;
            goto after_check;
        case ACTOR_SCRIPT_CONTROL_TOGGLE_HIDDEN:
            spad_work_eb = SELF(Actor);
            spad_work_eb->header.flags ^= ACTOR_FLAG_HIDDEN;
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_TOGGLE_NO_SCRIPT_START:
            spad_work_ec               = SELF(Actor);
            spad_work_ec->option_flags = (spad_work_ec->option_flags ^ ACTOR_OPT_NO_SCRIPT_START);
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_TOGGLE_ROUTE_LOCK:
            spad_work_ed               = SELF(Actor);
            spad_work_ed->option_flags = (spad_work_ed->option_flags ^ ACTOR_OPT_ROUTE_LOCKED);
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_TOGGLE_WAIT_STREAM:
            spad_work_ee               = SELF(Actor);
            spad_work_ee->option_flags = (spad_work_ee->option_flags ^ ACTOR_OPT_WAIT_STREAM);
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_SET_UNK_04:
            next_cursor_e8   = state->cursor + 1;
            state->cursor    = next_cursor_e8;
            state->move_mode = *(target_bytes + (next_cursor_e8 & HALF_MASK));
            if (Actor_GetOwner() == 2) {
                selection = 0;
                goto end_step;
            }
            return selection;
        case ACTOR_SCRIPT_CONTROL_MARK_MOVING:
            state->flags = (state->flags | ACTOR_INTERACTION_MOVING);
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_RELEASE_ROUTE:
            spad_work_e4                = SELF(Actor);
            g_ScratchPad.cells.bytes[3] = 0xFF;
            spad_work_e4->option_flags =
                (spad_work_e4->option_flags & ~(ACTOR_OPT_ROUTE_LOCKED | ACTOR_OPT_WAIT_STREAM));
            state->flags = (state->flags & ~ACTOR_INTERACTION_SCRIPT_RUNNING);
            goto end_step;
        case ACTOR_SCRIPT_CONTROL_SET_TINT:
            spad_work_ea = SELF(Actor);
            if (spad_work_ea->vars[3] != 0xA) {
                target_entry_ea = target_bytes + state->cursor;
                GFX_PaletteAllocFade((u8*)spad_work_ea, target_entry_ea[1], target_entry_ea[2], target_entry_ea[3],
                                     target_entry_ea[4]);
            } else {
                spad_work_ea->tint.rgb.r = SCRIPT_ARG8(target_bytes, state, 1);
                SELF(Actor)->tint.rgb.g  = SCRIPT_ARG8(target_bytes, state, 2);
                SELF(Actor)->tint.rgb.b  = SCRIPT_ARG8(target_bytes, state, 3);
            }
            next_cursor = state->cursor + 4;
        after_check:
            state->cursor = next_cursor;
        default:
        end_step:
            return selection & BYTE_MASK;
    }
}
