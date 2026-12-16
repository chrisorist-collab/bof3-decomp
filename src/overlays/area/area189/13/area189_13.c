/* area189: one source file; the bytes show no boundary inside this image. */
#include "area189_13.h"
#include "hooks/viewport.h"
#include "platform/platform.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(189);

void        Area_DesertMapDrawCells(void);
static void Area_CellSetTexture(s32 texture, POLY_FT4* prim);
static void Area_DesertMapSkyFollow(void);
static void Area_DesertMapSkyDraw(void);
static void Area_ReservePrimBytes(u8 size);
static void Area_DesertMapSkyDrawStars(s32 scale);
static void Area_DesertMapSkyDrawGlow(s32 shade, s32 x);
static void Area_DesertMapSkyDrawTwinkle(TILE_1* source);
static u8   Area_DesertMapExitButton(void);
static bool Area_DesertMapMenuButton(void);
static s32  Area_DesertMapReadDirection(void);
static void Area_DesertMapLeaderHalt(void);
static void Area_DesertMapStartMove(void);
static void Area_DesertMapStepMove(void);
static void Area_DesertMapStepArrive(void);
static void Char_AddFatigue(void);
static void Area_DesertMapDrainHP(void);

/* func_801F2C04 */
MATCH void Area_DesertMapUpdateCamera(void) {
    SVECTOR view;
    VECTOR  trans;

    g_AreaCameraX = (0x800000 - g_AreaScrollTargetX) >> 8;
    g_AreaCameraY = (0x800000 - g_AreaScrollTargetY) >> 8;
    if (g_AreaCameraAngle.vx != g_AreaPreviousCameraAngle.vx || g_AreaCameraAngle.vy != g_AreaPreviousCameraAngle.vy ||
        g_AreaCameraAngle.vz != g_AreaPreviousCameraAngle.vz) {
        g_AreaCameraRefreshCount  = 3;
        g_AreaPreviousCameraAngle = g_AreaCameraAngle;
    }
    RotMatrix(&g_AreaCameraAngle, &g_CameraMatrix);
    /* The view wraps around the cell grid origin into the 15-bit vertex range. */
    view.vx = (((u32)g_AreaCameraX >> 1) + AREA_CELL_ORIGIN) & 0x7FFF;
    view.vx -= AREA_CELL_ORIGIN;
    view.vy = (((u32)g_AreaCameraY >> 1) + AREA_CELL_ORIGIN) & 0x7FFF;
    view.vy -= AREA_CELL_ORIGIN;
    view.vz = (u32)g_AreaCameraHeight >> 1;
    ApplyMatrix(&g_CameraMatrix, &view, &trans);
    g_CameraMatrix.t[0] = trans.vx + g_AreaCameraOffsetX;
    g_CameraMatrix.t[1] = trans.vy + g_AreaCameraOffsetY;
    g_CameraMatrix.t[2] = trans.vz + g_AreaCameraOffsetZ + 0x1194;
    SetRotMatrix(&g_CameraMatrix);
    SetTransMatrix(&g_CameraMatrix);
    if (g_AreaCameraRefreshCount != 0) {
        Area_DesertMapDrawCells();
        g_AreaCameraRefreshCount -= 1;
    }
}

/* Draws the visible band of the map: the two per-buffer lists of every grid row are emptied, then
 * each cell of the rotated band is projected, culled against the screen box, textured, and linked
 * into the list its row and the draw buffer select. */
