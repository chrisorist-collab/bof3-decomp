/* The area cell palette, tile to quad, quad find, add and tint. */
#include "engine/slus/slus.h"
#include "platform/platform.h"
#include "hooks/runtime.h"
#include "hooks/viewport.h"
#include "hooks/online.h"

/* Maps a map cell (x, y) through the rotated isometric cell grid into (row, col), returning early if out of bounds. */
#define AREA_CELL_GRID_COORDS(x, y, x_origin, dx, dy, row, col, next, one, ret_stmt) \
    (dx)  = (x) - (x_origin);                                                        \
    (dy)  = (y) - g_AreaMap.tile_origin_y;                                           \
    (row) = (dx) + (dy);                                                             \
    if ((u32)(row) >= AREA_CELL_GRID_ROWS) {                                         \
        ret_stmt;                                                                    \
    }                                                                                \
    (next) = (row) + 1;                                                              \
    (row)  = g_AreaMap.grid_row + (next);                                            \
    (row)  = ((row) >= AREA_CELL_GRID_ROWS) ? ((row) - AREA_CELL_GRID_ROWS) : (row); \
    (col)  = (dx) - (dy);                                                            \
    (one)  = 1;                                                                      \
    if ((u32)(col) >= AREA_CELL_GRID_ROWS) {                                         \
        ret_stmt;                                                                    \
    }                                                                                \
    (col) = g_AreaMap.grid_column + ((col) / 2 + (one));                             \
    (col) = ((col) >= AREA_CELL_GRID_COLS) ? ((col) - AREA_CELL_GRID_COLS) : (col)

/* Walks a map cell's quad commands, switching 0x23 commands to 0x24 and toggling bit 0 on matching palette objects. */
#define AREA_CELL_TOGGLE_PALETTE(x, y, expected_val, new_val_expr)                                                 \
    dx      = (x) - g_AreaMap.tile_origin_x;                                                                       \
    dy      = (y) - g_AreaMap.tile_origin_y;                                                                       \
    changed = 0;                                                                                                   \
    row     = dx + dy;                                                                                             \
    if ((u32)row >= AREA_CELL_GRID_ROWS) {                                                                         \
        return 0;                                                                                                  \
    }                                                                                                              \
    next = row + 1;                                                                                                \
    row  = g_AreaMap.grid_row + next;                                                                              \
    row  = (row >= AREA_CELL_GRID_ROWS) ? (row - AREA_CELL_GRID_ROWS) : row;                                       \
    col  = dx - dy;                                                                                                \
    one  = 1;                                                                                                      \
    if ((u32)col >= AREA_CELL_GRID_ROWS) {                                                                         \
        return 0;                                                                                                  \
    }                                                                                                              \
    col  = g_AreaMap.grid_column + (col / 2 + one);                                                                \
    col  = (col >= AREA_CELL_GRID_COLS) ? (col - AREA_CELL_GRID_COLS) : col;                                       \
    cell = g_AreaCellGrid[row][col];                                                                               \
    if (cell == 0) {                                                                                               \
        return 0;                                                                                                  \
    }                                                                                                              \
    map   = AREA_MAP_BYTES;                                                                                        \
    entry = (u8*)(g_AreaMapBundle.cell_record_offset * 4 + (uptr)(map + cell * 4));                                \
    end   = entry + (*(u16*)(entry - 2) * 4 - 4);                                                                  \
    if (entry != end) {                                                                                            \
        do {                                                                                                       \
            word = *(s32*)entry;                                                                                   \
            if ((word & 0xFF000000) == 0x23000000) {                                                               \
                command      = (word & 0xFFFFFF) | 0x24000000;                                                     \
                *(s32*)entry = command;                                                                            \
                object =                                                                                           \
                    (s32*)((*MEM_PTR(u16, MAP_BUNDLE_BASE + DECOMP_OFFSETOF(AreaMapBundle, object_list_28)) * 4) + \
                           AREA_MAP_BYTES + (command & HALF_MASK) * 4);                                            \
                value = *object;                                                                                   \
                if ((value & 0xF001) == (expected_val)) {                                                          \
                    *object = (new_val_expr);                                                                      \
                    changed = 1;                                                                                   \
                }                                                                                                  \
            }                                                                                                      \
            entry += entry[2] * 4;                                                                                 \
        } while (entry != end);                                                                                    \
    }                                                                                                              \
    return changed

/* Probes the bundle cell grid. */
/* func_8015507C */
MATCH s32 Area_CellSetPalette(s32 x, s32 y) {
    s16  dx;
    s16  dy;
    s32  row;
    s32  col;
    s32  one;
    s32  next;
    u16  cell;
    u8*  map;
    u8*  entry;
    u8*  end;
    s32  word;
    s32  command;
    s32  value;
    s32  changed;
    s32* object;

    AREA_CELL_TOGGLE_PALETTE(x, y, 0x8000, value | 0x1);
}

/* Probes the bundle cell grid. */
/* func_80155218 */
MATCH u8 Area_CellClearPalette(s32 x, s32 y) {
    u8*  map;
    u8*  entry;
    u8*  end;
    s16  dx;
    s16  dy;
    s32  row;
    s32  col;
    s32  next;
    s32  one;
    s32  word;
    s32  command;
    s32  value;
    s32  changed;
    s32* object;
    u16  cell;

    AREA_CELL_TOGGLE_PALETTE(x, y, 0x8001, value & (~1));
}

