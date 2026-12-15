/* The text draw: glyphs, queue, strings and draw mode. */
#include "engine/slus/slus.h"
#include "hooks/text.h"

/* Seed the retail cursor one pixel below the requested origin. */
#if HOOK_PROVIDER_ENABLED
/* func_8014F800 */
MATCH void UI_TextDraw(s16 x, s16 y, s32 palette, u32 byte_count, u8* text) {
    HOOK_TEXT_PEN(x, TEXT_LINE_HEIGHT);
    HOOK_TextDrawCell(pen, x, y, palette, byte_count, text);
}
#endif

MATCH void HOOK_TextDrawCell(HOOK_TextPen* pen, s16 x, s16 y, s32 palette, u32 byte_count, u8* text) {
    g_UITextCursorX     = x;
    g_UITextLineStartX  = x;
    g_UITextCursorY     = y + 1;
    g_UITextCursorStyle = 0;
    HOOK_TextDrawRun(pen, palette, byte_count, text);
}

/* Draws a text record through the shared sprite cursor: STRING_COLOR selects the next byte as a palette source, STRING_NOCOLOR restores the saved one, STRING_NEWLINE advances a line, STRING_VAR recurses into a 0x20-byte row, STRING_NUM selects a glyph from the 21-column sheet, and ordinary bytes use the 31-column sheet. */
#if HOOK_PROVIDER_ENABLED
/* func_8014F84C */
MATCH u8* UI_TextDrawGlyphs(u8 palette, u8 byte_count, u8* text) {
    HOOK_TEXT_PEN(g_UITextLineStartX, TEXT_LINE_HEIGHT);
    return HOOK_TextDrawRun(pen, palette, byte_count, text);
}
#endif

MATCH u8* HOOK_TextDrawRun(HOOK_TextPen* pen, u8 palette, u8 byte_count, u8* text) {
    u8* str;
    u8  current_palette;
    u8  saved;
    u8  count;
    u8  shade;
    s32 height;
    u16 clut;
    u32 index;
    s32 glyph_y;

    str             = text;
    current_palette = palette;
    count           = byte_count;
    saved           = 0;
    UI_TextAddDrawMode(0);
    clut   = (palette & TEXT_PALETTE_COLOR_MASK) | STAGE_PALETTE_CLUT;
    index  = (palette & TEXT_PALETTE_SHADE_MASK) >> 3;
    shade  = g_NumberRowShades[index];
    height = TEXT_GLYPH_HEIGHT - g_NumberRowShades[index + 1];

    do {
        switch (*str) {
            case STRING_COLOR:
                str++;
                saved           = current_palette;
                current_palette = *str;
                clut            = (current_palette & TEXT_PALETTE_COLOR_MASK) | STAGE_PALETTE_CLUT;
                break;
            case STRING_NOCOLOR:
                current_palette = saved;
                clut            = (current_palette & TEXT_PALETTE_COLOR_MASK) | STAGE_PALETTE_CLUT;
                break;
            case STRING_NEWLINE:
                HOOK_TextNewline(pen);
                g_UITextCursorX = g_UITextLineStartX;
                g_UITextCursorY += TEXT_LINE_HEIGHT;
                break;
            case STRING_NUM:
                str++;
                if (!HOOK_TextPlace(pen, g_UITextCursorX, g_UITextCursorY, *str, HOOK_TEXT_NUMBER, current_palette,
                                    str - 1)) {
                    (GFX_CURSOR(SPRT))->u0 =
                        (((*str + TEXT_FONT_DIGIT_BIAS) % TEXT_FONT_DIGIT_COLS) * TEXT_FONT_DIGIT_WIDTH);
                    glyph_y                = ((*str + TEXT_FONT_DIGIT_BIAS) / TEXT_FONT_DIGIT_COLS) * TEXT_GLYPH_HEIGHT;
                    (GFX_CURSOR(SPRT))->v0 = (shade + glyph_y);
                    setWH((GFX_CURSOR(SPRT)), TEXT_GLYPH_WIDTH, height);
                    UI_TextQueueGlyph(HOOK_TEXT_X(pen, g_UITextCursorX), HOOK_TEXT_Y(pen, g_UITextCursorY), clut,
                                      shade);
                }
                g_UITextCursorX += TEXT_GLYPH_WIDTH;
                break;
            case STRING_VAR:
                str++;
                HOOK_TextObserve(g_TextVariables[*str], HOOK_TEXT_FIXED, HOOK_TEXT_VARIABLE, *str);
                HOOK_TextDrawRun(pen, current_palette & BYTE_MASK, TEXT_VARIABLE_LENGTH, &g_TextVariables[*str][0]);
                break;
            case STRING_SPACE:
                (void)HOOK_TextPlace(pen, g_UITextCursorX, g_UITextCursorY, *str, HOOK_TEXT_NORMAL, current_palette,
                                     str);
                g_UITextCursorX += TEXT_GLYPH_WIDTH;
                break;
            case STRING_END:
                break;
            default:
                if (!HOOK_TextPlace(pen, g_UITextCursorX, g_UITextCursorY, *str, HOOK_TEXT_NORMAL, current_palette,
                                    str)) {
                    (GFX_CURSOR(SPRT))->u0 = (((*str - TEXT_FONT_FIRST_CHAR) % TEXT_FONT_COLS) * TEXT_GLYPH_WIDTH);
                    glyph_y =
                        (((*str - TEXT_FONT_FIRST_CHAR) / TEXT_FONT_COLS) * TEXT_GLYPH_HEIGHT) + TEXT_FONT_V_OFFSET;
                    (GFX_CURSOR(SPRT))->v0 = (shade + glyph_y);
                    setWH((GFX_CURSOR(SPRT)), TEXT_GLYPH_WIDTH, height);
                    UI_TextQueueGlyph(HOOK_TEXT_X(pen, g_UITextCursorX), HOOK_TEXT_Y(pen, g_UITextCursorY), clut,
                                      shade);
                }
                g_UITextCursorX += TEXT_GLYPH_WIDTH;
                break;
        }
        str++;
    } while (
#ifdef AVOID_UB
        /* Retail reads *str after str++ before checking --count != 0, reading 1 byte past fixed-length labels like NameEntryLabels.start. */
        (--count & BYTE_MASK) != 0 && *str != STRING_END
#else
        *str != STRING_END && (--count & BYTE_MASK) != 0
#endif
    );
    return str + 1;
}