/* func_801F2DE0 */
MATCH void Area_DesertMapDrawCells(void) {
    u8*       base;
    u8*       next;
    s8*       rec;
    s8*       corner;
    u32       level;
    uptr      address;
    u32       row_offset;
    u32       column_offset;
    uptr      slot_offset;
    u32       offset;
    s32       row;
    s32       col;
    s32       angle;
    s32       orientation;
    s32       side;
    s32       index;
    s32       facing;
    s32       x;
    s32       y;
    s32       cell_index;
    u32       texture;
    u16       cell;
    u16       ux;
    u16       uy;
    u8        block;
    s16       sx;
    s16       sy;
    u16       slot;
    POLY_FT4* prim;
    POLY_FT4* cells;
    s32       tiles;
    u32       link;

    row                   = 0;
    base                  = (u8*)g_AreaCellPacketLists;
    level                 = g_GfxBufferIndex;
    row_offset            = 0;
    g_AreaCellPacketCount = 0;
    do {
        col           = 0;
        offset        = row_offset;
        column_offset = level;
        do {
            address = column_offset << (sizeof(AreaCellPacketList) == 16 ? 4 : 3);
            col++;
            slot_offset                                                      = address + offset;
            address                                                          = address + (uptr)base;
            *(u8**)((u8*)&g_AreaCellPacketLists[0][0].tail + slot_offset)    = (u8*)(offset + address);
            *(P_TAG**)((u8*)&g_AreaCellPacketLists[0][0].head + slot_offset) = NULL;
            column_offset += 2;
        } while (col < 2);
        row++;
        row_offset += sizeof(g_AreaCellPacketLists[0]);
    } while (row < AREA_CELL_GRID_ROWS);

    angle       = (g_AreaCameraAngle.vz + 0x100) >> 9;
    orientation = angle & 7;
    side        = (angle & 1) ^ 1;
    facing      = orientation * 6;
    sx          = g_AreaDesertMapScanRows[facing] - (((((u32)g_AreaCameraX >> 8) + 0x80) & BYTE_MASK) - 0x100);
    g_ScratchPad.cells.halves[0] = sx;
    g_AreaTileOriginX            = sx;
    sy = g_AreaDesertMapScanRows[facing + 3] - (((((u32)g_AreaCameraY >> 8) + 0x80) & BYTE_MASK) - 0x100);
    g_ScratchPad.cells.words[1]  = AREA_CELL_GRID_ROWS - side * 12;
    g_ScratchPad.cells.words[2]  = side * 12 + AREA_CELL_GRID_COLS;
    g_AreaCellPrimFreeIndex      = 0;
    g_ScratchPad.cells.halves[1] = sy;
    g_AreaTileOriginY            = sy;

    for (row = 0; row < g_ScratchPad.cells.words[1]; row++) {
        for (col = 0; col < g_ScratchPad.cells.words[2]; col++) {
            if (g_AreaCellPrimFreeIndex >= DECOMP_WS_CELL_CAPACITY) {
                continue;
            }
            index = orientation * 6;
            x     = g_ScratchPad.cells.halves[0] + col * g_AreaDesertMapScanRows[index + 1] +
                    row * g_AreaDesertMapScanRows[index + 2] / 2;
            y     = g_ScratchPad.cells.halves[1] + col * g_AreaDesertMapScanRows[index + 4] +
                    (row + 1) * g_AreaDesertMapScanRows[index + 5] / 2;

            block                     = g_AreaDesertMapBlockGrid[(y & 0xF0) | ((x & 0xF0) >> 4)];
            g_ScratchPadVectors[0].vx = (x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
            g_ScratchPadVectors[0].vy = (y << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
            cell_index                = ((block & 0xF0) | (y & 0xF)) * 0x60 + (((block & 0xF) << 4) | (x & 0xF));
            rec                       = (s8*)&AREA_MAP_CELLS[cell_index];
            g_ScratchPadCellCursor    = rec;
            g_ScratchPadVectors[0].vz = -(rec[0] * 16);
            gte_ldv0(&g_ScratchPadVectors[0]);
            gte_rtps();
            gte_stsxy(&g_ScratchPadScreen[0]);
            if (g_ScratchPadScreen[1] >= 0x79) {
                if (DECOMP_WS_PART_VISIBLE_X(g_ScratchPadScreen[0], 0xC7, 0x2CF)) {
                    goto draw;
                }
                continue;
            } else if (!DECOMP_WS_PART_VISIBLE_X(g_ScratchPadScreen[0], 0x31, 0x1A3)) {
                continue;
            }
        draw:
            slot                    = g_AreaCellPrimFreeIndex;
            g_AreaCellPrimFreeIndex = slot + 1;
            cells                   = g_AreaCellPrims[slot];
            tiles                   = (AREA_MAP_BUNDLE->width * AREA_MAP_BUNDLE->height + 1) >> 1;
            cell                    = AREA_MAP_GRID[cell_index];
            texture                 = (AREA_MAP_SECTION(AREA_MAP_BUNDLE->grid_offset) + tiles)[cell];
            Area_CellSetTexture(texture, &cells[g_GfxBufferIndex]);

            /* This draw buffer's packet of the pair. */
            prim                      = (POLY_FT4*)(g_GfxBufferIndex * sizeof(POLY_FT4) + (uptr)cells);
            LOW(prim->x0)             = LOW(g_ScratchPadScreen[0]);
            g_ScratchPadVectors[1].vx = (ux = g_ScratchPadVectors[0].vx) + 0x80;
            g_ScratchPadVector1.vy = uy = g_ScratchPadVectors[0].vy;
            corner                      = g_ScratchPadCellCursor;
            g_ScratchPadVector1.vz      = -(((LOW(corner[0]) << 16) >> 24) * 16);
            setVector(&g_ScratchPadVectors[2], ux, uy + 0x80, -(corner[2] * 16));
            /* The far corner reads the first corner's x again. */
            ux = g_ScratchPadVectors[0].vx;
            setVector(&g_ScratchPadVectors[3], ux + 0x80, uy + 0x80, -(corner[3] * 16));
            gte_ldv3c(&g_ScratchPadVectors[1]);
            gte_rtpt();

            next = (u8*)g_AreaCellPacketLists[AREA_CELL_GRID_ROWS - 1 - row][g_GfxBufferIndex].tail;
            setaddr(next, prim);
            g_AreaCellPacketLists[AREA_CELL_GRID_ROWS - 1 - row][g_GfxBufferIndex].tail = (P_TAG*)prim;
            gte_stsxy3(&prim->x1, &prim->x2, &prim->x3);
        }
    }
}

/* func_801F3378 */
MATCH static void Area_CellSetTexture(s32 texture, POLY_FT4* prim) {
    SetSemiTrans(prim, 0);
    /* The channel stores keep retail's b0, g0, r0 order. */
    prim->b0    = 0x80;
    prim->g0    = 0x80;
    prim->r0    = 0x80;
    prim->clut  = getClut(0, ((texture >> 24) & 0xF) + 0x1E3);
    prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    setUVWH(prim, (texture & 0xF) << 4, texture & 0xF0, 0xF, 0xF);
}

/* func_801F343C */
MATCH static void Area_DesertMapSkyUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDesertMapSkyStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3480 */
MATCH void Area_DesertMapSkyStart(void) {
    Area_SceneSelectRecord(680);
    SELF(Actor)->active_flags = 0;
    Script_Select(0);
    SELF(Actor)->draw_layer = 6;
    SELF(Actor)->scale_flag = 0;
    SELF(Actor)->header.step++;
}

/* func_801F34EC */
MATCH void Area_DesertMapSkyStep(void) {
    Area_DesertMapSkyFollow();
    Area_DesertMapSkyDraw();
}

/* Runs the task script, places the task at the scroll target on screen and flashes red in scene mode 2. */
/* func_801F3514 */
MATCH static void Area_DesertMapSkyFollow(void) {
    SVECTOR* vertex;
    u16*     screen;
    TILE*    tile;
    s32      depth;
    s32      flag;
    s32      tpage;
    u8       count;
    u8*      script;
    s16*     out;

    script = &g_Game.members[0].script_record;
    if (SELF(Actor)->script_record != *script) {
        Script_Request(*script);
        SELF(Actor)->script_record = *script;
    }
    if (g_PartyLeaderStep[0] == 3) {
        Script_AnimStepLoop();
    }

    if (g_AreaSceneMode == 1) {
        SELF(Actor)->tint.delta.r = 0x7F;
        SELF(Actor)->tint.delta.g = -0x80;
        SELF(Actor)->tint.delta.b = -0x80;
        g_AreaSceneMode           = 0;
    } else {
        SELF(Actor)->tint.delta.r = 0;
        SELF(Actor)->tint.delta.g = 0;
        SELF(Actor)->tint.delta.b = 0;
    }

    vertex                    = g_ScratchPadVectors;
    screen                    = g_ScratchPadScreen;
    /* Stored through a pointer: a member store lets the scroll loads move above it. */
    out                       = &SELF(Actor)->sort_key;
    *out                      = 0x3200;
    vertex->vx                = (s16)(((((g_AreaScrollTargetX - 1) & 0xFFFFFF) + 1) >> 9) - AREA_CELL_ORIGIN);
    g_ScratchPadVectors[0].vy = (s16)(((((g_AreaScrollTargetY - 1) & 0xFFFFFF) + 1) >> 9) - AREA_CELL_ORIGIN);
    g_ScratchPadVectors[0].vz = (s16)(-COORD_INT(g_Game.members[0].pos.z) / 2);
    RotTransPers(vertex, (s32*)screen, &depth, &flag);

    SELF(Actor)->screen_x = 0xA0;
    if (g_Game.members[0].vars[2] != 0) {
        SELF(Actor)->screen_y                   = g_ScratchPadScreen[1];
        g_Game.members[0].screen_y.signed_value = g_ScratchPadScreen[1];
    } else {
        SELF(Actor)->screen_y = g_Game.members[0].screen_y.signed_value;
    }

    if (g_AreaGridActorCount < 0x28) {
        count                   = g_AreaGridActorCount;
        g_AreaGridActorCount    = count + 1;
        g_AreaGridActors[count] = (sptr)g_Self;
    }

    if (g_AreaSceneMode == 2) {
        tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
        GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT, tpage);
        tile = GFX_CURSOR(TILE);
        SetTile(tile);
        PSX_SET_SEMI_TRANSPARENT(tile);
        setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
        setWH(tile, HOOK_VIEWPORT_WIDTH(), SCREEN_HEIGHT);
        setRGB0(tile, 0xFF, 0, 0);
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(TILE));
        g_AreaSceneMode = 0;
    }
}