/* Clears the cell byte in the map's byte-code table, maps the cell through the grid table g_AreaCellGrid, then walks the cell's primitive list and rewrites the render code of every quad command to 0x30. */
/* func_801553B8 */
MATCH void Area_CellClear(s32 x, s32 y) {
    AreaMapBundle* map;
    u8*            prim;
    u8*            end;
    s16            dx;
    s16            dy;
    s32            row;
    s32            col;
    s32            next;
    s32            one;
    u16            cell;

    map                                             = AREA_MAP_BUNDLE;
    (g_AreaCellCodes + (s16)y * map->width)[(s16)x] = 0;
    dx                                              = (x - ((u16)g_AreaMap.tile_origin_x - 1));
    dy                                              = (y - g_AreaMap.tile_origin_y);
    row                                             = dx + dy;
    if ((u32)row >= AREA_CELL_GRID_ROWS)
        return;
    next = row + 1;
    row  = g_AreaMap.grid_row + next;
    row  = (row >= AREA_CELL_GRID_ROWS) ? (row - AREA_CELL_GRID_ROWS) : row;
    col  = dx - dy;
    if ((u32)col >= AREA_CELL_GRID_ROWS)
        return;
    one  = 1;
    col  = g_AreaMap.grid_column + (col / 2 + one);
    col  = (col >= AREA_CELL_GRID_COLS) ? (col - AREA_CELL_GRID_COLS) : col;
    cell = g_AreaCellGrid[row][col];
    if (cell != 0) {
        prim = (u8*)(g_AreaMapBundle.cell_record_offset * 4 + (sptr)((u8*)map + cell * 4));
        end  = prim + (*(u16*)(prim - 2) * 4 - 4);
        while (prim != end) {
            if ((*(u32*)prim & 0xFF000000) == 0x03000000 || (*(u32*)prim & 0xFF000000) == 0x09000000 ||
                (*(u32*)prim & 0xFF000000) == 0x27000000) {
                *(u32*)prim = (*(u32*)prim & 0xFFFFFF) | 0x30000000;
            }
            prim += *(u8*)(prim + 2) * 4;
        }
    }
}

/* Retail keeps four of them eight bytes apart at sp+0x18, one cell above the array it declares. */
typedef union AreaTileCorner {
    s32 word;

    struct {
        u16 u;
        u16 v;
    } at;

    RECT rect;
} AreaTileCorner;

/* Each tile table entry is one word: u in its signed top byte, then v, then the width and height (table A) or the far corner (table B). */

/* func_80155560 */
MATCH void Area_ApplyTileToQuad(u32 part_word, POLY_FT4* prim, s32 mode) {
    AreaTileCorner uv[AREA_TILE_CORNER_SLOTS];
    s32*           rect;
    AreaMapBundle* bundle;
    POLY_FT4*      poly;
    s32            flag;
    s32            sel;
    s32            pal;
    s32            clut;
    s32            tpage;
    s32            swap;
    s32            i;
    s32            u;
    s32            v;
    s32            lum;

    flag = !((s32)part_word >> 31);
    sel  = ((s32)part_word >> 28) & 3;
    if (part_word & 0xF00) {
        if (part_word & 0x800) {
            bundle     = AREA_MAP_BUNDLE;
            rect       = (s32*)(bundle->tile_offsets[sel].quad_uvs * 4 + ((part_word & 0x7FF) * 8 + (uptr)bundle));
            uv[1].at.u = *rect >> 24;
            uv[1].at.v = (*rect >> 16) & BYTE_MASK;
            uv[2].at.u = (*rect >> 8) & BYTE_MASK;
            uv[2].at.v = *rect & BYTE_MASK;
            rect++;
            uv[3].at.u = *rect >> 24;
            uv[3].at.v = (*rect >> 16) & BYTE_MASK;
            uv[4].at.u = (*rect >> 8) & BYTE_MASK;
            uv[4].at.v = *rect & BYTE_MASK;
        } else {
            bundle     = AREA_MAP_BUNDLE;
            rect       = (s32*)(bundle->tile_offsets[sel].rect_uvs * 4 + ((part_word & BYTE_MASK) * 4 + (uptr)bundle));
            uv[1].at.u = uv[3].at.u = ((AreaTileRect*)rect)->raw >> 24;
            uv[1].at.v = uv[2].at.v = (((AreaTileRect*)rect)->raw >> 16) & BYTE_MASK;
            uv[2].at.u = uv[4].at.u = uv[1].at.u + ((((AreaTileRect*)rect)->raw >> 8) & BYTE_MASK);
            uv[3].at.v = uv[4].at.v = uv[1].at.v + (((AreaTileRect*)rect)->raw & BYTE_MASK);
        }
    } else {
        u          = (part_word & 0xF) << 4;
        v          = part_word & 0xF0;
        uv[1].at.u = uv[3].at.u = u;
        uv[1].at.v = uv[2].at.v = v;
        uv[2].at.u = uv[4].at.u = u | 0xF;
        uv[3].at.v = uv[4].at.v = v | 0xF;
    }
    if (part_word & 0x40000) {
        swap       = uv[1].word;
        uv[1].word = uv[3].word;
        uv[3].word = uv[4].word;
        uv[4].word = uv[2].word;
        uv[2].word = swap;
    }
    if (part_word & 0x10000) {
        swap       = uv[1].word;
        uv[1].word = uv[2].word;
        uv[2].word = swap;
        swap       = uv[3].word;
        uv[3].word = uv[4].word;
        uv[4].word = swap;
    }
    if (part_word & 0x20000) {
        swap       = uv[1].word;
        uv[1].word = uv[3].word;
        uv[3].word = swap;
        swap       = uv[2].word;
        uv[2].word = uv[4].word;
        uv[4].word = swap;
    }
    pal  = ((s32)part_word >> 24) & 0xF;
    clut = (pal * flag + 0x1E3) << 6;
    lum  = ((s32)part_word >> 16) & 0xF8;
    if (!flag) {
        clut |= pal;
    }
    tpage = getTPage(flag, (s32)part_word >> 12, (sel << 7) + AREA_TPAGE_X, AREA_TPAGE_Y);
    for (i = 0; i < mode; i++) {
        poly = &prim[i];
        SetSemiTrans(poly, ((s32)part_word >> 15) & 1);
        poly->r0 = poly->g0 = poly->b0 = lum;
        poly->clut                     = clut;
        poly->tpage                    = tpage;
        setUV4(poly, uv[1].at.u, uv[1].at.v, uv[2].at.u, uv[2].at.v, uv[3].at.u, uv[3].at.v, uv[4].at.u, uv[4].at.v);
    }
}

