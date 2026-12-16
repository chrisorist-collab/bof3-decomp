/* The area cell get, upload, bundle objects and primitive slots. */
#include "engine/slus/slus.h"

#define AREA_BUNDLE_RECORD_WORDS 3

/* Maps panel coordinates px/py into the map bundle (x = g_AreaTileOriginX + px/2 + py, y = g_AreaTileOriginY + px/2 - py) and, strictly inside the bundle's size, reads the 16-bit cell and reports a non-zero one through out, else zeroes out. */
/* func_801541C0 */
MATCH void Area_CellGet(s32 px, s32 py, AreaCell* out) {
    AreaMapBundle* bundle;
    s32            width;
    s32            x;
    s32            y;
    u16            tile;

    x = g_AreaMap.tile_origin_x + (px + 1) / 2 + py;
    y = g_AreaMap.tile_origin_y + px / 2 - py;

    if (x > 0) {
        bundle = AREA_MAP_BUNDLE;
        width  = bundle->width;
        if (x < width - 1) {
            if (y > 0) {
                if (y < g_AreaMapBundle.height - 1) {
                    tile = *(AREA_MAP_GRID + x + y * width);
                    if (tile != 0) {
                        out->tile_x = x;
                        out->tile_y = y;
                        return;
                    }
                }
            }
        }
    }
    out->tile_x = 0;
    out->tile_y = 0;
}

/* Resolves the bundle cell at (column, row) and uploads its word list plus the pad2 and pad1 linked rows to the g_AreaCellPrims row context for display buffer slot. */
/* func_80154294 */
MATCH s32 Area_CellUpload(s32 column, s32 row, POLY_FT4* context, s32 slot) {
    u32* entry;
    s32  tile_word;
    s32  flags;
    s32  cell;
    s32  size;
    u16  id;

    cell = AREA_MAP_GRID_ROW(row)[column];
    if (cell == 0) {
        return 0;
    }
    entry     = &AREA_MAP_TILES[cell];
    tile_word = *entry;
    flags     = ((tile_word & 0x40000000) >> 15) | (tile_word & 0x4000);
    Area_ApplyTileToQuad(tile_word, &context[slot], 1);
    entry++;
    id = context[1].pad2;
    if (id != 0) {
        s32 next_word;

        tile_word = *entry;
        Area_ApplyTileToQuad(tile_word, &g_AreaCellPrims[id][slot], 1);
        next_word = *entry;
        flags |= (next_word & 0x40000000) >> 18;
        entry++;
    }
    size = context[1].pad1;
    if (size != 0) {
        tile_word = *entry;
        if (tile_word != 0) {
            s32 next_word;

            Area_ApplyTileToQuad(tile_word, &g_AreaCellPrims[size][slot], 1);
            next_word = *entry;
            flags |= (next_word & 0x40000000) >> 17;
        } else {
            Area_CellFreePrimSlot(size);
            context[1].pad1 = 0;
        }
    }
    return flags;
}

typedef union AreaBundleRecord {
    u32 words[AREA_BUNDLE_RECORD_WORDS];

    struct {
        u16 tag;
        u16 count;
        u8  col;
        u8  row;
        u8  flags;
        u8  kind;
        u32 payload;
    } fields;
} AreaBundleRecord;