/* Draws the area 189 sky: the textured band and the white haze tile, two rows of sky quads coloured
 * by the desert clock, the stars, two layers of four haze bands, and the two glows by the target cell. */
/* func_801F3800 */
MATCH static void Area_DesertMapSkyDraw(void) {
    RECT*     window;
    POLY_FT4* prim;
    TILE*     tile;
    POLY_G4*  quad;
    POLY_G4*  first;
    s32       shade;
    s32       scale;
    s32       dist;
    s32       dx;
    s32       dy;
    s32       phase;
    s32       i;
    s32       j;
    s16*      ty;
    s16*      tx;

    window          = GFX_CURSOR(RECT);
    g_GfxPrimCursor = (u8*)(window + 1);
    /* Open-coded: setRECT stores w before h, retail stores h first. */
    window->x       = 32;
    window->y       = 0;
    window->h       = 32;
    window->w       = 32;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), window);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0x5A, HOOK_VIEWPORT_WIDTH(), 0x20);
    setUVWH(prim, 0, 0, 0xFF, 0x40);
    prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    prim->clut  = getClut(0, 0x1E4);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_FT4));

    window          = GFX_CURSOR(RECT);
    g_GfxPrimCursor = (u8*)(window + 1);
    /* Open-coded for the same h-before-w order. */
    window->x       = 0;
    window->y       = 0;
    window->h       = 256;
    window->w       = 256;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), window);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 320, 256), NULL);
    Area_ReservePrimBytes(sizeof(DR_MODE));

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, HOOK_VIEWPORT_LEFT(), 0x32);
    setWH(tile, HOOK_VIEWPORT_WIDTH(), 0x28);
    setRGB0(tile, 0xFF, 0xFF, 0xFF);
    Area_ReservePrimBytes(sizeof(TILE));

    if (g_SaveData.desert.clock < 0x1B0) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[0].vy = g_ScratchPadVectors[0].vz = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[1].vz = 0x80;
    } else if (g_SaveData.desert.clock < 0x1E0) {
        shade                     = (g_SaveData.desert.clock - 0x1B0) / 3;
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[0].vy = g_ScratchPadVectors[0].vz = shade * 8;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[1].vz = 0x80 - shade * 8;
        Area_PaletteApplyTint(0, 6, shade * 4 / 10 - 6, shade / 8 - 2, 0);
    } else if (g_SaveData.desert.clock < 0x390) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[0].vy = g_ScratchPadVectors[0].vz = 0x80;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[1].vz = 0;
    } else {
        shade = (g_SaveData.desert.clock - 0x390) / 3;
        phase = shade - 6;
        CLAMP_MIN(phase, 0);
        g_ScratchPadVectors[0].vx = 0x80 - phase * 12;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[0].vz = 0x80 - shade * 8;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[1].vz = shade * 8;
        Area_PaletteApplyTint(0, 6, g_AreaDesertMapSkyTints[shade][0], g_AreaDesertMapSkyTints[shade][1],
                              g_AreaDesertMapSkyTints[shade][2]);
    }

    for (j = 0; j < 2; j++) {
        for (i = DECOMP_WS_CLOUD_START(); i < 3; i++) {
            prim = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setXYWH(prim, (((g_AreaCameraAngle.vz * 5) >> 4) & BYTE_MASK) + (i - 1) * 0x100, 0, 0x100, 0x5A);
            setRGB0(prim, g_ScratchPadVectors[j].vx, g_ScratchPadVectors[j].vy, g_ScratchPadVectors[j].vz);
            prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 448, 256);
            prim->clut  = getClut(0, j + 0x1E6);
            setUVWH(prim, 0, j * 0x60, 0xFF, 0x5A);
            Area_ReservePrimBytes(sizeof(POLY_FT4));
        }
    }

    scale = g_ScratchPadVectors[1].vx;
    if (scale != 0) {
        Area_DesertMapSkyDrawStars(scale);
    }

    for (j = 0; j < 2; j++) {
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, j + 1, 320, 256), NULL);
        Area_ReservePrimBytes(sizeof(DR_MODE));
        first = GFX_CURSOR(POLY_G4);
        for (i = 0; i < 4; i++) {
            quad = &first[i];
            SetPolyG4(quad);
            PSX_SET_SEMI_TRANSPARENT(quad);
            setXY4(quad, DECOMP_WS_LEFT_IF(i == 0, g_AreaDesertMapSkyEdgesX[i]), 0x5A,
                   DECOMP_WS_RIGHT_IF(i == 3, g_AreaDesertMapSkyEdgesX[i + 1]), 0x5A,
                   DECOMP_WS_LEFT_IF(i == 0, g_AreaDesertMapSkyEdgesX[i]), g_AreaDesertMapSkyEdgesY[i],
                   DECOMP_WS_RIGHT_IF(i == 3, g_AreaDesertMapSkyEdgesX[i + 1]), g_AreaDesertMapSkyEdgesY[i + 1]);
            setRGB0(quad, g_ScratchPadVectors[j].vx, g_ScratchPadVectors[j].vy, g_ScratchPadVectors[j].vz);
            setRGB1(quad, g_ScratchPadVectors[j].vx, g_ScratchPadVectors[j].vy, g_ScratchPadVectors[j].vz);
            setRGB2(quad, 0, 0, 0);
            setRGB3(quad, 0, 0, 0);
            Area_ReservePrimBytes(sizeof(POLY_G4));
        }
    }

    tx    = &COORD_INT(g_AreaScrollTargetCoordX);
    dist  = abs(*tx - 0x1780);
    ty    = &COORD_INT(g_AreaScrollTargetCoordY);
    shade = 0xC0 - (dist + abs(*ty - 0x1380)) / 3;
    shade = MIN(0x80, shade);
    shade = MAX(0, shade);
    if (shade != 0) {
        Area_DesertMapSkyDrawGlow(shade,
                                  ((((g_AreaCameraAngle.vz + ANGLE_180) & ANGLE_MASK) - ANGLE_90) * 5 >> 4) - 0x28);
    }

    if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 4) != 0) {
        dx    = *tx - 0x1780;
        dy    = *ty;
        shade = 0x100 - (abs(dx) + abs(dy - 0xE00)) / 4;
        shade = MIN(0x80, shade);
        shade = MAX(0, shade);
        if (shade != 0) {
            Area_DesertMapSkyDrawGlow(
                shade,
                ((((g_AreaCameraAngle.vz + ratan2(dx, -dy) - ANGLE_90) & ANGLE_MASK) - ANGLE_45) * 10 >> 5) - 0x28);
        }
    }
}

