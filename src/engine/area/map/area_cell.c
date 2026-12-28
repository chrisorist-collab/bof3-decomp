#define FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE
#define FAKE_DECL_AREA_SCROLL_TARGET_Y_VOLATILE
#include "engine/slus/slus.h"
#include "hooks/runtime.h"
#include "hooks/viewport.h"
#include "hooks/online.h"
#include "platform/platform.h"

/* Walks one rotated column of the 56 x 28 cell grid (row cursor from g_AreaGridRowCursor wrapping at the last row, column fixed at g_AreaGridColCursor), passing every cell to func_801545B4 and func_801541C0. */
/* func_80152C9C */
MATCH void Area_CellLoadColumnPrev(void) {
    s32       row;
    s32       index;
    AreaCell* cell;

    row = g_AreaGridRowCursor;
    for (index = 0; index < AREA_CELL_GRID_ROWS; index++) {
        row  = (row == AREA_CELL_GRID_ROWS - 1) ? 0 : row + 1;
        cell = &g_AreaCells[row][g_AreaGridColCursor];
        Area_CellReleasePrims(cell);
        Area_CellGet(index, -1, cell);
    }
    g_AreaGridColCursor = (g_AreaGridColCursor != 0) ? g_AreaGridColCursor - 1 : AREA_CELL_GRID_COLS - 1;
    g_AreaTileOriginX--;
    g_AreaTileOriginY++;
}

/* Rebuilds one rotated column of the 56 x 28 cell grid (column cursor from g_AreaMap.grid_column wrapping at the last column, row cursors from g_AreaMap.grid_row wrapping at the last row), passing every cell to func_801545B4 and func_801541C0. */
/* func_80152D9C */
MATCH void Area_CellLoadColumnNext(void) {
    s32       row;
    s32       rotated_column;
    s32       grid_row;
    AreaCell* cell;

    rotated_column = 0;
    if (g_AreaMap.grid_column != AREA_CELL_GRID_COLS - 1) {
        rotated_column = g_AreaMap.grid_column + 1;
    }
    grid_row = g_AreaMap.grid_row;
    for (row = 0; row < AREA_CELL_GRID_ROWS; row++) {
        grid_row = (grid_row == AREA_CELL_GRID_ROWS - 1) ? 0 : grid_row + 1;
        cell     = &g_AreaCells[grid_row][rotated_column];
        Area_CellReleasePrims(cell);
        Area_CellGet(row, AREA_CELL_GRID_COLS, cell);
    }
    g_AreaMap.grid_column = rotated_column;
    g_AreaMap.tile_origin_x++;
    g_AreaMap.tile_origin_y--;
}

/* Walks the grid twice. */
/* func_80152E94 */
MATCH void Area_CellLoadRowsPrev(void) {
    s32       i;
    s32       rotated_column;
    s32       col;
    s32       base;
    AreaCell* cell;

    for (i = 0; i < 2; i++) {
        rotated_column = g_AreaGridColCursor;
        for (col = 0; col < AREA_CELL_GRID_COLS; col++) {
            rotated_column = (rotated_column == AREA_CELL_GRID_COLS - 1) ? 0 : rotated_column + 1;
            cell           = &g_AreaCells[g_AreaGridRowCursor][rotated_column];
            Area_CellReleasePrims(cell);
            if (i == 0) {
                base = -2;
            } else {
                base = -3;
            }
            Area_CellGet(base, col, cell);
        }
        g_AreaGridRowCursor = (g_AreaGridRowCursor != 0) ? g_AreaGridRowCursor - 1 : AREA_CELL_GRID_ROWS - 1;
    }
    g_AreaTileOriginX--;
    g_AreaTileOriginY--;
}

