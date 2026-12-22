/* The area height sample, get, offset and read steps. */
#include "engine/slus/slus.h"

/* Samples the bundle's four-corner cell records and height bytes at the 16.16 point (x, y): the half-cell bits pick the corner formula, g_AreaHeightOffsetEnabled scales the height byte (cleared by the caller), and the result is the larger diagonal sum * 16 or, with both half-cell bits, the largest corner * 32, as s16. */
/* The height of corner `n` (0-3) of one map cell word: a byte each, read from the whole word. */
#define AREA_CELL_CORNER(cell, n) ((cell) >> ((n) * 8))

/* func_8015477C */
MATCH s16 Area_HeightSample(s32 x, s32 y) {
    s8   corner[QUAD_VERTEX_COUNT];
    s32  lower;
    s32  column;
    s32  upper;
    s32  row_start;
    s32  lift;
    s32  stride;
    s8*  heights_below;
    u32* cell_below;
    u32* cell_next;
    u32  corners;
    s32  width;
    s32  whole_x;
    s32  whole_y;
    u32  outside;
    s32  column_offset;
    uptr row_cells;
    s32  next;
    s32  next_offset;
    s8*  heights;
    u32* cell;
    u8*  bundle;

    /* kept: the bundle address is a constant in a register, not the g_AreaMapBundle symbol. */
    bundle  = AREA_MAP_BYTES;
    width   = *bundle;
    whole_x = FIX_INT(x);
    whole_y = FIX_INT(y);
    outside = (u32)whole_x >> 31;
    outside |= whole_x >= width;
    outside |= (u32)whole_y >> 31;
    outside |= whole_y >= g_AreaMapBundle.height;
    if (outside != 0) {
        return 0;
    }
    y &= ~0x7FFF;
    row_start = FIX_INT(y) * width;
    x &= ~0x7FFF;
    column        = FIX_INT(x);
    column_offset = column * 4;
    row_cells     = (uptr)((u8*)AREA_MAP_CELLS + row_start * 4);
    cell          = (u32*)(column_offset + row_cells);
    heights       = (s8*)(g_AreaMapBundle.height_offset * 4 + (sptr)(column + bundle)) + row_start;
    if (!((x | y) & HALF_MASK)) {
        lift    = heights[0] * g_AreaHeightOffsetEnabled;
        corners = cell[0];
        return (s16)(((s8)AREA_CELL_CORNER(corners, 1) + lift + (s8)AREA_CELL_CORNER(corners, 2) + lift) * 16);
    }
    Seam_GuardHeightSampleEdge(x, y, whole_x, whole_y, width, g_AreaMapBundle.height);
    stride        = width * 4;
    cell_below    = (u32*)((u8*)cell + stride);
    heights_below = heights + width;
    if ((u16)x != (u16)y) {
        if ((u16)x != 0) {
            corner[0] = AREA_CELL_CORNER(cell[0], 1) + heights[0] * g_AreaHeightOffsetEnabled;
            corner[1] = AREA_CELL_CORNER(cell[0], 3) + heights[0] * g_AreaHeightOffsetEnabled;
            corner[2] = AREA_CELL_CORNER(cell[1], 0) + heights[1] * g_AreaHeightOffsetEnabled;
            corner[3] = AREA_CELL_CORNER(cell[1], 2) + heights[1] * g_AreaHeightOffsetEnabled;
        } else {
            corner[0] = AREA_CELL_CORNER(cell[0], 2) + heights[0] * g_AreaHeightOffsetEnabled;
            corner[1] = AREA_CELL_CORNER(cell[0], 3) + heights[0] * g_AreaHeightOffsetEnabled;
            corner[2] = AREA_CELL_CORNER(*cell_below, 0) + *heights_below * g_AreaHeightOffsetEnabled;
            corner[3] = (u16)AREA_CELL_CORNER(*cell_below, 1) + *heights_below * g_AreaHeightOffsetEnabled;
        }
        upper = corner[0] + corner[1];
        lower = corner[2] + corner[3];
        if (lower < upper) {
            return upper * 16;
        }
        return lower * 16;
    }
    corner[0]   = AREA_CELL_CORNER(cell[0], 3) + heights[0] * g_AreaHeightOffsetEnabled;
    corner[1]   = AREA_CELL_CORNER(cell[1], 2) + heights[1] * g_AreaHeightOffsetEnabled;
    next_offset = stride + 4;
    next        = width + 1;
    cell_next   = (u32*)((u8*)cell + next_offset);
    corner[2]   = AREA_CELL_CORNER(*cell_next, 0) + heights[next] * g_AreaHeightOffsetEnabled;
    corner[3]   = AREA_CELL_CORNER(*cell_below, 1) + *heights_below * g_AreaHeightOffsetEnabled;
    if ((corner[0] >= corner[1]) & (corner[0] >= corner[2]) & (corner[0] >= corner[3])) {
        return corner[0] << 5;
    }
    if ((corner[1] >= corner[2]) & (corner[1] >= corner[3])) {
        return corner[1] << 5;
    }
    if (corner[2] < corner[3]) {
        return corner[3] << 5;
    }
    return corner[2] << 5;
}