/* func_801F4150 */
MATCH static void Area_DesertMapSkyDrawGlow(s32 shade, s32 x) {
    POLY_FT4* prim;
    s32       i;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXYWH(prim, x, 0x48, 0x4E, 0x1E);
    setRGB0(prim, shade, shade, shade);
    prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 448, 256);
    prim->clut  = getClut(0, 0x1E8);
    setUVWH(prim, 0, 0xC0, 0x4F, 0x1F);
    Area_ReservePrimBytes(sizeof(POLY_FT4));

    for (i = 0; i < 2; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXYWH(prim, x, 0x48, 0x4E, 0x1E);
        setRGB0(prim, g_ScratchPadVectors[i].vx * shade / 0x80, g_ScratchPadVectors[i].vy * shade / 0x80,
                g_ScratchPadVectors[i].vz * shade / 0x80);
        prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 448, 256);
        prim->clut  = getClut(0, i + 0x1E6);
        setUVWH(prim, i * 0x50, 0xC0, 0x4F, 0x1F);
        Area_ReservePrimBytes(sizeof(POLY_FT4));
    }
}

/* Draws the rain sheet: three placed tiles and a three-tile column stepping down the screen. */
/* func_801F43E8 */
MATCH static void Area_DesertMapSkyDrawStars(s32 scale) {
    TILE_1* tile;
    s16     cell_y;
    s32     x;
    s16     y;
    s32     tile_y;
    s32     cy;
    s32     dx;
    s32     dy;
    u32     angle;
    s32     step;
    s32     i;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_ReservePrimBytes(sizeof(TILE_1));
    tile = GFX_CURSOR(TILE_1);
    SetTile1(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, (((g_AreaCameraAngle.vz + ANGLE_45) & 0xFFFu) * 5) >> 4, 0x2D);
    setRGB0(tile, ((scale << 8) - scale) / 128, (RANDOM_MASK(0x7F)) * scale / 128, (RANDOM_MASK(0x7F)) * scale / 128);
    Area_ReservePrimBytes(sizeof(TILE_1));
    Area_DesertMapSkyDrawTwinkle(tile);

    cell_y   = COORD_INT(g_AreaScrollTargetCoordY);
    tile     = GFX_CURSOR(TILE_1);
    y        = cell_y / 85 - 1;
    tile->y0 = y;
    if ((u16)y < 0x5A) {
        SetTile1(tile);
        PSX_SET_SEMI_TRANSPARENT(tile);
        tile->x0 = (((g_AreaCameraAngle.vz + ANGLE_90) & 0xFFFu) * 5) >> 4;
        setRGB0(tile, ((scale << 8) - scale) / 128, (RANDOM_MASK(0x7F)) * scale / 128,
                (RANDOM_MASK(0x7F)) * scale / 128);
        Area_ReservePrimBytes(sizeof(TILE_1));
        Area_DesertMapSkyDrawTwinkle(tile);
    }

    dy = 0x1400;
    dy -= COORD_INT(g_AreaScrollTargetCoordY);
    dy   = abs(dy);
    tile = GFX_CURSOR(TILE_1);
    y    = dy * dy / 98304;
    if ((COORD_INT(g_AreaScrollTargetCoordX) >> 8) >= 0xF) {
        y = (COORD_INT(g_AreaScrollTargetCoordX) - 0xF00) / 25 + (s16)(y + 8);
    } else {
        y = y + 8;
    }
    tile->y0 = y;
    if ((u16)y < 0x5A) {
        SetTile1(tile);
        PSX_SET_SEMI_TRANSPARENT(tile);
        tile->x0 = (((g_AreaCameraAngle.vz - ANGLE_45) * 5) >> 4) + (COORD_INT(g_AreaScrollTargetCoordY) - 0x1480) / 17;
        setRGB0(tile, ((rand() + 0x80) & BYTE_MASK) * scale / 128, ((rand() + 0x80) & BYTE_MASK) * scale / 128,
                ((rand() + 0x80) & BYTE_MASK) * scale / 128);
        Area_ReservePrimBytes(sizeof(TILE_1));
        Area_DesertMapSkyDrawTwinkle(tile);
    }

    dx = abs(COORD_INT(g_AreaScrollTargetCoordX) - 0x1480);
    dy = abs(COORD_INT(g_AreaScrollTargetCoordY) - 0x1380);
    dx = dx > 0x900 ? 0x900 : dx;
    dy = dy > 0x400 ? 0x400 : dy;
    dx = (0xD00 - (dx + dy)) / 43 + 0x14;
    dx = dx < 0x28 ? 0x28 : dx;
    x  = COORD_INT(g_AreaScrollTargetCoordX);
    CLAMP_MIN(x, 0xB00);
    x  = x > 0x1E00 ? 0x1E00 : x;
    cy = COORD_INT(g_AreaScrollTargetCoordY);
    CLAMP_MIN(cy, 0xF00);
    cy = cy > 0x1800 ? 0x1800 : cy;
    for (i = 0, step = 0, tile_y = dx; i < 3; i++) {
        tile     = GFX_CURSOR(TILE_1);
        tile->y0 = tile_y;
        if ((s16)tile_y < 0x5A) {
            SetTile1(tile);
            PSX_SET_SEMI_TRANSPARENT(tile);
            angle    = g_AreaCameraAngle.vz + ratan2(cy - 0x1380, x - 0x1480) + 0x633;
            tile->x0 = ((angle & ANGLE_MASK) * 5 >> 4) - step;
            setRGB0(tile, (RANDOM_MASK(0x7F)) * scale / 128, (RANDOM_MASK(0x7F)) * scale / 128,
                    ((scale << 8) - scale) / 128);
            Area_ReservePrimBytes(sizeof(TILE_1));
        }
        step += 0xA;
        tile_y += 8;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ReservePrimBytes.inc.c"

/* Bilinear height of the map cell at the 16.16 point from its four corner heights. */
/* func_801F4A04 */
MATCH static s16 Area_DesertMapSampleHeight(s32 x, s32 y) {
    s32   cell_x;
    s32   cell_y;
    u8    block;
    s32   row;
    s32   col;
    s32   cell_index;
    u32   packed;
    s8    c0;
    s8    c1;
    s8    c2;
    s8    c3;
    s32   height;
    Coord x_pos;
    Coord y_pos;

    x_pos.fixed = x + COORD_HALF;
    cell_x      = COORD_INT(x_pos);
    y_pos.fixed = y + COORD_HALF;
    cell_y      = COORD_INT(y_pos);
    block       = g_AreaDesertMapBlockGrid[(cell_y & 0xF0) | ((cell_x & 0xF0) >> 4)];
    row         = cell_y & 0xF;
    col         = cell_x & 0xF;
    cell_index  = ((block & 0xF0) | row) * 0x60 + ((block & 0xF) << 4 | col);
    packed      = ((AreaCellCorners*)(AREA_MAP_BUNDLE + 1))[cell_index].word;

    c0 = (s8)packed;
    c1 = (s8)(packed >> 8);
    c2 = (s8)(packed >> 16);
    c3 = (s8)(packed >> 24);

    if (COORD_FRAC(x_pos) + COORD_FRAC(y_pos) <= COORD_ONE) {
        height = c0 + (c1 - c0) * COORD_FRAC(x_pos) / COORD_ONE + (c2 - c0) * COORD_FRAC(y_pos) / COORD_ONE;
    } else {
        height = c3 - (c3 - c2) * (COORD_ONE - COORD_FRAC(x_pos)) / COORD_ONE -
                 (c3 - c1) * (COORD_ONE - COORD_FRAC(y_pos)) / COORD_ONE;
    }
    return height << 5;
}

/* func_801F4B64 */
MATCH static void Area_DesertMapSkyDrawTwinkle(TILE_1* source) {
    TILE_1* tile;
    s32     i;

    for (i = 0; i < AREA189_TWINKLE_COUNT; i++) {
        tile = GFX_CURSOR(TILE_1);
        SetTile1(tile);
        PSX_SET_SEMI_TRANSPARENT(tile);
        setXY0(tile, source->x0 + g_AreaDesertMapTwinkleOffsets[i].x, source->y0 + g_AreaDesertMapTwinkleOffsets[i].y);
        setRGB0(tile, source->r0 >> 2, source->g0 >> 2, source->b0 >> 2);
        Area_ReservePrimBytes(sizeof(TILE_1));
    }
}

/* func_801F4C38 */
MATCH void Area_DesertMapInit(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 130)) {
        g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    }
}

