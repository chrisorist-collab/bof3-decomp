/* area170: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area170_13.h"

static void Area_HeShellsDrawPanel(s32 x, s32 y);
static void Area_HeShellsDrawMode(u16 line_index);
static void Area_HeShellsFillQuad(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2, s16 x3, s16 y3, u8 r, u8 g, u8 b,
                                  u8 semi_trans);
static void Area_HeShellsDrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b, u8 semi_trans);
static void Area_HeShellsDrawMark(s32 x, s32 y, s8 type);
static void Area_HeShellsFillTriangle(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2, u8 r, u8 g, u8 b, u8 semi_trans);

/* func_801F2CF8 */
MATCH static void Area_HeShellsDialUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHeShellsDialModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2D3C */
MATCH void Area_HeShellsDialStart(void) {
    SELF(Actor)->header.mode++;
    SELF(Actor)->screen_x       = 5;
    SELF(Actor)->sprite_section = &g_AreaHeShellsDialPhases[SELF(Actor)->vars[3]];
}

static inline u8* Area_HeShellsDialCell(Actor* actor) {
    return (u8*)actor->sprite_section;
}

/* func_801F2D80 */
MATCH void Area_HeShellsDialInput(void) {
    Actor* actor;
    u8     old;

    old = *Area_HeShellsDialCell(SELF(Actor));
    if ((g_PadStates[0].pressed & PADLleft) != 0) {
        *Area_HeShellsDialCell(SELF(Actor)) = old + 1;
        if (*Area_HeShellsDialCell(SELF(Actor)) >= 9) {
            *Area_HeShellsDialCell(SELF(Actor)) = 0;
        }
    }
    if ((g_PadStates[0].pressed & PADLright) != 0) {
        *Area_HeShellsDialCell(SELF(Actor)) -= 1;
        if ((s8)*Area_HeShellsDialCell(SELF(Actor)) < 0) {
            *Area_HeShellsDialCell(SELF(Actor)) = 8;
        }
    }
    if (old != *Area_HeShellsDialCell(SELF(Actor))) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    }

    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
        actor                                    = SELF(Actor);
        g_AreaHeShellsDialPhases[actor->vars[3]] = *Area_HeShellsDialCell(actor);
        g_SaveData.scene_event_timer             = 1;
        SELF(Actor)->header.mode += 1;
    } else if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        g_SaveData.scene_event_timer = 0xFF;
        SELF(Actor)->header.mode += 2;
    }

    Area_HeShellsDrawPanel(LOH(SELF(Actor)->screen_x), SELF(Actor)->screen_y);
}

/* func_801F2F48 */
MATCH void Area_HeShellsDialApply(void) {
    Area_HeShellsSetMap();
    SELF(Actor)->header.mode++;
}

/* func_801F2F80 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* Draws the glyph panel at (x, y): a 90 by 70 box, ten column and eight row lines, then the
 * 9 by 7 glyph grid that starts at the phase column of the glyph sheet. */
/* func_801F2FA0 */
MATCH static void Area_HeShellsDrawDial(s16 x, s16 y, s8* glyphs, u8 phase) {
    s16 px;
    s16 py;
    u8  column;
    u8  row;
    u8  glyph_column;
    u8  glyph_row;

    Area_HeShellsDrawMode(2);
    Area_HeShellsFillQuad(x, y, x + 90, y, x, y + 70, x + 90, y + 70, 0x40, 0x40, 0x40, 1);
    Area_HeShellsDrawMode(1);
    for (column = 0; column < 10; column++) {
        px = x + column * 10;
        Area_HeShellsDrawLine(px, y, px, y + 69, 0x96, 0x96, 0x96, 0);
    }
    for (row = 0; row < 8; row++) {
        py = y + row * 10;
        Area_HeShellsDrawLine(x, py, x + 89, py, 0x96, 0x96, 0x96, 0);
    }
    for (glyph_column = 0; glyph_column < 9; glyph_column++) {
        px = x + glyph_column * 10;
        for (glyph_row = 0; glyph_row < 7; glyph_row++) {
            Area_HeShellsDrawMark(px, (s16)(y + glyph_row * 10), glyphs[glyph_row * 9 + phase]);
        }
        phase++;
        if (phase >= 9) {
            phase = 0;
        }
    }
}