/* Probes the bundle cell grid. */

/* func_801558F0 */
MATCH s32 Area_CellGetId(s32 x, s32 y) {
    s32 dx;
    s32 dy;
    s32 row;
    s32 col;
    s32 one; /* FAKE: the addend must live in its own local; inlining the 1 measures 97.87. */
    s32 next;

    AREA_CELL_GRID_COORDS(x, y, g_AreaMap.tile_origin_x, dx, dy, row, col, next, one, return 0);
    return g_AreaCells[row][col].prim_slot & AREA_CELL_PRIM_MASK;
}

/* Maps the screen cell (column, row) through the cell lookup and returns the pool record for the current display buffer (g_GfxBufferIndex). */
/* func_801559AC */
MATCH POLY_FT4* Area_CellFindQuad(s32 column, s32 row) {
    POLY_FT4* prim;
    s32       index;

    index = Area_CellGetId(column, row);
    if (index == 0) {
        prim = 0;
    } else {
        prim = &g_AreaCellPrims[index][g_GfxBufferIndex];
    }
    return prim;
}

/* Claims a packet slot for the map cell at the packed (x, y) position: an in-range slot under the buffer's packet limit takes a 0x30-byte record whose tag address becomes the cursor. */
/* func_80155A08 */
MATCH void Area_CellAddPrim(s32 x, s32 y, s32 depth, s32 size) {
    u8* cursor;
    u8* next;
    u8* packet;
    u8* limit;
    s32 index;
    s32 value;
    s32 cell;
    s32 seed;
    s32 count;
    s32 addend;

    index = FIX_INT(x) - g_AreaMap.tile_origin_x;
    value = FIX_INT(y) - g_AreaMap.tile_origin_y;
    if (x & HALF_MASK) {
        value += 1;
    }
    /* FAKE: keeps index in its own pseudo so the sum lands in a fresh register; pure C best 93.33. */
    FAKE(index++; index--);
    cell = index;
    cell += value;
    seed = (s8)depth;
    if (y & HALF_MASK) {
        addend = seed + 1;
        count  = cell + addend;
    } else {
        count = cell + seed;
    }
    if ((u32)count < AREA_CELL_GRID_ROWS) {
        cursor = g_GfxPrimCursor;
        limit  = MEM_PTR(u8, g_GfxBufferIndex * 0x9000 + PRIM_ARENA_BASE);
        next   = cursor + (size & BYTE_MASK);
        if (next < limit) {
            packet = (u8*)g_AreaCellPacketLists[count][g_GfxBufferIndex + 4].tail;
            setaddr(packet, cursor);
            g_GfxPrimCursor                                         = next;
            g_AreaCellPacketLists[count][g_GfxBufferIndex + 4].tail = (P_TAG*)cursor;
        }
    }
}

/* Unless bit 0 of g_ScenarioState.flags_01 is set, re-tints the palette working copy via Area_PaletteApplyTint (row seeds 0xFFFF and 0xFFF, the cue in delta as the red/green/blue delta) and walks the palette record list g_AreaMapBundle.record_list_offset through Area_PaletteCycle, which marks the palette dirty. */
/* func_80155AF8 */
MATCH void Area_PaletteUpdateTint(s32 delta) {
    if ((g_ScenarioState.flags_01 & 0x1) == 0) {
        Area_PaletteApplyTint(0xFFFF, 0xFFF, delta, delta, delta);
        Area_PaletteCycle();
    }
}

