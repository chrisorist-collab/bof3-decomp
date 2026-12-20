#include "engine/game/00/game_00.h"

/* func_801A8F94 */
MATCH u8 Script_OpsUpdateFlow(ScriptState* state, ScriptStream base, s32 seed) {
    s32       left;
    s32       sel;
    s8        operand_length;
    u8        group;
    AreaLoad* area;

    sel = seed;
    for (;;) {
        group = base[state->cursor] & ACTOR_SCRIPT_GROUP_MASK;
        if (!(group < ACTOR_SCRIPT_GROUP_WALK_FACING_0_1 || group == ACTOR_SCRIPT_GROUP_VAR ||
              group == ACTOR_SCRIPT_GROUP_SOUND))
            break;
        if (group < ACTOR_SCRIPT_GROUP_WALK_FACING_0_1) {
            switch (base[state->cursor]) {
                case ACTOR_SCRIPT_FLOW_JUMP:
                    if ((SCRIPT_ARG8(base, state, 1) & ACTOR_SCRIPT_TARGET_HI_MASK) == ACTOR_SCRIPT_TARGET_HI_LABEL) {
                        state->cursor = (u16)SCRIPT_ARG16(base, state, 1);
                        state->cursor = Script_FindLabel(state, (u8)state->cursor, base);
                    } else {
                        state->cursor += (u16)SCRIPT_ARG16(base, state, 1);
                    }
                    break;
                case ACTOR_SCRIPT_FLOW_LOOP:
                    if (state->count != 0) {
                        if (--state->count == 0) {
                            state->cursor += 3;
                            break;
                        }
                        state->cursor += (s8)SCRIPT_ARG8(base, state, 1);
                    } else {
                        state->count = base[state->cursor + 2];
                        state->cursor += (s8)SCRIPT_ARG8(base, state, 1);
                    }
                    break;
                case ACTOR_SCRIPT_FLOW_IF_VAR_EQUALS:
                    left = base[state->cursor + 1];
                    goto if_equal;
                case ACTOR_SCRIPT_FLOW_IF_VARS_EQUAL:
                    left = Script_ReadValue(base[state->cursor + 1]);
                if_equal:
                    if (Script_ReadValue(base[state->cursor + 2]) == left)
                        state->cursor = (u16)SCRIPT_ARG16(base, state, 3);
                    else
                        state->cursor = (u16)SCRIPT_ARG16(base, state, 5);
                    state->cursor = Script_FindLabel(state, (u8)state->cursor, base);
                    break;
                case ACTOR_SCRIPT_FLOW_IF_VAR_LESS:
                    left = base[state->cursor + 1];
                    goto if_less;
                case ACTOR_SCRIPT_FLOW_IF_VARS_LESS:
                    left = Script_ReadValue(base[state->cursor + 1]);
                if_less:
                    if (Script_ReadValue(base[state->cursor + 2]) < left)
                        state->cursor = (u16)SCRIPT_ARG16(base, state, 3);
                    else
                        state->cursor = (u16)SCRIPT_ARG16(base, state, 5);
                    state->cursor = Script_FindLabel(state, (u8)state->cursor, base);
                    break;
                case ACTOR_SCRIPT_FLOW_IF_VAR_MASK:
                    left = base[state->cursor + 1];
                    goto if_mask;
                case ACTOR_SCRIPT_FLOW_IF_VARS_MASK:
                    left = Script_ReadValue(base[state->cursor + 1]);
                if_mask:
                    if (Script_ReadValue(base[state->cursor + 2]) & left)
                        state->cursor = (u16)SCRIPT_ARG16(base, state, 3);
                    else
                        state->cursor = (u16)SCRIPT_ARG16(base, state, 5);
                    state->cursor = Script_FindLabel(state, (u8)state->cursor, base);
                    break;
                case ACTOR_SCRIPT_FLOW_CALL_AREA_SCRIPT:
                    area = g_AreaLoads[g_GameArea.area_id];
                    PORT(if (area != NULL && area->area_scripts != NULL &&
                             ((AreaScriptCallback*)area->area_scripts)[SCRIPT_ARG8(base, state, 1)] != NULL))(
                        (AreaScriptCallback*)area->area_scripts)[SCRIPT_ARG8(base, state, 1)](area);
                    sel = SELF(Actor)->direction;
                    state->cursor += 2;
                    break;
                case ACTOR_SCRIPT_FLOW_SKIP:
                    state->cursor += 2;
                    break;
                case ACTOR_SCRIPT_FLOW_END:
                    state->cursor = 0;
                    break;
                case ACTOR_SCRIPT_FLOW_SHOW_BATTLERS:
                    if (base[state->cursor + 1] != 0)
                        Party_BattlersShow();
                    else
                        Party_BattlersHide();
                    state->cursor += 2;
                    break;
                case ACTOR_SCRIPT_FLOW_SET_POSITION:
                    if (Actor_GetOwner() == 2) {
                        COORD_INT(g_PartyPos.x)  = SCRIPT_ARG8(base, state, 1);
                        COORD_FRAC(g_PartyPos.x) = (SCRIPT_ARG8(base, state, 2) != 0) << 0xF;
                        COORD_INT(g_PartyPos.y)  = SCRIPT_ARG8(base, state, 3);
                        COORD_FRAC(g_PartyPos.y) = (SCRIPT_ARG8(base, state, 4) != 0) << 0xF;
                        g_ScrollHeight           = Area_HeightSample(g_PartyPos.x.fixed, g_PartyPos.y.fixed);
                        sel                      = ACTOR_SCRIPT_NO_FACING;
                    } else {
                        COORD_INT(SELF(Actor)->pos.x)  = SCRIPT_ARG8(base, state, 1);
                        COORD_FRAC(SELF(Actor)->pos.x) = (SCRIPT_ARG8(base, state, 2) != 0) << 0xF;
                        COORD_INT(SELF(Actor)->pos.y)  = SCRIPT_ARG8(base, state, 3);
                        COORD_FRAC(SELF(Actor)->pos.y) = (SCRIPT_ARG8(base, state, 4) != 0) << 0xF;
                        COORD_INT(SELF(Actor)->pos.z) =
                            Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
                    }
                    state->cursor += 5;
                    break;
                case ACTOR_SCRIPT_FLOW_RUN_SCRIPT:
                    left = base[state->cursor + 1];
                    goto run_script;
                case ACTOR_SCRIPT_FLOW_RUN_TALK_SCRIPT:
                    left = s_TalkMessageIds[base[state->cursor + 1]][g_GameState->chr.character_id];
                run_script:
                    state->flags |= ACTOR_INTERACTION_SCRIPT_RUNNING;
                    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
                    if ((base[state->cursor + 3] & ACTOR_SCRIPT_RUN_STEP_MOVE) != 0)
                        SELF(Actor)->header.flags |= ACTOR_FLAG_STEP_MOVE;
                    else
                        SELF(Actor)->header.flags &= ~ACTOR_FLAG_STEP_MOVE;
                    SELF(Actor)->mirror = base[state->cursor + 2];
                    if ((base[state->cursor + 3] & ACTOR_SCRIPT_RUN_BEGIN) != 0) {
                        Script_Begin((u8)(left & BYTE_MASK), SCRIPT_ARG8(base, state, 4));
                        state->cursor += 1;
                    } else {
                        Script_Select((u8)(left & BYTE_MASK));
                    }
                    state->cursor += 4;
                    break;
            }
        } else if (group == ACTOR_SCRIPT_GROUP_VAR) {
            operand_length = g_ScriptFlowOperandHandlers[base[state->cursor] & 3](base + state->cursor);
            if (operand_length < 0)
                break;
            state->cursor += operand_length + 1;
        } else {
            Script_OpsRunSound(state, base);
            state->cursor += 1;
        }
    }
    return sel;
}