/* func_801F4C70 */
MATCH void Area_StartEvent32(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x32, 0);
    }
}

/* func_801F4CC0 */
MATCH void Area_StartEvent32Step1(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x32, 1);
    }
}

/* func_801F4D14 */
MATCH void Area_DesertMapReturnEvent(void) {
    u8* flags;

    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        Game_ClearScriptActive();
        flags  = &g_ScenarioState.flags_01;
        *flags = *flags & 0xFE;
        if (g_SaveData.scene_event.step != 0) {
            Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD(24), TO_COORD(48), FACING_UP);
        } else {
            Game_RequestAreaChange(AREA_ID_DESERT_ENTRANCE_CAMP, TO_COORD(26) + COORD_HALF, TO_COORD(28), FACING_UP);
        }
        g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
        g_SaveData.scene_event.step = 0;
    }
}

/* func_801F4D9C */
MATCH static void Area_DesertMapLeaderUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDesertMapLeaderStepHandlers, SELF(Actor)->header.step);
}

/* Start the Desert of Death walk: camera, leader height and the encounter pace from the party equipment. */
/* func_801F4DE0 */
MATCH void Area_DesertMapLeaderStart(void) {
    s32 value;
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    u8* flags;

    SetGeomOffset(0xA0, 0xB9);
    SetGeomScreen(0x12C);
    g_AreaCameraAngle.vx     = -0x2EE;
    SELF(Actor)->direction   = g_SaveData.return_point.facing;
    g_AreaCameraAngleZ       = ((0x12 - g_SaveData.return_point.facing) & 0xF) << 8;
    g_AreaScrollTargetX      = LOW(SELF(Actor)->pos.x.fixed);
    g_AreaScrollTargetY      = LOW(SELF(Actor)->pos.y.fixed);
    g_AreaCameraOffsetZ      = -0xD80;
    x                        = LOW(SELF(Actor)->pos.x.fixed);
    y                        = LOW(SELF(Actor)->pos.y.fixed);
    g_AreaCameraRefreshCount = 4;
    SELF(Actor)->pos.z.fixed = TO_COORD(Area_DesertMapSampleHeight(x, y));
    Actor_ClearVelocity();
    SELF(Actor)->active_flags  = 0;
    SELF(Actor)->script_record = 0;
    g_EncounterSteps           = 0;

    value = RANDOM_MASK(0x1F) + 0x96;
    count = Party_CountOrder(PARTY_ORDER_FIELD);
    for (i = 0; i < count; i++) {
        if ((Char_CountEquipped(g_Game.members[i].character_index, EQUIP_GROUP_ACCESSORY, ACCESSORY_HOLY_MANTLE) &
             BYTE_MASK) != 0) {
            break;
        }
    }
    if (i < count) {
        value <<= 1;
    }
    for (i = 0; i < count; i++) {
        if ((Char_CountEquipped(g_Game.members[i].character_index, EQUIP_GROUP_ACCESSORY, ACCESSORY_BELL_COLLAR) &
             BYTE_MASK) != 0) {
            break;
        }
    }
    if (i < count) {
        value >>= 1;
    }
    if (g_AreaSceneScriptActive == 0) {
        value <<= 1;
    }
    g_EncounterStepThreshold = value;

    flags = g_SaveData.scene_event_flags;
    SYS_ClearFlag(flags, 0x75);
    SYS_ClearFlag(flags, 0x76);
    SYS_ClearFlag(flags, 0x8B);
    SYS_ClearFlag(flags, 0x8C);
    SYS_ClearFlag(flags, 0x8D);
    SYS_ClearFlag(flags, 0x8E);
    SELF(Actor)->header.step += 1;
}

