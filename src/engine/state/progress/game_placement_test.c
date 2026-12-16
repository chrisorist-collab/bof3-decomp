/* The map cell and placement tests. */
#include "engine/game/00/game_00.h"

static s32 Game_TestMapCellsWide(s32 pos_x, s32 pos_y, s32 wanted_code, s32 mask_cells);
static u8  Game_TestMapCellsNarrow(s32 pos_x, s32 pos_y, u8 wanted_code, u8 mask_cells);
static s32 Game_TestPlacementNarrow(s32 pos_x, s32 pos_y, s16 probe_range);
static s32 Game_TestPlacementWide(s32 pos_x, s32 pos_y, s16 probe_range);

/* func_801C39D8 */
MATCH u8 Game_TestMapCells(s32 pos_x, s32 pos_y, s32 flag, s32 wanted_code, u8 mask_cells) {
    GAME_TEST_MAP_CELLS(Game_TestMapCellsWide, Game_TestMapCellsNarrow, pos_x, pos_y, flag, wanted_code, mask_cells);
}

/* func_801C3A18 */
MATCH static u8 Game_TestMapCellsNarrow(s32 pos_x, s32 pos_y, u8 wanted_code, u8 mask_cells) {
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
    if (mask_cells != 0) {
        for (i = 0; i < 4; i++) {
            cells[i] &= 0xF0;
        }
    }
    if (cells[0] != wanted_code) {
        return 0;
    }
    if (((pos_x & HALF_MASK) != 0) && (cells[1] != cells[0])) {
        return 0;
    }
    if (((pos_y & HALF_MASK) != 0) && (cells[2] != wanted_code)) {
        return 0;
    }
    if (((pos_x & HALF_MASK) == 0) || ((pos_y & HALF_MASK) == 0) || (cells[3] == wanted_code)) {
        return 1;
    }
    return 0;
}

/* func_801C3B78 */
MATCH static s32 Game_TestMapCellsWide(s32 pos_x, s32 pos_y, s32 wanted_code, s32 mask_cells) {
    u8  cells[QUAD_VERTEX_COUNT];
    u8* cell;
    u8  single;
    s16 x_hi;
    s16 y_hi;
    s16 x_next;
    s16 y_next;
    s16 x_prev;
    s16 y_prev;
    s32 x_raw;
    s32 y_raw;
    s32 wanted;
    s32 mask;

    x_hi     = pos_x >> 0x10;
    y_hi     = pos_y >> 0x10;
    wanted   = wanted_code;
    mask     = mask_cells;
    cells[0] = AREA_CELL_CODE_S16(x_hi, y_hi);
    x_next   = x_hi + 1;
    y_next   = y_hi + 1;
    cells[1] = AREA_CELL_CODE_S16(x_next, y_hi);
    cells[2] = AREA_CELL_CODE_S16(x_hi, y_next);
    cells[3] = AREA_CELL_CODE_S16(x_next, y_next);
    cell     = cells;
    if (mask & BYTE_MASK) {
        do {
            *cell &= 0xF0;
            cell += 1;
        } while ((sptr)cell < (sptr)(cells + 4));
    }
    if (cells[0] != (wanted & BYTE_MASK)) {
        return 0;
    }
    if (cells[1] != cells[0]) {
        return 0;
    }
    if (cells[2] != cells[1]) {
        return 0;
    }
    if (cells[3] != cells[2]) {
        return 0;
    }
    if (!(pos_x & HALF_MASK)) {
        x_prev   = (pos_x >> 0x10) - 1;
        y_raw    = pos_y >> 0x10;
        cells[0] = AREA_CELL_CODE_S16(x_prev, y_raw);
        cells[1] = AREA_CELL_CODE_S16(x_prev, y_raw + 1);
        cell     = cells;
        if (mask & BYTE_MASK) {
            do {
                *cell &= 0xF0;
                cell += 1;
            } while ((sptr)cell < (sptr)(cells + 2));
        }
        if (cells[0] != (wanted & BYTE_MASK)) {
            return 0;
        }
        if (cells[1] != cells[0]) {
            return 0;
        }
    }
    if ((pos_y & HALF_MASK) == 0) {
        x_raw    = pos_x >> 0x10;
        y_prev   = (pos_y >> 0x10) - 1;
        cells[0] = AREA_CELL_CODE_S16(x_raw, y_prev);
        cells[1] = AREA_CELL_CODE_S16(x_raw + 1, y_prev);
        cell     = cells;
        if (mask & BYTE_MASK) {
            do {
                *cell &= 0xF0;
                cell += 1;
            } while ((sptr)cell < (sptr)(cells + 2));
        }
        if (cells[0] != (wanted & BYTE_MASK)) {
            return 0;
        }
        if (cells[1] != cells[0]) {
            return 0;
        }
    }
    if ((pos_x & HALF_MASK) != 0) {
        return 1;
    }
    if (pos_y & HALF_MASK) {
        return 1;
    }
    single   = AREA_CELL_CODE_S16((pos_x >> 0x10) - 1, (pos_y >> 0x10) - 1);
    cells[0] = single;
    if (mask & BYTE_MASK) {
        cells[0] = single & 0xF0;
    }
    if (cells[0] == (wanted & BYTE_MASK)) {
        return 1;
    }
    /* Distinct local keeps the compare above a branch; `return 0` is if-converted to xor/sltiu. */
    x_raw = 0;
    return x_raw;
}

