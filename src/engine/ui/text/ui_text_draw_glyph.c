#include "engine/slus/slus.h"
#include "hooks/text.h"

#define MESSAGE_WINDOW_PAD_BYTES 3

/* The message window with the byte ahead of it: UI_TextDrawGlyph reads both through this one block. */
typedef struct MessageWindowBlock {
    u8        row_offset_index;                 /* 0x00 - row of g_TextRowOffsets the glyph height uses */
    u8        pad_01[MESSAGE_WINDOW_PAD_BYTES]; /* 0x01-0x03 */
    MenuState window;                           /* 0x04 - g_UIMessageWindow */
} MessageWindowBlock;

ASSERT_SIZE(MessageWindowBlock, 0x14);

#define WINDOW      ((MessageWindowBlock*)g_UIMessagePhase)
#define GLYPH       ((POLY_FT4*)g_GfxPrimCursor)

/* The glyph's cell in the font sheet: 31 glyphs of 8 by 12 texels per row, from '0', below the first 72 rows. */
#define GLYPH_INDEX (*text - TEXT_FONT_FIRST_CHAR)
#define GLYPH_U     ((GLYPH_INDEX % TEXT_FONT_COLS) * TEXT_GLYPH_WIDTH)
#define GLYPH_V     (((GLYPH_INDEX / TEXT_FONT_COLS) * TEXT_GLYPH_HEIGHT) + TEXT_FONT_V_OFFSET)

#define GLYPH_X     HOOK_TEXT_X(pen, WINDOW->window.text.x)
#define GLYPH_Y     HOOK_TEXT_Y(pen, WINDOW->window.text.y)

/* Rows the glyph loses for the current row offset. */
#define ROW_OFFSET  g_TextRowOffsets[WINDOW->row_offset_index]
#define GLYPH_BOTTOM                                                                                                \
    (GLYPH_Y + ((u16)((u16)WINDOW->window.cue_counter + 12) -                                                       \
                ((s32)(((((s32)((u16)WINDOW->window.cue_counter << 0x10) >> 0xC) + 192) / 12) * ROW_OFFSET) >> 4)))
#define GLYPH_RIGHT ((u16)WINDOW->window.cue_counter + (GLYPH_X + 8))

/* Draws one glyph of the message text at the window's text cursor in a palette colour, then advances the cursor. */
#if HOOK_PROVIDER_ENABLED
/* func_80151E24 */
MATCH void UI_TextDrawGlyph(s32 color, u8* text) {
    HOOK_TEXT_PEN(WINDOW->window.text.x, TEXT_DIALOGUE_LINE_HEIGHT);
    HOOK_TextDrawAnimated(pen, color, text);
}
#endif

MATCH void HOOK_TextDrawAnimated(HOOK_TextPen* pen, s32 color, u8* text) {
    s32 height;
    s32 index;
    s32 width;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, 1) & HALF_MASK);
    if (!HOOK_TextPlace(pen, WINDOW->window.text.x, WINDOW->window.text.y, *text, HOOK_TEXT_ANIMATED, color, text)) {
        index       = color & TEXT_PALETTE_COLOR_MASK;
        GLYPH->clut = GetClut(index * 16, STAGE_PALETTE_Y);
        width       = 8;
        if (WINDOW->window.cue_counter < 9) {
            height = 12;
        } else {
            width  = 7;
            height = 11;
        }
        if (*text != STRING_SPACE) {
            GLYPH->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
            setUV3(GLYPH, (s8)GLYPH_U, (s8)GLYPH_V, (s8)(width + GLYPH_U), (s8)GLYPH_V, (s8)GLYPH_U,
                   (s8)((s8)GLYPH_V + (height - ROW_OFFSET)));
            GLYPH->u3 = (s8)(width + GLYPH_U);
            GLYPH->v3 = (s8)((s8)GLYPH_V + (height - ROW_OFFSET));
            PSX_SET_NEUTRAL_RGB(GLYPH);
            setXY4(GLYPH, (u16)GLYPH_X, (u16)GLYPH_Y, (s16)GLYPH_RIGHT, (u16)GLYPH_Y, (u16)GLYPH_X, (s16)GLYPH_BOTTOM,
                   (s16)GLYPH_RIGHT, (s16)GLYPH_BOTTOM);
            SetPolyFT4(GLYPH);
            PSX_SET_SEMI_TRANSPARENT(g_GfxPrimCursor);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
        }
    }
    g_UIMessageWindow.text.x += (u16)WINDOW->window.cue_counter;
}
