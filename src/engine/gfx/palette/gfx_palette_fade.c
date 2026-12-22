/* The palette fade slots: allocation, release and the cell marking. */
#include "engine/game/00/game_00.h"

u32 D_80195800 = 30;

/* func_8019651C */
MATCH s32 GFX_PaletteAllocFade(void* owner, s32 red, s32 green, s32 blue, s32 fade_flags) {
    s32 slot;
    s32 fade_index;
    s32 slot_flags;
    s32 flagged;
    u8  saved_byte;
    u8  palette_type;

    slot_flags = fade_flags * 2 + 0x41;
    flagged    = slot_flags | 0x80;

    for (slot = 0; slot < PALETTE_FADE_COUNT; slot++) {
        if ((g_PaletteFades[slot].flags & PALETTE_FADE_ACTIVE) == 0) {
            g_PaletteFades[slot].flags = slot_flags;
            if ((PALETTE_OWNER(owner)->palette_type == PALETTE_TYPE_CELL) &&
                ((PALETTE_OWNER(owner)->flags & 0x4) == 0)) {
                g_PaletteFades[slot].flags = flagged;
            }
            fade_index                       = slot & BYTE_MASK;
            g_PaletteFades[slot].cell_index  = GFX_PaletteMarkCells(PALETTE_OWNER(owner)->palette_type, fade_index, 1);
            saved_byte                       = PALETTE_OWNER(owner)->saved_byte;
            g_PaletteFades[slot].saved_byte  = saved_byte;
            palette_type                     = PALETTE_OWNER(owner)->palette_type;
            g_PaletteFades[slot].target      = owner;
            g_PaletteFades[slot].offset.r    = red;
            g_PaletteFades[slot].offset.g    = green;
            g_PaletteFades[slot].offset.b    = blue;
            g_PaletteFades[slot].table_index = palette_type;
            return fade_index;
        }
    }
    return 0xFF;
}

/* func_80196670 */
MATCH void GFX_PaletteFreeFade(u8 index) {
    PaletteOwner* target;
    u8            saved;

    Seam_GuardIndexVoid(index, PALETTE_FADE_COUNT);
    if ((g_PaletteFades[index].flags & PALETTE_FADE_ACTIVE) == 0u) {
        return;
    }
    if ((g_PaletteFades[index].flags & 0x80u) != 0u) {
        g_PaletteFades[index].target->flags &= 0xFBu;
    }
    target                      = g_PaletteFades[index].target;
    saved                       = g_PaletteFades[index].saved_byte;
    g_PaletteFades[index].flags = 0u;
    target->saved_byte          = saved;
    GFX_PaletteMarkCells(g_PaletteFades[index].table_index, index, 0u);
}

/* func_80196718 */
MATCH void GFX_PaletteFreeFadeTarget(void* owner) {
    s32 index;

    index = 0;
    do {
        if (g_PaletteFades[index].target == owner) {
            GFX_PaletteFreeFade(index);
        }
        index += 1;
    } while (index < PALETTE_FADE_COUNT);
}

/* func_80196784 */
MATCH u8 GFX_PaletteMarkCells(u8 mode, u8 value, u8 search) {
    u8 result;
    u8 row;
    u8 column;

    if (search != 0) {
        result = GFX_PaletteFindFreeCell(mode);
    } else {
        result = GFX_PaletteFindCell(value);
        value  = 0xFF;
    }

    PORT(if (result == 0xFFu) { return result; })

    row    = g_ScratchPad.cells.bytes[0];
    column = g_ScratchPad.cells.bytes[1];
    switch (mode) {
        case PALETTE_TYPE_ROW:
            g_PaletteCells[row][column + 15] = value;
            g_PaletteCells[row][column + 14] = value;
            g_PaletteCells[row][column + 13] = value;
            g_PaletteCells[row][column + 12] = value;
            g_PaletteCells[row][column + 11] = value;
            g_PaletteCells[row][column + 10] = value;
            g_PaletteCells[row][column + 9]  = value;
            g_PaletteCells[row][column + 8]  = value;
            /* fallthrough */
        case PALETTE_TYPE_CELLS_8:
            g_PaletteCells[row][column + 7] = value;
            g_PaletteCells[row][column + 6] = value;
            g_PaletteCells[row][column + 5] = value;
            g_PaletteCells[row][column + 4] = value;
            /* fallthrough */
        case PALETTE_TYPE_CELLS_4:
            g_PaletteCells[row][column + 3] = value;
            g_PaletteCells[row][column + 2] = value;
            /* fallthrough */
        case PALETTE_TYPE_CELLS_2:
            g_PaletteCells[row][column + 1] = value;
            /* fallthrough */
        case PALETTE_TYPE_CELL:
            g_PaletteCells[row][column] = value;
            break;
        default:
            break;
    }
    return result;
}
