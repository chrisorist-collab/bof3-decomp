/* area199: one source file; the bytes show no boundary inside this image. */
#include "area199_13.h"
#include "hooks/viewport.h"

#define AREA199_SHADE_COUNT 2
#define AREA199_SIZE_COUNT  2

static void Area_DrawBackdrop(s32 y_offset);

static void Area_DrawMemberTrails(void);
static void Area_DrawLightPillar(void);
static void Area_DrawRisingGlow(void);
static void Area_DrawShadedRing(s32 x, s32 y, s32 radius, s32 shade);
static void Area_EndSaveDiscDraw(s32 x, s32 y, s32 radius, s32 shade_in);
void        Area_EndSaveClearTrails(void);

/* func_801F2C04 */
MATCH static void Area_RunSceneMode(void) {
    Callback handler;

    handler = g_AreaEndSaveSceneModeHandlers[g_AreaSceneMode];
    handler();
    Area_DrawMemberTrails();
    Area_DrawLightPillar();
}

/* func_801F2C50 */
MATCH static void Area_EndSaveWaitCamera(void) {
    if (g_AreaCameraX == 0x16FF) {
        SELF(Actor)->header.step = 4;
    }
}

/* func_801F2C7C */
MATCH static void Area_EndSaveOverlaySlide(void) {
    s32 x;

    x                        = SELF(Actor)->pos.x.fixed - ((g_FrameCount & 0x3) < 1);
    SELF(Actor)->pos.x.fixed = x;
    Area_DrawBackdrop(x);
}

/* func_801F2CC0 */
MATCH void Area_EndSaveDrawBackdropStatic(void) {
    Area_DrawBackdrop(0);
}

/* func_801F2CE0 */
MATCH void Area_EndSaveScrollBackdrop(void) {
    Actor* actor = SELF(Actor);
    s32    y     = actor->pos.y.fixed;

    if (y > 256) {
        Area_DrawRisingGlow();
    } else if (y > 128) {
        Area_DrawRisingGlow();
        SELF(Actor)->pos.y.fixed += 2;
    } else {
        actor->pos.y.fixed = y > 96 ? y + 2 : y + 1;
    }
    Area_DrawBackdrop(SELF(Actor)->pos.y.fixed);
}

/* func_801F2D7C */
MATCH static void Area_EndSaveResetTrails(void) {
    Actor* work;

    do {
        work                           = SELF(Actor);
        g_AreaSceneMode                = 0;
        work->pos.x.fixed              = 0x54;
        work->pos.y.fixed              = 0;
        work->pos.z.fixed              = 0;
        g_Area199TrailCells[0][0].x    = 0x7E;
        g_Area199TrailCells[0][0].y    = 0x14;
        g_Area199TrailCells[0][0].flag = 1;
        g_Area199TrailCells[0][1].x    = 0x54;
        g_Area199TrailCells[0][1].y    = 0x13;
        g_Area199TrailCells[0][1].flag = 0;
    } while (0);
}

/* func_801F2DE8 */
MATCH void Area_EndSaveStartSlide(void) {
    Area_EndSaveClearTrails();
    g_AreaSceneMode = 1;
}

/* func_801F2E14 */
MATCH void Area_EndSaveClearTrails(void) {
    s32 i;
    s32 j;
    u8  fill;

    i    = 0;
    fill = 0xFF;
    do {
        g_AreaEndSaveTrailHeads[i] = 0;
        j                          = 0x1F;
        do {
            g_Area199TrailCells[j][i].x = fill;
            j -= 1;
        } while (j >= 0);
        i += 1;
    } while (i < AREA199_TRAIL_MEMBER_COUNT);
    g_Area199TrailCells[0][0].flag = 1;
    g_Area199TrailCells[0][1].flag = 0;
    g_AreaSceneMode                = 0;
}

/* Draws the area backdrop: the two opening panels, then the cell sprites of the payload table,
 * scrolled by y_offset. */