/* Walks two rotated rows of the cell grid. */
/* func_80152FB0 */
MATCH void Area_CellLoadRowsNext(void) {
    s32 row;
    s32 col;
    s32 grid_row;
    s32 rotated_column;

    for (row = 0; row < 2; row++) {
        grid_row       = (g_AreaGridRowCursor == AREA_CELL_GRID_ROWS - 1) ? 0 : g_AreaGridRowCursor + 1;
        rotated_column = g_AreaGridColCursor;
        for (col = 0; col < AREA_CELL_GRID_COLS; col++) {
            rotated_column = (rotated_column == AREA_CELL_GRID_COLS - 1) ? 0 : rotated_column + 1;
            Area_CellReleasePrims(&g_AreaCells[grid_row][rotated_column]);
            Area_CellGet(row + AREA_CELL_GRID_ROWS, col, &g_AreaCells[grid_row][rotated_column]);
        }
        g_AreaGridRowCursor = grid_row;
    }
    g_AreaTileOriginX++;
    g_AreaTileOriginY++;
}

#define RING_INSET (*(s32*)(g_ScratchPad.cells.bytes + 0xC))

/* Appends the packet to a list of the cell ordering table. */
#define LINK_PACKET(row, list, pkt)                                                                              \
    (setaddr(g_AreaCellPacketLists[row][list].tail, pkt), g_AreaCellPacketLists[row][list].tail = (P_TAG*)(pkt))