/* func_801C3E40 */
MATCH s32 Game_TestPlacement(s32 pos_x, s32 pos_y, s32 probe_flag, s16 probe_range) {
    if ((probe_flag & BYTE_MASK) == 0) {
        return Game_TestPlacementNarrow(pos_x, pos_y, probe_range) & BYTE_MASK;
    }
    return Game_TestPlacementWide(pos_x, pos_y, probe_range) & BYTE_MASK;
}

/* func_801C3E80 */
MATCH static bool Game_PlacementCellsBlocked(s32 pos_x, s32 pos_y, s32 probe_flag) {
    s32 i;

    i = 0;
    while (s_AreaProbeCellCodes[i] != 0xFF) {
        if ((Area_CellTestCorners(pos_x, pos_y, probe_flag, s_AreaProbeCellCodes[i], 1) & BYTE_MASK) == 0) {
            return 1;
        }
        i++;
    }
    if ((Area_CellTestCorners(pos_x, pos_y, probe_flag, 0x10, 0) & BYTE_MASK) == 0) {
        return 1;
    }
    if ((g_Game.current->status.field.flags.unsigned_value & 0x1) == 0) {
        if ((Area_CellTestCorners(pos_x, pos_y, probe_flag, 0x11, 0) & BYTE_MASK) == 0) {
            return 1;
        }
    }
    if ((Area_CellTestCorners(pos_x, pos_y, probe_flag, 0x20, 0) & BYTE_MASK) == 0) {
        if ((Area_CellTestCorners(pos_x, pos_y, probe_flag, 0x21, 0) & BYTE_MASK) == 0) {
            return 1;
        }
    }
    if ((Area_CellTestCorners(pos_x, pos_y, probe_flag, 0xC0, 0) & BYTE_MASK) == 0) {
        if ((Area_CellTestCorners(pos_x, pos_y, probe_flag, 0xA0, 1) & BYTE_MASK) == 0) {
            return 1;
        }
    }
    return (Area_CellTestCorners(pos_x, pos_y, probe_flag, 0xA2, 0) & BYTE_MASK) == 0;
}

/* func_801C4040 */
MATCH static s32 Game_TestPlacementNarrow(s32 pos_x, s32 pos_y, s16 probe_range) {
    s32 dist;
    s32 found;
    u16 saved;

    if ((Game_PlacementCellsBlocked(pos_x, pos_y, 0) & BYTE_MASK) != 0) {
        return 1;
    }
    if ((pos_x & HALF_MASK) != 0) {
        if ((s16)Area_HeightReadStep(pos_x, pos_y, FACING_RIGHT) >= 0x41) {
            /* Retail reloads the scratch flag per test; clean C may hoist. */
            if (g_ScratchPad.cells.bytes[0] != 0) {
                return 1;
            }
        }
    }
    if ((pos_y & HALF_MASK) != 0) {
        if ((s16)Area_HeightReadStep(pos_x, pos_y, FACING_DOWN) >= 0x41) {
            if (g_ScratchPad.cells.bytes[0] != 0) {
                return 1;
            }
        }
    }
    if (((pos_x & HALF_MASK) != 0) && ((pos_y & HALF_MASK) != 0)) {
        if ((s16)Area_HeightReadStep(pos_x, pos_y, FACING_DOWN_RIGHT) >= 0x41) {
            if (g_ScratchPad.cells.bytes[0] != 0) {
                return 1;
            }
        }
    }
    dist = Area_HeightRead(pos_x, pos_y) - probe_range;
    dist = ABS(dist);
    if (dist < 193) {
        saved                         = COORD_INT(SELF(Actor)->pos.z);
        COORD_INT(SELF(Actor)->pos.z) = (u16)probe_range;
        found                         = ~Actor_FindInRange(pos_x, pos_y, 0) != 0;
        COORD_INT(SELF(Actor)->pos.z) = saved;
        return found;
    }
    return 1;
}