/* Rotates the row/column cursors, walks a segment of the g_AreaCellGrid cell table and dispatches every populated cell's record list through the g_AreaCellDrawHandlers callbacks. */
/* func_80155B40 */
MATCH void Area_CellDrawLayer(s32 layer) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    u32*   packet;
    P_TAG* entry;
    s32    col;
    /* FAKE: Retail keeps the column offset in s6 across the callback calls. */
    FAKE_REG(s32, col_offset, "s6");
    u16* row_base;
    u8*  base;
    u8*  record;
    u8*  end;
    s32  next;
    s32  row;
    s32  index;
    s32  cell;
    s32  cell_x;
    s32  cell_y;
    u32  header;

    entry = g_AreaCellPacketLists[layer][g_GfxBufferIndex].head;
    if (entry != NULL) {
        packet = (u32*)g_GfxFieldSceneOTHead;
        setaddr(packet, entry);
        g_GfxFieldSceneOTHead = (uptr)g_AreaCellPacketLists[layer][g_GfxBufferIndex].tail;
    }

    next = layer + 1;
    row  = g_AreaMap.grid_row + next;
    row  = (row >= AREA_CELL_GRID_ROWS) ? (row - AREA_CELL_GRID_ROWS) : row;

    col_offset = DECOMP_WS_RING_INSET(g_AreaRingInset);
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        col_offset = (col_offset < 2) ? 0 : col_offset - 2;
    }

    col = row ^ 0x1;
    col &= 1;
    col += g_AreaMap.grid_column + col_offset;
    col = (col >= AREA_CELL_GRID_COLS) ? (col - AREA_CELL_GRID_COLS) : col;

    index = 0;
    if ((AREA_CELL_GRID_COLS - col_offset * 2) > 0) {
        base     = (u8*)&g_AreaCellGrid;
        row_base = (u16*)(base + row * AREA_CELL_GRID_COLS * 2);
        do {
            col  = (col == AREA_CELL_GRID_COLS - 1) ? 0 : col + 1;
            cell = row_base[col];
            if (cell != 0) {
                record = AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4 + cell * 4;
                header = *(u32*)(record - 4);
                end    = record + ((header >> 16) * 4 - 4);
                cell_x = (header >> 8) & BYTE_MASK;
                cell_y = header & BYTE_MASK;
                while (record != end) {
                    HOOK_BEGIN_FIELD_MODEL(record);
                    DECOMP_WS_DRAW_RECORD(record, cell_x, cell_y, index, col_offset);
                    HOOK_END_FIELD_DRAW();
                    record += record[2] * 4;
                }
            }
            index++;
        } while (index < (AREA_CELL_GRID_COLS - col_offset * 2));
    }
}

/* Chooses the draw mode for the current scene, appends a 12-byte primitive, then re-links the scene's cached packet into the ordering-table slot selected by g_AreaDrawMode when the scene entry is live. */
/* func_80155D88 */
MATCH void Area_SceneAddPrim(s32 scene) {
    uptr*    slot;
    OT_TYPE* packet;
    P_TAG*   entry;
    s32      mode;

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, AREA_TPAGE_X, AREA_TPAGE_Y);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, mode);
    entry = g_AreaCellPacketLists[scene][g_GfxBufferIndex + 2].head;
    if (entry != NULL) {
        slot   = (uptr*)&g_GfxOTHeads[g_AreaDrawMode];
        packet = (OT_TYPE*)*slot;
        setaddr(packet, entry);
        *slot = (uptr)g_AreaCellPacketLists[scene][g_GfxBufferIndex + 2].tail;
    }
}

/* Resolves a palette-tint request word (bits 8-15 the class, bit 0 the polarity): classes FA/FF compare the low byte with a reference byte, FC00 folds in the entry-0 UI state, FB00 tests g_AreaCameraAngle.vz against a 0x801-frame window at 0x200, and the low classes test a bit of the g_SaveData.scene_flag_rows row the class byte names. */
/* func_80155E7C */
MATCH s8 Area_TestCondition(s32 request) {
    s16 tag     = request;
    s32 shifted = request << 16;

    if ((tag & 0xFF00) == 0x4000) {
        return tag & 0x1;
    }
    if ((tag & 0xFF00) == 0xFF00) {
        return g_AreaSceneScriptActive ^ (tag & 0x1);
    }
    if ((tag & 0xFF00) == 0xFE00) {
        return ((request & BYTE_MASK) ^ g_AreaSceneMode) == 0;
    }
    if ((tag & 0xFF00) == 0xFD00) {
        return ((request & BYTE_MASK) ^ g_GameArea.cell_type) != 0;
    }
    if ((tag & 0xFF00) == 0xFC00) {
        return (tag & 0x1) ^ ((g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_CAMERA_LOOK) |
                              (g_SysThreads[0].tail.game_entry.state == GAME_MODE_SHOP));
    }
    if ((tag & 0xFF00) == 0xFB00) {
        s32 bit = request & 0x1;

        if (((g_AreaCamera.angle.vz - ANGLE_45) & ANGLE_MASK) < 0x801) {
            return bit ^ 0x1;
        }
        return bit;
    }
    if ((tag & 0xFF00) == 0xFA00) {
        return ((request & BYTE_MASK) ^ g_SceneRecord.sbyte) == 0;
    }
    if ((tag & 0xFF00) < 0x2000) {
        return SYS_TestFlag(g_SaveData.scene_flag_rows[shifted >> 24], request & BYTE_MASK);
    }
    if ((tag & 0xFF00) < 0x4000) {
        return SYS_TestFlag(g_SaveData.scene_flag_rows[(shifted >> 24) & 0x1F], request & BYTE_MASK) == 0;
    }
    return tag & 0x1;
}