/* Queues the glyph sprite UI_TextDrawString prepared: neutral colour, clut, position (x, y + shade), semi-transparent, on the UI layer. */
/* func_8014FB80 */
MATCH void UI_TextQueueGlyph(s16 x, s16 y, u16 clut, u8 shade) {
    SPRT* sprite;
    SPRT* position;

    sprite                 = GFX_CURSOR(SPRT);
    sprite->r0             = GFX_COLOR_NEUTRAL;
    sprite->clut           = clut;
    (GFX_CURSOR(SPRT))->g0 = GFX_COLOR_NEUTRAL;
    (GFX_CURSOR(SPRT))->b0 = GFX_COLOR_NEUTRAL;
    position               = GFX_CURSOR(SPRT);
    setXY0(position, x, y + shade);
    SetSprt(position);
    PSX_SET_SEMI_TRANSPARENT(GFX_CURSOR(SPRT));
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* The unsigned casts make retail emit srl (not sra); the `tpage` local keeps the 0x2F OR on the first operand. */

/* Builds the texture-page draw-mode word for the current graphics mode: modes 1 and 2 take the shifted 0x300-bit form, every other mode the 0x100/0x200-bit form, then the 12-byte primitive is appended at slot 1. */
/* func_8014FC00 */
MATCH void UI_TextAddDrawMode(s32 mode) {
    s32 draw_mode;
    u32 tpage;

    if (GetGraphType() == 1 || GetGraphType() == 2) {
        draw_mode = (((u32)(mode & 0x300) >> 3) | 0x8F);
    } else {
        tpage     = (((u32)(mode & 0x100)) >> 4) | 0x2F;
        draw_mode = (tpage | (((mode & 0x200)) << 2));
    }
    GFX_AddDrawMode(draw_mode);
}

/* Draws a text string's glyph bytes through the shared sprite cursor at (x, y): 0x01 starts a new line 9 lower at the first x, 0xFF skips one glyph, 0x15 maps the next byte into the 32-column sheet and other bytes the 31-column sheet. */
/* func_8014FC90 */
MATCH const u8* UI_TextDrawString(s16 x, s16 y, s32 palette, u8 byte_count, const u8* text) {
    u8* str;
    s16 left;
    u16 clut;
    u32 index;
    u8  shade;
    u8  trim;
    s32 glyph_y;
    u8  c;

    HOOK_TEXT_PEN(x, TEXT_SMALL_LINE_HEIGHT);
    left = x;
    str  = (u8*)text;
    UI_TextAddDrawMode(0);
    clut  = (palette & TEXT_PALETTE_COLOR_MASK) | STAGE_PALETTE_CLUT;
    index = ((u32)palette & TEXT_PALETTE_SHADE_MASK) >> 3;
    c     = *str;
    /* FAKE: the non-const read keeps the retail load order of the table bytes. */
    shade = ((u8*)g_TextRowShades)[index];
    trim  = ((u8*)g_TextRowShades)[index + 1];

    while (c != STRING_END) {
        if ((byte_count & BYTE_MASK) == 0) {
            break;
        }
        switch (c) {
            case STRING_NEWLINE:
                HOOK_TextNewline(pen);
                x = left;
                y += TEXT_SMALL_LINE_HEIGHT;
                break;
            case STRING_SPACE:
                (void)HOOK_TextPlace(pen, x, y, *str, HOOK_TEXT_SMALL, palette, str);
                x += TEXT_GLYPH_WIDTH;
                break;
            case STRING_END:
                break;
            case STRING_NUM:
                str++;
                if (!HOOK_TextPlace(pen, x, y, *str, HOOK_TEXT_SMALL_ALT, palette, str - 1)) {
                    setUV0((GFX_CURSOR(SPRT)), (((*str + TEXT_FONT_ALT_BIAS) % TEXT_FONT_ALT_COLS) * TEXT_GLYPH_WIDTH),
                           (shade + ((*str + TEXT_FONT_ALT_BIAS) / TEXT_FONT_ALT_COLS) * TEXT_SMALL_HEIGHT));
                    setWH((GFX_CURSOR(SPRT)), TEXT_GLYPH_WIDTH, TEXT_SMALL_HEIGHT - trim);
                    UI_TextQueueGlyph(HOOK_TEXT_X(pen, x), HOOK_TEXT_Y(pen, y), clut, shade);
                }
                x += TEXT_GLYPH_WIDTH;
                break;
            default:
                if (!HOOK_TextPlace(pen, x, y, *str, HOOK_TEXT_SMALL, palette, str)) {
                    (GFX_CURSOR(SPRT))->u0 = (((*str - TEXT_FONT_FIRST_CHAR) % TEXT_FONT_COLS) * TEXT_GLYPH_WIDTH);
                    glyph_y =
                        (((*str - TEXT_FONT_FIRST_CHAR) / TEXT_FONT_COLS) * TEXT_SMALL_HEIGHT) + TEXT_SMALL_V_OFFSET;
                    (GFX_CURSOR(SPRT))->v0 = (shade + glyph_y);
                    setWH((GFX_CURSOR(SPRT)), TEXT_GLYPH_WIDTH, TEXT_SMALL_HEIGHT - trim);
                    UI_TextQueueGlyph(HOOK_TEXT_X(pen, x), HOOK_TEXT_Y(pen, y), clut, shade);
                }
                x += TEXT_GLYPH_WIDTH;
                break;
        }
        str++;
#ifdef AVOID_UB
        /* Retail reads *str after str++ before checking byte_count == 0 on the next iteration. */
        byte_count--;
        if ((byte_count & BYTE_MASK) == 0) {
            break;
        }
        c = *str;
#else
        c = *str;
        byte_count--;
#endif
    }
    return str + 1;
}

/* Draws the ASCII string at (x, y + 1) as 8x12 sprite cells. */
/* func_8014FF0C */
MATCH void UI_TextDrawASCII(s16 left, s16 top, s32 flags, u8* text) {
    /* FAKE: the two pins reproduce retail's callee-saved assignment; the logic alone lets the allocator pick different saved registers. */
    FAKE_REG(SPRT*, sprite, "s1"); /* FAKE: sprite cursor */
    u8* str;
    s16 x;
    s16 y;
    u8  shade;
    s16 x0;
    u16 color;
    s32 value;
    HOOK_TEXT_PEN(left, TEXT_LINE_HEIGHT);

    str = text;
    x   = left;
    y   = top + 1;
    {
        /* FAKE: the attribute copy shares s0 with the divisor constant. */
        FAKE_REG(s32, attr, "s0");
        attr = flags;
        UI_TextAddDrawMode(0);
        color = ((attr & TEXT_PALETTE_CLUT_MASK) | STAGE_PALETTE_CLUT);
    }
    x0     = x;
    shade  = GFX_COLOR_NEUTRAL;
    sprite = GFX_CURSOR(SPRT);
    do {
        if (*str == '\n') {
            HOOK_TextNewline(pen);
            x = x0;
            y += TEXT_LINE_HEIGHT;
        } else if (*str != ' ' && *str != '\0') {
            if (!HOOK_TextPlace(pen, x, y, *str, HOOK_TEXT_ASCII, flags, str)) {
                sprite->clut = color;
                setRGB0(sprite, shade, shade, shade);
                setWH(sprite, TEXT_GLYPH_WIDTH, TEXT_GLYPH_HEIGHT);
                sprite->u0 = (((*str - TEXT_FONT_FIRST_CHAR) % TEXT_FONT_COLS) * TEXT_GLYPH_WIDTH);
                value      = ((*str - TEXT_FONT_FIRST_CHAR) / TEXT_FONT_COLS) * TEXT_GLYPH_HEIGHT + TEXT_FONT_V_OFFSET;
                setXY0(sprite, HOOK_TEXT_X(pen, x), HOOK_TEXT_Y(pen, y));
                sprite->v0 = value;
                SetSprt(sprite);
                PSX_SET_SEMI_TRANSPARENT(sprite);
                GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
            }
            sprite = GFX_CURSOR(SPRT);
        } else if (*str == ' ') {
            if (HOOK_TextPlace(pen, x, y, *str, HOOK_TEXT_ASCII, flags, str)) {
                sprite = GFX_CURSOR(SPRT);
            }
        }
        str++;
        x += 8;
    } while (*str != '\0');
}

/* Emits one 8x8 glyph sprite per non-space byte in the string, advancing eight pixels per byte and wrapping to the next row on newline. */
/* func_80150098 */
MATCH void UI_TextDrawGlyphString(s16 x, s16 y, u32 clut, const u8* text) {
    s16 start_x;
    /* FAKE: retail keeps the CLUT argument in s0 across the calls. */
    FAKE_REG(u32, cl, "s0");
    s16     X;
    s16     Y;
    s32     t1;
    s32     v0a;
    s32     v0b;
    u8*     p;
    u8      ca;
    u8      cb;
    u8      cc;
    SPRT_8* sprite;
    u16     color;
    HOOK_TEXT_PEN(x, TEXT_SMALL_HEIGHT);
    p  = (u8*)text;
    X  = x;
    Y  = y;
    cl = clut;
    UI_TextAddDrawMode(0);
    sprite  = GFX_CURSOR(SPRT_8);
    cl      = cl & TEXT_PALETTE_CLUT_MASK;
    color   = (cl | STAGE_PALETTE_CLUT);
    start_x = X;
    do {
        cc = *p;
        if (cc == '\n') {
            HOOK_TextNewline(pen);
            X = start_x;
            Y += TEXT_SMALL_HEIGHT;
        } else if ((cc != ' ') && (cc != '\0')) {
            if (!HOOK_TextPlace(pen, X, Y, cc, HOOK_TEXT_GLYPH, cl, p)) {
                sprite->clut = color;
                PSX_SET_NEUTRAL_RGB(sprite);
                ca = *p;
                t1 = (ca) - ' ';
                if (t1 < 0) {
                    v0b = (ca)-1;
                } else {
                    v0b = t1;
                }
                sprite->u0 = ((t1 - ((v0b >> 5) << 5)) << 3);
                cb         = *p;
                if (((cb) - ' ') < 0) {
                    v0a = (cb)-1;
                } else {
                    v0a = (cb) - ' ';
                }
                sprite->v0 = ((v0a >> 5) << 3);
                setXY0(sprite, HOOK_TEXT_X(pen, X), HOOK_TEXT_Y(pen, Y));
                SetSprt8(sprite);
                PSX_SET_SEMI_TRANSPARENT(sprite);
                GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT_8));
            }
            sprite = GFX_CURSOR(SPRT_8);
        } else if (cc == ' ') {
            if (HOOK_TextPlace(pen, X, Y, cc, HOOK_TEXT_GLYPH, cl, p)) {
                sprite = GFX_CURSOR(SPRT_8);
            }
        }
        p += 1;
        X += TEXT_GLYPH_WIDTH;
    } while ((*p) != '\0');
}