/* Draws the three glyph panels, the arrow between them and, every other frame, the row bars of
 * the panel SELF(Actor)->vars[3] selects. */
/* func_801F31DC */
MATCH static void Area_HeShellsDrawPanel(s32 x, s32 y) {
    s32 panel_x;
    s32 offset;
    s16 left;
    s16 right;
    s16 top;
    s16 middle;
    s16 bottom;

    Area_HeShellsDrawMode(0);
    Area_HeShellsFillQuad(x, (s16)(y + 5), (s16)(x + 5), y, x, (s16)(y + 0x55), (s16)(x + 5), (s16)(y + 0x5A), 0, 0x80,
                          0, 1);
    Area_HeShellsFillQuad((s16)(x + 5), y, (s16)(x + 0x131), y, (s16)(x + 5), (s16)(y + 0x5A), (s16)(x + 0x131),
                          (s16)(y + 0x5A), 0, 0x80, 0, 1);
    Area_HeShellsFillQuad((s16)(x + 0x131), y, (s16)(x + 0x136), (s16)(y + 5), (s16)(x + 0x131), (s16)(y + 0x5A),
                          (s16)(x + 0x136), (s16)(y + 0x55), 0, 0x80, 0, 1);
    Area_HeShellsDrawDial((s16)(x + 9), (s16)(y + 0xA), g_AreaHeShellsDialGlyphs[0][0], g_AreaHeShellsDialPhases[0]);
    Area_HeShellsDrawDial((s16)(x + 0x6D), (s16)(y + 0xA), g_AreaHeShellsDialGlyphs[1][0], g_AreaHeShellsDialPhases[1]);
    Area_HeShellsDrawDial((s16)(x + 0xD1), (s16)(y + 0xA), g_AreaHeShellsDialGlyphs[2][0], g_AreaHeShellsDialPhases[2]);

    panel_x = x - 1;
    if (((g_FrameCount >> 4) & 1) == 0) {
        return;
    }
    top    = (s16)(y + 0x29);
    middle = (s16)(y + 0x2D);
    bottom = (s16)(y + 0x31);
    Area_HeShellsFillTriangle((s16)(panel_x + SELF(Actor)->vars[3] * 100 + 7), top,
                              (s16)(panel_x + SELF(Actor)->vars[3] * 100 + 3), middle,
                              (s16)(panel_x + SELF(Actor)->vars[3] * 100 + 7), bottom, 0xC8, 0xC8, 0xC8, 0);
    Area_HeShellsFillTriangle((s16)(panel_x + (s16)(SELF(Actor)->vars[3] * 100 + 100) + 4), top,
                              (s16)(panel_x + (s16)(SELF(Actor)->vars[3] * 100 + 100) + 8), middle,
                              (s16)(panel_x + (s16)(SELF(Actor)->vars[3] * 100 + 100) + 4), bottom, 0xC8, 0xC8, 0xC8,
                              0);
    offset = SELF(Actor)->vars[3] * 100 + 0xA;
    left   = (s16)(panel_x + offset);
    right  = (s16)(panel_x + offset + 0x5A);
    top    = (s16)(y + 0xA);
    bottom = (s16)(y + 0x50);
    Area_HeShellsDrawLine(left, top, right, top, 0xC8, 0xC8, 0xC8, 0);
    Area_HeShellsDrawLine(left, top, left, bottom, 0xC8, 0xC8, 0xC8, 0);
    Area_HeShellsDrawLine(left, bottom, right, bottom, 0xC8, 0xC8, 0xC8, 0);
    Area_HeShellsDrawLine(right, top, right, bottom, 0xC8, 0xC8, 0xC8, 0);
}

/* func_801F3594 */
MATCH static void Area_HeShellsFillQuad(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2, s16 x3, s16 y3, u8 r, u8 g,
                                        u8 b, u8 semi_trans) {
    POLY_F4* prim;

    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    SetSemiTrans(prim, semi_trans);
    setXY4(prim, x0, y0, x1, y1, x2, y2, x3, y3);
    setRGB0(prim, r, g, b);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F4));
}