/* Walks the bundle record list g_AreaMapBundle.object_list_28: a header of 0x8001 marks a palette entry whose low flag bit is cleared, and its twelve-byte entries each write their payload word into the map row that the halfword table and the entry's row and bits 14-19 select. */
/* func_80154438 */
MATCH void Area_BundleApplyObjects(void) {
    /* FAKE: unused frame, 16 bytes. */
    FAKE_STACK_PADS(u8, 16);
    u32* record;
    u32* entry;
    s32  entry_index;
    s32  row_product;
    s32  lookup_product;
    u32  header;
    u32  clean_header;
    u32  value;
    u32  payload;
    u32  table_offset;
    u32  row_offset;
    u32  sum;
    u32  shifted;
    u32  half;
    u32  base_offset;
    u16* lookup;
    u32* destination;
    u16  table;
    u16  map_value;
    u8   width;
    u8   stride;
    u32  entry_row;

    record = AREA_MAP_SECTION(g_AreaMapBundle.object_list_28);
    if (*record != 0) {
        do {
            header = *record;
            if ((header & HALF_MASK) == 0x8001) {
                clean_header = header & ~1u;
                *record      = clean_header;
                if (((AreaBundleRecord*)record)->fields.kind < 2) {
                    entry_index = 0;
                    if ((s32)(clean_header >> 16) > 0) {
                        do {
                            entry          = record + entry_index;
                            value          = entry[1];
                            entry_row      = ((AreaBundleRecord*)entry)->fields.row;
                            table          = (&AREA_MAP_BUNDLE->grid_offset)[0];
                            width          = (&AREA_MAP_BUNDLE->width)[0];
                            stride         = (&AREA_MAP_BUNDLE->height)[0];
                            row_product    = width * stride;
                            lookup_product = (value & BYTE_MASK) * width;
                            table_offset   = table << 2;
                            row_offset     = entry_row << 1;
                            sum            = table_offset + row_offset;
                            shifted        = (value >> 14) & 0x3C;
                            half           = (row_product + 1) >> 1;
                            base_offset    = MAP_BUNDLE_BASE + (half << 2);
                            lookup         = MEM_PTR(u16, (lookup_product << 1) + sum + MAP_BUNDLE_BASE);
                            map_value      = *lookup;
                            destination    = MEM_PTR(u32, table_offset + base_offset + (map_value << 2) + shifted);
                            payload        = entry[2];
                            *destination   = payload;
                        } while ((entry_index += 3) < ((AreaBundleRecord*)record)->fields.count);
                    }
                }
            }
            /* FAKE: the empty loops lift the record pointer over the entry pointer in the allocator; pure C best 6 rows. */
            do {
                do {
                    do {
                        do {
                            record += ((AreaBundleRecord*)record)->fields.count + 1;
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
        } while (*record != 0);
    }
}

/* Pops the primitive-ring slot at the free ring index g_AreaCellPrimFreeIndex and advances it, returning 0 when the ring is empty. */
/* func_8015456C */
MATCH s32 Area_CellAllocPrimSlot(void) {
    u16 index;
    u16 prim_slot;

    index = g_AreaCellPrimFreeIndex;
    if ((index & HALF_MASK) == 0) {
        return 0;
    }
    prim_slot               = g_AreaCellPrimFreeSlots[index];
    g_AreaCellPrimFreeIndex = (index + 1) & (DECOMP_WS_CELL_CAPACITY - 1);
    return prim_slot;
}

/* Releases the cell's low-12-bit prim_slot, then the nonzero pad1 and pad2 link slots of its g_AreaCellPrims slot. */
/* func_801545B4 */
MATCH void Area_CellReleasePrims(AreaCell* entry) {
    u16 id;
    u16 linked_id;

    id = entry->prim_slot & AREA_CELL_PRIM_MASK;
    if (id != 0) {
        Area_CellFreePrimSlot(id);
        entry->prim_slot = 0;
        linked_id        = g_AreaCellPrims[id][1].pad1;
        if (linked_id != 0) {
            Area_CellFreePrimSlot(linked_id);
            g_AreaCellPrims[id][1].pad1 = 0;
        }
        linked_id = g_AreaCellPrims[id][1].pad2;
        if (linked_id != 0) {
            Area_CellFreePrimSlot(linked_id);
            g_AreaCellPrims[id][1].pad2 = 0;
        }
    }
}

/* Pushes a primitive-ring slot back onto the free ring at index (g_AreaCellPrimFreeIndex - 1) & 0x3FF. */
/* func_80154664 */
MATCH void Area_CellFreePrimSlot(u16 prim_slot) {
    u16 index;

    index                          = (g_AreaCellPrimFreeIndex - 1) & (DECOMP_WS_CELL_CAPACITY - 1);
    g_AreaCellPrimFreeIndex        = index;
    g_AreaCellPrimFreeSlots[index] = prim_slot;
}

/* Walks the 0x38 x 0x1C cell grid, advancing the row and column cursors from g_AreaGridRowCursor/g_AreaGridColCursor with wraparound at 0x37/0x1B and passing each rotated cell of g_AreaCells to func_801541C0. */
/* func_80154698 */
MATCH void Area_CellRefreshGrid(void) {
    s32 row;
    s32 col;
    s32 grid_row;
    s32 rotated_column;

    grid_row = g_AreaMap.grid_row;
    for (row = 0; row < AREA_CELL_GRID_ROWS; row++) {
        grid_row = (grid_row == AREA_CELL_GRID_ROWS - 1) ? 0 : grid_row + 1;
        for (col = 0, rotated_column = g_AreaMap.grid_column; col < AREA_CELL_GRID_COLS; col++) {
            rotated_column = (rotated_column == AREA_CELL_GRID_COLS - 1) ? 0 : rotated_column + 1;
            Area_CellGet(row, col, &g_AreaCells[grid_row][rotated_column]);
        }
    }
    Area_CellIndex();
}