/* Projects the anchor vertex of each five-record part in the list at parts and, when it lands on screen, builds a textured quadrangle from the part's four vertex offsets and packed colour word, appending it to the ordering-table bucket its flag bits select. */
/* func_80156000 */
MATCH void Area_DrawPartQuads(ScenePart* parts, s32 shift_x, s32 shift_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    ScenePart* p;
    POLY_FT4*  prim;
    s32        i;
    s32        n;
    u32        mask;
    u8         ot;

    AREA_CHECK_PARTS_ORIGIN(parts, shift_x, shift_y);
    for (n = 1; n != parts->head.count; n += 5) {
        setVector(&verts[0], shift_x + parts[n].vertex.x * 2, shift_y + parts[n].vertex.y * 2, parts[n].raw);
        gte_ldv0(&verts[0]);
        gte_rtps();
        p    = &parts[n];
        prim = GFX_CURSOR(POLY_FT4);
        gte_stsxy2(&prim->x0);
        if (DECOMP_WS_PART_VISIBLE_X(prim->x0, 0x63, 0x207U) && (u16)(prim->y0 + 0x95) < 0x1C1U) {
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            for (i = 1; i < 4; i++) {
                setVector(&verts[i], shift_x + p[i].vertex.x * 2, shift_y + p[i].vertex.y * 2, p[i].raw);
            }
            gte_ldv3c(&verts[1]);
#ifdef BOF3_GODOT_ONLINE
            if (!Online_BorrowedQuad(&parts[n + 4].raw, prim))
#endif
            Area_ApplyTileToQuad(parts[n + 4].raw, prim, 1);
            gte_rtpt();
            if (parts[n + 4].raw & 0x4000) {
                /* Per-arm: keeps the constant's load inside the loop. */
                mask = 0x40000000;
                ot   = GFX_LAYER_BATTLE_SCENE;
                if (parts[n + 4].raw & mask) {
                    ot = GFX_LAYER_BACKDROP;
                }
            } else {
                mask = 0x40000000;
                ot   = GFX_LAYER_FIELD_SCENE;
                if (!(parts[n + 4].raw & mask)) {
                    ot = g_AreaDrawMode;
                }
            }
            GFX_AddPrim(ot, sizeof(POLY_FT4));
            gte_stsxy3(&prim->x1, &prim->x2, &prim->x3);
        }
    }
}

/* Draws one textured quadrangle per five-word part in the list at parts: four vertices built from signed byte offsets around the projected origin, and a primitive code chosen from the part texture word. */
/* func_80156228 */
MATCH void Area_DrawQuad(ScenePart* parts, s32 origin_x, s32 origin_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    ScenePart* rec;
    POLY_FT4*  prim;
    s32        i;
    s32        n;

    AREA_CHECK_PARTS_ORIGIN(parts, origin_x, origin_y);
    n = 1;
    if (parts->head.count != 1) {
        do {
            rec = &parts[n];
            setVector(&verts[0], origin_x + rec[0].vertex.x * 2, origin_y + rec[0].vertex.y * 2, rec[0].raw);
            gte_ldv0(&verts[0]);
            gte_rtps();
            prim = GFX_CURSOR(POLY_FT4);
            gte_stsxy(&prim->x0);
            if (DECOMP_WS_PART_VISIBLE_X(prim->x0, 0x3B, 0x1B7) && ((u16)(prim->y0 + 0x95) < 0x1C1)) {
                SetPolyFT4(prim);
                SetShadeTex(prim, 0);
                for (i = 1; i < 4; i++) {
                    setVector(&verts[i], origin_x + rec[i].vertex.x * 2, origin_y + rec[i].vertex.y * 2, rec[i].raw);
                }
                gte_ldv3c(&verts[1]);
                Area_ApplyTileToQuad(rec[4].raw, prim, 1);
                gte_rtpt();
                GFX_AddPrim((rec[4].raw & 0x40000000) ? GFX_LAYER_BACKDROP : GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));
                gte_stsxy3(&prim->x1, &prim->x2, &prim->x3);
            }
            n += 5;
        } while (n != parts->head.count);
    }
}

