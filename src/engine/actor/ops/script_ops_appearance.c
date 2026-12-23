#include "engine/game/00/game_00.h"

#define PACK24(c, o) (Seam_ShlI32((s32)(s8)(c)[o], 0x10) | ((c)[(o) + 1] << 8))

/* Halfword view of ScriptState's flags and wait_timer pair (retail loads them with lhu). */
typedef union ScriptStateHead {
    ScriptState state;
    u16         flags_word;
} ScriptStateHead;

/* func_801AAB00 */
/* Runs one appearance opcode. */
/* func_801AAB00 */
MATCH u8 Script_OpsRunAppearance(ScriptState* sub, ScriptStream stream, u8 value) {
    u8* code;
    u8* cmd;
    u8  slot;
    s32 cur;
    s8  turn_delta;
    u8  goal;
    u16 step;
    u8  turn_arg;

    code = stream;
    switch (code[sub->cursor]) {
        case ACTOR_SCRIPT_APPEARANCE_START_PALETTE_FADE:
            if (Actor_GetOwner() != 1) {
                g_CurrentActor->fade_slot =
                    GFX_PaletteAllocFade(SELF(void), (code + sub->cursor)[1], (code + sub->cursor)[2],
                                         (code + sub->cursor)[3], (code + sub->cursor)[4]);
            } else {
                g_Game.current->palette_fade =
                    GFX_PaletteAllocFade(SELF(void), (code + sub->cursor)[1], (code + sub->cursor)[2],
                                         (code + sub->cursor)[3], (code + sub->cursor)[4]);
            }
            sub->cursor += 4;
            break;
        default:
            break;
        case ACTOR_SCRIPT_APPEARANCE_ADD_PALETTE_FADE:
            if (Actor_GetOwner() != 1) {
                Seam_AddPaletteFadeOffset(g_PaletteFades, g_CurrentActor->fade_slot, PALETTE_FADE_COUNT,
                                          (code + sub->cursor)[1], (code + sub->cursor)[2], (code + sub->cursor)[3]);
            } else {
                Seam_AddPaletteFadeOffset(g_PaletteFades, g_Game.current->palette_fade, PALETTE_FADE_COUNT,
                                          (code + sub->cursor)[1], (code + sub->cursor)[2], (code + sub->cursor)[3]);
            }
            sub->cursor += 3;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SUB_PALETTE_FADE:
            if (Actor_GetOwner() != 1) {
                Seam_SubPaletteFadeOffset(g_PaletteFades, g_CurrentActor->fade_slot, PALETTE_FADE_COUNT,
                                          (code + sub->cursor)[1], (code + sub->cursor)[2], (code + sub->cursor)[3]);
            } else {
                Seam_SubPaletteFadeOffset(g_PaletteFades, g_Game.current->palette_fade, PALETTE_FADE_COUNT,
                                          (code + sub->cursor)[1], (code + sub->cursor)[2], (code + sub->cursor)[3]);
            }
            sub->cursor += 3;
            break;
        case ACTOR_SCRIPT_APPEARANCE_ADD_SCALE:
            SELF(Actor)->scale_flag = (code + sub->cursor)[1];
            SELF(Actor)->scale.x += PACK24(code + sub->cursor, 2);
            SELF(Actor)->scale.y += PACK24(code + sub->cursor, 4);
            sub->cursor += 5;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SUB_SCALE:
            SELF(Actor)->scale_flag = (code + sub->cursor)[1];
            SELF(Actor)->scale.x -= PACK24(code + sub->cursor, 2);
            SELF(Actor)->scale.y -= PACK24(code + sub->cursor, 4);
            sub->cursor += 5;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SET_TRANSPARENCY:
            if ((code + sub->cursor)[1] & 0x80) {
                *SELF(u8) |= ACTOR_FLAG_SEMI_TRANSPARENT;
            } else {
                *SELF(u8) &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
            }
            SELF(Actor)->tint.delta.flags = (code + sub->cursor)[1] & 3;
            sub->cursor += 1;
            break;
        case ACTOR_SCRIPT_APPEARANCE_ADD_TINT:
            SELF(Actor)->tint.rgb.r += (code + sub->cursor)[1];
            SELF(Actor)->tint.rgb.g += (code + sub->cursor)[2];
            SELF(Actor)->tint.rgb.b += (code + sub->cursor)[3];
            sub->cursor += 3;
            break;
        case ACTOR_SCRIPT_APPEARANCE_ADD_SCALE_AND_MOVE:
            SELF(Actor)->scale_flag = 2;
            SELF(Actor)->scale.x += PACK24(code + sub->cursor, 1);
            SELF(Actor)->scale.y += PACK24(code + sub->cursor, 3);
            SELF(Actor)->pos.x.fixed += PACK24(code + sub->cursor, 5);
            SELF(Actor)->pos.y.fixed += PACK24(code + sub->cursor, 7);
            SELF(Actor)->pos.z.fixed += PACK24(code + sub->cursor, 9);
            sub->cursor += 0xA;
            break;
        case ACTOR_SCRIPT_APPEARANCE_TURN_TO:
            cmd  = code + sub->cursor;
            slot = SELF(Actor)->direction;
            if (slot == cmd[1]) {
                sub->cursor += 2;
            } else {
                turn_arg = cmd[2];
                if (turn_arg & 0x80) {
                    SELF(Actor)->direction = (slot + 1) & 7;
                } else {
                    SELF(Actor)->direction = (slot - 1) & 7;
                }
                if (Actor_GetOwner() != 1) {
                    Script_DispatchSelector(SELF(Actor)->direction);
                } else {
                    Script_Select(SELF(Actor)->direction);
                }
                sub->wait_timer = turn_arg & 0xF;
                sub->cursor -= 1;
            }
            value = SELF(Actor)->direction;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SET_UNK_2B:
            SELF(Actor)->rotation = (code + sub->cursor)[1];
            sub->cursor += 1;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SET_UNK_94:
            g_CurrentActor->action_index = (code + sub->cursor)[1];
            sub->cursor += 1;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SELECT_SCENE_SCRIPT: {
            const u8* scene = code + sub->cursor;
            Area_SceneSelectRecord(scene[2] | (scene[1] << 8));
        }
            Script_Select((code + sub->cursor)[3]);
            SELF(Actor)->mirror = (code + sub->cursor)[4] & 1;
            sub->cursor += 4;
            break;
        case ACTOR_SCRIPT_APPEARANCE_WAIT_UNTIL_MOVE_ENDS:
            if ((((ScriptStateHead*)sub)->flags_word &
                 (ACTOR_INTERACTION_SCRIPT_REQUEST | ACTOR_INTERACTION_SCRIPT_PENDING)) ==
                ACTOR_INTERACTION_SCRIPT_REQUEST) {
                sub->cursor -= 1;
            }
            break;
        case ACTOR_SCRIPT_APPEARANCE_FREE_PALETTE_FADE:
            GFX_PaletteFreeFadeTarget(SELF(void));
            break;
        case ACTOR_SCRIPT_APPEARANCE_TURN_TO_PARTY:
            cur  = SELF(Actor)->direction & 7;
            goal = g_Game.members[0].facing ^ 4;
            step = cur;
            if (step != goal) {
                turn_delta = goal - cur;
                if (turn_delta > 0) {
                    SELF(Actor)->direction = (step + 1) & 7;
                } else {
                    SELF(Actor)->direction = (step - 1) & 7;
                }
                if (Actor_GetOwner() != 1) {
                    Script_DispatchSelector(SELF(Actor)->direction);
                } else {
                    Script_Select(SELF(Actor)->direction);
                }
                sub->wait_timer = 2;
                sub->cursor -= 1;
            }
            value = SELF(Actor)->direction;
            break;
    }
    return value;
}
