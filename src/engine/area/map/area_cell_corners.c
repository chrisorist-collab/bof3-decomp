/* The cell corner test. */
#include "engine/game/00/game_00.h"

static u8 Area_CellCornersLackCode(s32 pos_x, s32 pos_y, u8 wanted_code, u8 mask_cells);
static u8 Area_CellNeighborhoodClear(s32 pos_x, s32 pos_y, u8 wanted_code, u8 mask_cells);

/* func_801C472C */
MATCH u8 Area_CellTestCorners(s32 pos_x, s32 pos_y, s32 flag, s32 wanted_code, u8 mask_cells) {
    GAME_TEST_MAP_CELLS(Area_CellNeighborhoodClear, Area_CellCornersLackCode, pos_x, pos_y, flag, wanted_code,
                        mask_cells);
}

/* func_801C476C */
MATCH static u8 Area_CellCornersLackCode(s32 pos_x, s32 pos_y, u8 wanted_code, u8 mask_cells) {
    u8  cells[QUAD_VERTEX_COUNT];
    s16 x;
    s16 y;
    s32 i;

    x        = FIX_INT(pos_x);
    y        = FIX_INT(pos_y);
    cells[0] = Area_CellGetCode(x, y);
    cells[1] = Area_CellGetCode((s16)(x + 1), y);
    cells[2] = Area_CellGetCode(x, (s16)(y + 1));
    cells[3] = Area_CellGetCode((s16)(x + 1), (s16)(y + 1));
    for (i = 0; i < 4; i++) {
        if ((cells[i] & 0xF0) == 0x20) {
            cells[i] &= 0x21;
        }
    }
    if (mask_cells != 0) {
        for (i = 0; i < 4; i++) {
            cells[i] &= 0xF0;
        }
    }
    if (cells[0] != wanted_code) {
        if (((pos_x & HALF_MASK) != 0) && (cells[1] == wanted_code)) {
            return 0;
        }
        if (((pos_y & HALF_MASK) != 0) && (cells[2] == wanted_code)) {
            return 0;
        }
        if (((pos_x & HALF_MASK) == 0) || ((pos_y & HALF_MASK) == 0) || (cells[3] != wanted_code)) {
            goto found;
        }
    }
    return 0;
found:
    return 1;
}

/* func_801C48FC */
MATCH static u8 Area_CellNeighborhoodClear(s32 pos_x, s32 pos_y, u8 wanted_code, u8 mask_cells) {
    u8  cells[QUAD_VERTEX_COUNT];
    s32 i;

    cells[0] = Area_CellGetCode(FIX_INT(pos_x), FIX_INT(pos_y));
    cells[1] = Area_CellGetCode((s16)(FIX_INT(pos_x) + 1), FIX_INT(pos_y));
    cells[2] = Area_CellGetCode(FIX_INT(pos_x), (s16)(FIX_INT(pos_y) + 1));
    cells[3] = Area_CellGetCode((s16)(FIX_INT(pos_x) + 1), (s16)(FIX_INT(pos_y) + 1));
    for (i = 0; i < 4; i++) {
        if ((cells[i] & 0xF0) == 0x20) {
            cells[i] &= 0x21;
        }
    }
    if (mask_cells != 0) {
        for (i = 0; i < 4; i++) {
            cells[i] &= 0xF0;
        }
    }
    if ((cells[0] == wanted_code) || (cells[1] == wanted_code) || (cells[2] == wanted_code) ||
        (cells[3] == wanted_code)) {
        goto fail;
    }
    if ((pos_x & HALF_MASK) == 0) {
        cells[0] = Area_CellGetCode((s16)(FIX_INT(pos_x) - 1), FIX_INT(pos_y));
        cells[1] = Area_CellGetCode((s16)(FIX_INT(pos_x) - 1), (s16)(FIX_INT(pos_y) + 1));
        if ((cells[0] & 0xF0) == 0x20) {
            cells[0] &= 0x21;
        }
        if ((cells[1] & 0xF0) == 0x20) {
            cells[1] &= 0x21;
        }
        if (mask_cells != 0) {
            for (i = 0; i < 4; i++) {
                cells[i] &= 0xF0;
            }
        }
        if ((cells[0] == wanted_code) || (cells[1] == wanted_code)) {
            goto fail;
        }
    }
    if ((pos_y & HALF_MASK) == 0) {
        cells[0] = Area_CellGetCode(FIX_INT(pos_x), (s16)(FIX_INT(pos_y) - 1));
        cells[1] = Area_CellGetCode((s16)(FIX_INT(pos_x) + 1), (s16)(FIX_INT(pos_y) - 1));
        if ((cells[0] & 0xF0) == 0x20) {
            cells[0] &= 0x21;
        }
        if ((cells[1] & 0xF0) == 0x20) {
            cells[1] &= 0x21;
        }
        if (mask_cells != 0) {
            for (i = 0; i < 4; i++) {
                cells[i] &= 0xF0;
            }
        }
        if ((cells[0] == wanted_code) || (cells[1] == wanted_code)) {
            goto fail;
        }
    }
    if (((pos_x & HALF_MASK) != 0) || ((pos_y & HALF_MASK) != 0)) {
        return 1;
    }
    cells[0] = Area_CellGetCode((s16)(FIX_INT(pos_x) - 1), (s16)(FIX_INT(pos_y) - 1));
    if (mask_cells != 0) {
        cells[0] &= 0xF0;
    }
    if (cells[0] != wanted_code) {
        return 1;
    }
fail:
    return 0;
}

/* func_801C4C48 */
MATCH void Area_CheckWalkStepHeight(void) {
    Actor* work;
    u8     step;
    s32    x;
    s32    y;

    work = SELF(Actor);
    step = work->timer;
    x    = work->pos.x.fixed + (work->vel.x * step);
    y    = work->pos.y.fixed + (work->vel.y * step);
    Area_HeightReadStep(x, y, work->direction);
    if ((g_ScratchPad.cells.bytes[0] == 0) && ((Area_HeightRead(x, y) - COORD_INT(SELF(Actor)->pos.z)) >= 0x80)) {
        g_Game.current->u.field.counter.unsigned_value = (u8)(g_Game.current->u.field.counter.unsigned_value - 1);
        Area_RunWalk();
    }
}