/* Draws the shadowed sprite pairs of the field object at obj, positioned from the (x, y) map cell. */
/* func_8015642C */
MATCH void Area_DrawCellSpritePairs(u8* obj, s32 x, s32 y) {
    s32 depth;
    s32 flag;
    s32 order;
    s32 index;
    s32 tpage;
    /* FAKE: the reused colour byte goes to global allocation after this block-local byte takes v0. */
    FAKE_REG(u8, shade, "v1");
    s32       packet_size;
    u8        value;
    s32       part;
    s32       j;
    s32       z;
    s16*      screen;
    POLY_FT4* prim;
    /* FAKE: puts the packet step before the V steps and the top step in the branch slot. */
    FAKE_REG(POLY_FT4*, p, "s0");
    u8*        top;
    u8*        bottom;
    u8*        tops;
    s32        base;
    s32        corner_pair;
    s32        column_base;
    const u16* row_x;
    const u16* row_y;
    /* FAKE: keeps the scratchpad Y sample in t0 before the vector stores. */
    FAKE_REG(u16, vy, "t0");
    u16      vx;
    s32      sampled_z;
    SVECTOR* corners;
    s16*     scr;
    /* FAKE: keeps the row byte offset in v1 for both table rows. */
    FAKE_REG(s32, row_offset, "v1");
    const u8* table;
    s32*      cell;
    u16       depth_delta;
    s32       depth_offset;
    SVECTOR*  vector_2;
    SVECTOR*  vector_3;
    SVECTOR*  vector_0;

    if ((*(u32*)obj >> 28) != 0) {
        order = GFX_LAYER_FIELD_SCENE;
    } else {
        order = g_AreaDrawMode;
    }
    index                       = (obj[3] & 0xF) - 1;
    g_ScratchPad.cells.words[0] = (x - 0x81) << 7;
    g_ScratchPad.cells.words[1] = (y - 0x80) << 7;
    sampled_z                   = -((s16)Area_HeightSample((x - 1) << 0x10, y << 0x10) / 2);
    vector_2                    = &g_ScratchPadVectors[2];
    vector_3                    = vector_2 + 1;
    vector_0                    = vector_2 - 2;
    /* FAKE: finishes the three argument addresses before narrowing the sampled Z. */
    FAKE_ORDER_FENCE();
    screen                      = g_ScratchPadScreen;
    vx                          = g_ScratchPad.cells.halves[0];
    vy                          = g_ScratchPad.cells.words[1];
    depth_offset                = index * 2;
    z                           = (s16)sampled_z;
    g_ScratchPad.cells.words[2] = z;
    g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = vx;
    g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = vy;
    depth_delta                                           = *(u16*)((u8*)g_SpriteCellHeights + depth_offset);
    /* FAKE: keeps the vz pairs behind the vx and vy stores; pure C lifts them to the top of the block. */
    FAKE_BARRIER();
    g_ScratchPadVectors[1].vz = g_ScratchPadVectors[3].vz = z;
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[2].vz = z - depth_delta;
    RotTransPers3(vector_2, vector_3, vector_0, (s32*)screen, (s32*)(screen + 2), (s32*)(screen + 4), &depth, &flag);
    /* FAKE: keeps the cell index in s4 and the primitive base in s5. */
    FAKE_USE(index);
    if (DECOMP_WS_PART_VISIBLE_X(screen[0], 0x50, 0x1E1U) && (g_ScratchPadScreen[3] >= -0x14) &&
        (g_ScratchPadScreen[1] < 0x105)) {
        part = 0;
        if (part < g_SpriteCellPartCounts[index]) {
            scr = g_ScratchPadScreen;
            do {
                /* FAKE: a second set keeps the corner vector base out of the loop pass. */
                corners = &g_ScratchPadVectors[0];
                j       = 0;
                tops    = (u8*)g_SpriteCellTopV;
                base    = index * 2;
                bottom  = (u8*)&g_SpriteCellBottomV[base];
                prim    = (POLY_FT4*)g_GfxPrimCursor;
                top     = (u8*)(base + tops);
                for (p = prim; j < 2; p++, bottom++, top++, j++) {
                    /* FAKE: set in the pair loop, the size moves out twice and raises the loop pass's bar for the values after it. */
                    packet_size = sizeof(POLY_FT4);
                    SetPolyFT4(p);
                    SetShadeTex(p, 0);
                    p->x2 = scr[0];
                    p->y2 = scr[1];
                    p->x3 = scr[2];
                    p->y3 = scr[3];
                    /* Non-const casts keep GCC 2.7.2 from hoisting these .rodata loads out of the pair loop. */
                    value = ((u8*)g_SpriteCellLeftU)[index];
                    p->u0 = p->u2 = value;
                    value         = ((u8*)g_SpriteCellRightU)[index];
                    p->u1 = p->u3 = value;
                    value         = *top;
                    p->v0 = p->v1 = value;
                    shade         = *bottom;
                    value         = GFX_COLOR_NEUTRAL;
                    p->r0 = p->g0 = p->b0 = value;
                    p->v2 = p->v3 = shade;
                    p->clut       = getClut(((u8*)g_SpriteCellCluts)[index], STAGE_PALETTE_Y + 3);
                    tpage         = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
                    p->tpage      = tpage;
#ifdef BOF3_GODOT_ONLINE
                    if(obj[2]==2)Online_BorrowedPlant((const u32*)(obj+4),p);
#endif
                    GFX_AddPrim((u8)order, packet_size);
                }
                j    = 0;
                cell = g_ScratchPad.cells.words;
                /* FAKE: the two fences keep the scratchpad base, the first row and the column base in source order. */
                FAKE_ORDER_FENCE();
                table      = (const u8*)g_SpriteCellCornerX;
                row_offset = (base + index) * 4;
                row_x      = (const u16*)(row_offset + table);
                FAKE_ORDER_FENCE();
                column_base = part * 2;
                table       = (const u8*)g_SpriteCellCornerY;
                row_y       = (const u16*)(row_offset + table);
                /* FAKE: a later use of base keeps the row offset in the part loop. */
                z           = base;
                for (; j < 4; j++) {
                    corner_pair               = j >> 1;
                    g_ScratchPadVectors[j].vx = row_x[column_base + corner_pair] + cell[0];
                    g_ScratchPadVectors[j].vy = row_y[column_base + corner_pair] + cell[1];
                }
                corners = &g_ScratchPadVectors[0];
                RotTransPers4(corners, corners + 1, corners + 2, corners + 3, (s32*)&prim[0].x0, (s32*)&prim[0].x1,
                              (s32*)&prim[1].x0, (s32*)&prim[1].x1, &depth, &flag);
                part++;
            } while (part < g_SpriteCellPartCounts[index]);
        }
    }
}