#define BLOCKED(px, py, dir) ((s16)Area_HeightReadStep((px), (py), (dir)) >= 0x41 && g_ScratchPad.cells.bytes[0])

/* func_801C41D0 */
MATCH static s32 Game_TestPlacementWide(s32 pos_x, s32 pos_y, s16 probe_range) {
    Coord a;
    Coord b;

    s32 dist;
    s32 found;
    u16 saved;

    if (Game_PlacementCellsBlocked(pos_x, pos_y, 1) & BYTE_MASK)
        return 1;
    COORD_INT(b)  = FIX_INT(pos_y);
    COORD_INT(a)  = FIX_INT(pos_x);
    COORD_FRAC(a) = COORD_HALF;
    COORD_FRAC(b) = COORD_HALF;
    if (BLOCKED(a.fixed, b.fixed, 4))
        return 1;
    COORD_FRAC(a) = COORD_HALF;
    COORD_FRAC(b) = 0;
    if (BLOCKED(a.fixed, b.fixed, 3))
        return 1;
    COORD_FRAC(a) = 0;
    COORD_FRAC(b) = COORD_HALF;
    if (BLOCKED(a.fixed, b.fixed, 5))
        return 1;
    if ((FIX_FRAC(pos_x)) == 0) {
        COORD_INT(a)  = FIX_INT(pos_x) - 1;
        COORD_FRAC(b) = 0;
        COORD_FRAC(a) = COORD_HALF;
        COORD_INT(b)  = FIX_INT(pos_y);
        if (BLOCKED(a.fixed, b.fixed, 7))
            return 1;
        COORD_INT(b) = FIX_INT(pos_y) + 1;
        if (BLOCKED(a.fixed, b.fixed, 7))
            return 1;
        COORD_INT(a) = FIX_INT(pos_x);
        COORD_INT(b) = FIX_INT(pos_y) + 1;
        if (BLOCKED(a.fixed, b.fixed, 7))
            return 1;
        COORD_INT(b)  = FIX_INT(pos_y);
        COORD_FRAC(a) = 0;
        COORD_INT(a)  = FIX_INT(pos_x) - 1;
        COORD_FRAC(b) = COORD_HALF;
        if (BLOCKED(a.fixed, b.fixed, 1))
            return 1;
        COORD_INT(a) = FIX_INT(pos_x) + 1;
        if (BLOCKED(a.fixed, b.fixed, 1))
            return 1;
    }
    if ((FIX_FRAC(pos_y)) == 0) {
        COORD_INT(b)  = FIX_INT(pos_y) - 1;
        COORD_FRAC(a) = 0;
        COORD_FRAC(b) = COORD_HALF;
        COORD_INT(a)  = FIX_INT(pos_x);
        if (BLOCKED(a.fixed, b.fixed, 1))
            return 1;
        COORD_INT(a) = FIX_INT(pos_x) + 1;
        if (BLOCKED(a.fixed, b.fixed, 1))
            return 1;
        COORD_INT(b) = FIX_INT(pos_y);
        COORD_INT(a) = FIX_INT(pos_x) + 1;
        if (BLOCKED(a.fixed, b.fixed, 1))
            return 1;
        COORD_INT(a)  = FIX_INT(pos_x);
        COORD_FRAC(b) = 0;
        COORD_FRAC(a) = COORD_HALF;
        COORD_INT(b)  = FIX_INT(pos_y) - 1;
        if (BLOCKED(a.fixed, b.fixed, 3))
            return 1;
        COORD_INT(b) = FIX_INT(pos_y) + 1;
        if (BLOCKED(a.fixed, b.fixed, 3))
            return 1;
    }
    if ((FIX_FRAC(pos_x)) == 0 && (FIX_FRAC(pos_y)) == 0) {
        COORD_FRAC(a) = 0;
        COORD_INT(a)  = FIX_INT(pos_x) - 1;
        COORD_FRAC(b) = 0;
        COORD_INT(b)  = FIX_INT(pos_y) - 1;
        if (BLOCKED(a.fixed | COORD_HALF, b.fixed | COORD_HALF, 0))
            return 1;
    }
    dist = Area_HeightRead(pos_x, pos_y) - probe_range;
    dist = ABS(dist);
    if (dist < 193) {
        saved                         = COORD_INT(SELF(Actor)->pos.z);
        COORD_INT(SELF(Actor)->pos.z) = (u16)probe_range;
        found                         = ~Actor_FindInRange(pos_x, pos_y, 1) != 0;
        COORD_INT(SELF(Actor)->pos.z) = saved;
        return found;
    }
    return 1;
}
