/* The area width and its helpers. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

/* func_801C6FD4 */
MATCH u32 Area_GetWidth(s32 map_column, s32 map_row) {
    u16 row;
    s32 index;
    u16 tile;
    u16 offset;

    PORT(if (HOOK_ONLINE_CUSTOM_SOLID(map_column,map_row)) return 0;)
    row = map_row & HALF_MASK;
    if (((u32)(map_column & HALF_MASK) >= g_AreaMapBundle.width) || (row >= g_AreaMapBundle.height)) {
        return 0;
    }
    index  = map_column + (g_AreaMapBundle.width * (s16)map_row);
    tile   = index;
    offset = tile >> 1;
    if ((tile & 0x1) != 0) {
        return MEM_PTR(u8, PSX_ARENA_AREA_HEIGHT)[offset] & 0xF;
    }
    return (MEM_PTR(u8, PSX_ARENA_AREA_HEIGHT)[offset] >> 4) & 0xF;
}

/* Callee entry writes one word through out and returns the incoming pointer (caller ignores the result). */

/* func_801C7064 */
MATCH bool Area_IsFootprintOnScreen(s32 x, s32 y, s32 reach, s32 height) {
    u16 halves[SCREEN_AXIS_COUNT];
    s32 step;
    s32 prev;
    u32 count;
    s32 base_x;
    s32 base_y;

    step  = ((reach & BYTE_MASK) + 1) << 14;
    prev  = step;
    count = 0;
    do {
        s32 saved;

        base_x = x + prev;
        base_y = y + step;
        Area_ProjectPosition(halves, base_x, base_y, Seam_ShlI32(Area_HeightSample(base_x, base_y), 0x10));
        if (halves[0] >= SCREEN_WIDTH) {
            return 0;
        }
        if (halves[1] < SCREEN_HEIGHT) {
            saved = prev;
            prev  = step;
            step  = -saved;
            count += 1;
        } else {
            return 0;
        }
    } while ((count & BYTE_MASK) < 4);
    base_x = x + prev;
    base_y = y + step;
    Area_ProjectPosition(halves, base_x, base_y, Seam_ShlI32(Area_HeightSample(base_x, base_y), 0x10));
    return ((s16)halves[1] - (height & BYTE_MASK)) >= 8;
}

/* func_801C7188 */
MATCH s16 Area_AbsDelta(s16 value) {
    if (value < 0)
        return -value;
    return value;
}

/* func_801C71AC */
MATCH s32 Area_SignOfDelta(s32 delta) {
    s32 v0;
    s32 v1;

    v0 = delta;
    v1 = (s32)((u32)v0 << 0x10);
    if (v1 > 0) {
        return 1;
    }
    return v1 >> 0x1F;
}
