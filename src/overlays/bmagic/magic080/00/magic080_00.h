#ifndef OVERLAY_BMAGIC_MAGIC080_00_H
#define OVERLAY_BMAGIC_MAGIC080_00_H

/* The bmagic/magic080/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_RECALL_CELL_U_V_COUNT  6
#define BMAGIC_RECALL_GLYPH_U_V_COUNT 7

/* The texture corner of each 12-pixel sprite. */
extern Vec2U16 g_BMagicRecallCellUVs[BMAGIC_RECALL_CELL_U_V_COUNT];
extern Vec2U16 g_BMagicRecallGlyphUVs[BMAGIC_RECALL_GLYPH_U_V_COUNT];

/* Draws COUNT 12-pixel sprites in a row from the effect cell, each textured from its CELLS corner on the page at (960, PAGE_Y). */
#define MAGIC080_DRAW_CELLS(COUNT, CELLS, PAGE_Y)                                                         \
    for (i = 0; i < COUNT; i++) {                                                                         \
        prim = (POLY_FT4*)g_GfxPrimCursor;                                                                \
        SetPolyFT4(prim);                                                                                 \
        setXY4(prim, SELF(PartyMember)->screen_x.value + i * 12, SELF(PartyMember)->screen_y.value,       \
               SELF(PartyMember)->screen_x.value + (i + 1) * 12, SELF(PartyMember)->screen_y.value,       \
               SELF(PartyMember)->screen_x.value + i * 12, SELF(PartyMember)->screen_y.value + 12,        \
               SELF(PartyMember)->screen_x.value + (i + 1) * 12, SELF(PartyMember)->screen_y.value + 12); \
        PSX_SET_NEUTRAL_RGB(prim);                                                                        \
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, PAGE_Y);                    \
        prim->clut  = GetClut(0, 0x1E0);                                                                  \
        setUVWH(prim, CELLS[i].x, CELLS[i].y, 12, 12);                                                    \
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));                                           \
    }

#endif