/* The height step at the 16.16 point (x, y) for one facing: 0 off the grid, the corner rise on a
 * half-cell edge, else the slope between the corners `mode` picks; byte 0 of the scratchpad says if it is one. */
/* func_80154ABC */
MATCH s32 Area_HeightGet(s32 x, s32 y, u8 mode) {
    s8   corner[QUAD_VERTEX_COUNT];
    s8   first;
    s8   second;
    s8   third;
    s8   fourth;
    s32  high;
    u8   top;
    s32  upper;
    s32  lower;
    s32  low;
    s32  diff;
    s32  row_start;
    s32  next;
    s32  next_offset;
    u32* cell_next;
    s32  column;
    s32  column_offset;
    uptr row_cells;
    s32  stride;
    s8*  heights_below;
    u32* cell_below;
    u32  corners;
    s32  lift;
    s32  width;
    s32  whole_x;
    s32  whole_y;
    u32  outside;
    u32  side;
    u32  facing;
    u8   odd_mode;
    s8*  heights;
    u32* cell;
    u8*  bundle;

    bundle  = AREA_MAP_BYTES;
    width   = *bundle;
    whole_x = FIX_INT(x);
    whole_y = FIX_INT(y);
    outside = (u32)whole_x >> 31;
    outside |= whole_x >= width;
    outside |= (u32)whole_y >> 31;
    outside |= whole_y >= g_AreaMapBundle.height;
    if (outside != 0) {
        g_ScratchPad.cells.bytes[0] = 0;
        return 0;
    }
    y &= ~0x7FFF;
    row_start = FIX_INT(y) * width;
    x &= ~0x7FFF;
    column        = FIX_INT(x);
    column_offset = column * 4;
    row_cells     = (uptr)((u8*)AREA_MAP_CELLS + row_start * 4);
    cell          = (u32*)(column_offset + row_cells);
    heights       = (s8*)(g_AreaMapBundle.height_offset * 4 + (sptr)(column + bundle)) + row_start;
    if (!((x | y) & HALF_MASK)) {
        g_ScratchPad.cells.bytes[0] = 0;
        lift                        = heights[0] * g_AreaHeightOffsetEnabled;
        corners                     = cell[0];
        return (s16)(((s8)AREA_CELL_CORNER(corners, 1) + lift + (s8)AREA_CELL_CORNER(corners, 2) + lift) * 16);
    }
    Seam_GuardHeightGetEdge(x, y, whole_x, whole_y, width, g_AreaMapBundle.height, g_ScratchPad.cells.bytes);
    stride        = width * 4;
    cell_below    = (u32*)((u8*)cell + stride);
    heights_below = heights + width;
    if ((u16)x != (u16)y) {
        if ((u16)x != 0) {
            corner[0] = AREA_CELL_CORNER(cell[0], 1) + heights[0] * g_AreaHeightOffsetEnabled;
            corner[1] = AREA_CELL_CORNER(cell[0], 3) + heights[0] * g_AreaHeightOffsetEnabled;
            corner[2] = AREA_CELL_CORNER(cell[1], 0) + heights[1] * g_AreaHeightOffsetEnabled;
            corner[3] = AREA_CELL_CORNER(cell[1], 2) + heights[1] * g_AreaHeightOffsetEnabled;
        } else {
            corner[0] = AREA_CELL_CORNER(cell[0], 2) + heights[0] * g_AreaHeightOffsetEnabled;
            corner[1] = AREA_CELL_CORNER(cell[0], 3) + heights[0] * g_AreaHeightOffsetEnabled;
            corner[2] = AREA_CELL_CORNER(*cell_below, 0) + *heights_below * g_AreaHeightOffsetEnabled;
            corner[3] = AREA_CELL_CORNER(*cell_below, 1) + *heights_below * g_AreaHeightOffsetEnabled;
        }
        if ((corner[0] == corner[2]) & (corner[1] == corner[3])) {
            g_ScratchPad.cells.bytes[0] = 0;
            return (s16)((corner[0] + corner[1]) * 16);
        }
        g_ScratchPad.cells.bytes[0] = 1;
        lower                       = corner[2] + corner[3];
        upper                       = corner[0] + corner[1];
        diff                        = upper - lower;
        return (s16)(ABS(diff) * 16);
    }
    corner[0] = first = AREA_CELL_CORNER(cell[0], 3) + heights[0] * g_AreaHeightOffsetEnabled;
    corner[1] = second = AREA_CELL_CORNER(cell[1], 2) + heights[1] * g_AreaHeightOffsetEnabled;
    next_offset        = stride + 4;
    next               = width + 1;
    cell_next          = (u32*)((u8*)cell + next_offset);
    corner[2] = third = AREA_CELL_CORNER(*cell_next, 0) + heights[next] * g_AreaHeightOffsetEnabled;
    corner[3] = fourth = AREA_CELL_CORNER(*cell_below, 1) + *heights_below * g_AreaHeightOffsetEnabled;
    if ((first == second) & (first == third) & (first == fourth)) {
        g_ScratchPad.cells.bytes[0] = 0;
        return (s16)(first << 5);
    }
    g_ScratchPad.cells.bytes[0] = 1;
    /* FAKE: plain C differs by three rows; weight the mode test to keep the direction in its retail register. */
    do {
        odd_mode = mode & 1;
    } while (0);
    if (odd_mode) {
        s32 drop;

        side = mode >> 1;
        top  = corner[side];
        if (corner[side] < corner[(side + 1) & 3]) {
            top = corner[(side + 1) & 3];
        }
        drop = (s8)top - corner[(side + 2) & 3];
        return (s16)(ABS(drop) * 32);
    } else {
        s32 drop;

        facing = mode >> 1;
        drop   = corner[facing] - corner[(facing + 2) & 3];
        return (s16)(ABS(drop) * 32);
    }
}