/* func_801F2E80 */
MATCH static void Area_DrawBackdrop(s32 y_offset) {
    RECT*     window;
    POLY_FT4* prim;
    s32       i;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }
    window          = GFX_CURSOR(RECT);
    g_GfxPrimCursor = (u8*)(window + 1);
    window->x       = 0x10;
    window->y       = 0;
    window->h       = 0x10;
    window->w       = 0x10;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 576, 256), window);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, 0x100, 0, HOOK_VIEWPORT_LEFT(), 0x100, 0x100, 0x100);
    setUV4(prim, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
    prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 576, 256);
    prim->clut  = getClut(0, 487);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_FT4));

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    setXY4(prim, 0x100, 0, HOOK_VIEWPORT_RIGHT(), 0, 0x100, 0x100, HOOK_VIEWPORT_RIGHT(), 0x100);
    setUV4(prim, 0, 0, 0x40, 0, 0, 0xFF, 0x40, 0xFF);
    prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 576, 256);
    prim->clut  = getClut(0, 487);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_FT4));

    window          = GFX_CURSOR(RECT);
    g_GfxPrimCursor = (u8*)(window + 1);
    window->x       = 0;
    window->y       = 0;
    window->h       = 0x100;
    window->w       = 0x100;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 576, 256), window);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    for (i = 0; i < AREA199_BACKDROP_SPRITE_COUNT; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        setXY4(prim, g_AreaEndSaveCellSprites[i].x, g_AreaEndSaveCellSprites[i].y + y_offset,
               g_AreaEndSaveCellSprites[i].x + g_AreaEndSaveCellSprites[i].w, g_AreaEndSaveCellSprites[i].y + y_offset,
               g_AreaEndSaveCellSprites[i].x, g_AreaEndSaveCellSprites[i].y + y_offset + g_AreaEndSaveCellSprites[i].h,
               g_AreaEndSaveCellSprites[i].x + g_AreaEndSaveCellSprites[i].w,
               g_AreaEndSaveCellSprites[i].y + y_offset + g_AreaEndSaveCellSprites[i].h);
        setUV4(prim, g_AreaEndSaveCellSprites[i].u, g_AreaEndSaveCellSprites[i].v,
               g_AreaEndSaveCellSprites[i].u + g_AreaEndSaveCellSprites[i].u_size, g_AreaEndSaveCellSprites[i].v,
               g_AreaEndSaveCellSprites[i].u, g_AreaEndSaveCellSprites[i].v + g_AreaEndSaveCellSprites[i].v_size,
               g_AreaEndSaveCellSprites[i].u + g_AreaEndSaveCellSprites[i].u_size,
               g_AreaEndSaveCellSprites[i].v + g_AreaEndSaveCellSprites[i].v_size);
        prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, (g_AreaEndSaveCellSprites[i].page << 7) + 0x140, 256);
        prim->clut  = getClut(0, g_AreaEndSaveCellSprites[i].page + 0x1E5);
        GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_FT4));
    }
}

#define AREA199_TRAIL_PART_WORD ((0x2580u << 16) | 0x8000u)

/* Stages each member's walked cells and draws both trail rows at every live cell. */
/* func_801F3398 */
MATCH static void Area_DrawMemberTrails(void) {
    POLY_FT4* prim;
    POLY_FT4* quad;
    POLY_FT4* below;
    s32       member;
    s32       slot;
    s32       i;
    s32       x;

    for (member = 0; member < AREA199_TRAIL_MEMBER_COUNT; member++) {
        if (g_Area199TrailCells[g_AreaEndSaveTrailHeads[member]][member].x >
            (x = FIX_INT(g_Actors[member + 1].pos.x.fixed + 0x4000))) {
            slot                                = (g_AreaEndSaveTrailHeads[member] + 1) & 0x1F;
            g_Area199TrailCells[slot][member].x = x;
            g_Area199TrailCells[slot][member].y = COORD_INT(g_Actors[member + 1].pos.y);
            g_Area199TrailCells[slot][member].flag =
                (g_Area199TrailCells[g_AreaEndSaveTrailHeads[member]][member].flag - 1) & 1;
            g_AreaEndSaveTrailHeads[member] = slot;
        }

        for (i = 0; i < AREA199_TRAIL_SLOT_COUNT; i++) {
            quad = Area_CellFindQuad(g_Area199TrailCells[i][member].x, g_Area199TrailCells[i][member].y);
            if (quad == NULL) {
                continue;
            }
            prim = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(prim);
            SetShadeTex(prim, 1);
            LOWU(prim->x0) = LOWU(quad->x0);
            LOWU(prim->x1) = LOWU(quad->x1);
            LOWU(prim->x2) = LOWU(quad->x2);
            LOWU(prim->x3) = LOWU(quad->x3);
            Area_ApplyTileToQuad(AREA199_TRAIL_PART_WORD + g_AreaEndSaveTrailTiles[member].top +
                                     g_Area199TrailCells[i][member].flag,
                                 prim, 1);
            Area_CellAddPrim(TO_COORD(g_Area199TrailCells[i][member].x), TO_COORD(g_Area199TrailCells[i][member].y), 0,
                             sizeof(POLY_FT4));

            below = Area_CellFindQuad(g_Area199TrailCells[i][member].x,
                                      g_Area199TrailCells[i][member].y + g_AreaEndSaveTrailStepY[member]);
            if (below == NULL) {
                continue;
            }
            prim = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(prim);
            SetShadeTex(prim, 1);
            LOWU(prim->x0) = LOWU(below->x0);
            LOWU(prim->x1) = LOWU(below->x1);
            LOWU(prim->x2) = LOWU(below->x2);
            LOWU(prim->x3) = LOWU(below->x3);
            Area_ApplyTileToQuad(AREA199_TRAIL_PART_WORD + g_AreaEndSaveTrailTiles[member].bottom +
                                     g_Area199TrailCells[i][member].flag,
                                 prim, 1);
            Area_CellAddPrim(TO_COORD(g_Area199TrailCells[i][member].x),
                             TO_COORD(g_Area199TrailCells[i][member].y + g_AreaEndSaveTrailStepY[member]), 0,
                             sizeof(POLY_FT4));
        }
    }
}

