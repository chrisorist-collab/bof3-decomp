/* The blocked-cell test. */
#include "engine/game/00/game_00.h"

/* func_801A20F8 */
MATCH u8 Area_CellIsBlocked(u16 cell_x, u16 cell_y) {
    s32 code_type;

    code_type = Area_CellGetCode((s16)cell_x, (s16)cell_y) & AREA_CELL_TYPE_MASK;
    switch (code_type) {
        case AREA_CELL_SOLID:
        case AREA_CELL_SPLIT_LAYER:
        case AREA_CELL_COUNTER:
        case AREA_CELL_BLOCKED_40:
        case AREA_CELL_EXAMINE:
        case AREA_CELL_EXIT:
        case AREA_CELL_LADDER:
        case AREA_CELL_PROP:
            return 1;
        case AREA_CELL_OPEN:
        case AREA_CELL_WALKABLE_60:
        case AREA_CELL_THRESHOLD:
            return 0;
        case AREA_CELL_LEDGE:
        case AREA_CELL_HAZARD:
        default:
            return 0;
    }
}

/* func_801A21EC */
MATCH s32 Area_IsStepTooHighAt(s32 x, s32 y) {
    s32 step_height;

    step_height = Area_HeightGet(x, y, SELF(Actor)->direction & 0x7);
    if (g_ScratchPad.cells.bytes[0] != 0 && (step_height << 16) > 0x400000) {
        return 1;
    }
    return 0;
}

/* func_801A223C */
MATCH s32 Area_CheckStepTooHigh(s32 x, s32 y) {
    return Area_IsStepTooHighAt(x, y) & BYTE_MASK;
}
