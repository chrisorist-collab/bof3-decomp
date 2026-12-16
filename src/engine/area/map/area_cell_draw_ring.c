#include "engine/slus/slus.h"
#include "hooks/viewport.h"
#include "platform/platform.h"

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
                        if (((east_edge_heights[4] < ((*(s32*)east_edge_heights << 0x10) >> 0x18)) |
                             (east_edge_heights[6] < (*(s32*)east_edge_heights >> 0x18))) != 0) {
                            prim[1].pad1 = Area_CellAllocPrimSlot();
                        }
                        south_edge_heights = g_ScratchPadCellCursor;
                        next_row_heights   = (s8*)(*map_width_ptr * 4 + (sptr)south_edge_heights);
                        if (((next_row_heights[0] < ((*(s32*)south_edge_heights << 8) >> 0x18)) |
                             (((*(s32*)next_row_heights << 0x10) >> 0x18) < (*(s32*)south_edge_heights >> 0x18))) !=
                            0) {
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
                                  -(((*(s32*)corner_heights << 0x10) >> 0x18) * 0x10));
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
