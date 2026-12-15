#include "game_01.h"

static u8*  Title_BuildGlyphPrim(s32 x, s32 y, s32 glyph, s32 palette, u8 flags);
static void Title_SetPrimAlpha(u8* prim, u8 alpha);

/* Each record supplies the glyph's UV origin, size, and CLUT Y. */
/* D_801D1C6C */
/* clang-format off */
static const WinGlyphGeometry s_TitleGlyphs[WIN_GLYPH_GEOMETRY_COUNT] = {
    {84, 60, 10, 10, 480},
    {96, 60, 12, 10, 480},
    {0, 0, 240, 160, 485},
    {0, 160, 48, 48, 485},
    {0, 0, 224, 128, 484},
    {0, 128, 96, 128, 484},
    {0, 208, 96, 16, 485},
    {0, 0, 224, 16, 486},
    {0, 16, 160, 16, 486},
    {0, 48, 144, 16, 486},
    {0, 0, 128, 80, 494},
    {0, 0, 256, 192, 487},
    {0, 0, 256, 192, 488},
    {0, 0, 256, 192, 489},
    {0, 0, 256, 192, 490},
    {0, 0, 224, 128, 491},
    {0, 128, 96, 128, 491},
    {0, 0, 240, 160, 491},
    {0, 160, 48, 48, 491},
    {0, 32, 160, 16, 486},
};
/* clang-format on */

/* The handler opens the selection-specific EXE effect for the current
 * selection.
 */
/* func_801D1134 */
MATCH void Title_StartSelectionEffect(void) { /* func_801D1134 */
    u8 selection;

    selection = g_SaveData.snd_bgm_id;

    if (selection != BGM_NONE) {
        SND_StartDecrescendo(g_BGMTracks[selection].sep_slot, g_BGMTracks[selection].sequence, BGM_CUE_LEVEL_DEFAULT,
                             0x10);
    }
}

/* The handler closes the current selection-specific EXE effect and clears
 * the active selection byte.
 */
/* func_801D1184 */
MATCH void Title_StopSelectionEffect(void) { /* func_801D1184 */
    u8* selection_ptr = &g_SaveData.snd_bgm_id;
    u8  selection     = *selection_ptr;

    if (selection != BGM_NONE) {
        SND_SeqStop(g_BGMTracks[selection].sep_slot, g_BGMTracks[selection].sequence);
        *selection_ptr = BGM_NONE;
    }
}

/* The handler clears the prompt gate after the EXE reaches idle selection
 * state, then draws the active frontend prompt and selection marker.
 */
/* func_801D11E4 */
MATCH void Title_DrawChoicePrompt(void) { /* func_801D11E4 */
    if (g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_AREA_CHANGE &&
        g_SysThreads[0].tail.game_entry.state == 2u && WINDOW_EFFECT_IDLE()) {
        LOBU(g_SysThreads[1].tail.title_screen.popup.request) = 0u;
    }

    if (g_AreaDrawFlags != 0u && LOBU(g_SysThreads[1].tail.title_screen.popup.request) != 0u) {
        GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 832, 256));
        Title_BuildGlyphPrim(192, 4, 10, 2, 0);
    }
}

/* The handler draws both New Game/Load prompt panels, their labels, and the
 * selection marker. When the popup is open, it pulses the active marker.
 */
/* func_801D12CC */
MATCH static void Title_DrawChoicePanels(u8 selected, u8 alpha) { /* func_801D12CC */
    u8* prim;
    s32 tpage;
    s32 pulse;
    s32 pulse_counter;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_AddDrawMode(tpage);
    prim = Title_BuildGlyphPrim(262, 130, 1, 1, selected);
    Title_SetPrimAlpha(prim, alpha);

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    prim = Title_BuildGlyphPrim(12, 200, 8, 2, selected);
    Title_SetPrimAlpha(prim, alpha);

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    prim = Title_BuildGlyphPrim(12, 212, 19, 2, selected);
    Title_SetPrimAlpha(prim, alpha);
    prim = Title_BuildGlyphPrim(172, 212, 9, 2, selected);
    Title_SetPrimAlpha(prim, alpha);

    if ((g_SysThreads[1].tail.title_screen.popup.request & WIN_POPUP_PENDING_MASK) == WIN_POPUP_PENDING_OPEN) {
        prim                                    = Title_BuildGlyphPrim(48, 184, 7, 2, 0);
        pulse_counter                           = g_SysThreads[1].tail.title_screen.pulse + 1u;
        g_SysThreads[1].tail.title_screen.pulse = pulse_counter;
        pulse = (pulse_counter & 0x20u) == 0u ? ((pulse_counter & 0x1Fu) << 2) : -128 - ((pulse_counter & 0x1Fu) << 2);
        setRGB0((SPRT*)prim, pulse, pulse, pulse);
    } else {
        g_SysThreads[1].tail.title_screen.pulse = 0u;
    }
}