/* Builds the projected quad for one map cell's texture entry, stages the primitive, and appends it to the ordering table. */
/* func_8015684C */
MATCH void Area_DrawCellQuad(u32* record, s32 cell_x, s32 cell_y) {
    AreaCellCorners* cell;
    AreaCellCorners* row;
    POLY_FT4*        prim;
    SVECTOR*         vert;
    SVECTOR          v[QUAD_VERTEX_COUNT];
    s32              flag;
    s32              p;
    s32              x;
    s32              y;
    u16              y_edge;
    s32              z;
    u8               state;

    if ((*record >> 0x1C) != 0) {
        state = GFX_LAYER_FIELD_SCENE;
    } else {
        state = g_AreaDrawMode;
    }
    row     = AREA_MAP_CELLS + cell_y * g_AreaMapBundle.width;
    cell    = (AreaCellCorners*)(cell_x * 4 + (uptr)row);
    x       = (cell_x - 128) << 7;
    v[0].vx = v[2].vx = x - AREA_CELL_HALF;
    prim              = GFX_CURSOR(POLY_FT4);
    y                 = (cell_y - 128) << 7;
    y_edge            = y - AREA_CELL_HALF;
    v[0].vy = v[2].vy = y | AREA_CELL_HALF;
    z                 = cell->corner_pair[1];
    v[1].vx = v[3].vx = x | AREA_CELL_HALF;
    v[1].vy = v[3].vy = y_edge;
    z                 = -((z & BYTE_MASK) << 4);
    vert              = &v[0];
    v[2].vz           = z;
    v[0].vz           = z - 128;
    z                 = -((u8)cell->corner_height[1] << 4);
    v[3].vz           = z;
    v[1].vz           = z - 128;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    RotTransPers4(vert, &v[1], &v[2], &v[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                  &flag);
    Area_ApplyTileToQuad(0xB1800110u, prim, 1);
    GFX_AddPrim(state, sizeof(POLY_FT4));
}

/* Draws eight stacked quads over a cell, each wider and lower than the last, swaying with the frame count. */
/* func_801569B8 */
MATCH void Area_DrawCellPlume(u8* record, s32 cell_x, s32 cell_y) {
    s32       p;
    s32       flag;
    POLY_FT4* prim;
    s32       i;
    s32       phase;
    s32       spread;
    s32       sway;
    s32       swing;
    s32       step;
    s32       jitter;
    s32       height;
    SVECTOR*  corners;
    s32       z;
    s32       wave;

    PORT(if(HOOK_ONLINE_BLANK_ACTIVE()&&record[2]==2) HOOK_ONLINE_SOURCE_EFFECT(record);)
    height  = Area_HeightSample(TO_COORD(cell_x - 1), TO_COORD(cell_y)) / 2;
    height  = -height;
    cell_x  = (cell_x - 0x81) << 7;
    cell_y  = (cell_y - 0x80) << 7;
    i       = 0;
    corners = g_ScratchPadVectors;
    phase   = g_FrameCount & 7;
    z       = (s16)height - phase * 8;
    wave    = phase;
    for (; i < 8; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        #ifdef BOF3_GODOT_ONLINE
        if(Online_BlankActive()&&record[2]==2)jitter=(s32)((g_FrameCount/2+i*3+(u32)cell_x/128+(u32)cell_y/128)&3u);
        else
#endif
        jitter = DECOMP_WS_PLUME_JITTER(record, cell_x, cell_y, i);
        swing  = abs(16 - (s32)((g_FrameCount & 0x1FFF) >> 8));
        step   = i * 32;
        step += 32;
        spread                 = phase * 4 + step + jitter;
        sway                   = wave * swing / 10;
        SPAD(0)->vectors[0].vz = z;
        SPAD(0)->vectors[1].vz = z;
        SPAD(0)->vectors[2].vz = z;
        SPAD(0)->vectors[3].vz = z;
        corners[0].vx          = cell_x - spread + sway;
        SPAD(0)->vectors[0].vy = cell_y - spread - sway;
        corners[1].vx          = cell_x + spread + sway;
        SPAD(0)->vectors[1].vy = cell_y - spread - sway;
        corners[2].vx          = cell_x - spread + sway;
        SPAD(0)->vectors[2].vy = cell_y + spread - sway;
        corners[3].vx          = cell_x + spread + sway;
        SPAD(0)->vectors[3].vy = cell_y + spread - sway;
        RotTransPers4(&corners[1], &corners[2], &corners[3], &corners[0], (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, (s32*)&prim->x0, &p, &flag);
        #ifdef BOF3_GODOT_ONLINE
        if(Online_BlankActive()&&record[2]==2&&Online_BorrowedQuad((const u32*)(record+4),prim)){
            const u32 word=((((7-i)*8+(7-phase))/4)<<19)|0xBA009124u;
            prim->r0=prim->g0=prim->b0=(word>>16)&0xf8;
            SetSemiTrans(prim,(word>>15)&1);
        }else
#endif
        Area_ApplyTileToQuad((((7 - i) * 8 + (7 - phase)) / 4) << 19 | 0xBA009124, prim, 1);
        GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_FT4));
        z -= 0x40;
        wave += 8;
    }
}

/* Draws the part list of one scene record: per run it builds an FT4 primitive from four packed cells (byte offsets around the origin), projects the quad, picks one of the run's animation frames from g_FrameCount modulo the run length and queues it. */
/* func_80156C18 */
MATCH void Area_DrawPartAnimation(ScenePart* parts, s32 origin_x, s32 origin_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    ScenePart* run;
    POLY_FT4*  prim;
    s32        depth;
    s32        flag;
    s32        i;
    s32        n;
    u32        skip;

    AREA_CHECK_PARTS_ORIGIN(parts, origin_x, origin_y);
    n = 1;
    if (parts->head.count != 1) {
        do {
            prim = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            for (i = 0; i < 4; i++) {
                setVector(&verts[i], origin_x + parts[n].vertex.x * 2, origin_y + parts[n].vertex.y * 2, parts[n].raw);
                n++;
            }
            RotTransPers4(&verts[1], &verts[2], &verts[3], &verts[0], (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          (s32*)&prim->x0, &depth, &flag);
            i    = 0;
            skip = g_FrameCount % parts[n].pick.table;
            run  = &parts[n];
        scan:
            if ((s32)skip >= *(i + run->pick.limit)) {
                i++;
                goto scan;
            }
            skip = (u32)(run->pick.extra + 5) >> 2;
#ifdef BOF3_GODOT_ONLINE
            if (!Online_BorrowedQuad(&(run + skip)[i].raw, prim))
#endif
            Area_ApplyTileToQuad((run + skip)[i].raw, prim, 1);
            n += skip + run->pick.extra;
            GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_FT4));
        } while (n != parts->head.count);
    }
}