/* Draws the visible window of the 0x37 by 0x1C tile ring. */
/* func_801530D0 */
MATCH void Area_CellDrawRing(void) {
    s32       grid_row;
    s32       next_row;
    s32       next_col;
    s32       wrapped_col;
    s32       tilt;
    s32       angle_inset;
    s32       distance_inset;
    s32       world_map_inset;
    s32       depth_threshold;
    u8*       map_width_ptr;
    s8*       sort_heights;
    s32       base_inset;
    s32       value;
    s32       packet_index;
    s32       grid_col;
    s32       draw_col;
    s32       draw_row;
    s32       prim_slot;
    u16       pending_upload;
    u16       height_sample;
    u16       wall_slot;
    u32       shifted_heights;
    AreaCell* cell;
    POLY_FT4* prim;
    POLY_FT4* cell_packet;
    POLY_FT4* wall_top_source;
    POLY_FT4* wall_packet;
    u16       corner_x;
    u16       corner_y;
    s32       distance_steps;
    s8*       next_row_heights;
    u8*       min_corner_height;
    s8*       corner_heights;
    s8*       east_edge_heights;
    s8*       south_edge_heights;
    s16*      screen_xy;
    SVECTOR*  remaining_corners;

    /* FAKE: retail has a third unused 8-byte slot with no source found; this constructor leaves it (frame 112 without). */
    Coord pad = {0};

    Area_CellResetPacketLists();
    tilt                  = g_AreaCameraAngle.vz - 0x200;
    tilt                  = ABS(tilt);
    /* Reuse the origin load locals for the upload slot and wrapped column to keep the load order. */
    value                 = g_AreaTileOriginX;
    wrapped_col           = g_AreaTileOriginY;
    g_AreaCellPacketCount = 0;
    g_AreaBackdropFlags &= 0xFE;
    angle_inset     = (0x160 - tilt) / 50;
    RING_INSET      = angle_inset;
    depth_threshold = (g_AreaTargetCellX - value) + (g_AreaTargetCellY - wrapped_col) + 8;
    base_inset      = 0;
    if (base_inset < angle_inset) {
        base_inset = angle_inset - 1;
    }
    RING_INSET     = base_inset;
    distance_steps = (s16)g_AreaCameraOffsetZ / 650;
    distance_inset = 0;
    if (base_inset >= (s16)distance_steps) {
        distance_inset = base_inset - (s16)distance_steps;
    }
    RING_INSET = distance_inset;
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        world_map_inset = 0;
        if (distance_inset >= 2) {
            world_map_inset = distance_inset - 2;
        }
        RING_INSET = world_map_inset;
    }
    draw_row = 0;
    if (g_AreaSceneMode == 0x23) {
        RING_INSET = 0;
    }
    map_width_ptr   = &AREA_MAP_BUNDLE->width;
    grid_row        = g_AreaGridRowCursor;
    /* The record pass needs the original bounds to preserve the gameplay RNG sequence. */
    g_AreaRingInset = RING_INSET;
    DECOMP_WS_EXPAND_RING(RING_INSET);
    min_corner_height = g_ScratchPad.cells.bytes;
    do {
        next_row = 0;
        if (grid_row != 0x37) {
            next_row = grid_row + 1;
        }
        grid_row    = next_row;
        grid_col    = g_AreaGridColCursor + RING_INSET;
        wrapped_col = grid_col;
        if (grid_col >= AREA_CELL_GRID_COLS) {
            wrapped_col = grid_col - AREA_CELL_GRID_COLS;
        }
        grid_col = wrapped_col;
        for (draw_col = 0; draw_col < (0x1C - (RING_INSET * 2)); draw_col++) {
            screen_xy         = g_ScratchPad.screen;
            remaining_corners = &g_ScratchPad.vectors[1];
            next_col          = 0;
            if (grid_col != 27) {
                next_col = grid_col + 1;
            }
            grid_col = next_col;
            cell     = &g_AreaCells[grid_row][grid_col];
            if ((cell->tile_x == 0) || (cell->tile_y == 0)) {
                Area_CellReleasePrims(cell);
                g_AreaBackdropFlags |= 1;
            } else {
                g_ScratchPadVectors[0].vx = (cell->tile_x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
                g_ScratchPadVectors[0].vy = (cell->tile_y << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
                {
                    /* FAKE: retail keeps the row address in v0 and the column offset in v1; pure C swaps them (7 rows). */
                    FAKE_REG(s8*, height_row, "v0");

                    height_row             = (s8*)AREA_MAP_CELLS + cell->tile_y * *map_width_ptr * 4;
                    g_ScratchPadCellCursor = (s8*)(cell->tile_x * 4 + (sptr)height_row);
                }
                g_ScratchPadVectors[0].vz = -(g_ScratchPadCellCursor[0] * 0x10);
                gte_ldv0(&g_ScratchPadVectors[0]);
                gte_rtps();
                gte_stsxy(screen_xy);
                if (DECOMP_WS_CELL_CULL_X(screen_xy[0]) || ((u16)(screen_xy[1] + 0xC8) >= 0x1EBU)) {
                    Area_CellReleasePrims(cell);
                } else {
                    prim_slot = cell->prim_slot & AREA_CELL_PRIM_MASK;
                    if (prim_slot != 0) {
                        prim           = g_AreaCellPrims[prim_slot];
                        pending_upload = prim[0].pad1;
                        if (pending_upload != 0) {
                            Area_CellUpload(cell->tile_x, cell->tile_y, prim, pending_upload - 1);
                            prim[0].pad1 = 0;
                        }
                        goto draw_cell;
                    }
                    cell->prim_slot = Area_CellAllocPrimSlot();
                    prim_slot       = cell->prim_slot;
                    if (prim_slot != 0) {
                        east_edge_heights = g_ScratchPadCellCursor;
                        prim              = g_AreaCellPrims[prim_slot];
                        if (((east_edge_heights[4] < Seam_PackedS8(east_edge_heights, 1)) |
                             (east_edge_heights[6] < (*(s32*)east_edge_heights >> 0x18))) != 0) {
                            prim[1].pad1 = Area_CellAllocPrimSlot();
                        }
                        south_edge_heights = g_ScratchPadCellCursor;
                        next_row_heights   = (s8*)(*map_width_ptr * 4 + (sptr)south_edge_heights);
                        if (((next_row_heights[0] < Seam_PackedS8(south_edge_heights, 2)) |
                             (Seam_PackedS8(next_row_heights, 1) < (*(s32*)south_edge_heights >> 0x18))) != 0) {
                            prim[1].pad2 = Area_CellAllocPrimSlot();
                        }
                        cell->prim_slot |= Area_CellUpload(cell->tile_x, cell->tile_y, prim, g_GfxBufferIndex);
                        value = 1;
                        if (g_GfxBufferIndex == 0) {
                            value = 2;
                        }
                        prim[0].pad1 = value;
                    draw_cell:
                        cell_packet           = (POLY_FT4*)(g_GfxBufferIndex * sizeof(POLY_FT4) + (uptr)prim);
                        LOWU(cell_packet->x0) = LOWU(*screen_xy);
                        corner_x              = SPAD(0u)->vectors[0].vx;
                        corner_y              = SPAD(0u)->vectors[0].vy;
                        corner_heights        = g_ScratchPadCellCursor;
                        setVector(&SPAD(0u)->vectors[1], corner_x + 0x80, corner_y,
                                  -(Seam_PackedS8(corner_heights, 1) * 0x10));
                        setVector(&SPAD(0u)->vectors[2], corner_x, corner_y + 0x80, -(corner_heights[2] * 0x10));
                        setVector(&SPAD(0u)->vectors[3], corner_x + 0x80, corner_y + 0x80, -(corner_heights[3] * 0x10));
                        gte_ldv3c(remaining_corners);
                        wall_top_source = &g_AreaCellPrims[prim_slot][g_GfxBufferIndex];
                        gte_rtpt();
                        if (cell->prim_slot & 0x8000) {
                            if (cell->prim_slot & 0x4000) {
                                LINK_PACKET((draw_row != 0) ? draw_row - 1 : 0, g_GfxBufferIndex, cell_packet);
                            } else {
                                LINK_PACKET(draw_row, g_GfxBufferIndex + 2, cell_packet);
                            }
                        } else if ((cell->prim_slot & 0x4000) &&
                                   ((g_AreaDrawMode == GFX_LAYER_FIELD_SCENE) ||
                                    ((g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE) && (depth_threshold < draw_row)))) {
                            {
                                /* FAKE: retail keeps the first height byte in v0 and the reload in v1; pure C swaps them (10 rows). */
                                FAKE_REG(u32, first_height, "v0");

                                first_height       = *(u32*)corner_heights ^ 0x80;
                                *min_corner_height = first_height;
                                shifted_heights    = *(u32*)corner_heights >> 8;
                                if (((shifted_heights & BYTE_MASK) ^ 0x80) < (first_height & BYTE_MASK)) {
                                    *min_corner_height = shifted_heights ^ 0x80;
                                }
                            }
                            sort_heights  = g_ScratchPadCellCursor;
                            height_sample = *(u16*)(sort_heights + 2);
                            if (((height_sample & BYTE_MASK) ^ 0x80) < *min_corner_height) {
                                *min_corner_height = height_sample ^ 0x80;
                            }
                            height_sample = (u8)sort_heights[3];
                            if (((height_sample & BYTE_MASK) ^ 0x80) < *min_corner_height) {
                                *min_corner_height = height_sample ^ 0x80;
                            }
                            packet_index = g_AreaCellPacketCount;
                            g_AreaCellPacketCount += 1;
                            g_AreaCellPackets[packet_index] = (draw_row << 0x18) |
                                                              (cell->prim_slot & AREA_CELL_PRIM_MASK) |
                                                              (*min_corner_height << 0x10);
                        } else {
                            LINK_PACKET(draw_row, g_GfxBufferIndex, &prim[g_GfxBufferIndex]);
                        }
                        gte_stsxy3((s32*)&prim[g_GfxBufferIndex].x1, (s32*)&prim[g_GfxBufferIndex].x2,
                                   (s32*)&prim[g_GfxBufferIndex].x3);
                        wall_slot = g_AreaCellPrims[prim_slot][1].pad1;
                        if (wall_slot != 0) {
                            s32 east_x;
                            s32 wall_y;
                            s32 buffer_index;

                            buffer_index          = g_GfxBufferIndex;
                            wall_packet           = &g_AreaCellPrims[wall_slot][buffer_index];
                            LOWU(wall_packet->x0) = LOWU(wall_top_source->x3);
                            LOWU(wall_packet->x1) = LOWU(wall_top_source->x1);
                            east_x                = cell->tile_x;
                            east_x <<= 7;
                            east_x -= AREA_CELL_ORIGIN - AREA_CELL_HALF;
                            g_ScratchPadVectors[0].vx = east_x;
                            wall_y                    = cell->tile_y;
                            wall_y -= 0x80;
                            wall_y <<= 7;
                            g_ScratchPadVectors[0].vy = wall_y - AREA_CELL_HALF;
                            {
                                s8* height_row;

                                height_row = (s8*)(AREA_MAP_CELLS + 1) + cell->tile_y * g_AreaMapBundle.width * 4;
                                g_ScratchPadCellCursor = (s8*)(cell->tile_x * 4 + (sptr)height_row);
                            }
                            g_ScratchPadVectors[0].vz = -(g_ScratchPadCellCursor[0] * 0x10);
                            wall_y += AREA_CELL_HALF;
                            setVector(&g_ScratchPadVectors[1], east_x, wall_y,
                                      -((s8) * (u16*)(g_ScratchPadCellCursor + 2) * 0x10));
                            gte_ldv3c(&g_ScratchPadVectors[0]);
                            setaddr(g_AreaCellPacketLists[draw_row][buffer_index + (((cell->prim_slot >> 0xC) & 2) ^ 2)]
                                        .tail,
                                    wall_packet);
                            gte_rtpt();
                            g_AreaCellPacketLists[draw_row][buffer_index + (((cell->prim_slot >> 0xC) & 2) ^ 2)].tail =
                                (P_TAG*)wall_packet;
                            gte_stsxy3((s32*)&wall_packet->x3, (s32*)&wall_packet->x2, (s32*)screen_xy);
                        }
                        wall_slot = g_AreaCellPrims[prim_slot][1].pad2;
                        if (wall_slot != 0) {
                            s32 south_y;
                            s32 wall_x;
                            s32 buffer_index;

                            buffer_index          = g_GfxBufferIndex;
                            wall_packet           = &g_AreaCellPrims[wall_slot][buffer_index];
                            LOWU(wall_packet->x0) = LOWU(wall_top_source->x2);
                            LOWU(wall_packet->x1) = LOWU(wall_top_source->x3);
                            wall_x                = cell->tile_x;
                            wall_x -= 0x80;
                            wall_x <<= 7;
                            g_ScratchPadVectors[0].vx = wall_x - AREA_CELL_HALF;
                            south_y                   = cell->tile_y;
                            south_y <<= 7;
                            south_y -= AREA_CELL_ORIGIN - AREA_CELL_HALF;
                            g_ScratchPadVectors[0].vy = south_y;
                            {
                                s8* height_row;

                                height_row = (s8*)AREA_MAP_CELLS + (cell->tile_y + 1) * g_AreaMapBundle.width * 4;
                                g_ScratchPadCellCursor = (s8*)(cell->tile_x * 4 + (sptr)height_row);
                            }
                            g_ScratchPadVectors[0].vz = -(g_ScratchPadCellCursor[0] * 0x10);
                            wall_x += AREA_CELL_HALF;
                            g_ScratchPadVectors[1].vx = wall_x;
                            SPAD(0u)->vectors[1].vy   = south_y;
                            SPAD(0u)->vectors[1].vz   = -(((*(s32*)g_ScratchPadCellCursor << 0x10) >> 0x18) * 0x10);
                            gte_ldv3c(&g_ScratchPadVectors[0]);
                            setaddr(g_AreaCellPacketLists[draw_row][buffer_index + (((cell->prim_slot >> 0xB) & 2) ^ 2)]
                                        .tail,
                                    wall_packet);
                            gte_rtpt();
                            g_AreaCellPacketLists[draw_row][buffer_index + (((cell->prim_slot >> 0xB) & 2) ^ 2)].tail =
                                (P_TAG*)wall_packet;
                            gte_stsxy3((s32*)&wall_packet->x2, (s32*)&wall_packet->x3, (s32*)screen_xy);
                        }
                    }
                }
            }
        }
        draw_row += 1;
    } while (draw_row < 0x37);
    Area_CellSortPackets();
}

/* Empties the two cell packet lists the buffer index selects in every grid row, then advances to the next row. */
/* func_80153CC4 */
MATCH void Area_CellResetPacketLists(void) {
    u8*  base;
    u32  level;
    s32  row;
    s32  row_offset;
    s32  column;
    u32  column_offset;
    uptr address;
    u32  slot;

    row        = 0;
    level      = g_GfxBufferIndex & BYTE_MASK;
    base       = (u8*)g_AreaCellPacketLists;
    row_offset = 0;
    do {
        column        = 0;
        column_offset = level;
        do {
            address = column_offset << (sizeof(AreaCellPacketList) == 16 ? 4 : 3);
            column++;
            slot                                                      = address + row_offset;
            address                                                   = address + (uptr)base;
            *(P_TAG**)((u8*)&g_AreaCellPacketLists[0][0].tail + slot) = (P_TAG*)(row_offset + address);
            *(P_TAG**)((u8*)&g_AreaCellPacketLists[0][0].head + slot) = NULL;
            column_offset += 2;
        } while (column < 2);
        row++;
        row_offset += sizeof(g_AreaCellPacketLists[0]);
    } while (row < AREA_CELL_GRID_ROWS);
}

/* Exchange-sorts the g_AreaCellPackets words by their high halfword, swapping each out-of-order pair through the scratchpad word at +0xC. */
/* func_80153D34 */
MATCH void Area_CellSortPackets(void) {
    s32 i;
    s32 j;
    u32 current;

    for (i = 0; i < g_AreaCellPacketCount; i++) {
        for (j = i + 1; j < g_AreaCellPacketCount; j++) {
            current = g_AreaCellPackets[i];
            if ((g_AreaCellPackets[j] >> 16) < (current >> 16)) {
                g_ScratchPad.cells.words[3] = current;
                g_AreaCellPackets[i]        = g_AreaCellPackets[j];
                g_AreaCellPackets[j]        = g_ScratchPad.cells.words[3];
            }
        }
    }
}

/* Initializes the field map renderer: sets the geometry screen, offset and back color, resets the 0x400 double FT4 primitives, seeds the camera position and scroll state from g_AreaScrollTargetX/g_AreaScrollTargetY, clears the 0x38 by 0x1C cell table, fills the identity draw order and builds the first view through Area_BundleApplyObjects, Area_BundleRunOpcodes and Area_CellIndex. */
/* func_80153DE8 */
MATCH void Area_InitMapRenderer(void) {
    s32       row;
    s32       i;
    AreaCell* cell;
    s32       target_x;
    s32       target_y;

    HOOK_FIELD_CAMERA_RESET();
    SetGeomScreen(1000);
    SetGeomOffset(SCREEN_HALF_WIDTH, SCREEN_HALF_HEIGHT);
    SetBackColor(120, 120, 120);
    for (row = 0; row < DECOMP_WS_CELL_CAPACITY; row++) {
        for (i = 0; i < 2; i++) {
            SetPolyFT4(&g_AreaCellPrims[row][i]);
            SetShadeTex(&g_AreaCellPrims[row][i], 0);
            g_AreaCellPrims[row][i].pad1 = 0;
            g_AreaCellPrims[row][i].pad2 = 0;
        }
    }
    setVector(&g_AreaCameraAngle, -682, 0, ANGLE_45);
    g_AreaPreviousCameraAngle = g_AreaCameraAngle;
    setXY4(&g_AreaCellPrims[0][0], 0, 0, 0, 0, 0, 0, 0, 0);
    setXY4(&g_AreaCellPrims[0][1], 0, 0, 0, 0, 0, 0, 0, 0);
    g_AreaCameraOffsetZ = 0;
    g_AreaCameraOffsetY = 0;
    g_AreaCameraOffsetX = 0;
    target_x            = g_AreaScrollTargetX;
    target_y            = g_AreaScrollTargetY;
#ifdef BOF3_GODOT_ONLINE
    Online_CameraTarget(&target_x,&target_y,1);
#endif
    g_AreaCameraX       = 0x7FFF - (target_x >> 8);
    g_AreaCameraY       = 0x8000 - (target_y >> 8);
    g_AreaTileOriginX   = (target_x >> 0x10) - 24;
    g_AreaTileOriginY   = (target_y >> 0x10) + 3;
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_FISHING) {
        g_AreaCameraHeight = 0;
    } else {
        #ifdef BOF3_GODOT_ONLINE
        g_AreaCameraHeight = (s32)Area_HeightSample(target_x,target_y);
#else
        g_AreaCameraHeight = (s32)Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
#endif
    }
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        g_AreaBackdropFlags = 0x80;
    } else {
        g_AreaBackdropFlags = 0;
    }
    g_AreaCellPacketCount = 0;
    if (g_AreaMapBundle.scroll != 0) {
        g_AreaTileRemainderY = g_AreaMapBundle.scroll;
    } else {
        g_AreaTileRemainderY = -g_AreaCameraHeight * 2;
    }
    g_AreaTileRemainderX      = 0;
    g_AreaCameraSpeed         = 0;
    g_AreaCameraHeightDelta   = 0;
    g_AreaHeightOffsetEnabled = 0;
    g_AreaSceneMode           = 0;
    g_AreaCameraRefreshCount  = 3;
    g_AreaCellCodes           = AREA_MAP_BYTES + g_AreaMapBundle.byte_code_offset * 4;
    for (row = 0; row < AREA_CELL_GRID_ROWS; row++) {
        for (i = 0; i < AREA_CELL_GRID_COLS; i++) {
            cell            = &g_AreaCells[row][i];
            cell->prim_slot = 0;
            Area_CellGet(row, i, cell);
        }
    }
    for (row = DECOMP_WS_CELL_CAPACITY - 1; row >= 0; row--) {
        g_AreaCellPrimFreeSlots[row] = row;
    }
    g_AreaCellPrimFreeIndex = 1;
    g_AreaGridColCursor     = 0x1B;
    g_AreaGridRowCursor     = 0x37;
    Area_BundleApplyObjects();
    Area_BundleRunOpcodes();
    Area_CellIndex();
}

