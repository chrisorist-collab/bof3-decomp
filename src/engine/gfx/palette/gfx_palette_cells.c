/* The palette cells and animation: search, upload, start, step and copy. */
#include "engine/game/00/game_00.h"

static void GFX_PaletteCopyAnimationColors(GraphicsPaletteAnimation* slot);

u32 D_80195818 = 0;

/* func_801968BC */
MATCH u8 GFX_PaletteFindFreeCell(u8 mode) {
    u8  row;
    u8* map;
    u8  column;
    u8  end;
    s32 last;

    for (row = 0; row < PALETTE_MAP_ROWS; row++) {
        for (column = 0; column < PALETTE_MAP_COLUMNS; column++) {
            map = g_PaletteCells[row];
            if (map[column] == 0xFFu) {
                g_ScratchPad.cells.bytes[0] = row;
                g_ScratchPad.cells.bytes[1] = column;
                switch (mode) {
                    case PALETTE_TYPE_CELL:
                        return (column + row * 16u - 0x40u);
                    case PALETTE_TYPE_ROW:
                        if (column != 0u) {
                            break;
                        }
                        end  = column;
                        last = 0x0F;
                        while (end <= last) {
                            if (map[end] != 0xFFu) {
                                break;
                            }
                            end++;
                        }
                        if (end == 0x10u) {
                            return (row + (column >> 4) + 0x1Cu);
                        }
                        break;
                    case PALETTE_TYPE_CELLS_2:
                        if ((column & 0x1u) != 0u) {
                            break;
                        }
                        end = column;
                        while (end <= column + 1) {
                            if (map[end] != 0xFFu) {
                                break;
                            }
                            end++;
                        }
                        if (end == column + 2) {
                            return (row * 8u + (column >> 1) - 0x20u);
                        }
                        break;
                    case PALETTE_TYPE_CELLS_4:
                        if ((column & 0x3u) != 0u) {
                            break;
                        }
                        end = column;
                        while (end <= column + 3) {
                            if (map[end] != 0xFFu) {
                                break;
                            }
                            end++;
                        }
                        if (end == column + 4) {
                            return (row * 4u + (column >> 2) + 0x70u);
                        }
                        break;
                    case PALETTE_TYPE_CELLS_8:
                        if ((column & 0x7u) != 0u) {
                            break;
                        }
                        end = column;
                        while (end <= column + 7) {
                            if (map[end] != 0xFFu) {
                                break;
                            }
                            end++;
                        }
                        if (end == column + 8) {
                            return (row * 2u + (column >> 3) + 0x38u);
                        }
                        break;
                    default:
                        break;
                }
            }
        }
    }
    return 0xFFu;
}

/* func_80196B20 */
MATCH u8 GFX_PaletteFindCell(u8 value) {
    u8        row;
    u8        column;
    const u8* entry;

    for (row = 0u; row < 4u; row++) {
        column = 0u;
        entry  = g_PaletteCells[row];
        do {
            if (entry[column] == value) {
                g_ScratchPad.cells.bytes[0] = row;
                g_ScratchPad.cells.bytes[1] = column;
                return value;
            }
            column++;
        } while (column < 16u);
    }
    return 0xFFu;
}

/* func_80196B9C */
MATCH void GFX_PaletteUploadRows(void) {
    Actor* work;
    u32    table_index;
    /* FAKE: retail keeps the dividend in v1. */
    FAKE_REG(u32, value, "v1");
    /* FAKE: retail keeps the divisor in v0. */
    FAKE_REG(u32, divisor, "v0");
    /* FAKE: retail keeps the quotient in a3. */
    FAKE_REG(u32, quotient, "a3");
    u32           remainder;
    u32           flags;
    u32           stride;
    u32           start;
    u32           cell_base;
    Actor*        loop_work;
    u32           product;
    volatile u16* colors;
    u32           color_index;

    work        = SELF(Actor);
    table_index = work->palette_8bit;
    value       = work->clut_select;
    divisor     = s_PaletteFadeRowDivisors[table_index];
    quotient    = value / divisor;
    remainder   = value % divisor;
    flags       = work->active_flags;
    stride      = s_PaletteFadeStrides[table_index];
    product     = stride * remainder;
    if ((flags & 0x4u) != 0u) {
        start = quotient + 0x10u;
    } else {
        start = quotient;
    }
    color_index = 1u;
    if (color_index < (s_PaletteFadeColorCounts[table_index] << 4)) {
        colors    = g_GraphicsPaletteDest + (start & BYTE_MASK) * 256u;
        cell_base = product & BYTE_MASK;
        loop_work = work;
        do {
            colors[cell_base + color_index] |= PSX_COLOR_STP_BIT;
            color_index++;
        } while (color_index < (s_PaletteFadeColorCounts[loop_work->palette_8bit] << 4));
    }
    g_GfxPalettePending = 1u;
}