/* Project the leader onto the screen, then pick its next step from the two scenario flags. */
/* func_801F5038 */
MATCH void Area_DesertMapLeaderProject(void) {
    u8* flags;
    s32 depth;
    s32 flag;

    setVector(&g_ScratchPadVectors[0], (s16)(((((g_AreaScrollTargetX - 1) & 0xFFFFFF) + 1) >> 9) - AREA_CELL_ORIGIN),
              (s16)(((((g_AreaScrollTargetY - 1) & 0xFFFFFF) + 1) >> 9) - AREA_CELL_ORIGIN),
              -COORD_INT(SELF(Actor)->pos.z) / 2);
    RotTransPers(&g_ScratchPadVectors[0], (s32*)g_ScratchPadScreen, &depth, &flag);

    flags                 = g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH];
    SELF(Actor)->screen_y = g_ScratchPadScreen[1];
    SELF(Actor)->vel.z    = 0;
    if (SYS_TestFlag(flags, 9) != 0 && SYS_TestFlag(flags, 10) == 0) {
        g_SpawnedActors[0].header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->header.step = 3;
        SELF(Actor)->vel.y       = -0x2000;
        SELF(Actor)->timer       = 120;
        g_ScenarioState.timer    = 60;
    } else {
        SELF(Actor)->header.step = 2;
    }
}

/* Runs one step of the talk-and-turn phase: the pad's turn step decides whether the
 * camera angle advances, the actor walks into the exit cells, or the area message
 * starts. Message path 2 writes the state byte through its pointer, path 3 by name. */
/* func_801F518C */
MATCH void Area_DesertMapLeaderControl(void) {
    u8*  state;
    u16* angle;
    s32  x;
    s32  y;

    if (GAME_SCRIPT_ACTIVE()) {
        return;
    }
    if (g_Game.walk_flags & AREA_WALK_ENTRY_PENDING) {
        return;
    }
    state = &g_GameRequest;
    if (*state != GAME_REQUEST_IDLE) {
        return;
    }
    if (Area_DesertMapExitButton() & BYTE_MASK) {
        return;
    }
    if (Area_DesertMapMenuButton() & BYTE_MASK) {
        return;
    }
    switch (Area_DesertMapReadDirection() & BYTE_MASK) {
        case 0:
            SELF(Actor)->timer = 0;
            Area_DesertMapLeaderHalt();
            break;
        case 1:
            g_Game.current->u.field.mode.unsigned_value = 1;
            angle                                       = &g_AreaCameraAngle.vz;
            *angle                                      = (*angle + (s8)SELF(Actor)->param.value) & 0xFFF;
            SELF(Actor)->header.step                    = 4;
            break;
        case 2:
            Area_DesertMapStartMove();
            x = SELF(Actor)->pos.x.fixed + SELF(Actor)->vel.x * SELF(Actor)->timer;
            y = SELF(Actor)->pos.y.fixed + SELF(Actor)->vel.y * SELF(Actor)->timer;
            if ((u32)((x >> 24) - 0x10) < 5 && (y >> 24) >= 0x18) {
                UI_MessageStartArea(MSG_AREA189_ASK_RETURN_BASE_CAMP);
                *state = GAME_REQUEST_MESSAGE;
                Area_DesertMapLeaderHalt();
                return;
            } else if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 4) &&
                       (u32)((x >> 24) - 0x15) < 5 && (y >> 24) < 0xF) {
                MESSAGE_START_WAIT(MSG_AREA189_ASK_RETURN_OASIS);
                Area_DesertMapLeaderHalt();
                return;
            }
            SELF(Actor)->timer--;
            Area_DesertMapStepMove();
            g_Game.current->u.field.mode.unsigned_value = 1;
            SELF(Actor)->header.step                    = 3;
            break;
    }
}

