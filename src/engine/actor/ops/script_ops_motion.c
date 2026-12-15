#include "engine/game/00/game_00.h"

/* Entity spawn counter cell in scratchpad (signed 16-bit slot index). */
/* The entry cell is stored through g_ScratchEntryWord and read back signed. */
/* func_801A9DE8 */
/* Runs one motion opcode. */
/* func_801A9DE8 */
MATCH u8 Script_OpsRunMotion(ScriptState* state, ScriptStream table, u8 value) {
    u8 byte;
    u8 result;

    byte = table[state->cursor];
    switch (byte) {
        case ACTOR_SCRIPT_MOTION_CLEAR_SCRIPT_ACTIVE:
            Game_ClearScriptActive();
            return value;
        case ACTOR_SCRIPT_MOTION_SET_SCRIPT_ACTIVE:
            Game_SetScriptActive();
            return value;
        case ACTOR_SCRIPT_MOTION_MOVE_SCRIPT: {
            u8 next;

            value        = *(table + state->cursor + 1);
            next         = *(table + state->cursor + 2);
            state->steps = next;
            if (next != 0) {
                if (Actor_GetOwner() != 2)
                    Area_MoveActorRoute(state, value);
                else
                    Area_SetFacingOffsetX(value);
            }
            state->cursor += 2;
            break;
        }
        case ACTOR_SCRIPT_MOTION_MOVE_SCRIPT_RAMP_Z: {
            u8 next;

            value        = *(table + state->cursor + 1);
            next         = *(table + state->cursor + 2);
            state->steps = next;
            if (next != 0) {
                if (Actor_GetOwner() != 2) {
                    Actor* work;
                    s32    den;

                    Area_MoveActorRoute(state, value);
                    work        = SELF(Actor);
                    den         = work->timer * state->steps;
                    work->vel.z = ((s16)((*(table + state->cursor + 3) << 8) | *(table + state->cursor + 4)) -
                                   (s16)COORD_INT(work->pos.z)) /
                                  den;
                    state->flags |= GAME_CURSOR_FLAG_MOVING;
                } else {
                    s16* counter;
                    s32  step;

                    counter            = (s16*)&g_ScratchPad;
                    *counter           = COORD_INT(SELF(Actor)->pos.z);
                    g_ScratchEntryWord = (s16)((*(table + state->cursor + 3) << 8) | *(table + state->cursor + 4));
                    Area_SetFacingOffsetX(value);
                    step                     = (0x80 / g_AreaCameraSpeed) * g_ScrollActor.script_state.steps;
                    g_ScrollActor.base.vel.z = ((g_ScratchPad.cells.halves[1] - *counter) << 16) / step;
                    state->flags |= ACTOR_INTERACTION_SCRIPT_RUNNING;
                }
            }
            state->cursor += 4;
            break;
        }
        case ACTOR_SCRIPT_MOTION_SET_Z_VELOCITY: {
            Actor* work;

            state->flags |= GAME_CURSOR_FLAG_MOVING;
            SELF(Actor)->timer = *(table + state->cursor + 3);
            if (SELF(Actor)->timer == 0)
                SELF(Actor)->timer = 1;
            work        = SELF(Actor);
            work->vel.z = ((s16)((*(table + state->cursor + 1) << 8) | *(table + state->cursor + 2)) -
                           (s16)COORD_INT(work->pos.z)) /
                          work->timer;
            work->vel.x = 0;
            work->vel.y = 0;
            state->cursor += 3;
            break;
        }
        case ACTOR_SCRIPT_MOTION_STOP_MOVING:
            state->flags &= ~GAME_CURSOR_FLAG_MOVING;
            break;
        case ACTOR_SCRIPT_MOTION_WAIT_WALK_ROUTE: {
            Actor* work;

            if ((Area_StepActorWalk(*(table + state->cursor + 1), *(table + state->cursor + 2)) << 24) != 0) {
                state->cursor--;
                return ACTOR_SCRIPT_NO_FACING;
            }
            state->cursor += 2;
            work  = SELF(Actor);
            value = work->direction & 0x7;
            break;
        }
        case ACTOR_SCRIPT_MOTION_SET_Z_POSITION: {
            u8     next;
            Actor* work;

            value        = *(table + state->cursor + 1);
            next         = *(table + state->cursor + 2);
            state->steps = next;
            if (next != 0) {
                if (Actor_GetOwner() != 2) {
                    Area_MoveActorRoute(state, value);
                    state->flags |= GAME_CURSOR_FLAG_MOVING;
                } else {
                    Area_SetFacingOffsetX(value);
                    g_AreaCameraHeightDelta = 0;
                    state->flags |= ACTOR_INTERACTION_SCRIPT_RUNNING;
                }
            }
            work                   = SELF(Actor);
            work->vel.z            = 0;
            COORD_INT(work->pos.z) = (u16)((*(table + state->cursor + 3) << 8) | *(table + state->cursor + 4));
            state->cursor += 4;
            break;
        }
        case ACTOR_SCRIPT_MOTION_WAIT_SCRIPT_READY:
            if (Script_AnimStepOnce() != 0)
                return value;
            SELF(Actor)->option_flags |= ACTOR_OPT_WAIT_STREAM;
            state->cursor--;
            break;
        case ACTOR_SCRIPT_MOTION_PLAY_CUE_ON_SCRIPT: {
            Actor* work;
            u16    mode;

            if (g_GameRequest != GAME_REQUEST_BATTLE) {
                mode                = Actor_ReadState();
                work                = SELF(Actor);
                GAME_ENTITY_COUNTER = mode;
                if ((work->script_pc != mode) && (mode == *(table + state->cursor + 2)))
                    SND_SEPlay((u16)(0x200u | *(table + state->cursor + 1)));
            }
            state->cursor += 2;
            break;
        }
        case ACTOR_SCRIPT_MOTION_SET_SCENARIO_STATE:
            g_ScenarioState.step = *(table + state->cursor + 1);
            /* Retail shares the +1 cursor advance with case 0xF8. */
            goto advance_one;
        case ACTOR_SCRIPT_MOTION_WALK_TO: {
            s32 hi;
            s32 lo;

            hi = (*(table + state->cursor + 1) << 16) | (*(table + state->cursor + 2) << 8);
            lo = (*(table + state->cursor + 3) << 16) | (*(table + state->cursor + 4) << 8);
            Area_StartActorWalkTo(hi, lo, *(table + state->cursor + 5), state);
            value = *(table + state->cursor + 6);
            if (Actor_GetOwner() == 1)
                state->steps = 1;
            state->cursor += 6;
            break;
        }
        case ACTOR_SCRIPT_MOTION_SET_ACTOR_MODE:
            Area_SetActorMode(state, *(table + state->cursor + 1), *(table + state->cursor + 2),
                              *(table + state->cursor + 3), *(table + state->cursor + 4));
        advance_one:
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_MOTION_SET_CELL_PALETTE: {
            Actor* work;

            work   = SELF(Actor);
            result = Area_CellSetPalette(COORD_INT(work->pos.x), COORD_INT(work->pos.y));
            /* Retail shares the cue check with case 0xFC. */
            goto queue_cue;
        }
        case ACTOR_SCRIPT_MOTION_CLEAR_CELL_PALETTE: {
            Actor* work;

            work   = SELF(Actor);
            result = Area_CellClearPalette(COORD_INT(work->pos.x), COORD_INT(work->pos.y));
        }
        queue_cue:
            if (result != 0)
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            return value;
        case ACTOR_SCRIPT_MOTION_WAIT:
            state->cursor--;
            return value;
    }
    return value;
}
