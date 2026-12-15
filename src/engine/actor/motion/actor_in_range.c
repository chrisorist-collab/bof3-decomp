/* The in-range test and search of actors. */
#include "engine/game/00/game_00.h"

/* func_801BDD58 */
/* Returns whether a point lies within reach of an actor record. */
/* func_801BDD58 */
MATCH u8 Actor_IsInRange(s32 pos_x, s32 pos_y, s16 z, s32 reach, Actor* record) {
    s32 step_x;
    s32 step_y;
    s32 x;
    s32 y;
    s32 height;
    s32 bound;

    height = abs(COORD_INT(record->pos.z) - z);
    reach += record->voice_flags.scene_flag;
    if (height > (reach << 7) + 0x100) {
        return 0;
    }
    step_x = record->vel.x * record->timer;
    step_y = record->vel.y * record->timer;
    x      = record->pos.x.fixed + step_x;
    y      = record->pos.y.fixed + step_y;
    bound  = (reach + 2) << 15;
    if (abs(pos_x - x) < bound) {
        if (abs(pos_y - y) < bound) {
            return 1;
        }
    }
    return 0;
}

/* func_801BDE14 */
MATCH s8 Actor_FindInRange(s32 pos_x, s32 pos_y, s32 range_mode) {
    s16 type;
    s32 index;
    s32 off;
    u8* slot;

    type  = Party_ClampFloorHeight(pos_x, pos_y);
    index = 0;
    off   = 0;
    do {
        slot = (u8*)g_Actors + off;
        if ((slot != SELF(u8)) && (((u8*)g_Actors)[off] != 0) && ((((u8*)g_Actors + 7)[off] & 0x80) == 0)) {
            if (((Actor_IsInRange(pos_x, pos_y, type, range_mode, (Actor*)slot)) & BYTE_MASK) != 0) {
                return index;
            }
        }
        index += 1;
        off += sizeof(Actor);
    } while (index < 34);
    return -1;
}
