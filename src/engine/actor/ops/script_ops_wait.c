#include "engine/game/00/game_00.h"

/* func_801AA470 */
/* Runs one wait or camera opcode. */
/* func_801AA470 */
MATCH u8 Script_OpsRunWait(ScriptState* state, ScriptStream base, u8 value) {
    u8*       cmd;
    u8        frames;
    u16       pc;
    u32       index;
    AreaLoad* area;

    switch (base[state->cursor]) {
        case ACTOR_SCRIPT_WAIT_SNAP_PARTY_TO_SCROLL:
            g_PartyPos.x.fixed = g_AreaScrollTargetX;
            g_PartyPos.y.fixed = g_AreaScrollTargetY;
            g_ScrollHeight     = Area_HeightSample(g_PartyPos.x.fixed, g_PartyPos.y.fixed);
            return value;
        case ACTOR_SCRIPT_WAIT_PLAY_CUE_ON_SCRIPT:
            if (g_GameRequest != GAME_REQUEST_BATTLE) {
                pc                           = Actor_ReadState();
                g_ScratchPad.cells.halves[0] = pc;
                if (SELF(Actor)->script_pc != pc) {
                    cmd = base + state->cursor;
                    if (pc == cmd[3])
                        Actor_PlayCueByDistance(cmd[1] << 8 | cmd[2], cmd[4]);
                }
            }
            state->cursor += 4;
            break;
        case ACTOR_SCRIPT_WAIT_TOGGLE_ROUTE_STEP:
            SELF(Actor)->option_flags ^= ACTOR_OPT_ROUTE_STEP;
            if (SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_STEP)
                SELF(Actor)->scale_flag = 0;
            else
                SELF(Actor)->scale_flag = 1;
            break;
        case ACTOR_SCRIPT_WAIT_TOGGLE_NO_TARGET:
            SELF(Actor)->option_flags ^= ACTOR_OPT_NO_TARGET;
            break;
        case ACTOR_SCRIPT_WAIT_SET_PARTY_SLOT_MOVE:
            g_ScratchPad.cells.bytes[1] = g_CurrentActor - g_PartyActors;
            if (g_ScratchPad.cells.bytes[1] >= 5)
                g_ScratchPad.cells.bytes[1] = 4;
            frames = SCRIPT_ARG8(base, state, 7);
            if (frames != 0) {
                g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_z =
                    g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_xy = frames;
                g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].delta.z =
                    (s16)SCRIPT_ARG16(base, state, 5) / g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_z;
                g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].delta.y =
                    (s16)SCRIPT_ARG16(base, state, 3) / g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_z;
                g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].delta.x =
                    (s16)SCRIPT_ARG16(base, state, 1) / g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_z;
            } else {
                SELF(Actor)->angle.z = (s16)SCRIPT_ARG16(base, state, 5);
                SELF(Actor)->angle.y = (s16)SCRIPT_ARG16(base, state, 3);
                SELF(Actor)->angle.x = (s16)SCRIPT_ARG16(base, state, 1);
            }
            state->flags |= ACTOR_INTERACTION_MOVING;
            state->cursor += 7;
            break;
        case ACTOR_SCRIPT_WAIT_WAIT_PARTY_SLOT_MOVE:
            g_ScratchPad.cells.bytes[1] = g_CurrentActor - g_PartyActors;
            index                       = g_ScratchPad.cells.bytes[1];
            if (index < 4) {
                if (g_ActorTurnRamps[index].frames_z + g_ActorTurnRamps[index].frames_xy == 0)
                    return value;
                state->cursor--;
            }
            break;
        case ACTOR_SCRIPT_WAIT_TOGGLE_PARTY_SLOT:
            g_ScratchPad.cells.bytes[1] = g_CurrentActor - g_PartyActors;
            if ((s8)g_ScratchPad.cells.bytes[1] < 0)
                g_ScratchPad.cells.bytes[1] = 4;
            g_ActorTurnRamps[(s8)g_ScratchPad.cells.bytes[1]].flags ^= 1;
            break;
        case ACTOR_SCRIPT_WAIT_SET_UNK_06:
            state->callback_index = SCRIPT_ARG8(base, state, 1);
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_WAIT_UNLOCK_SCROLL:
            g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            state->flags |= ACTOR_INTERACTION_MOVING;
            break;
        case ACTOR_SCRIPT_WAIT_WAIT_MESSAGE:
            if (g_GameRequest != GAME_REQUEST_MESSAGE)
                return value;
            state->cursor--;
            break;
        case ACTOR_SCRIPT_WAIT_WAIT_WINDOW_EFFECT:
            if (!WINDOW_EFFECT_BUSY())
                return value;
            state->cursor--;
            break;
        case ACTOR_SCRIPT_WAIT_MOVE_AND_SET_CELL_PALETTE:
            Actor_ApplyVelocity();
            COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
            /* fallthrough */
        case ACTOR_SCRIPT_WAIT_SET_CELL_PALETTE:
            Area_CellSetPalette(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
            return value;
        case ACTOR_SCRIPT_WAIT_CLEAR_CELL_PALETTE:
            Area_CellClearPalette(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
            return value;
        case ACTOR_SCRIPT_WAIT_CALL_AREA_SCRIPT:
            area = g_AreaLoads[g_GameArea.area_id];
            PORT(if (area != NULL && area->area_scripts != NULL &&
                     ((AreaScriptCallback*)area->area_scripts)[SCRIPT_ARG8(base, state, 1)] != NULL))(
                (AreaScriptCallback*)area->area_scripts)[SCRIPT_ARG8(base, state, 1)](area);
            value = SELF(Actor)->direction;
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_WAIT_WAIT_BATTLE:
            if (g_GameRequest != GAME_REQUEST_BATTLE)
                return value;
            state->cursor--;
            break;
    }
    return value;
}
