#include "engine/slus/slus.h"

enum {
    SECOND_PAGE_FIRST_ICON = 12,
    LAST_ICON              = 20,
    ICON_COUNT             = LAST_ICON + 1,
    ICON_TPAGE_X           = 896,
    ICON_TPAGE_Y           = 256,
    CLUT_COLUMN_MASK       = 0x3F
};

/* func_801644D8 */
MATCH void UI_IconDrawCell(u8 index, u16 x, u16 y, u8 width, u8 height, u8 shade) {
    POLY_FT4* prim;
    u8        clut_columns[ICON_COUNT];

    memcpy(clut_columns, g_UIIconClutColumns, sizeof(clut_columns));

    if (index < SECOND_PAGE_FIRST_ICON) {
        GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    } else {
        GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, ICON_TPAGE_X, ICON_TPAGE_Y));
    }
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    setRGB0(prim, shade, shade, shade);
    setXYWH(prim, x, y, width, height);
    if (index < SECOND_PAGE_FIRST_ICON) {
        setUVWH(prim, 0x38 + index * UI_ICON_CELL_SIZE, 0xE8, UI_ICON_CELL_SIZE, UI_ICON_CELL_SIZE);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    } else if (index < LAST_ICON) {
        setUVWH(prim, 0x78 + (index - SECOND_PAGE_FIRST_ICON) * UI_ICON_CELL_SIZE, 0xD0, UI_ICON_CELL_SIZE,
                UI_ICON_CELL_SIZE);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, ICON_TPAGE_X, ICON_TPAGE_Y);
    } else {
        setUVWH(prim, 0xA8, 0xF0, UI_ICON_CELL_SIZE - 1, UI_ICON_CELL_SIZE - 1);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, ICON_TPAGE_X, ICON_TPAGE_Y);
    }
    prim->clut = (clut_columns[index] & CLUT_COLUMN_MASK) | STAGE_PALETTE_CLUT;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* D_80149C78 */
const u8 g_UIIconClutColumns[UI_ICON_CLUT_COLUMN_BYTES] = {
    0x08, 0x09, 0x08, 0x09, 0x08, 0x08, 0x08, 0x08, 0x08, 0x09, 0x09, 0x09,
    0x08, 0x08, 0x09, 0x09, 0x08, 0x09, 0x09, 0x09, 0x09, 0x00, 0x00, 0x00,
};