/* Latches the active mode's sub-state flag into g_AreaHeightOffsetEnabled. */
/* func_80154ED0 */
MATCH void Area_HeightEnableOffset(void) {
    s32 flag;

    if (SELF(ActorBase) == &g_Game.indicator) {
        flag = g_Game.indicator.param.value & 0x1;
    } else {
        flag = g_Game.current->status.field.flags.unsigned_value & 0x1;
    }
    if (flag != 0) {
        g_AreaHeightOffsetEnabled = 1;
    }
}

/* Samples the ground height at the point with the mode's height offset latched, then clears the latch. */
/* func_80154F28 */
MATCH s16 Area_HeightRead(s32 x, s32 y) {
    s16 dist;

    Area_HeightEnableOffset();
    dist                      = Area_HeightSample(x, y);
    g_AreaHeightOffsetEnabled = 0;
    return dist;
}

/* Reads the mode's map value for the point through Area_HeightGet and clears the mode's sub-state flag before returning it. */
/* func_80154F78 */
MATCH s32 Area_HeightReadStep(s32 x, s32 y, u8 mode) {
    s16 dist;

    Area_HeightEnableOffset();
    dist                      = Area_HeightGet(x, y, mode);
    g_AreaHeightOffsetEnabled = 0;
    return dist;
}