/* func_801F53E4 */
MATCH void Area_DesertMapLeaderMove(void) {
    Actor* work;

    g_Game.current->u.field.mode.unsigned_value = 1;
    work                                        = SELF(Actor);
    if (work->timer == 0) {
        Area_DesertMapStepArrive();
    } else {
        work->timer = work->timer - 1;
        Area_DesertMapStepMove();
    }
}

/* func_801F5440 */
MATCH void Area_DesertMapLeaderTurn(void) {
    Actor* work;
    u16*   angle;

    work   = SELF(Actor);
    angle  = &g_AreaCameraAngle.vz;
    *angle = (*angle + (s8)work->param.value) & ANGLE_MASK;
    if ((((0x12 - work->direction) & 0xF) << 8) == *angle) {
        g_Game.current->u.field.mode.value = 0;
        SELF(Actor)->header.step           = 2;
    }
}

/* func_801F54B0 */
MATCH static void Area_DesertMapStartMove(void) {
    s32 ground;

    SELF(Actor)->timer = 8;
    SELF(Actor)->vel.x = g_AreaDirectionOffsets[SELF(Actor)->direction].x * 2;
    SELF(Actor)->vel.y = g_AreaDirectionOffsets[SELF(Actor)->direction].y * 2;
    ground             = Area_DesertMapSampleHeight(SELF(Actor)->pos.x.fixed + SELF(Actor)->vel.x * SELF(Actor)->timer,
                                                    SELF(Actor)->pos.y.fixed + SELF(Actor)->vel.y * SELF(Actor)->timer);
    SELF(Actor)->vel.z = (TO_COORD(ground) - SELF(Actor)->pos.z.fixed) / SELF(Actor)->timer;
}

/* func_801F559C */
MATCH static void Area_DesertMapStepMove(void) {
    Actor* work;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    g_AreaScrollTargetCoordX.fixed = work->pos.x.fixed;
    work->pos.y.fixed += work->vel.y;
    g_AreaScrollTargetCoordY.fixed = work->pos.y.fixed;
    g_AreaCameraRefreshCount       = 2;
    work->pos.z.fixed += work->vel.z;
}

/* The desert walk step: the day clock, the reserve, the random encounters and the step flags. */
/* func_801F5600 */
MATCH static void Area_DesertMapStepArrive(void) {
    s32 i;

    Actor_ClearVelocity();
    g_EncounterSteps++;
    g_SaveData.desert.clock++;
    if (g_SaveData.desert.clock == 0x1E0) {
        if (g_SaveData.desert.reserve != 0) {
            g_SaveData.desert.reserve += 8;
        }
        g_AreaSceneScriptActive = 0;
        g_ScenarioState.flags_01 &= 0xFE;
        MESSAGE_START_WAIT(5);
    }
    if (g_SaveData.desert.clock == 0x3C0) {
        if (g_SaveData.desert.reserve != 0) {
            g_SaveData.desert.reserve += 8;
        }
        g_SaveData.desert.clock = 0;
        g_AreaSceneScriptActive = 1;
        g_ScenarioState.flags_01 |= 1;
        g_SaveData.desert.days++;
        MESSAGE_START_WAIT(6);
    }
    if (g_SaveData.desert.reserve != 0) {
        for (i = 0; i < (g_AreaSceneScriptActive == 0 ? 3 : 1); i++) {
            if (g_SaveData.desert.reserve != 0) {
                g_SaveData.desert.reserve--;
            }
        }
        g_AreaDesertThirstSteps  = 0;
        g_AreaDesertDrainCounter = 0;
        if (g_SaveData.desert.reserve == 0) {
            MESSAGE_START_WAIT(1);
        }
    } else {
        if (LOBU(g_AreaDesertThirstSteps) >= RANDOM_MASK(7) + g_AreaSceneScriptActive * 20 + 7) {
            g_AreaDesertThirstSteps = 0;
            if (LOBU(g_AreaDesertDrainCounter) >= 4) {
                Char_AddFatigue();
                g_AreaSceneMode = 2;
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0xB));
                g_AreaDesertDrainCounter = 0;
            } else {
                Area_DesertMapDrainHP();
                g_AreaSceneMode = 1;
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 8));
                g_AreaDesertDrainCounter = g_AreaDesertDrainCounter + 1;
            }
        } else {
            g_AreaDesertThirstSteps = g_AreaDesertThirstSteps + 1;
        }
    }
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 4) == 0 &&
            (u32)((COORD_INT(SELF(Actor)->pos.x) >> 8) - 0x16) < 2 && (COORD_INT(SELF(Actor)->pos.y) >> 8) < 0x11) {
            Scene_BeginManmoFight();
        } else if (Area_TestStepHooks(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) == 0) {
            if ((COORD_INT(SELF(Actor)->pos.x) >> 8) < 10) {
                COORD_INT(SELF(Actor)->pos.x) += 0x100;
            }
            if ((COORD_INT(SELF(Actor)->pos.y) >> 8) < 14) {
                COORD_INT(SELF(Actor)->pos.y) += 0x100;
            }
            if ((COORD_INT(SELF(Actor)->pos.x) >> 8) >= 31) {
                COORD_INT(SELF(Actor)->pos.x) -= 0x100;
            }
            if ((COORD_INT(SELF(Actor)->pos.y) >> 8) >= 25) {
                COORD_INT(SELF(Actor)->pos.y) -= 0x100;
            }
            g_AreaScrollTargetCoordX.fixed = SELF(Actor)->pos.x.fixed;
            g_AreaCameraRefreshCount       = 2;
            g_AreaScrollTargetCoordY.fixed = SELF(Actor)->pos.y.fixed;
            if ((g_Game.flags & 0x20) == 0 && (u16)g_EncounterSteps >= g_EncounterStepThreshold) {
                g_EncounterSteps = 0;
                if ((COORD_INT(SELF(Actor)->pos.x) >> 8) == 0x0B && (COORD_INT(SELF(Actor)->pos.y) >> 8) == 0x0F) {
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x75);
                }
                if ((COORD_INT(SELF(Actor)->pos.x) >> 8) == 0x15 && (COORD_INT(SELF(Actor)->pos.y) >> 8) == 0x11) {
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x76);
                }
                if ((COORD_INT(SELF(Actor)->pos.x) >> 8) == 0x0C && (COORD_INT(SELF(Actor)->pos.y) >> 8) == 0x14) {
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x8B);
                }
                if ((COORD_INT(SELF(Actor)->pos.x) >> 8) == 0x10 && (COORD_INT(SELF(Actor)->pos.y) >> 8) == 0x11) {
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x8C);
                }
                if ((COORD_INT(SELF(Actor)->pos.x) >> 8) == 0x1D && (COORD_INT(SELF(Actor)->pos.y) >> 8) == 0x17) {
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x8D);
                }
                if ((COORD_INT(SELF(Actor)->pos.x) >> 8) == 0x14 && (COORD_INT(SELF(Actor)->pos.y) >> 8) == 0x14) {
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x8E);
                }
                g_GameEntryAreaId = AREA_ID_DESERT_BATTLEFIELD;
                g_GameEntryPosX   = TO_COORD(25);
                g_GameEntryPosY   = TO_COORD(25);
                g_GameEntryFacing = 4;
                g_SaveData.return_point.facing =
                    (SELF(Actor)->direction + g_AreaReturnFacingJitters[RANDOM_MASK(3)]) & 0xF;
                Game_RequestAreaChange(g_GameEntryAreaId, g_GameEntryPosX, g_GameEntryPosY, g_GameEntryFacing);
            } else if (!GAME_SCRIPT_ACTIVE()) {
                if (!(g_Game.walk_flags & AREA_WALK_ENTRY_PENDING) &&
                    (g_Game.input & (g_InputMasks[FIELD_INPUT_INTERACT] | PADLup | PADLright | PADLleft)) != 0) {
                    Area_DesertMapLeaderControl();
                    return;
                }
            }
        }
    }
    Area_DesertMapLeaderHalt();
}