/* The handler draws two paired frontend label groups at the requested
 * position. The first expanded pair is optional; both groups use the same
 * selection and alpha controls.
 */
/* func_801D150C */
MATCH static void Title_DrawLabelPair(s16 x, s16 y, u8 selected, u8 alpha) { /* func_801D150C */
    u8* prim;
    s32 tpage;

    if (selected != 0u) {
        tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 576, 256);
        GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
        prim = Title_BuildGlyphPrim(x, y, 15, 2, 1);
        Title_SetPrimAlpha(prim, alpha);
        prim = Title_BuildGlyphPrim((s16)(x + 224), y, 16, 2, 1);
        Title_SetPrimAlpha(prim, alpha);
    }

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 576, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    prim = Title_BuildGlyphPrim(x, y, 4, 2, selected);
    Title_SetPrimAlpha(prim, alpha);
    prim = Title_BuildGlyphPrim((s16)(x + 224), y, 5, 2, selected);
    Title_SetPrimAlpha(prim, alpha);
}

/* The handler draws a paired frontend label group at the requested position
 * and applies the supplied selection and alpha controls to both primitives.
 */
/* func_801D16DC */
MATCH static void Title_DrawIconPair(s16 x, s16 y, u8 selected, u8 alpha) { /* func_801D16DC */
    u8* prim;
    s32 tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 704, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    prim = Title_BuildGlyphPrim(x, y, 2, 2, selected);
    Title_SetPrimAlpha(prim, alpha);
    prim = Title_BuildGlyphPrim((s16)(x + 240), (s16)(y + 112), 3, 2, selected);
    Title_SetPrimAlpha(prim, alpha);
}

/* The table has five u16 fields per 10-byte row. Keep each symbol-relative
 * base separate so the loads retain the retail code shape. */
#define TITLE_GLYPH_FIELD(field, offset) (*(u16*)((u8*)&s_TitleGlyphs[0].field + (offset)))

/* func_801D17D8 */
MATCH static u8* Title_BuildGlyphPrim(s32 x, s32 y, s32 glyph, s32 palette, u8 flags) { /* func_801D17D8 */
    u8*   prim;
    SPRT* sprite;
    u32   geom;

    prim   = GFX_CURSOR(u8);
    sprite = (SPRT*)prim;
    SetSprt(sprite);
    SetSemiTrans(prim, flags);

    setRGB0(sprite, 128u, 128u, 128u);
    geom = (u8)glyph * (WIN_GEOMETRY_STRIDE * 2u);
    setXY0(sprite, x, y);
    setUV0(sprite, TITLE_GLYPH_FIELD(u0, geom), TITLE_GLYPH_FIELD(v0, geom));
    setWH(sprite, TITLE_GLYPH_FIELD(w, geom), TITLE_GLYPH_FIELD(h, geom));
    sprite->clut = getClut(0, TITLE_GLYPH_FIELD(clut_y, geom));
    GFX_AddPrim((u8)palette, sizeof(SPRT));
    return prim;
}

/* The handler writes one alpha value to the three color channels of a
 * frontend prim.
 */
/* func_801D18E8 */
MATCH static void Title_SetPrimAlpha(u8* prim, u8 alpha) { /* func_801D18E8 */
    setRGB0((SPRT*)prim, alpha, alpha, alpha);
}