/* func_801F3698 */
MATCH static void Area_HeShellsFillTriangle(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2, u8 r, u8 g, u8 b,
                                            u8 semi_trans) {
    POLY_F3* prim;

    prim = GFX_CURSOR(POLY_F3);
    SetPolyF3(prim);
    SetSemiTrans(prim, semi_trans);
    setXY2(prim, x0, y0, x1, y1);
    prim->x2 = x2;
    prim->y2 = y2;
    setRGB0(prim, r, g, b);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F3));
}

/* func_801F3774 */
MATCH static void Area_HeShellsDrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b, u8 semi_trans) {
    LINE_F2* line;

    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    SetSemiTrans(line, semi_trans);
    setXY2(line, x0, y0, x1, y1);
    setRGB0(line, r, g, b);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_F2));
}

/* func_801F3838 */
MATCH static void Area_HeShellsDrawMode(u16 line_index) {
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_4BIT, line_index & BYTE_MASK, 896, 256));
}

/* func_801F388C */
MATCH static void Area_HeShellsDrawMark(s32 x, s32 y, s8 type) {
    if (type == 1) {
        Area_HeShellsDrawLine(x + 2, y + 5, x + 8, y + 5, 0xC8, 0, 0, 0);
        Area_HeShellsDrawLine(x + 5, y + 2, x + 5, y + 8, 0xC8, 0, 0, 0);
    } else if (type == -1) {
        Area_HeShellsDrawLine(x + 2, y + 5, x + 8, y + 5, 0, 0, 0xC8, 0);
    }
}

/* func_801F3994 */
MATCH void Area_HeShellsSetMap(void) {
    u32* cell;
    u8   hidden;
    s32  row;
    s32  col;
    s32  k;
    u8   sum;
    s32  index;
    u8   wrapped;
    s32  cell_id;

    hidden = SYS_TestFlag(g_SaveData.scene_event_flags, 0x7E) == 0;
    row    = 0;
    do {
        col = 0;
        do {
            sum = 0;
            if (hidden != 0) {
                for (k = 0; (u8)k < 3; k++) {
                    index   = g_AreaHeShellsDialPhases[(u8)k] + col;
                    wrapped = index;
                    if (wrapped >= 9) {
                        wrapped = index - 9;
                    }
                    sum += (u8)g_AreaHeShellsDialGlyphs[(u8)k][(u8)row][wrapped];
                }
                if ((u8)sum != 0) {
                    sum = 1;
                }
            }
            Area_CellSetCode((u8)col + 0x16, (u8)row + 0x8E, g_AreaHeShellsBridgeCellCodes[(u8)row][(u8)col] * (u8)sum);
            cell  = &AREA_MAP_TILES[AREA_MAP_GRID_ROW((u8)row + 0x8E)[(u8)col + 0x16]];
            *cell = *cell & ~0xFF;
            *cell |= g_AreaHeShellsBridgeTiles[sum][(u8)row][(u8)col];
            cell_id = Area_CellGetId((u8)col + 0x16, (u8)row + 0x8E);
            if (cell_id != 0) {
                Area_ApplyTileToQuad(*cell, &g_AreaCellPrims[cell_id][0], 2);
            }
            col++;
        } while ((u8)col < 9);
        row++;
    } while ((u8)row < 7);
}

/* func_801F3BE8 */
MATCH static void Area_HeShellsLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHeShellsLiftStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F3C2C */
MATCH void Area_HeShellsLiftStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    s32    height;
    work                          = SELF(Actor);
    entry                         = COORD_INT(work->pos.x);
    pair                          = entry * 2;
    work->direction               = COORD_INT(work->pos.y) == 0;
    cell                          = SELF(Actor);
    COORD_INT(cell->pos.x)        = AREA_PAYLOAD_FIELD(g_AreaHeShellsLiftPlacements, u8, 0xC, pair);
    COORD_INT(cell->pos.y)        = AREA_PAYLOAD_FIELD(g_AreaHeShellsLiftPlacements, u8, 0xD, pair);
    height                        = Area_HeightSample(cell->pos.x.fixed, cell->pos.y.fixed);
    COORD_INT(SELF(Actor)->pos.z) = -height / 2 - AREA_PAYLOAD_FIELD(g_AreaHeShellsLiftPlacements, u16, 0, pair);
    SELF(Actor)->screen_y         = 0;
    SELF(Actor)->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(192, 1)
    Area_Update();
}

/* func_801F3DE8 */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceOutsidePartyCell.inc.c"