/* func_801F5D20 */
MATCH static void Area_DesertMapLeaderHalt(void) {
    Actor_ClearVelocity();
    SELF(Actor)->script_record                  = 0;
    g_Game.current->u.field.mode.unsigned_value = 0;
    SELF(Actor)->header.step                    = 2;
}

/* func_801F5D6C */
MATCH static u8 Area_DesertMapExitButton(void) {
    u8 index;

    if ((g_PadStates[0].pressed & PADstart) != 0) {
        index                           = (g_AreaSceneScriptActive < 1) ? AREA189_CAMP_EXIT_RECORD_BYTES : 0;
        g_GameEntryAreaId               = g_AreaDesertMapCampExits[index];
        g_GameEntryPosX                 = g_AreaDesertMapCampExits[index + 1] << 16;
        g_GameEntryPosY                 = g_AreaDesertMapCampExits[index + 2] << 16;
        g_GameEntryFacing               = 4;
        g_SaveData.return_point.x       = SELF(Actor)->pos.x.fixed;
        g_SaveData.return_point.y       = SELF(Actor)->pos.y.fixed;
        g_SaveData.return_point.area_id = g_GameAreaId;
        g_SaveData.return_point.pending++;
        g_SaveData.return_point.facing = (SELF(Actor)->direction + g_AreaReturnFacingJitters[RANDOM_MASK(3)]) & 0xF;
        Game_RequestAreaChange(g_GameEntryAreaId, g_GameEntryPosX, g_GameEntryPosY, g_GameEntryFacing);
        return 1;
    }
    return 0;
}

/* func_801F5EA8 */
MATCH static bool Area_DesertMapMenuButton(void) {
    if ((g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_MENU]) == 0) {
        return 0;
    }
    if (g_Game.flags & GAME_FLAG_MENU_LOCK) {
        return 0;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
    g_GameRequest            = GAME_REQUEST_MENU;
    SELF(Actor)->header.step = 2;
    return 1;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_ClearVelocity.inc.c"

/* Turns the task by the held pad direction and stores the turn step the script
 * reads: up only arms step 1 and returns 2, right and left arm steps 2 and 3,
 * step the facing and set the turn parameter. */
/* func_801F5F3C */
MATCH static s32 Area_DesertMapReadDirection(void) {
    if (g_PadStates[0].held & PADLup) {
        SELF(Actor)->script_record = 1;
        return 2;
    }
    if (g_PadStates[0].held & PADLright) {
        SELF(Actor)->script_record = 2;
        SELF(Actor)->direction     = SELF(Actor)->direction + 1;
        SELF(Actor)->param.value   = 0xF0;
    } else if (g_PadStates[0].held & PADLleft) {
        SELF(Actor)->script_record = 3;
        SELF(Actor)->direction     = SELF(Actor)->direction - 1;
        SELF(Actor)->param.value   = 0x10;
    } else {
        return 0;
    }
    SELF(Actor)->direction &= 0xF;
    return 1;
}

/* func_801F6024 */
MATCH static void Char_AddFatigue(void) {
    Character* chr;
    s32        i;
    u8         fatigue;

    i   = 0;
    chr = g_SaveData.characters;
loop:
    fatigue = chr->fatigue;
    if (fatigue < CHARACTER_FATIGUE_MAX) {
        chr->fatigue = fatigue + 1;
        Char_RebuildStats(chr);
    }
    i += 1;
    chr += 1;
    if (i < 7) {
        goto loop;
    }
}

/* func_801F6088 */
MATCH static void Area_DesertMapDrainHP(void) {
    s32 i;
    u16 amount;
    u16 loss;

    for (i = 0; i < 7; i++) {
        amount = (g_SaveData.characters[i].base.max_hp + 25) / 50;
        loss   = g_SaveData.characters[i].hp;
        if (amount < loss) {
            loss = amount;
        } else {
            loss--;
        }
        g_SaveData.characters[i].hp -= loss;
    }
}