/* func_801D18F8 */
MATCH void Title_UpdateBannerFade(void) { /* func_801D18F8 */
    volatile GameUIBannerState* state;
    volatile u16*               alpha;
    volatile u8*                phase_addr;
    s32                         i;
    s32                         x;
    s32                         marker;
    s32                         flags;
    s32                         a;
    s32                         sc;
    s32                         one;
    u8                          phase;
    u8*                         prim;

    /* Anchor the banner state on the fade-phase byte: the original derives the
     * scroll base (-15) and alpha cell (-13) from &g_UITitleFadePhase. */
    phase_addr = &g_SysThreads[1].tail.title_screen.popup.bytes.fade_phase;
    if (*phase_addr == 0) {
        return;
    }
    /* FAKE: the counter clear is the only statement of the block that follows
     * the guard, so it stays that block's first insn (retail's `beqz` delay
     * slot, `+0x34 move s1,zero`) without lengthening i's live range across
     * the rest of the pre-loop statements the way an unlocked early `i = 0`
     * does (the swap the RESIDUAL note records). Candidate's predecessor note:
     * "a source shape that keeps i's live range at 98 insns while making
     * `i = 0` the first insn after the branch". */
    do {
        i = 0;
    } while (0);
    state                 = (GameUIBannerState*)((phase_addr - 15));
    /* FAKE: retail materialises the loop's constant 1 between the state and
     * alpha computations (`+0x3c addiu s5,zero,1` between `+0x38 addiu
     * s0,v1,-15` and `+0x40 addiu s4,v1,-13`), not at the loop-invariant hoist
     * site; carrying it in a named local the two loop compares read puts the
     * `li` at this statement while the value still lives in a callee-saved
     * register across the loop's calls. */
    one                   = 1;
    alpha                 = &state->alpha;
    sc                    = g_UITitleBannerScroll + 2;
    x                     = SCREEN_WIDTH - sc;
    g_UITitleBannerScroll = sc;
    marker                = 320;

    for (; i < 4; x += 255, i++, marker += 128) {
        if (i < (s16)state->scroll / 640) {
            continue;
        }

        /* Read the dispatch phase through a non-volatile view so cc1 does not emit
         * an andi 0xFF zero-extension before the == 1 / == 3 compares. */
        phase = LOBU(state->phase);
        if (phase == one) {
            a            = state->alpha + 1;
            state->alpha = a;
            if ((s16)a >= 128) {
                a                  = 128;
                state->alpha       = a;
                a                  = 2;
                LOBU(state->phase) = a;
            }
        } else if (phase == 3) {
            a            = state->alpha - 1;
            state->alpha = a;
            if ((s16)a <= 0) {
                state->alpha       = 0;
                LOBU(state->phase) = 0;
            }
        } else {
            a            = 128;
            state->alpha = a;
        }

        if (g_SysThreads[1].tail.title_screen.popup.bytes.fade_phase == 0) {
            continue;
        }

        flags = GetGraphType() == one ? ((marker & 0x3FF) >> 6) | 0x200
                : GetGraphType() == 2 ? ((marker & 0x3FF) >> 6) | 0x200
                                      : ((marker & 0x3FF) >> 6) | 0x80;
        GFX_SET_DRAW_MODE(flags);

        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(DR_MODE));
        prim = Title_BuildGlyphPrim((s16)x, 24, (u8)(i + 11), 2, 0);
        setRGB0((SPRT*)prim, *alpha, *alpha, *alpha);
    }
}

/* The handler advances the two frontend window fades. It promotes the fade
 * phase when both channels saturate and draws the visible menu/window layers.
 */
/* func_801D1B00 */
MATCH void Title_UpdateWindowFade(void) { /* func_801D1B00 */
    /* FAKE: volatile u8 alias emits ephemeral lbu reads. */
    u8* phase;
    u8  p;
    /* FAKE: pin holds fade flags in s0 s1. */
    u8  primary_active;
    u8  secondary_active;
    /* FAKE: pin keeps increment in one register. */
    s32 alpha;

    primary_active   = 1;
    secondary_active = 1;
    phase            = (u8*)&g_SysThreads[1].tail.title_screen.popup.bytes.choice_phase;

    p = *phase;
    if (p == 1u) {
        alpha                                           = g_SysThreads[1].tail.title_screen.primary_alpha + 4u;
        g_SysThreads[1].tail.title_screen.primary_alpha = alpha;
        if ((s16)alpha >= 128) {
            g_SysThreads[1].tail.title_screen.primary_alpha = 128u;
            primary_active                                  = 0;
        }

        alpha                                             = g_SysThreads[1].tail.title_screen.secondary_alpha + 2u;
        g_SysThreads[1].tail.title_screen.secondary_alpha = alpha;
        if ((s16)alpha >= 128) {
            g_SysThreads[1].tail.title_screen.secondary_alpha = 128u;
            secondary_active                                  = 0;
        }

        if (primary_active == 0u && secondary_active == 0u) {
            *phase = 2u;
        }
    } else if (p == 2u) {
        primary_active                                    = 0;
        secondary_active                                  = 0;
        g_SysThreads[1].tail.title_screen.primary_alpha   = 128u;
        g_SysThreads[1].tail.title_screen.secondary_alpha = 128u;
    }

    if (g_SysThreads[1].tail.title_screen.popup.bytes.choice_phase != 0u) {
        Title_DrawChoicePanels(secondary_active, LOBU(g_SysThreads[1].tail.title_screen.secondary_alpha));
        Title_DrawIconPair(26, 24, secondary_active, LOBU(g_SysThreads[1].tail.title_screen.secondary_alpha));
        Title_DrawLabelPair(-6, 28, primary_active, LOBU(g_SysThreads[1].tail.title_screen.primary_alpha));
    }
}