/* func_80196C8C */
MATCH void GFX_PaletteUpdateAnimations(void) {
    u8 palette_slot;

    for (palette_slot = 0u; palette_slot < PALETTE_ANIMATION_COUNT; palette_slot++) {
        if ((g_PaletteAnimations[palette_slot].flags & 0x1u) != 0u) {
            GFX_PaletteStepAnimation(palette_slot);
        }
    }
}

/* func_80196CF0 */
MATCH u8 GFX_PaletteStartAnimation(u8* owner, u8* source_table) {
    u8 palette_slot;

    for (palette_slot = 0u; palette_slot < PALETTE_ANIMATION_COUNT; palette_slot++) {
        if ((g_PaletteAnimations[palette_slot].flags & 0x1u) == 0u) {
            g_PaletteAnimations[palette_slot].flags              = 1u;
            g_PaletteAnimations[palette_slot].owner              = owner;
            g_PaletteAnimations[palette_slot].source_table       = source_table;
            g_PaletteAnimations[palette_slot].last_script_record = 0xFFu;
            g_PaletteAnimations[palette_slot].clut_select        = ((Actor*)owner)->clut_select;
            return palette_slot;
        }
    }
    return 0xFFu;
}

/* func_80196D84 */
MATCH void GFX_PaletteStepAnimation(u8 palette_slot) {
    GraphicsPaletteAnimation* slot;
    PaletteAnimationStep*     entry;
    u8                        id;

    slot = &g_PaletteAnimations[palette_slot];
    id   = ((Actor*)slot->owner)->script_record;
    if (id != slot->last_script_record) {
        slot->current_entry      = ((PaletteAnimationStep**)slot->source_table)[id];
        slot->frames_left        = slot->current_entry->frames;
        slot->last_script_record = ((Actor*)slot->owner)->script_record;
    }
    if (slot->frames_left == 0) {
        PaletteAnimationStep* next;

        entry               = slot->current_entry;
        next                = entry + 1;
        slot->current_entry = next;
        if (entry[1].dest_column == GAME_NONE) {
            slot->current_entry = next - entry[1].src_column;
        }
        slot->frames_left = slot->current_entry->frames;
    }
    GFX_PaletteCopyAnimationColors(slot);
    slot->frames_left--;
}

/* func_80196E74 */
MATCH static void GFX_PaletteCopyAnimationColors(GraphicsPaletteAnimation* slot) {
    GraphicsPaletteAnimation* slot_copy;
    Actor*                    owner;
    PaletteAnimationStep*     entry;
    volatile u16*             base;
    u32                       index;
    u32                       stride;
    /* FAKE: retail keeps the dividend in v1. */
    FAKE_REG(u32, value, "v1");
    /* FAKE: retail keeps the divisor in v0. */
    FAKE_REG(u32, divisor, "v0");
    /* FAKE: retail keeps the quotient in t0. */
    FAKE_REG(u32, quotient, "t0");
    u32 remainder;
    u32 flags;
    u32 product;
    u32 dest;
    u32 start;
    u32 src;
    u32 i;

    slot_copy = slot;
    owner     = (Actor*)slot_copy->owner;
    index     = owner->palette_8bit;
    value     = slot_copy->clut_select;
    divisor   = s_PaletteSlotDivisors[index];
    quotient  = value / divisor;
    remainder = value % divisor;
    flags     = owner->active_flags;
    stride    = s_PaletteSlotStrides[index];
    product   = stride * remainder;
    entry     = slot_copy->current_entry;
    dest      = entry->dest_column + product;
    src       = entry->src_column + product;
    if ((flags & 0x4u) != 0u) {
        start = quotient + 0x10u;
    } else {
        start = quotient;
    }
    i = 0u;
    if (entry->count != 0u) {
        base = g_GraphicsPaletteDest + ((start & BYTE_MASK) << 8);
        do {
            base[(dest & BYTE_MASK) + (i & BYTE_MASK)] = base[(src & BYTE_MASK) + (i & BYTE_MASK)];
            i++;
        } while ((i & BYTE_MASK) < slot_copy->current_entry->count);
    }
    g_GfxPalettePending = 1u;
}
