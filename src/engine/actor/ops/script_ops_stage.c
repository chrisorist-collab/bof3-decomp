#include "engine/game/00/game_00.h"

u32 D_80195E3C = 0;

/* func_801AB458 */
/* Runs one scene stage opcode. */
/* func_801AB458 */
MATCH u8 Script_OpsRunStage(ScriptState* state, ScriptStream table, u8 value) {
    u8        byte;
    u8        flag;
    u8        slot;
    s32       delta_x;
    s32       delta_y;
    u32       sel;
    u32       span_y;
    s32       step;
    s16       span;
    VECTOR    pos;
    AreaLoad* entry;
    uptr*     list;

    byte = table[state->cursor];
    switch (byte) {
        case ACTOR_SCRIPT_STAGE_SET_SCRIPT_ACTIVE: {
            g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
            break;
        }
        case ACTOR_SCRIPT_STAGE_CLEAR_SCRIPT_ACTIVE: {
            g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            break;
        }
        case ACTOR_SCRIPT_STAGE_FADE_WHITE:
            state->flags |= ACTOR_INTERACTION_FADE_WHITE;
            break;
        case ACTOR_SCRIPT_STAGE_FADE_BLACK:
            state->flags |= ACTOR_INTERACTION_FADE_BLACK;
            break;
        case ACTOR_SCRIPT_STAGE_SET_TARGET_POS: {
            Area_GetActorSelectorPos(&pos, SCRIPT_ARG8(table, state, 1), SCRIPT_ARG8(table, state, 2));
            SELF(Actor)->pos.x.fixed = pos.vx;
            SELF(Actor)->pos.y.fixed = pos.vy;
            SELF(Actor)->pos.z.fixed = pos.vz;
            state->cursor += 2;
            break;
        }
        case ACTOR_SCRIPT_STAGE_CAMERA_SCROLL: {
            if ((g_AreaScrollTargetCoordX.fixed != g_Game.members[0].pos.x.fixed) ||
                (g_AreaScrollTargetCoordY.fixed != g_Game.members[0].pos.y.fixed)) {
                delta_x = g_AreaScrollTargetCoordX.fixed - g_Game.members[0].pos.x.fixed;
                delta_x = ABS(delta_x);
                sel     = (u32)delta_x >> 15;
                delta_y = g_AreaScrollTargetCoordY.fixed - g_Game.members[0].pos.y.fixed;
                delta_y = ABS(delta_y);
                span_y  = (u32)delta_y >> 15;
                if ((sel & BYTE_MASK) < (span_y & BYTE_MASK)) {
                    sel = span_y;
                }
                Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
                g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
                g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
                span                = Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed);
                g_AreaCameraSpeed   = 0x20;
                step                = sel & BYTE_MASK;
                if (step != 0) {
                    g_AreaCameraHeightDelta = (s16)((span - (s32)g_AreaCameraHeight) / (step * 4));
                } else {
                    g_AreaCameraHeightDelta = 0;
                }
                state->cursor--;
                break;
            }
            if (g_AreaCameraMoving != 0) {
                state->cursor--;
                break;
            }
            span = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
            Area_ScrollAdvance(span);
            break;
        }
        case ACTOR_SCRIPT_STAGE_SET_RECORD_INDEX:
            if (Actor_GetOwner() == 1) {
                entry                      = g_AreaLoads[g_GameArea.area_id];
                byte                       = SCRIPT_ARG8(table, state, 1);
                list                       = entry->actor_indices;
                g_GameState->u.field.index = PSX_PACK_ADDR(list[byte]);
            } else {
                state->script_index = SCRIPT_ARG8(table, state, 1);
            }
            state->cursor = 0xFFFF;
            break;
        case ACTOR_SCRIPT_STAGE_TINT_DARK:
            Script_TintDarkenDispatch();
            break;
        case ACTOR_SCRIPT_STAGE_TINT_LIGHT:
            Script_TintLightenDispatch();
            break;
        case ACTOR_SCRIPT_STAGE_START_XA:
            SND_XAStartStream(SCRIPT_ARG16(table, state, 1), 1);
            state->cursor += 2;
            break;
        case ACTOR_SCRIPT_STAGE_SOUND_STUB:
            SND_XAStreamNoop(SCRIPT_ARG16(table, state, 1), 1);
            state->cursor += 2;
            break;
        case ACTOR_SCRIPT_STAGE_WAIT_XA_IDLE:
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                break;
            }
            state->cursor--;
            break;
        case ACTOR_SCRIPT_STAGE_SPAWN_AT: {
            flag = SCRIPT_ARG8(table, state, 1);
            slot = g_GameState->chr.character_id;
            SELF(Actor)->param.value =
                Actor_SpawnAt(flag - 0x90, -((flag ^ 0x94) == 0) & 0xA, g_CharIndicatorHeights[g_CharSlot[slot]],
                              SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->pos.z.fixed);
            state->cursor += 1;
            break;
        }
        default:
            break;
    }
    return value;
}
