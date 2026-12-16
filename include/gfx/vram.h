#ifndef GFX_VRAM_H
#define GFX_VRAM_H

#include "types.h"

/* The PSX VRAM, in pixels. */
#define GFX_VRAM_WIDTH     1024
#define GFX_VRAM_HEIGHT    512

/* VRAM texture-page origins and UI texture-window Y offset. */
#define AREA_TPAGE_X       320
#define AREA_TPAGE_Y       256
#define UI_TEXWIN_Y        240

/* The stage palette: 32 CLUT rows of 256 words at VRAM (0, 480), uploaded by GFX_PaletteUpload
 * (@source: wiki:systems/rendering). Text CLUT words are 0x7800 | column, the first row. */
#define STAGE_PALETTE_Y    480
#define STAGE_PALETTE_CLUT 0x7800

/* CLUT (0, 494) the area sprite draws share (@source: wiki:formats/assets). */
#define WORLD_SPRITE_CLUT  0x7B80

/* How many palette cells a sprite owns (work byte 0x28): one 16-color cell, a whole 256-color row, or runs of 2, 4
 * and 8 cells. Area_BuildClut builds its CLUT word from it and GFX_PaletteFindFreeCell finds a free run of that size. */
typedef enum PaletteType {
    PALETTE_TYPE_CELL    = 0,
    PALETTE_TYPE_ROW     = 1,
    PALETTE_TYPE_CELLS_2 = 2,
    PALETTE_TYPE_CELLS_4 = 3,
    PALETTE_TYPE_CELLS_8 = 4,
} PaletteType;

#endif