/* Draws the rising glow: a disc that grows and brightens with the timer and four rings that close in on it. */
/* func_801F36DC */
MATCH static void Area_DrawRisingGlow(void) {
    s32 radius;
    s32 size;

    GFX_ADD_DITHERED_DRAW_MODE(4, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256));

    if (SELF(Actor)->timer < 0xFF) {
        SELF(Actor)->timer++;
    }

    if (SELF(Actor)->timer < 21) {
        radius = 0x20;
    } else {
        radius = (SELF(Actor)->timer - 0x14) * 20 + 0x20;
    }
    radius = MIN(0x1F4, radius);
    if (SELF(Actor)->timer >= 21) {
        size = (SELF(Actor)->timer - 0x14) * 12 + 0x80;
    } else {
        size = 0x80;
    }
    size = MIN(0xFF, size);
    Area_EndSaveDiscDraw(0x82, SELF(Actor)->timer + 0xA, radius, size);

    size = SELF(Actor)->timer * 12;
    size = MIN(0x30, size);

    Area_DrawShadedRing(0x82 + rsin(0x100) * (0x10E - SELF(Actor)->timer * 9) / ONE,
                        SELF(Actor)->timer + 0xA + rcos(0x100) * (0x10E - SELF(Actor)->timer * 9) / ONE, 0x40, size);
    Area_DrawShadedRing(0x82 + rsin(0x100) * (0xF0 - SELF(Actor)->timer * 8) / ONE,
                        SELF(Actor)->timer + 0xA + rcos(0x100) * (0xF0 - SELF(Actor)->timer * 8) / ONE, 0x20, size);
    Area_DrawShadedRing(0x82 + rsin(0x100) * (0xB4 - SELF(Actor)->timer * 6) / ONE,
                        SELF(Actor)->timer + 0xA + rcos(0x100) * (0xB4 - SELF(Actor)->timer * 6) / ONE, 8, size);
    Area_DrawShadedRing(0x82 + rsin(0x100) * (0x78 - SELF(Actor)->timer * 4) / ONE,
                        SELF(Actor)->timer + 0xA + rcos(0x100) * (0x78 - SELF(Actor)->timer * 4) / ONE, 0x10, size);
}

/* Draws a shaded ring around a screen position. */
/* func_801F3AB0 */
MATCH static void Area_DrawShadedRing(s32 x, s32 y, s32 radius, s32 shade) {
    POLY_G4* quad;
    s32      i;

    i = 0;
    do {
        quad = GFX_CURSOR(POLY_G4);
        SetPolyG4(quad);
        PSX_SET_SEMI_TRANSPARENT(quad);
        setXY4(quad, x + rsin(i * 64) * (radius + 2) / ONE, y + rcos(i * 64) * (radius + 2) / ONE,
               x + rsin((i + 1) * 64) * (radius + 2) / ONE, y + rcos((i + 1) * 64) * (radius + 2) / ONE,
               x + rsin(i * 64) * radius / ONE, y + rcos(i * 64) * radius / ONE, x + rsin((i + 1) * 64) * radius / ONE,
               y + rcos((i + 1) * 64) * radius / ONE);
        setRGB0(quad, 0, 0, 0);
        setRGB1(quad, 0, 0, 0);
        setRGB2(quad, shade, shade, shade);
        setRGB3(quad, shade, shade, shade);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_G4));

        quad = GFX_CURSOR(POLY_G4);
        SetPolyG4(quad);
        PSX_SET_SEMI_TRANSPARENT(quad);
        setXY4(quad, x + rsin(i * 64) * radius / ONE, y + rcos(i * 64) * radius / ONE,
               x + rsin((i + 1) * 64) * radius / ONE, y + rcos((i + 1) * 64) * radius / ONE,
               x + rsin(i * 64) * (radius - 8) / ONE, y + rcos(i * 64) * (radius - 8) / ONE,
               x + rsin((i + 1) * 64) * (radius - 8) / ONE, y + rcos((i + 1) * 64) * (radius - 8) / ONE);
        setRGB0(quad, shade, shade, shade);
        setRGB1(quad, shade, shade, shade);
        setRGB2(quad, 0, 0, 0);
        setRGB3(quad, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_G4));
        i++;
    } while (i < 64);
}