/* The area cell get, upload, bundle objects and primitive slots. */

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
#ifdef BOF3_GODOT_ONLINE
    if (!Online_BorrowedFloor(column, row, &context[slot],&flags))
#endif
    Area_ApplyTileToQuad(tile_word, &context[slot], 1);
    entry++;
    id = context[1].pad2;
    if (id != 0) {
        s32 next_word;

#ifdef BOF3_GODOT_ONLINE
        if (!Online_BorrowedWall(column,row,1,&g_AreaCellPrims[id][slot],&next_word))
#endif
        {
            tile_word = *entry;
            Area_ApplyTileToQuad(tile_word, &g_AreaCellPrims[id][slot], 1);
            next_word = *entry;
        }
        flags |= (next_word & 0x40000000) >> 18;
        entry++;
    }
    size = context[1].pad1;
    if (size != 0) {
#ifdef BOF3_GODOT_ONLINE
        s32 borrowed_word;
        int borrowed = Online_BorrowedWall(column,row,2,&g_AreaCellPrims[size][slot],&borrowed_word);
        if (borrowed == 2) {
            Area_CellFreePrimSlot(size);
            context[1].pad1 = 0;
        } else if (borrowed) {
            flags |= (borrowed_word & 0x40000000) >> 17;
        } else
#endif
        {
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