/* When the low 12 bits of the prim_slot of the rotated g_AreaCells entry are set they go to Area_CellDrawQuad with the slot byte minus 0x10. */

/* func_80156E00 */
MATCH void Area_CellDrawAtPoint(u8* unit, s32 x, s32 y) {
    s32 dx;
    s32 dy;
    s32 row;
    s32 col;
    s32 one;
    s32 next;
    s32 cell;

    AREA_CELL_GRID_COORDS(x, y, g_AreaMap.tile_origin_x, dx, dy, row, col, next, one, return);
    cell = g_AreaCells[row][col].prim_slot & AREA_CELL_PRIM_MASK;
    if (cell != 0) {
        /* Only validated custom source effects carry a second color word.
         * Scope the palette override to the original native draw call. */
        PORT(if (HOOK_ONLINE_BLANK_ACTIVE() && unit[2] == 2) {
            const unsigned color_index=(unit[3]-0x10)>>3;
            const u16 saved=AREA_MAP_BUNDLE->color[color_index];
            AREA_MAP_BUNDLE->color[color_index]=(u16)(unit[4]|(unit[5]<<8));
            Area_CellDrawQuad(unit[3]-0x10,cell);
            AREA_MAP_BUNDLE->color[color_index]=saved;
            HOOK_ONLINE_SOURCE_EFFECT(unit);
            return;
        })
        Area_CellDrawQuad(unit[3] - 0x10, cell);
    }
}

/* Copies the four vertex pairs of the g_AreaCellPrims rows that the mask bits select (1, 2, 4: the row, its pad2 and pad1 links) into one flat quad. */
/* func_80156ED4 */
MATCH void Area_CellDrawQuad(s32 mask, s32 index) {
    POLY_F4*  prim;
    u16*      color;
    POLY_FT4* record;
    s32       bit;

    for (bit = 1; bit < 8; bit <<= 1) {
        if (!(mask & bit)) {
            continue;
        }
        prim = GFX_CURSOR(POLY_F4);
        SetPolyF4(prim);
        switch (bit) {
            case AREA_CELL_LAYER_BASE:
                record = &g_AreaCellPrims[index][g_GfxBufferIndex];
                break;
            case AREA_CELL_LAYER_MID:
                record = &g_AreaCellPrims[g_AreaCellPrims[index][1].pad2][g_GfxBufferIndex];
                break;
            default:
                record = &g_AreaCellPrims[g_AreaCellPrims[index][1].pad1][g_GfxBufferIndex];
                break;
        }
        LOWU(prim->x0) = LOWU(record->x0);
        LOWU(prim->x1) = LOWU(record->x1);
        LOWU(prim->x2) = LOWU(record->x2);
        LOWU(prim->x3) = LOWU(record->x3);
        /* FAKE: the constant address form keeps the retail base materialization (the symbol form changes it). */
        color          = AREA_MAP_BUNDLE->color + (mask >> 3);
        setRGB0(prim, ((*color & 0x1F) * 8), ((*color >> 2) & 0xF8), ((*color >> 7) & 0xF8));
        GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_F4));
    }
}

/* Draws one Gouraud-shaded quadrangle per eight-record part in the list at parts: four vertices built from signed byte offsets around the projected origin, four packed RGBA colours, and a draw mode selected from the first colour's tpage bits. */
/* func_8015707C */
MATCH void Area_DrawGouraudQuads(ScenePart* parts, s32 shift_x, s32 shift_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    SVECTOR*   v;
    s32        flag;
    s32        p;
    ScenePart* rec;
    POLY_G4*   prim;
    s32        n;
    s32        i;
    s32        mode;

    AREA_CHECK_PARTS_ORIGIN(parts, shift_x, shift_y);
    PORT(if(HOOK_ONLINE_BLANK_ACTIVE()) HOOK_ONLINE_SOURCE_EFFECT((const u8*)parts);)
    n = 1;
    if (parts->head.count != 1) {
        v   = verts;
        rec = &parts[1];
        do {
            mode = getTPage(TPAGE_DEPTH_8BIT, rec[4].color.tpage, AREA_TPAGE_X, AREA_TPAGE_Y);
            GFX_ADD_DITHERED_DRAW_MODE(g_AreaDrawMode, mode);
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            for (i = 0; i < 4; i++, rec++, n++) {
                setVector(&v[i], shift_x + parts[n].vertex.x * 2, shift_y + parts[n].vertex.y * 2, parts[n].raw);
            }
            RotTransPers4(&verts[1], &verts[2], &verts[3], &verts[0], (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          (s32*)&prim->x0, &p, &flag);
            SetSemiTrans(prim, (rec[0].raw >> 31));
            setRGB0(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB1(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB2(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB3(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            n += 4;
            GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_G4));
        } while (n != parts->head.count);
    }
    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, AREA_TPAGE_X, AREA_TPAGE_Y);
    GFX_ADD_LAYER_DRAW_MODE(g_AreaDrawMode, mode);
}