/* func_801F3EA0 */
MATCH static void Area_EndSaveDiscDraw(s32 x, s32 y, s32 radius, s32 shade_in) {
    u8       shade = shade_in;
    POLY_G3* prim;
    s32      i;

    i = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, x, y, x + rsin(i << 6) * radius / ONE, y + rcos(i << 6) * radius / ONE,
               x + rsin((i + 1) << 6) * radius / ONE, y + rcos((i + 1) << 6) * radius / ONE);
        setRGB0(prim, shade, shade, shade);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_G3));
        i++;
    } while (i < AREA_SHADE_FAN_SEGMENTS);
}

/* Draws the two-panel light pillar: two full-texture quads per band, sliding down as the step grows. */
/* func_801F400C */
MATCH static void Area_DrawLightPillar(void) {
    RECT*     window;
    POLY_FT4* prim;
    s32       shade[AREA199_SHADE_COUNT];
    s32       size[AREA199_SIZE_COUNT];
    s32       i;

    if (SELF(Actor)->header.step == 0) {
        return;
    }
    shade[0] = (0x80 - abs(0x80 - SELF(Actor)->header.step)) >> 1;
    if (abs(0x80 - SELF(Actor)->header.step) > 0x40) {
        shade[1] = 0x80 - abs(0x80 - SELF(Actor)->header.step);
    } else {
        shade[1] = ((rcos((SELF(Actor)->header.step - 0x40) << 5) >> 7) + 0x60) >> 1;
    }
    size[0] = SELF(Actor)->header.step & 0x3F;
    size[1] = (SELF(Actor)->header.step * 2) & 0x3F;

    for (i = 0; i < 2; i++) {
        window          = GFX_CURSOR(RECT);
        g_GfxPrimCursor = (u8*)(window + 1);
        window->x       = 0;
        window->y       = 0;
        window->h       = 0x40;
        window->w       = 0x40;
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 448, 256), window);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(DR_MODE));

        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY4(prim, -size[i], size[i] - 0x20, -size[i] + 0x100, size[i] - 0x20, -size[i], size[i] + 0xE0,
               -size[i] + 0x100, size[i] + 0xE0);
        setUV4(prim, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
        setRGB0(prim, shade[i], shade[i], shade[i]);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_QUARTER, 704, 256);
        prim->clut  = getClut(0, 483);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));

        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY4(prim, 0x100 - size[i], size[i] - 0x20, 0x200 - size[i], size[i] - 0x20, 0x100 - size[i], size[i] + 0xE0,
               0x200 - size[i], size[i] + 0xE0);
        setUV4(prim, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
        setRGB0(prim, shade[i], shade[i], shade[i]);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_QUARTER, 704, 256);
        prim->clut  = getClut(0, 483);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));

        window          = GFX_CURSOR(RECT);
        g_GfxPrimCursor = (u8*)(window + 1);
        window->x       = 0;
        window->y       = 0;
        window->h       = 0x100;
        window->w       = 0x100;
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 448, 256), window);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(DR_MODE));
    }
    SELF(Actor)->header.step += 4;
}

/* func_801F4478 */
MATCH void Area_AnswerPickStep(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        g_ScenarioState.sub_step = 0;
    } else {
        g_ScenarioState.sub_step = 1;
    }
}

/* D_801F44B8 */
PORT(const)
Callback g_AreaEndSaveSceneModeHandlers[AREA199_SCENE_MODE_COUNT] = {
    Area_EndSaveWaitCamera,  Area_EndSaveOverlaySlide, Area_EndSaveDrawBackdropStatic, Area_EndSaveScrollBackdrop,
    Area_EndSaveResetTrails, Area_EndSaveStartSlide,   Area_EndSaveClearTrails};
