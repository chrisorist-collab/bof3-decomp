/* area030: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "area030_04.h"
#include "hooks/mods.h"

static void Fishing_FishStepHeading(void);

static s32 Fishing_CheckAnchorSettle(void);

static void Fishing_DrawHUD(s16 panel_x, s16 panel_y);
static void Fishing_DrawDepthGauge(s16 panel_x, s16 panel_y);
static void Fishing_DrawIconStrip(s16 strip_x, s16 strip_y, u8 icon_mode, s32 icon_count);
static void Fishing_ActorDrawScaled(void);
static void Fishing_DrawReelCursor(s16 panel_x, s16 panel_y, u8 panel_width, s8 u_offset, u8 ot_layer, s8 is_enabled);
static void Fishing_DrawGlyph(u8 color, u8* pixels, u8 mask, s16 value);
static void Fishing_DrawCatchBar(s16 panel_x, s16 panel_y);
static void Fishing_DrawCatchIcon(s16 sprite_x, s16 sprite_y, u8 icon_index);
static void Fishing_DrawCatchRow(s32 item, s32 count, s32 column);
static void Fishing_DrawRank(s16 x, s16 y);
static void Fishing_DrawIconRow(s16 cell_x, s16 cell_y, u16 icon_index);
static void Fishing_DrawPageNumber(void);
static void Fishing_DrawRecordWindow(s16 panel_x, s16 panel_y);
static void Fishing_DrawRecordHeader(s16 list_x, s16 list_y);
static void Fishing_DrawTab(s16 x, s16 y, u8 column_mode);
static void Fishing_ShopDrawListHeader(s32 x, s16 y);
static void Fishing_ShopDrawMarker(s16 x, s16 y, u8 height);
static void Fishing_ShopDrawPanelFrame(s32 x, s32 y);
static void Fishing_DrawWindowOutline(u16 x, u16 y, u16 w, u16 h, u8 shade);
static void Fishing_SelectGear(void);
static bool Fishing_FishStacksFull(void);
static void Fishing_DrawDimScreen(void);
static void Fishing_DrawPromptBox(s32 x, s32 y);
static void Fishing_DrawCautionBox(s32 x, s32 y);
static void Fishing_UpdateDownFlash(void);
static void Fishing_StepLabelSlots(void);
static void Fishing_ReelPlaySE(void);
static void Fishing_DrawNewRecord(void);
static s32  Fishing_EndOnButton(u16 request);
static void Fishing_ActorsReset(void);
static bool Fishing_LureInRange(void);
static void Fishing_MoveFish(void);
static bool Fishing_CursorDistanceFlag(u8 current_byte, u8 target_byte);
static void Fishing_FishStaminaAdd(s8 delta);

/* Returns without observable side effects. */
/* func_801D0C90 */
MATCH void Area_DoNothing(void) {
}

/* Dispatches the AREA030 scratchpad work byte 0x01 through the
 * overlay's handler table. */
/* func_801D0C98 */
MATCH void Fishing_UpdateHUDStep(void) {
    g_FishingHUDStepHandlers[SELF(FishingState)->handler_index]();
}

/* Copies the four AREA030 entry bytes into the scratch record and
 * seeds its panel fields, position limit and state counter. */
/* func_801D0CDC */
MATCH void Fishing_HUDInit(void) {
    FishingState* panel;
    FishingState* blank;
    FishingState* state;

    SELF(FishingState)->saved_25       = g_Game.members[0].sheet_page;
    SELF(FishingState)->saved_26       = g_Game.members[0].sheet_row;
    SELF(FishingState)->saved_value_27 = g_Game.members[0].clut_select;
    SELF(FishingState)->saved_value_28 = g_Game.members[0].palette_8bit;
    SELF(FishingState)->state_29       = 2;
    SELF(FishingState)->active_flags   = 0x80;

    panel                      = SELF(FishingState);
    panel->counter_48          = 0;
    blank                      = SELF(FishingState);
    panel->origin_x            = 0x39;
    panel->origin_y            = 0xC8;
    blank->tint_flags          = 0;
    SELF(FishingState)->tint.r = 0;
    SELF(FishingState)->tint.g = 0;
    SELF(FishingState)->tint.b = 0;

    state                = SELF(FishingState);
    state->cursor_10     = 0xF0;
    state->handler_index = (state->handler_index + 1);
}

/* Subtracts 8 from the work position, clamps it to 0xAE when lower, increments the work state byte, and
 * submits the position. */
/* func_801D0DDC */
MATCH void Fishing_HUDSlideIn(void) {
    FishingState* work;
    u8            state;
    s32           position;

    work            = SELF(FishingState);
    position        = work->cursor_10 - 8;
    work->cursor_10 = position;
    if (position < 174) {
        state               = work->handler_index;
        work->cursor_10     = 0xAE;
        work->handler_index = state + 1;
    }
    Fishing_DrawHUD(12, SELF(FishingState)->cursor_10);
}

/* Dispatches the per-slot handler selected by scratchpad work byte
 * 0x02, then opens dialog 0xC at the work area's halfword 0x10. */
/* func_801D0E40 */
MATCH void Fishing_HUDUpdateMode(void) {
    g_FishingHUDModeHandlers[SELF(FishingState)->mode_index]();
    Fishing_DrawHUD(12, SELF(FishingState)->cursor_10);
}

/* Adds 8 to the work position and, once it reaches 0xF1, resets the
 * position to 0xF0, clears the sub-state bytes and steps the work state, then
 * submits the position. */
/* func_801D0E9C */
MATCH void Fishing_HUDSlideOut(void) {
    FishingState* work;
    s32           position;
    FishingState* sub;

    work            = SELF(FishingState);
    position        = work->cursor_10 + 8;
    work->cursor_10 = position;
    if (position >= 241) {
        work->handler_index           = 1;
        sub                           = SELF(FishingState);
        work->cursor_10               = 0xF0;
        sub->mode_index               = 0;
        SELF(FishingState)->sub_index = 0;
    }
    Fishing_DrawHUD(12, SELF(FishingState)->cursor_10);
}

/* Dispatches the AREA030 scratchpad work byte 0x03 through the
 * overlay's handler table. */
/* func_801D0F18 */
MATCH void Fishing_UpdateSubStep(void) {
    g_FishingSubStepHandlers[SELF(FishingState)->sub_index]();
}

/* Fills the area's 32-entry CLUT working copy from the palette
 * block selected by g_Game.members[0].clut_select: entries 1-30 come from the selected 0x200-byte
 * block plus the selected 0x40-byte unit, marked opaque, and entries 0 and 31
 * are cleared. It then publishes the palette serial and either selects the
 * late stage (g_AreaTargetCellY >= 0x39) or seeds the panel bytes before stepping the
 * scratchpad state byte 0x03. */
/* func_801D0F5C */
MATCH void Fishing_LoadAreaClut(void) {
    u8*  selected;
    u16* dest;
    u32  palette;
    u32  row;
    u32  offset;
    u8   entry;
    u16  color;
    s32  i;

    i        = 1;
    selected = &g_Game.members[0].clut_select;
    palette  = AREA_PALETTE_WORK;
    dest     = (u16*)GAME_PALETTE_MIRROR + 1;
    do {
        entry  = *selected;
        offset = i * 2;
        row    = ((entry >> 3) << 9) + palette;
        color  = MEM(u16, offset + (((entry & 0x7) << 6) + row));
        i += 1;
        dest[96] = color | PSX_COLOR_STP_BIT;
        dest += 1;
    } while (i < 31);

    g_AreaPaletteMirrorSlot3[0]    = 0;
    g_AreaPaletteMirrorSlot3End    = 0;
    g_GfxPalettePending            = 1;
    SELF(FishingState)->tint_flags = 1;

    if (COORD_INT(g_AreaCamera.scroll_y) >= 0x39) {
        SELF(FishingState)->mode_index = 3;
        SELF(FishingState)->sub_index  = 2;
    } else {
        SELF(FishingState)->saved_index = SELF(FishingState)->saved_value_27;
        SELF(FishingState)->flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(FishingState)->saved_value_27 = 0x7B;
        SELF(FishingState)->tint.r         = -0x80;
        SELF(FishingState)->tint.g         = -0x80;
        SELF(FishingState)->tint.b         = -0x80;
        SELF(FishingState)->sub_index      = (SELF(FishingState)->sub_index + 1);
    }
}

/* Grows the three AREA030 scratch bytes by 0x10 and, once the first
 * one reaches -0x40, clears them and the scratch flags before stepping the
 * scratch state, then defers to the AREA030 handler. */
/* func_801D10AC */
MATCH void Fishing_HUDTintBrighten(void) {
    SELF(FishingState)->tint.r += 0x10;
    SELF(FishingState)->tint.g += 0x10;
    SELF(FishingState)->tint.b += 0x10;

    if (SELF(FishingState)->tint.r >= -0x40) {
        SELF(FishingState)->tint.r = 0;
        SELF(FishingState)->tint.g = 0;
        SELF(FishingState)->tint.b = 0;
        SELF(FishingState)->flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(FishingState)->saved_value_27 = SELF(FishingState)->saved_index;
        SELF(FishingState)->sub_index      = 0;
        SELF(FishingState)->mode_index++;
    }
    Fishing_CopyPlayerAnim();
}

/* Copies current AREA030 settings into the active scratch record.
 * Mode 1 clears its flag and returns; otherwise a signed world value at least
 * 0x39 sets the flag to 3 before the remaining fields are copied. */
/* FAKE: retail stores the +0x54..+0x5A fields through byte-pointer views; typed stores let gcc hoist the later loads.
 */
/* func_801D11C0 */
MATCH void Fishing_CopyPlayerAnim(void) {
    if (g_Game.members[0].header.step == FISHING_SCENE_READY) {
        ACTOR_CLEAR_STEP();
        return;
    }
    if (COORD_INT(g_AreaCamera.scroll_y) >= 0x39) {
        SELF(Actor)->header.step = 3;
    }
    SELF(Actor)->mirror            = g_Game.members[0].mirror;
    SELF(Actor)->script_step_count = g_Game.members[0].script_step_count;
    SELF(Actor)->anim_delay        = g_Game.members[0].anim_delay;
    SELF(Actor)->script_record     = g_Game.members[0].script_record;
    SELF(Actor)->script            = g_Game.members[0].script;
    SELF(Actor)->range_54.table    = g_Game.members[0].range_54;
    SELF(Actor)->script_pc         = g_Game.members[0].script_pc;
    SELF(Actor)->frame_cells       = g_Game.members[0].frame_cells;
    Area_AddActor();
}

/* Dispatches the AREA030 scratchpad mode byte through the overlay's
 * jump table. */
/* func_801D12C8 */
MATCH void Fishing_UpdateHUDInitStep(void) {
    g_FishingHUDInitStepHandlers[SELF(FishingState)->sub_index]();
}

/* Fills area palette entries 1-30 from the selected CLUT block,
 * marks them opaque, resets palette state, initializes scratchpad values,
 * and advances the work state before calling func_8014D4E0. */
/* func_801D130C */
MATCH void Fishing_InitHUDClut(void) {
    s32           i;
    u8*           selected;
    u16*          dest;
    u32           palette;
    u32           row;
    u32           offset;
    u8            entry;
    u16           color;
    FishingState* state_work;

    i        = 1;
    selected = &g_Game.members[0].clut_select;
    palette  = AREA_PALETTE_WORK;
    dest     = &g_AreaPaletteCopy[15][1];
    do {
        entry  = *selected;
        offset = i * 2;
        row    = ((entry >> 3) << 9) + palette;
        color  = MEM(u16, offset + (((entry & 0x7) << 6) + row));
        i += 1;
        dest[96] = color | PSX_COLOR_STP_BIT;
        dest += 1;
    } while (i < 31);

    g_AreaPaletteMirrorSlot3[0]     = 0;
    g_AreaPaletteMirrorSlot3End     = 0;
    SELF(FishingState)->saved_index = SELF(FishingState)->saved_value_27;
    SELF(FishingState)->flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(FishingState)->saved_value_27 = 0x7B;
    SELF(FishingState)->tint_flags     = 1;
    SELF(FishingState)->tint.r         = -0x40;
    SELF(FishingState)->tint.g         = -0x40;
    SELF(FishingState)->tint.b         = -0x40;
    state_work                         = SELF(FishingState);
    g_GfxPalettePending                = 1;
    state_work->sub_index              = (state_work->sub_index + 1);
    Area_AddActor();
}

/* Decays the three AREA030 scratch bytes by 0x10 and, once the first
 * one wraps to -0x80, clears them and the scratch flags before advancing the
 * scratch state byte; any other value defers to the AREA030 handler. */
/* func_801D1434 */
MATCH void Fishing_HUDTintDarken(void) {
    SELF(FishingState)->tint.r -= 0x10;
    SELF(FishingState)->tint.g -= 0x10;
    SELF(FishingState)->tint.b -= 0x10;

    if (SELF(FishingState)->tint.r == -0x80) {
        SELF(FishingState)->tint.r = 0;
        SELF(FishingState)->tint.g = 0;
        SELF(FishingState)->tint.b = 0;
        SELF(FishingState)->flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(FishingState)->saved_value_27 = SELF(FishingState)->saved_index;
        SELF(FishingState)->sub_index++;
    } else {
        Fishing_CopyPlayerAnim();
    }
}

/* Selects the AREA030 scratch mode bytes from the world state:
 * mode 1 clears the flag, otherwise a low world halfword sets it; either
 * way the follow byte is cleared. */
/* func_801D1538 */
MATCH void Fishing_SelectHUDMode(void) {
    FishingState* spike;

    if (g_Game.members[0].header.step == FISHING_SCENE_READY) {
        spike             = SELF(FishingState);
        spike->mode_index = 0;
    } else {
        u8 bit = 1;

        if (COORD_INT(g_AreaCamera.scroll_y) >= 0x38) {
            return;
        }
        spike             = SELF(FishingState);
        spike->mode_index = bit;
    }

    spike            = SELF(FishingState);
    spike->sub_index = 0;
}

/* Draws the AREA030 countdown panel: it lays out three icon cells,
 * formats the remaining count from the world byte pair into the shared UI
 * character buffer, and draws the two-line caption with an extra emphasis row
 * when the count has reached 50 in graphics mode 4. */
/* func_801D159C */
MATCH static void Fishing_DrawHUD(s16 panel_x, s16 panel_y) {
    s8 remaining;

    Fishing_SetDrawMode(5, GFX_LAYER_EFFECT);
    Fishing_DrawSprite(13, GFX_LAYER_EFFECT, (panel_x + 24), (panel_y + 8));
    Fishing_SetDrawMode(0, GFX_LAYER_EFFECT);
    Fishing_DrawSprite(14, GFX_LAYER_EFFECT, panel_x, panel_y);
    Fishing_DrawSprite(15, GFX_LAYER_EFFECT, (panel_x + 256), panel_y);

    if (g_SpawnedActors[0].header.mode == 0) {
        remaining = 0;
    } else {
        /* FAKE: retail reads the low byte of the y integer half (lbu). */
        remaining = 62 - *(u8*)&COORD_INT(g_SpawnedActors[0].pos.y);
    }

    CLAMP_MIN(remaining, 0);
    TEXT_Format(g_UITextFormatBuffer, g_FishingTwoDigitFormat, remaining);

    if (remaining >= 0x32 && g_Game.members[0].header.step == FISHING_SCENE_HOOKED && (g_FrameCount & 4) != 0) {
        UI_TextDrawASCII((panel_x + 240), (panel_y + 26), UI_TEXT_HIGHLIGHT, g_UITextFormatBuffer);
    } else {
        UI_TextDrawASCII((panel_x + 240), (panel_y + 26), UI_TEXT_NORMAL, g_UITextFormatBuffer);
    }
    Fishing_DrawDepthGauge(panel_x, panel_y);
}

/* Builds the AREA030 Gouraud quad panel: two 16-pixel-wide columns
 * whose right column repeats the left column's edge, then appends the 0x24-byte
 * prim with the caller's semi-transparency mode. */
/* func_801D1744 */
MATCH static void Fishing_DrawGaugeGradient(s16 panel_x, s16 panel_y, u8 column_shade) {
    POLY_G4* prim;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    prim->x0 = panel_x;
    prim->x1 = panel_x + 16;
    prim->y0 = panel_y;
    prim->y1 = panel_y;
    prim->x2 = prim->x0;
    prim->x3 = prim->x1;
    prim->y2 = prim->y0 + 32;
    prim->y3 = prim->y2;
    setRGB0(prim, 100, 100, 128);
    setRGB1(prim, 100, 100, 128);
    setRGB2(prim, 0, 0, 80);
    setRGB3(prim, 0, 0, 80);
    GFX_AddPrim(column_shade, sizeof(POLY_G4));
}

/* PsyQ SetSprt16; the SDK map omits this entry, so the address name is kept. */

/* Configures the shared 16x16 sprite prim as the AREA030 mode
 * icon and appends it with the caller's semi-transparency mode. The sprite's U
 * coordinate comes from the texture table entry selected by the world graphics
 * mode bits. */
/* func_801D1818 */
MATCH static void Fishing_DrawGaugeMarker(s16 sprite_x, s16 sprite_y, u8 icon_index) {
    SPRT_16* prim;

    Fishing_SetDrawMode(0, icon_index);
    prim = GFX_CURSOR(SPRT_16);
    SetSprt16(prim);
    PSX_SET_NEUTRAL_RGB(prim);
    prim->clut = getClut(0, 489);
    setXY0(prim, sprite_x, sprite_y);
    setUV0(prim, g_FishingMarkerFrames[(g_FrameCount >> 0x3) & 3], 72);
    GFX_AddPrim(icon_index, sizeof(SPRT_16));
}

/* Configures the shared 8x8 sprite prim as the dim AREA030 icon
 * marker and appends it with the caller's semi-transparency mode. */
/* func_801D18CC */
MATCH static void Fishing_DrawIcon(s16 sprite_x, s16 sprite_y, u8 icon_index) {
    SPRT_8* prim;

    prim = GFX_CURSOR(SPRT_8);
    SetSprt8(prim);
    PSX_SET_NEUTRAL_RGB(prim);
    prim->clut = getClut(0, 489);
    setXY0(prim, sprite_x, sprite_y);
    setUV0(prim, 184, 72);
    GFX_AddPrim(icon_index, sizeof(SPRT_8));
}

/* PsyQ SetPolyF4; the SDK map omits this entry, so the address name is kept. */

/* Draws the AREA030 panel's bottom caption bar: a Gouraud panel plus
 * a 16x16 mode sprite, then a flat quad built from the two caption columns. The
 * bar top tracks the world height helper unless the countdown gate is off, and
 * the second icon slides up while the count is still running. */
/* func_801D195C */
MATCH static void Fishing_DrawDepthGauge(s16 panel_x, s16 panel_y) {
    POLY_F4* prim;
    s16      x;
    s16      y;
    s16      base;

    Fishing_DrawGaugeGradient((panel_x + 88), (panel_y + 8), 4);

    if (g_SpawnedActors[0].header.mode == 0) {
        y = panel_y;
    } else {
        y = panel_y - Area_HeightSample(g_SpawnedActors[0].pos.x.fixed, g_SpawnedActors[0].pos.y.fixed) / 32;
    }
    base = panel_y;
    CLAMP_MIN(y, base);
    x = (panel_x + 89);
    Fishing_DrawGaugeMarker(x, y, 4);

    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    prim->x1 = (panel_x + 105);
    setXY0(prim, x, (y + 16));
    prim->y1 = (y + 16);
    prim->y2 = (base + 40);
    prim->y3 = (base + 40);
    setRGB0(prim, 72, 32, 0);
    prim->x2 = prim->x0;
    prim->x3 = prim->x1;
    GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_F4));

    if (g_SpawnedActors[0].header.mode == 4) {
        y = 180;
        if (COORD_INT(g_SpawnedActors[0].pos.z) <= 0) {
            y = 180 - COORD_INT(g_SpawnedActors[0].pos.z) / 32;
        }
        Fishing_DrawIcon((panel_x + 105), y, 2);
    }
}

/* Dispatches the AREA030 scratchpad state byte through the overlay's
 * jump table. */
/* func_801D1B10 */
MATCH static void Fishing_CastGaugeUpdate(void) {
    g_FishingCastGaugeStepHandlers[SELF(FishingState)->handler_index]();
}

/* Seeds the AREA030 scratchpad record for the next state and advances
 * the state byte. */
/* func_801D1B54 */
MATCH void Fishing_CastGaugeInit(void) {
    FishingState* record;
    u8            cast_speed;

    record                = SELF(FishingState);
    cast_speed            = g_FishingRodRow->cast_power_speed;
    record->pos_x         = 0;
    record->cursor_10     = 0;
    record->counter_1C    = 0;
    record->step_delta    = cast_speed;
    record->handler_index = (record->handler_index + 1);
}

/* Queues the two AREA030 menu icon gouraud quads: the top half with
 * the light corners at the bottom, then the bottom half with the light corners
 * at the top. */

/* func_801D1B88 */
MATCH static void Fishing_DrawGaugeFill(s16 quad_x, s16 quad_y, s16 quad_width, u8 corner_shade) {
    POLY_G4* prim;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    setXY0(prim, quad_x, quad_y);
    prim->x1 = quad_x + quad_width;
    prim->y1 = quad_y;
    setRGB0(prim, 0, 0, 0);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, 0, 128, 0);
    setRGB3(prim, 0, 128, 0);
    prim->x2 = prim->x0;
    prim->x3 = prim->x1;
    prim->y2 = prim->y0 + 4;
    prim->y3 = prim->y2;
    GFX_AddPrim(corner_shade & BYTE_MASK, sizeof(POLY_G4));

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    prim->x1 = quad_x + quad_width;
    setXY0(prim, quad_x, quad_y + 4);
    prim->y1 = quad_y + 4;
    setRGB0(prim, 0, 128, 0);
    setRGB1(prim, 0, 128, 0);
    setRGB2(prim, 0, 0, 0);
    setRGB3(prim, 0, 0, 0);
    prim->x2 = prim->x0;
    prim->x3 = prim->x1;
    prim->y2 = prim->y0 + 4;
    prim->y3 = prim->y2;
    GFX_AddPrim(corner_shade & BYTE_MASK, sizeof(POLY_G4));
}

/* Advances the active AREA030 panel animation (the 0xC scroll
 * position, the 0x10 spring) according to the panel mode, then draws the
 * panel window and the bar whose length follows the scroll position; mode 3
 * also seeds the next panel's position. */
/* func_801D1CF0 */
MATCH void Fishing_CastGaugeSweep(void) {
    FishingState* work;
    FishingState* fresh;
    FishingState* back;
    s32           speed;

    work  = SELF(FishingState);
    speed = work->step_delta;
    if (speed != 0) {
        switch (g_FishingRodRow->cast_sweep_direction) {
            case 0:
                work->pos_x = work->pos_x + speed;
                if ((s32)work->step_delta > 0 && work->pos_x >= 0xFF) {
                    work->pos_x      = 0xFF;
                    work->step_delta = -work->step_delta;
                } else {
                    back = SELF(FishingState);
                    if ((s32)back->step_delta < 0 && back->pos_x <= 0) {
                        back->pos_x      = 0;
                        back->step_delta = -back->step_delta;
                    }
                }
                break;
            case 1:
                if (work->pos_x == GAME_NONE) {
                    work->pos_x = 0;
                } else {
                    work->pos_x = work->pos_x + speed;
                    if (work->pos_x >= 0x100) {
                        work->pos_x = 0xFF;
                    }
                }
                break;
            case 2:
                if (work->cursor_10 < 0) {
                    work->cursor_10 = work->cursor_10 + speed;
                    if (work->cursor_10 >= 0) {
                        work->cursor_10 = -1;
                    }
                } else {
                    work->cursor_10 = work->cursor_10 + speed;
                }
                fresh        = SELF(FishingState);
                fresh->pos_x = fresh->pos_x + fresh->cursor_10;
                if (fresh->cursor_10 > 0) {
                    if (fresh->pos_x >= 0xFF) {
                        fresh->pos_x     = 0xFF;
                        fresh->cursor_10 = -fresh->cursor_10;
                    }
                } else if (fresh->pos_x <= 0) {
                    fresh->pos_x     = 0;
                    fresh->cursor_10 = 0;
                }
                break;
        }
    }
    Fishing_SetDrawMode(0, GFX_LAYER_EFFECT_FRONT);
    Fishing_DrawSprite(16, GFX_LAYER_EFFECT_FRONT, 135, 180);
    Fishing_DrawGaugeFill(136, 203, ((SELF(FishingState)->pos_x * 96) / 255), 2);
    if (g_Game.members[0].header.step == FISHING_SCENE_WAIT) {
        SELF(FishingState)->origin_x = 0xB8;
        SELF(FishingState)->origin_y = 0xD1;
        SELF(FishingState)->handler_index += 1;
    }
}

/* Draws the AREA030 status banner: queues the current mode's label
 * strip, then the icon quad with the elapsed-battle count clamped to 0..4. */

/* func_801D1F38 */
MATCH void Fishing_CastGaugeShowGear(void) {
    u8 label;
    s8 count;
    s8 elapsed;

    if (g_FrameCount & 0x40) {
        label = g_SaveData.fishing_equipment.rod_id;
        UI_TextDraw(138, 200, UI_TEXT_NORMAL, ITEM_NAME_LENGTH, (u8*)&g_Accessories[label]);
    } else {
        label = g_SaveData.fishing_equipment.lure_id;
        UI_TextDraw(138, 200, UI_TEXT_NORMAL, ITEM_NAME_LENGTH, (u8*)&g_Accessories[label]);
    }

    count = (g_SpawnedActors[0].owner_slot - g_FishingLureRow->depth_level);
    if (count >= 0) {
        elapsed = count;
        if (count >= 5) {
            elapsed = 4;
        }
    } else {
        elapsed = 0;
    }

    count = elapsed;
    if (count != 0) {
        Fishing_DrawIconStrip((g_SpawnedActors[0].screen_x + 0xA), (g_SpawnedActors[0].screen_y - 0x18), 2, (u8)count);
    }
}

/* Queues the two AREA030 icon strip primitives for the selected mode. */
/* func_801D2034 */
MATCH static void Fishing_DrawIconStrip(s16 strip_x, s16 strip_y, u8 icon_mode, s32 icon_count) {
    Fishing_SetDrawMode(0, icon_mode);
    Fishing_DrawSprite(23, icon_mode, strip_x, strip_y);
    Fishing_DrawSprite((u8)(icon_count + 0x17), icon_mode, (strip_x + 40), strip_y);
}

/* Dispatches the AREA030 battle-intro scratchpad state byte through
 * the overlay's jump table. */
/* func_801D20C8 */
MATCH static void Fishing_LureUpdate(void) {
    g_FishingLureStepHandlers[SELF(FishingState)->handler_index]();
}

/* Starts the lure cast and positions the camera over its travel height. */
/* func_801D210C */
MATCH void Fishing_LureCast(void) {
    FishingState* work;
    s32           distance;
    s32           cursor_y;
    s32           index;

    work                                  = SELF(FishingState);
    work->motion.fixed                    = g_Game.members[0].pos.x.fixed;
    work->y_38.pos_y                      = g_Game.members[0].pos.y.fixed - COORD_HALF;
    COORD_INT(SELF(FishingState)->bounce) = Area_HeightSample(work->motion.fixed, work->y_38.pos_y) + 0x100;

    distance                      = g_FishingRodRow->max_distance * g_SpawnedActors[2].vx / 255 + 8;
    SELF(FishingState)->cursor_10 = distance;
    SELF(FishingState)->cue_index = distance / 15;
    if (SELF(FishingState)->cue_index >= 4) {
        SELF(FishingState)->cue_index = 3;
    }
    cursor_y                      = SELF(FishingState)->y_38.pos_y - (SELF(FishingState)->cursor_10 << 15);
    SELF(FishingState)->cursor_10 = cursor_y;
    if (cursor_y >= FISHING_CAMERA_Y_MAX) {
        g_AreaScrollTargetCoordY.fixed = FISHING_CAMERA_Y_MAX;
    } else if (cursor_y < FISHING_CAMERA_Y_MIN) {
        g_AreaScrollTargetCoordY.fixed = FISHING_CAMERA_Y_MIN;
    } else {
        g_AreaScrollTargetCoordY.fixed = cursor_y;
    }

    g_AreaCameraSpeed                = 0;
    SELF(FishingState)->pos_x        = 0;
    SELF(FishingState)->bounce_speed = g_FishingLureCastSteps[SELF(FishingState)->cue_index].step;
    SELF(FishingState)->bounce_accel = g_FishingLureCastSteps[SELF(FishingState)->cue_index].limit;
    SELF(FishingState)->active_flags = 0;
    SELF(FishingState)->state_29     = 5;
    SELF(FishingState)->counter_48   = 1;
    SELF(FishingState)->flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(FishingState)->saved_index  = 0;
    SELF(FishingState)->tint.r       = 0;
    SELF(FishingState)->tint.g       = 0;
    SELF(FishingState)->tint.b       = 0;
    SELF(FishingState)->screen_depth = 0;
    SELF(FishingState)->angle_x      = 0;
    SELF(FishingState)->angle_y      = 0;
    SELF(FishingState)->angle_z      = 0;
    SELF(FishingState)->state_2A     = 0;
    SELF(FishingState)->counter_48   = 1;

    Area_SceneSelectRecord(g_FishingLureRow->scene_id);
    Script_Select(1);
    index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 10;
    }
    SELF(FishingState)->counter_07 = g_FishingLureRow->depth_level;
    SELF(FishingState)->handler_index++;
}

/* Clamps the work record's height to the retail range, then either
 * settles the record on arrival (clears motion and advances the state) or steps
 * its Y coordinate toward the target and updates X/Z from the current motion. */
/* func_801D23F4 */
MATCH void Fishing_LureFly(void) {
    s32           target_y;
    s32           step;
    s32           current_y;
    s32           height;
    FishingState* work_d;
    FishingState* work_b;
    FishingState* work_e;
    FishingState* work_a;
    FishingState* work_c;

    height = SELF(FishingState)->cursor_10;
    if (height >= FISHING_CAMERA_Y_MAX) {
        g_AreaScrollTargetCoordY.fixed = FISHING_CAMERA_Y_MAX;
    } else if (height < FISHING_CAMERA_Y_MIN) {
        g_AreaScrollTargetCoordY.fixed = FISHING_CAMERA_Y_MIN;
    } else {
        g_AreaScrollTargetCoordY.fixed = height;
    }
    work_a    = SELF(FishingState);
    current_y = work_a->y_38.pos_y;
    target_y  = work_a->cursor_10;
    if (current_y == target_y) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        work_b               = SELF(FishingState);
        work_b->timer        = 0;
        work_c               = SELF(FishingState);
        work_b->bounce.fixed = 0;
        work_b->bounce_speed = 0;
        work_b->bounce_accel = 0;
        work_c->step_index   = 0;
        if (g_AreaCameraMoving == 0) {
            work_c                = SELF(FishingState);
            g_AreaCameraSpeed     = 0;
            work_c->cursor_10     = 0;
            work_c->handler_index = (work_c->handler_index + 1);
        }
        Script_Select(4U);
    } else {
        if (current_y == (target_y + g_FishingLureFlyCueSteps[work_a->cue_index].height_offset)) {
            work_a->bounce_accel = g_FishingLureFlyCueSteps[work_a->cue_index].step_delta;
        }
        work_d               = SELF(FishingState);
        step                 = work_d->bounce_speed + work_d->bounce_accel;
        work_d->bounce_speed = step;
        if (((work_d->cursor_10 + g_FishingLureFlyCueSteps[work_d->cue_index].height_offset) < work_d->y_38.pos_y) &&
            (step < 0)) {
            work_d->bounce_speed = 0;
            work_d->bounce_accel = 0;
        }
        work_e               = SELF(FishingState);
        work_e->motion.fixed = (work_e->motion.fixed + work_e->pos_x);
        work_e->y_38.pos_y   = (work_e->y_38.pos_y - 0x4000);
        work_e->bounce.fixed = (work_e->bounce.fixed + work_e->bounce_speed);
        if (work_e->y_38.pos_y == TO_COORD(60)) {
            g_AreaCameraSpeed = 0x40;
        }
        Script_AnimStepLoop();
    }
    Area_AddGridActor();
}

/* Advances the AREA030 state byte when the world gate is open,
 * then runs the shared state dispatcher. */
/* func_801D25F0 */
MATCH void Fishing_LureSettle(void) {
    FishingState* record;

    if (Script_AnimStepOnce() != 0u) {
        Script_Select(3);
        record                = SELF(FishingState);
        record->handler_index = (record->handler_index + 1);
    }

    Area_AddGridActor();
}

/* Advances the work record's motion and bounce timers and selects the walk animation direction. */
/* func_801D2648 */
MATCH void Fishing_LureFloat(void) {
    s32 total;
    s32 step;
    s32 cursor;
    s16 slot;

    if (SELF(FishingState)->step_index != 0) {
        SELF(FishingState)->step_index -= 1;
        if (SELF(FishingState)->step_index == 0 && (s8)g_FishingLureRow->depth_level < SELF(FishingState)->counter_07) {
            SELF(FishingState)->step_index = g_FishingLureRow->step_index;
            SELF(FishingState)->counter_07 -= 1;
        }
    }
    SELF(FishingState)->motion.fixed += SELF(FishingState)->pos_x;
    SELF(FishingState)->y_38.pos_y += SELF(FishingState)->cursor_10;
    step                             = SELF(FishingState)->bounce_speed + SELF(FishingState)->bounce_accel;
    total                            = SELF(FishingState)->bounce.fixed + step;
    SELF(FishingState)->bounce_speed = step;
    SELF(FishingState)->bounce.fixed = total;
    if (total > 0 && SELF(FishingState)->bounce_accel == 0) {
        if (SELF(FishingState)->saved_index == 0) {
            SELF(FishingState)->bounce.fixed = 0;
        } else {
            SELF(FishingState)->bounce_speed = 0x40000;
            SELF(FishingState)->bounce_accel = -0x8000;
            slot                             = Actor_FindFreeSpawned() & BYTE_MASK;
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xA;
            }
        }
    } else {
        if (SELF(FishingState)->bounce.fixed < 0 && SELF(FishingState)->bounce_accel != 0) {
            SELF(FishingState)->bounce_accel = 0;
            SELF(FishingState)->saved_index  = 0;
        } else {
            if (SELF(FishingState)->bounce.fixed > 0) {
                SELF(FishingState)->saved_index = 1;
            } else {
                SELF(FishingState)->saved_index = 0;
            }
        }
    }
    SELF(FishingState)->tint_flags = 0;
    if (COORD_INT(SELF(FishingState)->bounce) > 0) {
        SELF(FishingState)->flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(FishingState)->tint.r = 0;
    } else {
        SELF(FishingState)->flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    }
    SELF(FishingState)->tint.g = SELF(FishingState)->tint.r;
    SELF(FishingState)->tint.b = SELF(FishingState)->tint.r;
    cursor                     = SELF(FishingState)->cursor_10;
    if (cursor > 0) {
        Script_Request(2);
    } else if (cursor < 0) {
        Script_Request(0);
    } else {
        Script_Request(3);
    }
    Script_AnimStepLoop();
    SELF(FishingState)->counter_48 = 2;
    Fishing_ActorDrawScaled();
}

/* Selects the load mode from the scheduled-area flag, then copies the
 * selected AREA030 table row into the scratch record's probe fields and runs
 * the per-frame tail. */
/* func_801D28DC */
MATCH void Fishing_LureHooked(void) {
    FishingState* work;

    if (g_SpawnedActors[5].selection < 0) {
        Script_Request(2);
    } else {
        Script_Request(3);
    }

    work                    = SELF(FishingState);
    work->motion.fixed      = g_Actors[g_FishingHookedFish].pos.x.fixed;
    work->y_38.pos_y        = g_Actors[g_FishingHookedFish].pos.y.fixed;
    COORD_INT(work->bounce) = COORD_INT(g_Actors[g_FishingHookedFish].pos.z);

    Script_AnimStepLoop();
    Fishing_ActorDrawScaled();
}

/* Dispatches the AREA030 scratchpad state byte through the overlay's
 * jump table. */
/* func_801D2978 */
MATCH void Fishing_ActorUpdate(void) {
    g_FishingActorRunHandlers[SELF(FishingState)->handler_index]();
}

/* Initialises the AREA030 scratch work record: copies the five world
 * state bytes at (u32)&D_80143FEC..(u32)&D_80143FF0 into scratch offsets 0x24..0x28, marks
 * 0x29 with 5, clears the byte at 0x48 and the words at 0x3C and 0x60..0x6C,
 * seeds the delta bytes 0x5D..0x5F with -100, then refreshes the record through
 * Fishing_ActorFollow and advances the scratch work index at 0x01. */
/* func_801D29BC */
MATCH void Fishing_ActorInit(void) {
    volatile Actor*        leader;
    volatile FishingState* work;

    leader = (Actor*)&g_SpawnedActors[0];

    SELF(FishingState)->active_flags   = leader->active_flags;
    SELF(FishingState)->saved_25       = leader->sheet_page;
    SELF(FishingState)->saved_26       = leader->sheet_row;
    SELF(FishingState)->saved_value_27 = leader->clut_select;
    SELF(FishingState)->saved_value_28 = leader->palette_8bit;
    SELF(FishingState)->state_29       = 5;

    work                           = SELF(volatile FishingState);
    work->counter_48               = 0;
    work->bounce.fixed             = 0;
    SELF(FishingState)->tint_flags = 0;

    SELF(FishingState)->tint.r       = -100;
    SELF(FishingState)->tint.g       = -100;
    SELF(FishingState)->tint.b       = -100;
    SELF(FishingState)->screen_depth = 0;
    SELF(FishingState)->angle_x      = 0;
    SELF(FishingState)->angle_y      = 0;
    SELF(FishingState)->angle_z      = 0;

    Fishing_ActorFollow();

    SELF(FishingState)->handler_index += 1;
}

/* Either advances the local AREA030 scratch record from the shared
 * world state or falls back to the game-side helper when the countdown gate is
 * not active. */
/* func_801D2AE0 */
MATCH void Fishing_ActorFollow(void) {
    Actor*          work;
    volatile Actor* leader;

    leader = (Actor*)&g_SpawnedActors[0];

    if ((COORD_INT(g_SpawnedActors[0].pos.z) <= 0) || (leader->header.mode == 0u)) {
        Actor_Clear();
        return;
    }

    work              = SELF(Actor);
    work->pos.x.fixed = leader->pos.x.fixed;
    work->pos.y.fixed = leader->pos.y.fixed;
    work->mirror      = leader->mirror;

    work                    = SELF(Actor);
    work->script_step_count = leader->script_step_count;
    work                    = SELF(Actor);
    work->anim_delay        = leader->anim_delay;
    work                    = SELF(Actor);
    work->script_record     = leader->script_record;
    work                    = SELF(Actor);
    work->script            = leader->script;
    work->range_54          = leader->range_54;
    work->script_pc         = leader->script_pc;
    work->frame_cells       = leader->frame_cells;
    Area_AddGridActor();
}

/* Reads byte 0x01 of the scratchpad work object pointed at by the
 * non-volatile pointer cell at 0x1F800044, then calls the handler stored at
 * that index in the g_FishingReelGaugeStepHandlers dispatch table. */
/* func_801D2BF0 */
MATCH static void Fishing_ReelGaugeRun(void) {
    Callback handler;

    handler = g_FishingReelGaugeStepHandlers[SELF(Actor)->header.mode];
    handler();
}

/* Builds the AREA030 fish arrow textured quad from page (576, 256) with CLUT
 * (0, 489), mirrored when flip is nonzero, and queues the prim.
 */

/* func_801D2C34 */
MATCH static void Fishing_DrawFishArrow(s16 x, s16 y, s8 flip, u8 ot_index) {
    POLY_FT4* prim;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);

    prim->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 576, 256);
    prim->clut  = getClut(0, 489);
    setXY0(prim, (x - 8), y);
    prim->x1 = (x + 8);
    PSX_SET_NEUTRAL_RGB(prim);
    prim->y1 = y;
    prim->x2 = prim->x0;
    prim->x3 = prim->x1;
    prim->y2 = prim->y0 + 8;
    prim->y3 = prim->y2;

    if ((flip & BYTE_MASK) == 0) {
        prim->u0 = 40;
        prim->u1 = 56;
    } else {
        prim->u0 = 56;
        prim->u1 = 40;
    }

    prim->v0 = 88;
    prim->v1 = 88;
    prim->u2 = prim->u0;
    prim->u3 = prim->u1;
    prim->v2 = prim->v0 + 8;
    prim->v3 = prim->v2;

    GFX_AddPrim(ot_index & BYTE_MASK, sizeof(POLY_FT4));
}

/* Clears the scratch work object's bytes 0x09-0x0B and halfword
 * 0x30, then advances its state byte 0x01. */
/* func_801D2D74 */
MATCH void Fishing_ReelGaugeInit(void) {
    FishingState* record;
    FishingState* retired;

    record                          = SELF(FishingState);
    record->timer                   = 0;
    retired                         = SELF(FishingState);
    record->origin_y                = 0;
    retired->step_index             = 0;
    SELF(FishingState)->saved_index = 0;
    SELF(FishingState)->handler_index += 1;
}

/* func_801D2DC4 */
/* Reel gauge: moves the cursor toward the hooked fish's limit, then draws the gauge line, the
 * cursor row and the fish arrow. */
/* func_801D2DC4 */
MATCH void Fishing_ReelGaugeUpdate(void) {
    LINE_F2*      prim;
    FishingState* work;
    FishingState* gauge;
    FishingState* panel;
    s16           cursor;
    s16           line;
    s16           marker_y;
    s16           fish_y;
    s16           arrow_y;
    s16           origin;
    s8            limit;
    s32           step;
    s16           bound;
    u8            band;
    u8            size;
    u8            timer;
    s8            flip;

    Fishing_SetDrawMode(0, GFX_LAYER_EFFECT_FRONT);
    Fishing_DrawSprite(0x11, GFX_LAYER_EFFECT_FRONT, 135, 180);
    work = SELF(FishingState);
    if (work->cursor_10 == 0) {
        limit  = (s8)g_Actors[g_FishingHookedFish].counter;
        origin = work->origin_y;
        step   = g_FishingRodRow->reel_cursor_size * 4;
        if ((origin + step + 12 < limit) || (limit < origin - step - 12)) {
            timer = work->timer;
            if (timer >= 15) {
                if (limit < origin) {
                    work->cursor_10 = -1;
                } else if (origin < limit) {
                    work->cursor_10 = 1;
                }
            } else {
                work->timer = timer + 1;
            }
        } else {
            work->timer = 0;
        }
    } else {
        work->timer = 0;
    }
    SELF(FishingState)->origin_y += SELF(FishingState)->cursor_10;
    gauge  = SELF(FishingState);
    cursor = gauge->origin_y;
    if (cursor < g_FishingRodRow->reel_cursor_size * 4 - 36) {
        bound = g_FishingRodRow->reel_cursor_size * 4 - 36;
    } else {
        bound = 36 - g_FishingRodRow->reel_cursor_size * 4;
        if (bound >= cursor) {
            bound = gauge->origin_y;
        }
    }
    gauge->origin_y = bound;
    prim            = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    prim->x0 = 185;
    prim->x1 = 185;
    prim->y0 = 201;
    prim->y1 = 213;
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_F2));

    size     = g_FishingRodRow->reel_cursor_size;
    panel    = SELF(FishingState);
    band     = size * 8 + 24;
    line     = panel->origin_y - size * 4 + 173;
    marker_y = line + size * 8 + 24;
    fish_y   = (s8)g_Actors[g_FishingHookedFish].counter + 185;
    if ((fish_y > marker_y) || (fish_y < line)) {
        Fishing_DrawReelCursor(line, 203, band, (panel->step_index & 7) * 2, GFX_LAYER_EFFECT_FRONT, 1);
    } else {
        Fishing_DrawReelCursor(line, 203, band, (panel->step_index & 7) * 2, GFX_LAYER_EFFECT_FRONT, 0);
    }
    if (g_Actors[g_FishingHookedFish].header.mode == 4) {
        prim = GFX_CURSOR(LINE_F2);
        SetLineF2(prim);
        prim->x0 = 136;
        prim->x1 = g_Actors[g_FishingHookedFish].ext.bounds.half_height * 96 / 256 + 136;
        prim->y0 = 211;
        prim->y1 = 211;
        setRGB0(prim, 128, 0, 0);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_F2));

        flip    = g_Actors[g_FishingHookedFish].vel.y >= 0;
        arrow_y = fish_y < 144 ? 144 : fish_y > 228 ? 228 : fish_y;
        Fishing_DrawFishArrow(arrow_y, 203, flip, 2);
        if (g_Game.members[0].header.step == FISHING_SCENE_HOOKED && g_Actors[g_FishingHookedFish].vars[1] != 3 &&
            (marker_y < arrow_y || arrow_y < line) && !(g_FrameCount & 0xF)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
        }
    }
}

/* Sets the graphic-0 draw mode on the work layer, places the panel
 * sprite at (x, y), gives it the requested width and shifts its u coordinate,
 * then, unless the shared state word masks the layer off (bit 8), sets graphic
 * 6 and appends the matching semi-transparent tile primitive to the layer. */
/* func_801D3244 */
MATCH static void Fishing_DrawReelCursor(s16 panel_x, s16 panel_y, u8 panel_width, s8 u_offset, u8 ot_layer,
                                         s8 is_enabled) {
    TILE* prim;
    SPRT* sprite;
    u8    width;
    s16   x;
    s16   y;
    s8    u_shift;
    u8    enabled;
    u8    layer;
    s32   w;

    layer   = ot_layer;
    x       = panel_x;
    y       = panel_y;
    enabled = is_enabled;
    u_shift = u_offset;
    width   = panel_width;

    Fishing_SetDrawMode(0, layer);
    sprite     = Fishing_DrawSprite(28, layer, x, y);
    w          = width & BYTE_MASK;
    sprite->w  = w;
    sprite->u0 = sprite->u0 + u_shift;

    if (enabled != 0 && (g_FrameCount & 0x8) == 0) {
        Fishing_SetDrawMode(6, GFX_LAYER_EFFECT_FRONT);
        prim = GFX_CURSOR(TILE);
        SetTile(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x, y);
        setWH(prim, w, 8);
        setRGB0(prim, 255, 0, 0);
        GFX_AddPrim(layer, sizeof(TILE));
    }
}

/* Dispatches the AREA030 scratchpad state byte through the overlay's
 * jump table. */
/* func_801D3358 */
MATCH static void Fishing_UpdateMode(void) {
    g_FishingPopupModeHandlers[SELF(Actor)->header.mode]();
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Seeds the AREA030 panel scratch record for the cursor phase, arms
 * the mode helper with the cursor row and queues the cue that row selects. */
/* func_801D339C */
MATCH void Fishing_PopupInit(void) {
    FishingState* panel;
    FishingState* other;
    FishingState* state;
    u16           cue;

    Area_SceneSelectRecord(0x2B);

    panel               = SELF(FishingState);
    panel->origin_x     = 0x186;
    panel->active_flags = 0x80;
    other               = SELF(FishingState);
    panel->origin_y     = 0x6E;
    other->counter_48   = 0;

    SELF(FishingState)->state_29 = 2;
    SELF(FishingState)->tint.r   = 0;
    SELF(FishingState)->tint.g   = 0;
    SELF(FishingState)->tint.b   = 0;
    SELF(FishingState)->state_2A = 0;

    Script_Select(SELF(FishingState)->cue_index);

    cue = g_FishingPopupScenes[SELF(FishingState)->cue_index];
    if (cue != 0xFFFF) {
        SND_SEPlay(cue);
    }

    state                = SELF(FishingState);
    state->handler_index = (state->handler_index + 1);
}

/* Counts down the AREA030 scratch timer at +0x2E; when it falls
 * below the threshold it reloads the counter pair and advances the state
 * byte, then runs the shared state dispatcher. */
/* func_801D34A0 */
MATCH void Fishing_PopupSlideIn(void) {
    FishingState* work;
    s32           val;
    FishingState* stepped;

    work = SELF(FishingState);

    val            = work->origin_x - 0x1E;
    work->origin_x = val;

    if ((s16)val < 0xA1) {
        work->timer            = 30;
        stepped                = SELF(FishingState);
        work->origin_x         = 0xA0;
        stepped->handler_index = (stepped->handler_index + 1);
    }

    Area_AddActor();
}

/* Ticks down the AREA030 scratch counter at +0x09, advancing the
 * state byte when it reaches zero, then runs the shared state dispatcher. */
/* func_801D3510 */
MATCH void Fishing_PopupHold(void) {
    u8* head = SELF(u8);
    u8* tail;
    u8  frames_left;

    frames_left = (head[9] - 1);
    head[9]     = frames_left;

    tail = SELF(u8);
    if (tail[9] == 0) {
        tail[1] = (tail[1] + 1);
    }

    Area_AddActor();
}

/* Counts down the AREA030 scratch timer at +0x2E; on expiry it
 * resets the timer and the state byte, otherwise it runs the shared
 * state dispatcher. */
/* func_801D3574 */
MATCH void Fishing_PopupSlideOut(void) {
    FishingState* work;
    s32           val;

    work           = SELF(FishingState);
    val            = work->origin_x - 0x1E;
    work->origin_x = val;

    if ((s16)val < -0x45) {
        work->origin_x      = 0xA0;
        work->handler_index = 0;
        return;
    }

    Area_AddActor();
}

/* When the record pointer left the D_80144124 slot and the state
 * byte is below 4, resets the work area; otherwise dispatches the scratch
 * record byte at +1 through the overlay's jump table. */
/* func_801D35CC */
MATCH static void Fishing_PromptUpdate(void) {
    FishingState* record;

    record = SELF(FishingState);
    if (((u8*)record != &g_SpawnedActors[3].header.flags) && (g_SpawnedActors[3].header.mode < 4u)) {
        Actor_Clear();
        return;
    }
    g_FishingPromptStepHandlers[SELF(FishingState)->handler_index]();
}

/* Resets the AREA030 scratchpad panel: it clears the state flag byte,
 * rewinds the panel vertical offset to -0x19, and advances the state byte. */
/* func_801D3650 */
MATCH void Fishing_PromptInit(void) {
    FishingState* state;
    FishingState* next;
    s32           start_y;

    state             = SELF(FishingState);
    state->counter_07 = 0;
    next              = SELF(FishingState);
    start_y           = -0x19;
    state->origin_y   = start_y;
    next->handler_index += 1;
}

/* Advances the local scratch vertical offset, wraps it at the panel
 * limit while stepping the state byte, then routes the panel draw through the
 * helper at `0x801D9534`. */
/* func_801D3684 */
MATCH void Fishing_PromptSlideIn(void) {
    s32 val;

    val                          = SELF(FishingState)->origin_y + 8;
    SELF(FishingState)->origin_y = val;

    if ((s16)val >= 0x13) {
        SELF(FishingState)->origin_y      = 0x12;
        SELF(FishingState)->handler_index = (SELF(FishingState)->handler_index + 1);
    }

    Fishing_DrawWindowFrame(MENU_HEADER_X, SELF(FishingState)->origin_y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
}

/* func_801D36F8 */
MATCH void Fishing_PromptSpawnIcon(void) {
    FishingState* record;
    s8            slot;
    u8            area;

    record = SELF(FishingState);
    if (g_FishingPromptSets[record->cue_index][3] != 0) {
        slot = Actor_FindFreeSpawned();
        if (slot != -1) {
            g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[slot].type         = 0xF;
            area                               = SELF(FishingState)->cue_index;
            g_SpawnedActors[slot].anim_delay   = 0;
            g_SpawnedActors[slot].link         = 0;
            g_SpawnedActors[slot].header.mode  = 8;
            g_SpawnedActors[slot].area_slot    = area;
        }
        SELF(FishingState)->handler_index = 6;
    } else {
        record->row_4B                    = g_FishingPromptSets[record->cue_index][0];
        SELF(FishingState)->handler_index = SELF(FishingState)->handler_index + 1;
    }
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
}

/* Runs the panel helper, then issues the 0x1D text-row draw for
 * the fixed row selected by the scratch record byte at +0x4B. */
/* func_801D3824 */
MATCH void Fishing_PromptDrawTitle(void) {
    u8* record;
    s32 index;

    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    record = SELF(u8);
    index  = record[0x4B];
    UI_TextDraw(29, 20, UI_TEXT_NORMAL, g_FishingMessages[index].length, g_FishingMessages[index].text);
}

/* Runs the panel helper, then issues the 0x1D text-row draw for the
 * table entry selected by the scratch record byte at +0x4B. */
/* func_801D3898 */
MATCH void Fishing_PromptHoldTitle(void) {
    FishingState* record;
    s32           index;

    Fishing_PromptSlideOut();
    record = SELF(FishingState);
    index  = record->row_4B;
    UI_TextDraw(29, (record->origin_y + 2), UI_TEXT_NORMAL, g_FishingMessages[index].length,
                g_FishingMessages[index].text);
}

/* Draws the AREA030 panel header row through the shared helper at
 * `0x801D9534`. */
/* func_801D3908 */
MATCH void Fishing_DrawPanelHeader(void) {
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
}

/* Advances the local scratch vertical offset and routes the next
 * AREA030 panel draw through the later helper at `0x801D9534`. */
/* func_801D3938 */
MATCH void Fishing_PromptSlideOut(void) {
    s32 val;

    val                          = SELF(FishingState)->origin_y - 8;
    SELF(FishingState)->origin_y = val;

    if ((s16)val < -0x19) {
        if (SELF(FishingState)->counter_07 != 0u) {
            SELF(FishingState)->handler_index = 1u;
        } else {
            SELF(FishingState)->handler_index = 0u;
        }
    }

    Fishing_DrawWindowFrame(MENU_HEADER_X, SELF(FishingState)->origin_y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
}

/* Initialises the AREA030 panel scratch record from the current
 * sub-state table entry and advances the panel animation counter. */
/* func_801D39B8 */
MATCH void Fishing_PromptPickText(void) {
    FishingState* record;
    FishingState* panel;
    FishingState* state;
    u8(*table)[4];
    u8* row;
    s32 column;
    u8* value;

    record         = SELF(FishingState);
    table          = g_FishingPromptSets;
    column         = record->column;
    row            = table[record->cue_index];
    record->row_4B = row[column];

    panel             = SELF(FishingState);
    value             = g_FishingMessages[panel->row_4B].text;
    panel->counter_49 = 0;

    state               = SELF(FishingState);
    panel->flags_58     = 0;
    panel->item.pointer = value;
    state->timer        = 4;

    panel                = SELF(FishingState);
    panel->origin_x      = 0x125;
    panel->handler_index = (panel->handler_index + 1);
}

/* Panel cursor fields of the scratchpad work record. */
#define FISHING_CURSOR_TIMER    (SELF(FishingState)->timer)
#define FISHING_CURSOR_ROW_Y    (SELF(FishingState)->origin_x)
#define FISHING_CURSOR_ITEM_PTR (SELF(FishingState)->item.pointer)
#define FISHING_CURSOR_COUNT    (SELF(FishingState)->counter_49)
#define FISHING_CURSOR_CATEGORY (SELF(FishingState)->row_4B)
#define FISHING_CURSOR_FLAG     (SELF(FishingState)->step_index)
#define FISHING_CURSOR_STEP     (SELF(FishingState)->handler_index)

/* Ticks the AREA030 panel item cursor: counts the entry timer down and draws the shrinking row, or on expiry
 * skips a two-byte item code, advances the item pointer and entry count, clamps the count to the category table and
 * hands the new category row to the cursor. */
/* func_801D3A54 */
MATCH void Fishing_PromptScrollText(void) {
    FishingState* work;
    u8*           item;
    u8            max;
    u8            entry_count;
    u8*           item_next;

    work = SELF(FishingState);
    work->timer -= 1;
    work->origin_x -= 2;
    if (FISHING_CURSOR_TIMER == 0) {
        item = (u8*)FISHING_CURSOR_ITEM_PTR;
        if (*item == 0x12 || *item == 0x15) {
            FISHING_CURSOR_ITEM_PTR = item + 1;
        }
        entry_count             = FISHING_CURSOR_COUNT + 1;
        item_next               = FISHING_CURSOR_ITEM_PTR + 1;
        FISHING_CURSOR_ITEM_PTR = item_next;
        FISHING_CURSOR_COUNT    = entry_count;
        FISHING_CURSOR_TIMER    = 4;
        max                     = g_FishingMessages[FISHING_CURSOR_CATEGORY].length;
        if (FISHING_CURSOR_COUNT >= max) {
            FISHING_CURSOR_COUNT = max;
            if (g_FishingMessages[FISHING_CURSOR_CATEGORY].palette != GAME_NONE) {
                FISHING_CURSOR_FLAG = 4;
            } else {
                FISHING_CURSOR_FLAG = 0;
            }
            FISHING_CURSOR_TIMER    = g_FishingMessages[FISHING_CURSOR_CATEGORY].duration;
            FISHING_CURSOR_ITEM_PTR = g_FishingMessages[FISHING_CURSOR_CATEGORY].text;
            FISHING_CURSOR_STEP += 1;
        }
    } else {
        Fishing_DrawGlyph(0, (u8*)FISHING_CURSOR_ITEM_PTR, (8 - FISHING_CURSOR_TIMER * 2) & 0xFE,
                          FISHING_CURSOR_TIMER * 2 + 0x11D);
    }
    if (FISHING_CURSOR_COUNT != 0) {
        UI_TextDraw(FISHING_CURSOR_ROW_Y, (g_SpawnedActors[3].screen_y + 2), UI_TEXT_NORMAL, FISHING_CURSOR_COUNT,
                    g_FishingMessages[FISHING_CURSOR_CATEGORY].text);
    }
}

/* One palette row of g_FishingMessages spans this many bytes. */
#define FISHING_PALETTE_ROW_STRIDE 0xC
/* A palette colour entry spans this many bytes in g_FishingCueColors. */
#define FISHING_COLOR_ENTRY_SIZE   3
/* The queue table g_FishingPromptSets holds this many column slots per row. */
#define FISHING_QUEUE_COLUMN_COUNT 3
/* The palette entry is drawn this many pixels wide. */
#define FISHING_PALETTE_WIDTH      8
/* The entry animation runs this many steps. */
#define FISHING_EXPAND_STEP_COUNT  4
/* Each entry-animation step narrows the palette entry by this many pixels. */
#define FISHING_EXPAND_STEP_STRIDE 2

/* Slides the area-030 shop text: advances the entry animation, queues the next palette entry into the world
 * record table, and redraws the row highlight and the fill bar. */
/* func_801D3C74 */
MATCH void Fishing_PromptGrowGlyphs(void) {
    s32           color_offset;
    s32           color_index;
    s8            entry;
    u8            count;
    u8            anim_count;
    u8            queue_pos;
    u8            color;
    FishingState* palette;
    FishingState* queue;
    FishingState* draw;
    FishingState* flag;
    FishingState* work;
    FishingState* anim;
    FishingState* timer;

    work           = SELF(FishingState);
    count          = work->step_index;
    work->origin_x = (work->origin_x - 2);
    if (count != 0) {
        work->step_index = (count - 1);
        anim             = SELF(FishingState);
        anim_count       = anim->step_index;
        color_offset     = g_FishingMessages[anim->row_4B].palette;
        Fishing_DrawGlyph(g_FishingCueColors.entries[color_offset].palette,
                          g_FishingCueColors.entries[color_offset].glyph,
                          FISHING_PALETTE_WIDTH - (anim_count * FISHING_EXPAND_STEP_STRIDE),
                          0x125 - ((FISHING_EXPAND_STEP_COUNT - anim_count) * FISHING_EXPAND_STEP_STRIDE));
    } else {
        work->timer = (work->timer - 1);
        timer       = SELF(FishingState);
        if (timer->timer == 0) {
            timer->column = (timer->column + 1);
            queue         = SELF(FishingState);
            queue_pos     = queue->column;
            if ((queue_pos >= FISHING_QUEUE_COLUMN_COUNT) ||
                (g_FishingPromptSets[queue->cue_index][queue_pos] == GAME_NONE)) {
                queue->column = 0U;
            }
            if (g_SpawnedActors[3].header.mode != 7) {
                entry = Actor_FindFreeSpawned();
                if (entry != -1) {
                    g_SpawnedActors[entry].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[entry].type         = 0xF;
                    g_SpawnedActors[entry].header.mode  = 8;
                    g_SpawnedActors[entry].area_slot    = SELF(FishingState)->cue_index;
                    g_SpawnedActors[entry].anim_delay   = SELF(FishingState)->column;
                    g_SpawnedActors[entry].link         = 0;
                }
            }
            flag                = SELF(FishingState);
            flag->handler_index = (flag->handler_index + 1);
        }
        palette = SELF(FishingState);
        color   = g_FishingMessages[palette->row_4B].palette;
        if (color != GAME_NONE) {
            UI_TextDraw((palette->origin_x + (palette->counter_49 * FISHING_PALETTE_WIDTH)),
                        (g_SpawnedActors[3].screen_y + 2), g_FishingCueColors.entries[color].palette, 1U,
                        g_FishingCueColors.entries[color].glyph);
        }
    }
    draw = SELF(FishingState);
    UI_TextDraw(draw->origin_x, (g_SpawnedActors[3].screen_y + 2), UI_TEXT_NORMAL, draw->counter_49,
                draw->item.pointer);
}

/* Advances the area message scroll, draws its text line and icon strip. */
/* func_801D3F40 */
MATCH void Fishing_PromptScrollGlyphs(void) {
    u8  id;
    u8  ch;
    u8  left;
    u8  style;
    s16 index;
    s16 scroll;

    scroll                       = (SELF(FishingState)->origin_x - 2);
    SELF(FishingState)->origin_x = scroll;
    if (scroll < 29 && SELF(FishingState)->counter_49 != 0) {
        SELF(FishingState)->text.pointer = SELF(FishingState)->item.pointer;
        ch                               = *SELF(FishingState)->item.pointer;
        if (ch == 0x12 || ch == 0x15) {
            SELF(FishingState)->item.pointer = SELF(FishingState)->item.pointer + 1;
        }
        left                             = SELF(FishingState)->counter_49 - 1;
        SELF(FishingState)->item.pointer = SELF(FishingState)->item.pointer + 1;
        SELF(FishingState)->counter_49   = left;
        SELF(FishingState)->origin_x     = 0x23;
        SELF(FishingState)->timer        = 4;
    }
    style = SELF(FishingState)->timer;
    if (style != 0) {
        style -= 1;
        SELF(FishingState)->timer = style;
        Fishing_DrawGlyph(0, SELF(FishingState)->text.pointer,
                          ((8 - ((4 - SELF(FishingState)->timer) * 2)) & 0xFE) | 0x80, 0x1D);
    }
    if (SELF(FishingState)->counter_49 != 0) {
        s16* ox = &g_SpawnedActors[3].screen_y;
        UI_TextDraw(SELF(FishingState)->origin_x, (*ox + 2), UI_TEXT_NORMAL, SELF(FishingState)->counter_49,
                    SELF(FishingState)->item.pointer);
        id = g_FishingMessages[SELF(FishingState)->row_4B].palette;
        if (id != GAME_NONE) {
            UI_TextDraw((SELF(FishingState)->origin_x + (SELF(FishingState)->counter_49 * 8)), (*ox + 2),
                        g_FishingCueColors.entries[id].palette, 1, g_FishingCueColors.entries[id].glyph);
        }
    } else {
        id = g_FishingMessages[SELF(FishingState)->row_4B].palette;
        if (id != GAME_NONE) {
            UI_TextDraw(SELF(FishingState)->origin_x, (g_SpawnedActors[3].screen_y + 2),
                        g_FishingCueColors.entries[id].palette, 1, g_FishingCueColors.entries[id].glyph);
            if ((s16)SELF(FishingState)->origin_x == 0x1D) {
                SELF(FishingState)->timer = 4;
                SELF(FishingState)->handler_index += 1;
            }
        } else {
            Actor_Clear();
        }
    }
}

/* Counts the AREA030 box timer down and, while it runs, draws the
 * shrinking clip row for the selected entry; at zero it hands off to the box
 * teardown. */
/* func_801D41E4 */
MATCH void Fishing_PromptShrinkGlyphs(void) {
    FishingState* work;
    FishingState* state;
    s32           index;

    work        = SELF(FishingState);
    work->timer = (work->timer - 1);

    state = SELF(FishingState);
    if (state->timer != 0) {
        index = g_FishingMessages[state->row_4B].palette;
        Fishing_DrawGlyph(g_FishingCueColors.entries[index].palette, g_FishingCueColors.entries[index].glyph,
                          ((8 - (4 - state->timer) * 2) & 0xFE) | 0x80, 0x1D);
        return;
    }
    Actor_Clear();
}

/* Dispatches the AREA030 scratchpad state byte through the overlay's
 * jump table. */
/* func_801D42A0 */
MATCH static void Fishing_CatchPageUpdate(void) {
    g_FishingStepHandlers[SELF(FishingState)->handler_index]();
}

/* Resets the AREA030 scratchpad record for the next state: clears the
 * state, clip, and draw fields, primes the colour step and depth slots, marks
 * the record busy and advances the state byte. */
/* func_801D42E4 */
MATCH void Fishing_InitCursor(void) {
    FishingState* work;
    FishingState* advanced;

    SELF(Actor)->direction    = FACING_UP_LEFT;
    SELF(Actor)->vars[3]      = 0;
    SELF(Actor)->option_flags = ACTOR_OPT_NO_TARGET;
    SELF(Actor)->timer        = 4;
    SELF(Actor)->counter      = 0;

    work              = SELF(FishingState);
    work->saved_index = 0;
    advanced          = SELF(FishingState);

    work->motion.fixed = 0;
    work->y_38.pos_y   = 0;
    work->bounce.fixed = 0;
    work->pos_x        = 0;
    work->cursor_10    = 0;

    advanced->script_section = 0xFFFF;
    advanced->handler_index  = (advanced->handler_index + 1);
}

/* Steps the area panel back one cursor row (unk_09); when it reaches
 * row 0 it sets the 0x0B mode and moves unk_01 to the next state, or to 4
 * when bit 0 of unk_07 is set. It then draws the panel frame and rows at the
 * row offset, the selection mask (1 << unk_06) appearing only in mode 0x0B
 * once g_PartyLeaderSubStep is at least 3. */
/* func_801D4378 */
MATCH void Fishing_StepPanelBack(void) {
    s32 mask;

    SELF(FishingState)->timer--;
    if (SELF(FishingState)->timer == 0) {
        SELF(FishingState)->saved_index = 1;
        if (!(SELF(FishingState)->counter_07 & 0x1)) {
            SELF(FishingState)->handler_index++;
        } else {
            SELF(FishingState)->handler_index = 4;
        }
    }
    if (SELF(FishingState)->saved_index == 0) {
        Fishing_DrawWindowFrame(MENU_HEADER_X, (MENU_HEADER_Y - SELF(FishingState)->timer * 16) & 0xFFFE,
                                MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
        Fishing_DrawTabs((u16)(SELF(FishingState)->timer * FISHING_SHOP_SLIDE_STEP + FISHING_SHOP_COLUMNS_X),
                         FISHING_SHOP_COLUMNS_Y, 0);
    } else {
        Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
        mask = 0;
        if (g_PartyLeaderSubStep[0] >= 3) {
            mask = (1 << SELF(FishingState)->cue_index) & BYTE_MASK;
        }
        Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
    }
    Fishing_ShopDrawEquipment(FISHING_EQUIP_PANEL_X - SELF(FishingState)->timer * FISHING_SHOP_SLIDE_STEP,
                              FISHING_PANEL_CONTENT_Y);
    if (!(SELF(FishingState)->counter_07 & 0x1)) {
        Fishing_ShopDrawRodList((s16)(SELF(FishingState)->timer * FISHING_SHOP_SLIDE_STEP + FISHING_ITEM_PANEL_X),
                                FISHING_PANEL_CONTENT_Y);
    } else {
        Fishing_ShopDrawLureList(SELF(FishingState)->timer * FISHING_SHOP_SLIDE_STEP + FISHING_ITEM_PANEL_X,
                                 FISHING_PANEL_CONTENT_Y);
    }
}

/* Runs the panel helper, derives the option mask from the scratch
 * record byte at +6 when the progress counter reaches 3, then issues the
 * three panel draws. */
/* func_801D4570 */
MATCH void Fishing_DrawRodPage(void) {
    Fishing_DrawCue(0);
}

/* Runs the panel helper, derives the option mask from the scratch
 * record byte at +6 when the progress counter reaches 3, then issues the
 * three panel draws. */
/* func_801D45F8 */
MATCH void Fishing_DrawLurePage(void) {
    Fishing_DrawCue(1);
}

/* Advances the area panel's cursor step and draws its rows: the
 *           0x0B mode picks the full-width or indented row band, the 0x07 flag
 *           picks the normal or alternate row renderer, and at step 4 the mode
 *           sets the next cursor byte (advance or 0xC). */
/* func_801D4680 */
MATCH void Fishing_ShopPageSlideIn(void) {
    s32 x;
    s32 y;
    s32 t;
    s32 flags;

    SELF(FishingState)->timer++;
    if (SELF(FishingState)->saved_index == 0) {
        Fishing_DrawWindowFrame(MENU_HEADER_X, (MENU_HEADER_Y - (SELF(FishingState)->timer * 16)) & 0xFFFE,
                                MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0U);
        y     = FISHING_SHOP_COLUMNS_Y;
        flags = 0;
        t     = SELF(FishingState)->timer * 3;
        x     = t << 4;
        x -= t;
        x += FISHING_SHOP_COLUMNS_X;
        x &= HALF_MASK;
    } else {
        Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0U);
        flags = 0;
        if (g_PartyLeaderSubStep[0] >= 3) {
            flags = (1 << SELF(FishingState)->cue_index) & BYTE_MASK;
        }
        x = FISHING_SHOP_COLUMNS_X;
        y = FISHING_SHOP_COLUMNS_Y;
    }
    Fishing_DrawTabs(x, y, flags);
    Fishing_ShopDrawEquipment((FISHING_EQUIP_PANEL_X - (SELF(FishingState)->timer * FISHING_SHOP_SLIDE_STEP)),
                              FISHING_PANEL_CONTENT_Y);
    if (!(SELF(FishingState)->counter_07 & 0x1)) {
        Fishing_ShopDrawRodList((s16)((SELF(FishingState)->timer * FISHING_SHOP_SLIDE_STEP) + FISHING_ITEM_PANEL_X),
                                FISHING_PANEL_CONTENT_Y);
    } else {
        Fishing_ShopDrawLureList(((SELF(FishingState)->timer * FISHING_SHOP_SLIDE_STEP) + FISHING_ITEM_PANEL_X),
                                 FISHING_PANEL_CONTENT_Y);
    }
    if (SELF(FishingState)->timer == 4) {
        if (SELF(FishingState)->saved_index == 0) {
            SELF(FishingState)->handler_index = 0;
            return;
        }
        if (SELF(FishingState)->cue_index == 1) {
            SELF(FishingState)->handler_index++;
        } else if (SELF(FishingState)->cue_index == 2) {
            SELF(FishingState)->handler_index = 0xC;
        }
    }
}

/* Scans the 0x20-entry table at 0x80144FE4 from the work record's key
 * word, advancing the key until it hits an occupied entry or wraps back to the
 * start, then seeds the menu panel, the cue mask and the step timer. */
/* func_801D4884 */
MATCH void Fishing_CatchPageNext(void) {
    FishingState* record;
    FishingState* scan;
    s16           index;
    s16           next;
    u32           mask;
    s32           wrap_key;  /* the key value that marks the table scan wrapping */
    s32           wrap_flag; /* the flag the work record gets when it wraps */

    wrap_key                   = 0;
    record                     = SELF(FishingState);
    wrap_flag                  = 1;
    COORD_INT(record->bounce)  = 0;
    COORD_FRAC(record->bounce) = 0;
    /* FAKE: scan copy holds the retail a0 loop base; one pointer scores 89.06%. */
    scan                       = record;
loop:
    index = COORD_INT(scan->bounce);
    if (g_SaveData.fish_best_catch[index] == 0) {
        next                    = index + 1;
        COORD_INT(scan->bounce) = next;
        if (next >= 0x20) {
            COORD_INT(scan->bounce) = 0;
        }
        if (COORD_INT(scan->bounce) != wrap_key) {
            goto loop; /* retail branches back to the loop head */
        }
        COORD_FRAC(scan->bounce) = wrap_flag;
    }
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0U);
    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3) {
        mask = (1 << SELF(FishingState)->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
    SELF(FishingState)->timer = 4;
    SELF(FishingState)->handler_index += 1;
}

/* Slides the AREA030 fishing panel in: steps the slide counter at
 * work+0x09 down, draws the panel bars, the recorded or blank catch row keyed
 * by work+0x3E, the counter panel and the frame offset by that counter, then
 * the option mask, and advances the work state at work+0x01 once the counter
 * reaches zero. */
/* func_801D4984 */
MATCH void Fishing_CatchPageSlideIn(void) {
    s16 key;
    s32 mask;

    SELF(FishingState)->timer--;
    Fishing_DrawCatchBar(-(SELF(FishingState)->timer * 80), FISHING_CATCH_BAR_Y);
    key = COORD_INT(SELF(FishingState)->bounce);
    if (g_SaveData.fish_best_catch[key] != 0) {
        Fishing_DrawCatchIcon(SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP + FISHING_CATCH_ICON_X,
                              FISHING_CATCH_ICON_Y, key);
        Fishing_DrawCatchRow(COORD_INT(SELF(FishingState)->bounce) & BYTE_MASK,
                             g_SaveData.fish_best_catch[COORD_INT(SELF(FishingState)->bounce)],
                             SELF(FishingState)->timer);
    } else {
        Fishing_DrawCatchIcon(SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP + FISHING_CATCH_ICON_X,
                              FISHING_CATCH_ICON_Y, GAME_NONE);
        Fishing_DrawCatchRow(0xFF, 0, SELF(FishingState)->timer);
    }
    Fishing_DrawRank(FISHING_CATCH_RANK_X, SELF(FishingState)->timer * FISHING_CATCH_ROW_STEP + FISHING_CATCH_RANK_Y);
    Fishing_DrawIconRow(8, SELF(FishingState)->timer * FISHING_CATCH_ROW_STEP + FISHING_CATCH_ROW_Y, 65535);
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3u) {
        mask = BIT(SELF(FishingState)->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
    if (SELF(FishingState)->timer == 0) {
        SELF(FishingState)->handler_index++;
    }
}

/* Draws the AREA030 fishing panel: stages the panel bars at y 0x4E,
 * selects the fishing record row by the scratch pose, shows the recorded or
 * blank catch row and the pose-keyed icon, then draws the counter panel, the
 * frame at (0x14, 0x12, 0x118, 0x13) and the option mask derived from the work
 * slot when the area state is at least 3. */
/* func_801D4B60 */
MATCH void Fishing_CatchPageShow(void) {
    s16 key;
    u8  fish;
    s32 mask;

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    key  = COORD_INT(SELF(FishingState)->bounce);
    fish = g_SaveData.fish_best_catch[key];
    if (fish != 0) {
        Fishing_DrawCatchRow(key & BYTE_MASK, fish, 0);
        Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, COORD_INT(SELF(FishingState)->bounce));
        Fishing_DrawIconRow(8, FISHING_CATCH_ROW_Y, COORD_INT(SELF(FishingState)->bounce));
    } else {
        Fishing_DrawCatchRow(0xFF, 0, 0);
        Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, GAME_NONE);
        Fishing_DrawIconRow(8, FISHING_CATCH_ROW_Y, 65535);
    }
    Fishing_DrawRank(FISHING_CATCH_RANK_X, FISHING_CATCH_RANK_Y);
    Fishing_DrawPageNumber();
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3u) {
        mask = BIT(SELF(FishingState)->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
}

/* Advances the area panel's slide step (unk_09) and draws the fish
 * page for fish unk_3E: its g_SaveData.fish_best_catch record byte, or id 0xFF and 0 while
 * that byte is 0, with the title sliding left in mode 0 (unk_08) and right
 * otherwise; at step 4 it makes unk_3C the current fish and advances unk_01. */
/* func_801D4C84 */
MATCH void Fishing_CatchPageIconOut(void) {
    s32 mask;

    SELF(FishingState)->timer++;
    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    if (g_SaveData.fish_best_catch[COORD_INT(SELF(FishingState)->bounce)] != 0) {
        Fishing_DrawCatchRow(COORD_INT(SELF(FishingState)->bounce) & BYTE_MASK,
                             g_SaveData.fish_best_catch[COORD_INT(SELF(FishingState)->bounce)], 0);
    } else {
        Fishing_DrawCatchRow(0xFF, 0, 0);
    }
    if (SELF(FishingState)->counter_08 == 0) {
        if (g_SaveData.fish_best_catch[COORD_INT(SELF(FishingState)->bounce)] != 0) {
            Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X - SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP,
                                  FISHING_CATCH_ICON_Y, COORD_INT(SELF(FishingState)->bounce));
        } else {
            Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X - SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP,
                                  FISHING_CATCH_ICON_Y, GAME_NONE);
        }
    } else {
        if (g_SaveData.fish_best_catch[COORD_INT(SELF(FishingState)->bounce)] != 0) {
            Fishing_DrawCatchIcon(SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP + FISHING_CATCH_ICON_X,
                                  FISHING_CATCH_ICON_Y, COORD_INT(SELF(FishingState)->bounce));
        } else {
            Fishing_DrawCatchIcon(SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP + FISHING_CATCH_ICON_X,
                                  FISHING_CATCH_ICON_Y, GAME_NONE);
        }
    }
    Fishing_DrawRank(FISHING_CATCH_RANK_X, FISHING_CATCH_RANK_Y);
    Fishing_DrawIconRow(8, FISHING_CATCH_ROW_Y, 65535);
    Fishing_DrawPageNumber();
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3) {
        mask = (1 << SELF(FishingState)->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
    if (SELF(FishingState)->timer == 4) {
        COORD_INT(SELF(FishingState)->bounce) = COORD_FRAC(SELF(FishingState)->bounce);
        SELF(FishingState)->handler_index++;
    }
}

/* Draws one panel row: counts the work timer down, draws the entry for the current key at the
 * offset set by the direction flag, then the frame, and resets the state to 8 once the timer reaches zero. */
/* func_801D4E70 */
MATCH void Fishing_CatchPageIconIn(void) {
    FishingState* work;
    s16           key;
    s16           key_a;
    s16           key_b;
    s32           index;
    s32           mask;
    u8            fish;

    SELF(FishingState)->timer--;
    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    key   = COORD_INT(SELF(FishingState)->bounce);
    fish  = g_SaveData.fish_best_catch[key];
    index = key & BYTE_MASK;
    if (fish == 0) {
        index = GAME_NONE;
        fish  = 0;
    }
    Fishing_DrawCatchRow(index, fish, 0);
    work = SELF(FishingState);
    if (work->counter_08 == 0) {
        key_a = COORD_INT(work->bounce);
        if (g_SaveData.fish_best_catch[key_a] != 0) {
            Fishing_DrawCatchIcon((work->timer * FISHING_CATCH_ICON_STEP) + FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y,
                                  key_a & BYTE_MASK);
        } else {
            Fishing_DrawCatchIcon((work->timer * FISHING_CATCH_ICON_STEP) + FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y,
                                  GAME_NONE);
        }
    } else {
        key_b = COORD_INT(work->bounce);
        if (g_SaveData.fish_best_catch[key_b] != 0) {
            Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X - (work->timer * FISHING_CATCH_ICON_STEP), FISHING_CATCH_ICON_Y,
                                  key_b & BYTE_MASK);
        } else {
            Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X - (work->timer * FISHING_CATCH_ICON_STEP), FISHING_CATCH_ICON_Y,
                                  GAME_NONE);
        }
    }
    Fishing_DrawRank(FISHING_CATCH_RANK_X, FISHING_CATCH_RANK_Y);
    Fishing_DrawIconRow(8, FISHING_CATCH_ROW_Y, 65535);
    Fishing_DrawPageNumber();
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3) {
        mask = (1 << SELF(FishingState)->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
    if (SELF(FishingState)->timer == 0) {
        SELF(FishingState)->handler_index = 8;
    }
}

/* Draws one row of the rotating status display. */
/* func_801D5048 */
MATCH void Fishing_CatchPageSlideOut(void) {
    s32 mask;
    u8  height;

    height = MENU_HEADER_HEIGHT;
    if (SELF(FishingState)->saved_index == 0) {
        Fishing_DrawWindowFrame(MENU_HEADER_X,
                                (MENU_HEADER_Y - (SELF(FishingState)->timer * FISHING_HEADER_SLIDE_STEP)) & 0xFFFE,
                                MENU_HEADER_WIDTH, height, 0);
        mask = 0;
        Fishing_DrawTabs(((SELF(FishingState)->timer * FISHING_SHOP_SLIDE_STEP) + FISHING_SHOP_COLUMNS_X) & HALF_MASK,
                         FISHING_SHOP_COLUMNS_Y, 0);
        goto draw; /* the shared tail draws the row once, from either arm */
    }
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, height, 0);
    if (g_PartyLeaderSubStep[0] >= 3) {
        mask = (1 << SELF(FishingState)->cue_index) & BYTE_MASK;
    } else {
        mask = 0;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
draw:
    SELF(FishingState)->timer++;
    Fishing_DrawCatchBar((-(SELF(FishingState)->timer * TO_COORD(80)) >> 0x10), FISHING_CATCH_BAR_Y);
    if (g_SaveData.fish_best_catch[COORD_INT(SELF(FishingState)->bounce)] != 0) {
        Fishing_DrawCatchIcon(SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP + FISHING_CATCH_ICON_X,
                              FISHING_CATCH_ICON_Y, COORD_INT(SELF(FishingState)->bounce) & BYTE_MASK);
        Fishing_DrawCatchRow(COORD_INT(SELF(FishingState)->bounce) & BYTE_MASK,
                             g_SaveData.fish_best_catch[COORD_INT(SELF(FishingState)->bounce)],
                             SELF(FishingState)->timer);
    } else {
        Fishing_DrawCatchIcon(SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP + FISHING_CATCH_ICON_X,
                              FISHING_CATCH_ICON_Y, GAME_NONE);
        Fishing_DrawCatchRow(0xFF, 0, SELF(FishingState)->timer);
    }
    Fishing_DrawRank(FISHING_CATCH_RANK_X, SELF(FishingState)->timer * FISHING_CATCH_ROW_STEP + FISHING_CATCH_RANK_Y);
    Fishing_DrawIconRow(8, SELF(FishingState)->timer * FISHING_CATCH_ROW_STEP + FISHING_CATCH_ROW_Y, 65535);
    if (SELF(FishingState)->timer == 4) {
        if (SELF(FishingState)->saved_index == 0) {
            SELF(FishingState)->handler_index = 0;
        } else if (SELF(FishingState)->cue_index == 0) {
            SELF(FishingState)->handler_index = 2;
        } else if (SELF(FishingState)->cue_index == 2) {
            SELF(FishingState)->handler_index++;
        }
    }
}

/* Draws a fixed frame, passes a bit selected by work byte 6 when
 * g_PartyLeaderSubStep is at least 3, then resets work fields and increments byte 1. */
/* func_801D52D4 */
MATCH void Fishing_RecordInit(void) {
    FishingState* work;
    FishingState* stepped;
    u32           mask;

    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);

    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3) {
        mask = (1u << SELF(Actor)->vars[3]) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);

    SELF(Actor)->direction   = FACING_UP_LEFT;
    work                     = SELF(FishingState);
    work->step_index         = 0;
    stepped                  = SELF(FishingState);
    work->bounce.fixed       = 0;
    work->bounce_speed       = 0;
    work->bounce_accel       = 0;
    stepped->timer           = 4;
    SELF(Actor)->header.mode = (u8)(SELF(Actor)->header.mode + 1);
}

/* Arms the panel window and cursor row, counts the panel timer down
 * and, at zero, claims a free entry row for the selected scene and advances the
 * work state. */
/* FAKE: retail reads the distance halfword unsigned (lhu). */
/* func_801D5398 */
MATCH void Fishing_RecordSlideIn(void) {
    FishingState* work;
    s32           index;
    s32           mask;

    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);

    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3) {
        mask = (1 << SELF(FishingState)->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);

    work        = SELF(FishingState);
    work->timer = (u8)(work->timer - 1);
    Fishing_DrawRecordWindow(39, (s16)(SELF(FishingState)->timer * 60 + 64));

    if (SELF(FishingState)->timer == 0) {
        index                               = Actor_FindFreeSpawned() & BYTE_MASK;
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 0x1A;
        g_SpawnedActors[index].header.mode  = 0x10;
        g_SpawnedActors[index].header.step  = (u8)COORD_INT(SELF(Actor)->pos.z);

        work                = SELF(FishingState);
        work->handler_index = (u8)(work->handler_index + 1);
    }
}

/* Runs the panel helper, derives the option mask from the scratch
 * record byte at +6 when the progress counter reaches 3, then issues the two
 * panel draws. */
/* func_801D54F8 */
MATCH void Fishing_RecordShow(void) {
    FishingState* record;
    s32           mask;

    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3u) {
        record = SELF(FishingState);
        mask   = BIT(record->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
    Fishing_DrawRecordWindow(39, 64);
}

/* Advances the scratchpad step byte, draws the AREA030 frame (its
 * width shrinks by 0x10 per step when the direction byte is clear, otherwise
 * fixed) and the strip at the step-derived offset, then on step 4 sets the next
 * work step from the direction byte: 0 with no direction, else 2 for 0 and 6
 * for 1. */
/* func_801D5574 */
MATCH void Fishing_RecordSlideOut(void) {
    s32 offset;
    s32 y;
    s32 mask;
    s32 t;

    SELF(FishingState)->timer += 1;
    if (SELF(FishingState)->saved_index == 0) {
        Fishing_DrawWindowFrame(MENU_HEADER_X, (MENU_HEADER_Y - SELF(FishingState)->timer * 16) & 0xFFFE,
                                MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
        y      = FISHING_SHOP_COLUMNS_Y;
        mask   = 0;
        t      = SELF(FishingState)->timer * 3;
        offset = t << 4;
        offset -= t;
        offset += FISHING_SHOP_COLUMNS_X;
        offset &= HALF_MASK;
    } else {
        Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
        mask = 0;
        if (g_PartyLeaderSubStep[0] >= 3) {
            mask = (1 << SELF(FishingState)->cue_index) & BYTE_MASK;
        }
        offset = FISHING_SHOP_COLUMNS_X;
        y      = FISHING_SHOP_COLUMNS_Y;
    }
    Fishing_DrawTabs(offset, y, mask);
    Fishing_DrawRecordWindow(39, (SELF(FishingState)->timer * 60 + 64));
    if (SELF(FishingState)->timer == 4) {
        if (SELF(FishingState)->saved_index == 0) {
            SELF(FishingState)->handler_index = 0;
        } else if (SELF(FishingState)->cue_index == 0) {
            SELF(FishingState)->handler_index = 2;
        } else if (SELF(FishingState)->cue_index == 1) {
            SELF(FishingState)->handler_index = 6;
        }
    }
}

/* When the gate pair is clear, dispatches the scratch record byte
 * at +2 through the overlay's jump table; otherwise resets the work area. */
/* func_801D56F4 */
MATCH void Fishing_UpdateSubStepByMode(void) {
    FishingState* record;

    if ((g_SpawnedActors[6].direction != 0) || (g_SpawnedActors[6].header.mode != 0xE)) {
        Actor_Clear();
        return;
    }
    record = SELF(FishingState);
    g_FishingModeModeHandlers[record->mode_index]();
}

/* Dispatches the AREA030 scratchpad state byte through the overlay's
 * jump table. */
/* func_801D576C */
MATCH void Fishing_GuideIntroRun(void) {
    g_FishingGuideIntroHandlers[SELF(FishingState)->sub_index]();
}

/* Claims up to two free AREA030 entry rows for the running scene, then
 * seeds the scratch record for the later menu phase and steps the work state. */
/* func_801D57B0 */
MATCH void Fishing_GuideRyuInit(void) {
    FishingState* work;
    FishingState* panel;
    FishingState* other;
    s32           index;

    index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 0x1A;
        g_SpawnedActors[index].header.mode  = 0x10;
        g_SpawnedActors[index].sub_step     = 2;
    }

    index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 0x1A;
        g_SpawnedActors[index].header.mode  = 0x10;
        g_SpawnedActors[index].sub_step     = 4;
    }

    Area_SceneSelectRecord(0x47);
    SELF(FishingState)->active_flags = 0x80;
    SELF(FishingState)->state_29     = 1;
    SELF(FishingState)->state_2A     = 0;

    panel             = SELF(FishingState);
    panel->counter_48 = 0;
    other             = SELF(FishingState);
    panel->origin_x   = 0x5E;
    panel->origin_y   = 0xC2;
    other->timer      = 0;

    SELF(FishingState)->step_index = 0;
    SELF(FishingState)->tint.r     = 0;
    SELF(FishingState)->tint.g     = 0;
    SELF(FishingState)->tint.b     = 0;

    work            = SELF(FishingState);
    work->sub_index = (work->sub_index + 1);
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Walks the AREA030 prompt cue table: while a cue is pending it
 * decrements the countdown and runs the per-frame tail; otherwise it advances
 * the cue index, arms the cue through the mode helper, latches the new
 * countdown and bumps the index. */
/* func_801D5958 */
MATCH void Fishing_GuideRyuStep(void) {
    FishingState* work;
    FishingState* next;
    FishingState* current;
    s32           index;

    work = SELF(FishingState);
    if (work->timer == 0) {
        index = work->step_index;
        if (g_FishingGuideRyuSteps[index].script_id == GAME_NONE) {
            work->step_index = g_FishingGuideRyuSteps[index].duration;
        }

        next = SELF(FishingState);
        Script_Select(g_FishingGuideRyuSteps[next->step_index].script_id);

        current        = SELF(FishingState);
        current->timer = g_FishingGuideRyuSteps[current->step_index].duration;

        current             = SELF(FishingState);
        current->step_index = (current->step_index + 1);
    } else {
        work->timer = (work->timer - 1);
        Script_AnimStepLoop();
    }
    Area_AddActor();
}

/* Seeds the AREA030 scratch record for the later menu phase, clears
 * its panel state and bumps scratch state byte `0x03`. */
/* func_801D5A48 */
MATCH void Fishing_GuideFishInit(void) {
    FishingState* record;
    FishingState* retired;
    FishingState* tail;

    Area_SceneSelectRecord(0x21);
    SELF(FishingState)->active_flags = 0x80;
    SELF(FishingState)->state_29     = 1;
    SELF(FishingState)->state_2A     = 1;

    record             = SELF(FishingState);
    record->counter_48 = 0;
    retired            = SELF(FishingState);
    record->origin_x   = 0xA2;
    record->origin_y   = 0xC2;
    retired->tint.r    = 0;

    SELF(FishingState)->tint.g     = 0;
    SELF(FishingState)->tint.b     = 0;
    SELF(FishingState)->timer      = 0;
    SELF(FishingState)->step_index = 0;
    SELF(FishingState)->cue_index  = 0;

    tail             = SELF(FishingState);
    tail->pos_x      = 0;
    tail->step_delta = 4;
    tail->cue_index  = 0;
    Script_Select(0);

    tail            = SELF(FishingState);
    tail->sub_index = (tail->sub_index + 1);
}

/* Sequences two argument-free subsystem helpers: calls
 * Script_AnimStepLoop() then func_8014D4E0(), then returns. A void, argument-free
 * thunk. */

/* Declared file-locally: this module's shared header omits the callee; its
 * real signature (sibling modules' area030_04.h) is u8 Script_AnimStepLoop(void). */

/* func_801D5B48 */
MATCH void Fishing_GuideStepActor(void) {
    Script_AnimStepLoop();
    Area_AddActor();
}

/* Seeds the AREA030 scratch record for the later menu phase, then
 * arms the 0x0A subsystem step and retires scratch state byte `0x03`. */

/* Declared file-locally: this module's shared header omits the callee. */

/* func_801D5B70 */
MATCH void Fishing_GuideCastInit(void) {
    Area_SceneSelectRecord(0x47);
    SELF(FishingState)->active_flags = 0x80;
    SELF(FishingState)->state_29     = 1;
    SELF(FishingState)->state_2A     = 0;

    {
        FishingState* record;
        FishingState* retired;

        record             = SELF(FishingState);
        record->counter_48 = 0;
        retired            = SELF(FishingState);
        record->origin_x   = 0xE8;
        record->origin_y   = 0xC2;
        retired->timer     = 0;
    }

    SELF(FishingState)->step_index = 0;
    SELF(FishingState)->tint.r     = 0;
    SELF(FishingState)->tint.g     = 0;
    SELF(FishingState)->tint.b     = 0;

    Script_Select(0xA);

    {
        FishingState* record;

        record            = SELF(FishingState);
        record->sub_index = (record->sub_index - 1);
    }
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingGuideGaugeHandlers dispatch table. */

/* Fishing_GuideGaugeRun */
/* Fishing_GuideGaugeRun */
/* func_801D5C48 */
MATCH void Fishing_GuideGaugeRun(void) {
    Callback handler = g_FishingGuideGaugeHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Seeds the AREA030 scratch record for the later menu phase, clears
 * its panel state and bumps scratch state byte `0x03`. */
/* func_801D5C8C */
MATCH void Fishing_GuideGaugeInit(void) {
    FishingState* record;
    FishingState* retired;
    FishingState* tail;
    FishingState* state;

    Area_SceneSelectRecord(0x47);
    SELF(FishingState)->active_flags = 0x80;
    SELF(FishingState)->state_29     = 1;
    SELF(FishingState)->state_2A     = 0;

    record             = SELF(FishingState);
    record->counter_48 = 0;
    retired            = SELF(FishingState);
    record->origin_x   = 0xEC;
    record->origin_y   = 0xA2;
    retired->tint.r    = 0;

    SELF(FishingState)->tint.g     = 0;
    SELF(FishingState)->tint.b     = 0;
    SELF(FishingState)->timer      = 0;
    SELF(FishingState)->step_index = 0;
    SELF(FishingState)->cue_index  = 0;

    tail             = SELF(FishingState);
    tail->cue_index  = 0;
    state            = SELF(FishingState);
    tail->pos_x      = 0;
    tail->step_delta = 4;
    state->sub_index = (state->sub_index + 1);
}

/* Advances the area-030 scrolling banner: steps the 3-byte frame table, bounces the strip between its ends,
 * and draws the three letter rows plus the page counter. */
/* func_801D5D88 */
MATCH void Fishing_ScrollBanner(void) {
    s32           offset;
    s32           scroll;
    s32           previous;
    FishingState* work;

    u8 mode;

    mode = SELF(FishingState)->timer;
    if (mode == 0) {
        offset = SELF(FishingState)->step_index;
        if (g_FishingGuideGaugeSteps[offset].script_id == GAME_NONE) {
            SELF(FishingState)->step_index = g_FishingGuideGaugeSteps[offset].duration;
            SELF(FishingState)->pos_x      = 0;
            SELF(FishingState)->step_delta = 4;
            SELF(FishingState)->cue_index  = 0;
        }
        Script_Select(g_FishingGuideGaugeSteps[SELF(FishingState)->step_index].script_id);
        SELF(FishingState)->timer = g_FishingGuideGaugeSteps[SELF(FishingState)->step_index].duration;
        SELF(FishingState)->step_index += 1;
    } else {
        SELF(FishingState)->timer = mode - 1;
        Script_AnimStepLoop();
    }
    Area_AddActor();
    Fishing_SetDrawMode(0, GFX_LAYER_UI);
    Fishing_DrawSprite(21, GFX_LAYER_UI, 50, 122);
    Fishing_DrawSprite(22, GFX_LAYER_UI, 188, 122);
    Fishing_DrawSprite(16, GFX_LAYER_UI, 54, 128);
    work     = SELF(FishingState);
    previous = work->step_index - 1;
    mode     = g_FishingGuideGaugeSteps[previous].mode;
    if (mode == 0) {
        scroll      = work->pos_x + work->step_delta;
        work->pos_x = scroll;
        if ((s32)work->step_delta > 0) {
            if (scroll >= 97) {
                work->pos_x      = 0x60;
                work->step_delta = -work->step_delta;
            }
        } else if (scroll < 0) {
            work->pos_x      = 0;
            work->step_delta = -work->step_delta;
        }
    } else if (mode == 0x1 && !(g_FrameCount & 1)) {
        work->cue_index = work->cue_index + 1;
    }
    Fishing_DrawGaugeFill(57, 151, SELF(FishingState)->pos_x, 1);
    TEXT_Format(g_UITextFormatBuffer, g_FishingTwoDigitFormat, SELF(FishingState)->cue_index);
    UI_TextDrawASCII(FISHING_BANNER_COUNTER_X, FISHING_BANNER_COUNTER_Y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    Area_AddActor();
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingGuideDepthHandlers dispatch table. */

/* Fishing_GuideDepthRun */
/* Fishing_GuideDepthRun */
/* func_801D6000 */
MATCH void Fishing_GuideDepthRun(void) {
    Callback handler = g_FishingGuideDepthHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Seeds the AREA030 scratch record for the later menu phase, clears
 * its panel state and bumps scratch state byte `0x03`. */
/* func_801D6044 */
MATCH void Fishing_GuideDepthInit(void) {
    FishingState* record;
    FishingState* retired;
    FishingState* tail;

    Area_SceneSelectRecord(0x47);
    SELF(FishingState)->active_flags = 0x80;
    SELF(FishingState)->state_29     = 1;
    SELF(FishingState)->state_2A     = 0;

    record             = SELF(FishingState);
    record->counter_48 = 0;
    retired            = SELF(FishingState);
    record->origin_x   = 0xF0;
    record->origin_y   = 0xC2;
    retired->tint.r    = 0;

    SELF(FishingState)->tint.g     = 0;
    SELF(FishingState)->tint.b     = 0;
    SELF(FishingState)->timer      = 0;
    SELF(FishingState)->step_index = 0;
    SELF(FishingState)->cue_index  = 0;

    tail            = SELF(FishingState);
    tail->sub_index = (tail->sub_index + 1);
}

/* Work-row fields behind the area-030 scratchpad pointer. */
#define BANNER_TIMER (SELF(FishingState)->timer)
#define BANNER_INDEX (SELF(FishingState)->step_index)
#define BANNER_FRAME (SELF(FishingState)->cue_index)

/* Advances the area-030 title banner: walks the 3-byte frame table, queues the shop record when the frame
 * asks for it, clamps the scroll frame, and draws the banner panels. */
/* func_801D6128 */
MATCH void Fishing_ScrollTitleBanner(void) {
    s8            delta;
    s32           prev;
    s32           last;
    FishingState* work;
    s8            frame;
    s8            frame_value;
    s32           entry_offset;
    s32           entry;
    u8            count;

    count = BANNER_TIMER;
    if (count == 0) {
        entry_offset = BANNER_INDEX;
        if (g_FishingBannerSteps[entry_offset].script_id == 0) {
            BANNER_INDEX = g_FishingBannerSteps[entry_offset].duration;
            BANNER_FRAME = 0;
        }
        Script_Select(g_FishingBannerSteps[BANNER_INDEX].script_id);
        BANNER_TIMER = g_FishingBannerSteps[BANNER_INDEX].duration;
        if (g_FishingBannerSteps[BANNER_INDEX].delta == 0x50) {
            entry                               = Actor_FindFreeSpawned() & BYTE_MASK;
            g_SpawnedActors[entry].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[entry].type         = 0x1A;
            g_SpawnedActors[entry].header.mode  = 0x10;
            g_SpawnedActors[entry].header.step  = 2;
            g_SpawnedActors[entry].sub_step     = 2;
            g_SpawnedActors[entry].screen_x     = 0xF0;
            g_SpawnedActors[entry].screen_y     = 0xA6;
        }
        BANNER_INDEX += 1;
    } else {
        BANNER_TIMER = count - 1;
        Script_AnimStepLoop();
    }
    Area_AddActor();
    prev = BANNER_INDEX;
    prev -= 1;
    delta = g_FishingBannerSteps[prev].delta;
    if (delta != 0x50 && !(g_FrameCount & 0x3)) {
        BANNER_FRAME += delta;
        work  = SELF(FishingState);
        frame = work->cue_index;
        if (frame >= 0) {
            if (frame < 25) {
                frame_value = frame;
            } else {
                frame_value = 24;
            }
        } else {
            frame_value = 0;
        }
        work->cue_index = frame_value;
    }
    Fishing_DrawGaugeGradient(236, 112, 1);
    Fishing_DrawGaugeMarker(236, 128, 1);
    Fishing_SetDrawMode(0, GFX_LAYER_UI);
    Fishing_DrawSprite(20, GFX_LAYER_UI, 228, 104);
    last = BANNER_INDEX;
    last -= 1;
    if (g_FishingBannerSteps[last].delta != 0) {
        Fishing_DrawIcon(252, BANNER_FRAME + 112, 1);
    }
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Seeds the AREA030 scratch record for the later menu phase, aims the
 * panel window at the screen centre and bumps scratch state byte `0x03`. */
/* func_801D6414 */
MATCH void Fishing_GuideBiteInit(void) {
    FishingState* record;
    FishingState* center;
    FishingState* retired;
    FishingState* tail;

    Area_SceneSelectRecord(0x2B);
    SELF(FishingState)->active_flags = 0x80;
    SELF(FishingState)->state_29     = 0;
    SELF(FishingState)->state_2A     = 0;

    record             = SELF(FishingState);
    record->counter_48 = 2;

    center          = SELF(FishingState);
    center->tint.r  = 0;
    retired         = SELF(FishingState);
    center->scale_x = 0x8000;
    center->scale_y = 0x8000;
    retired->tint.g = 0;

    SELF(FishingState)->tint.b = 0;

    tail        = SELF(FishingState);
    tail->timer = 64;

    SELF(FishingState)->cue_index = 0;
    Script_Select(3);

    tail            = SELF(FishingState);
    tail->sub_index = (tail->sub_index + 1);
}

/* Ticks down the work counter at scratch+9 and dispatches on the
 * new value. */
/* func_801D64E8 */
MATCH void Fishing_BlinkUntilTimeout(void) {
    u8 count;

    SELF(Actor)->timer -= 1;
    count = SELF(Actor)->timer;
    if (count == 0) {
        Actor_Clear();
        return;
    }
    if (count & 0x8) {
        Area_AddActor();
    }
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingGuideTechHandlers dispatch table. */

/* Fishing_GuideTechRun */
/* Fishing_GuideTechRun */
/* func_801D6554 */
MATCH void Fishing_GuideTechRun(void) {
    Callback handler = g_FishingGuideTechHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Seeds the AREA030 scratch record for the later menu phase, clears
 * its panel state, bumps scratch state byte `0x03` and arms mode 3. */
/* func_801D6598 */
MATCH void Fishing_GuideTechInit(void) {
    FishingState* record;
    FishingState* retired;
    FishingState* tail;

    Area_SceneSelectRecord(0x47);
    SELF(FishingState)->active_flags = 0x80;
    SELF(FishingState)->state_29     = 1;
    SELF(FishingState)->state_2A     = 0;

    record             = SELF(FishingState);
    record->counter_48 = 0;
    retired            = SELF(FishingState);
    record->origin_x   = 0xCA;
    record->origin_y   = 0xBA;
    retired->tint.r    = 0;

    SELF(FishingState)->tint.g      = 0;
    SELF(FishingState)->tint.b      = 0;
    SELF(FishingState)->timer       = 0;
    SELF(FishingState)->step_index  = 0;
    SELF(FishingState)->saved_index = 0;

    tail            = SELF(FishingState);
    tail->sub_index = (tail->sub_index + 1);
    Script_Select(3);
}

/* Draws the area-030 HUD cell grid, steps the page timer and advances the page row when it expires. */
/* func_801D6684 */
MATCH void Fishing_GuideTechStep(void) {
    s32 row;
    s32 col;
    u8  page;
    u8  cell;

    if (SELF(FishingState)->step_index != 0) {
        Fishing_DrawIconStrip(0xD4, 0x8A, 0, (u8)(SELF(FishingState)->saved_index + 1));
        page = SELF(FishingState)->timer / 12;
    } else {
        SELF(FishingState)->timer++;
        page = SELF(FishingState)->timer / 12;
        if (g_FishingCells[SELF(FishingState)->saved_index][page] == 0xFF) {
            SELF(FishingState)->step_index = 50;
        }
    }
    if (SELF(FishingState)->step_index == 0 && g_FishingCells[SELF(FishingState)->saved_index][page] == 1 &&
        (u8)(SELF(FishingState)->timer % 12) < 10) {
        Script_AnimStepLoop();
    }
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 8; col++) {
            cell = g_FishingCells[row][col];
            if (cell == 0xFF) {
                break;
            }
            if (row == SELF(FishingState)->saved_index) {
                if ((u8)(SELF(FishingState)->timer % 12) < 10 && col == page) {
                    UI_TextDraw((s16)(col * 12 + 132), (s16)(row * 13 + 155), cell, 1,
                                &g_FishingTechGlyphs[cell].glyph);
                } else {
                    UI_TextDrawString((s16)(col * 12 + 132), (s16)(row * 13 + 158), (u8)(g_FishingCells[row][col] * 3),
                                      1, &g_FishingTechGlyphs[g_FishingCells[row][col]].glyph);
                }
            } else {
                UI_TextDrawString((s16)(col * 12 + 132), (s16)(row * 13 + 158), (u8)(7 - cell), 1,
                                  &g_FishingTechGlyphs[cell].glyph);
            }
        }
    }
    Area_AddActor();
    if (SELF(FishingState)->step_index != 0) {
        SELF(FishingState)->step_index--;
        if (SELF(FishingState)->step_index == 0) {
            SELF(FishingState)->timer = 0;
            SELF(FishingState)->saved_index++;
            if (SELF(FishingState)->saved_index >= 4) {
                SELF(FishingState)->saved_index = 0;
            }
        }
    }
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingGuideReelHandlers dispatch table. */

/* Fishing_GuideReelRun */
/* Fishing_GuideReelRun */
/* func_801D69E8 */
MATCH void Fishing_GuideReelRun(void) {
    Callback handler = g_FishingGuideReelHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Seeds the AREA030 scratch record for the later menu phase and bumps
 * scratch state byte `0x03`. */
/* func_801D6A2C */
MATCH void Fishing_GuideReelInit(void) {
    Area_SceneSelectRecord(0x47);
    SELF(FishingState)->active_flags = 0x80;
    SELF(FishingState)->state_29     = 1;
    SELF(FishingState)->state_2A     = 0;

    {
        FishingState* record;
        FishingState* retired;

        record             = SELF(FishingState);
        record->counter_48 = 0;
        retired            = SELF(FishingState);
        record->origin_x   = 0xF0;
        record->origin_y   = 0xBA;
        retired->timer     = 0;
    }

    SELF(FishingState)->step_index = 0;
    SELF(FishingState)->cue_index  = 0;

    {
        FishingState* record;
        FishingState* retired;

        record            = SELF(FishingState);
        record->tint.r    = 0;
        retired           = SELF(FishingState);
        record->pos_x     = 0x6A;
        record->cursor_10 = 0x6A;
        retired->tint.g   = 0;
    }

    SELF(FishingState)->tint.b = 0;
    SELF(FishingState)->row_4B = 0xFF;

    {
        FishingState* record;

        record            = SELF(FishingState);
        record->sub_index = (record->sub_index + 1);
    }
}

/* Refreshes the AREA030 HUD panel state, clamps the two tracked x
 * positions into their visible ranges, then routes the two marker helpers. */
/* func_801D6B28 */
MATCH static void Fishing_ClampHUDMarkers(s8 panel_type) {
    s32 left_x;
    s32 right_x;

    Area_AddActor();
    Fishing_SetDrawMode(0, GFX_LAYER_UI);
    Fishing_DrawSprite(21, GFX_LAYER_UI, 50, 150);
    Fishing_DrawSprite(22, GFX_LAYER_UI, 188, 150);
    Fishing_DrawSprite(17, GFX_LAYER_UI, 54, 156);

    {
        FishingState* work;
        FishingState* shown;
        FishingState* pair;
        s32           value;

        work   = SELF(FishingState);
        value  = work->pos_x;
        left_x = (value < 57) ? 57 : ((value >= 122) ? 121 : value);

        shown       = SELF(FishingState);
        work->pos_x = left_x;

        value   = shown->cursor_10;
        right_x = (value < 65) ? 65 : ((value >= 149) ? 148 : value);

        pair             = SELF(FishingState);
        shown->cursor_10 = right_x;

        if ((pair->cursor_10 < pair->pos_x) || (pair->pos_x + 0x20 < pair->cursor_10)) {
            Fishing_DrawReelCursor(pair->pos_x, 0xB3, 0x20u, ((pair->cue_index & 0x7u) << 1), GFX_LAYER_UI, 1);
        } else {
            Fishing_DrawReelCursor(pair->pos_x, 0xB3, 0x20u, ((pair->cue_index & 0x7u) << 1), GFX_LAYER_UI, 0);
        }
    }

    if ((panel_type & BYTE_MASK) == 0) {
        Fishing_DrawFishArrow(SELF(FishingState)->cursor_10, 0xB3, 0, 1u);
    } else {
        Fishing_DrawFishArrow(SELF(FishingState)->cursor_10, 0xB3, 1, 1u);
    }
}

/* Advances the scratchpad step counter and moves the work position
 *           by the current entry's deltas, then redraws the panel row and
 *           two counters. */
/* func_801D6CB0 */
MATCH void Fishing_GuideReelStep(void) {
    u8 steps;
    s8 direction;

    steps = SELF(FishingState)->timer;
    if (steps == 0) {
        if (g_FishingGuideReelSteps[SELF(FishingState)->step_index].animation_id == -1) {
            SELF(FishingState)->step_index = g_FishingGuideReelSteps[SELF(FishingState)->step_index].next_step;
        }
        Script_Request(g_FishingGuideReelSteps[SELF(FishingState)->step_index].animation_id & 0x7F);
        SELF(FishingState)->timer      = g_FishingGuideReelSteps[SELF(FishingState)->step_index].next_step;
        SELF(FishingState)->step_index = SELF(FishingState)->step_index + 1;
    } else {
        SELF(FishingState)->timer = steps - 1;
        if (!(g_FishingGuideReelSteps[SELF(FishingState)->step_index - 1].animation_id & 0x80)) {
            Script_AnimStepLoop();
        }
    }
    SELF(FishingState)->pos_x += g_FishingGuideReelSteps[SELF(FishingState)->step_index - 1].delta_x;
    SELF(FishingState)->cursor_10 += g_FishingGuideReelSteps[SELF(FishingState)->step_index - 1].delta_y;
    SELF(FishingState)->cue_index -= g_FishingGuideReelSteps[SELF(FishingState)->step_index - 1].delta_x;
    direction = 1;
    if (g_FishingGuideReelSteps[SELF(FishingState)->step_index - 1].delta_y < 0) {
        /* FAKE: keeps GCC from turning the flag into sge (nor/srl); 7 pure-C spellings stayed at 96.24%. */
        FAKE_BARRIER();
        direction = 0;
    }
    Fishing_ClampHUDMarkers(direction);
    Fishing_DrawReelCursor(0xCE, 0x5C, 0x20, 0, GFX_LAYER_UI, 0);
    Fishing_DrawFishArrow(227, 105, 0, 1);
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingGuideTensionHandlers dispatch table. */

/* Fishing_GuideTensionRun */
/* Fishing_GuideTensionRun */
/* func_801D6EC4 */
MATCH void Fishing_GuideTensionRun(void) {
    Callback handler = g_FishingGuideTensionHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Calls Fishing_GuideReelInit then writes 0x37 through the scratch-pad
 * pointer cell at `0x1F800044` to byte offset `0x0B`. */
/* func_801D6F08 */
MATCH void Fishing_GuideTensionInit(void) {
    Fishing_GuideReelInit();
    SELF(Actor)->param.value = 0x37;
}

/* Advances the accessory panel's step cursor through the
 * g_FishingGuideTensionSteps entry table, reserves a scenario row for the selected ability,
 * moves the panel by the step deltas and redraws its counter. */
/* func_801D6F34 */
MATCH void Fishing_GuideTensionStep(void) {
    u8 steps;
    u8 slot;
    s8 direction;

    steps = SELF(FishingState)->timer;
    if (steps == 0) {
        if (g_FishingGuideTensionSteps[SELF(FishingState)->step_index].animation_id == -1) {
            SELF(FishingState)->step_index  = g_FishingGuideTensionSteps[SELF(FishingState)->step_index].next_step;
            SELF(FishingState)->saved_index = 0x37;
            SELF(FishingState)->pos_x       = 0x6A;
            SELF(FishingState)->cursor_10   = 0x6A;
        }
        Script_Request(g_FishingGuideTensionSteps[SELF(FishingState)->step_index].animation_id & 0x7F);
        if ((g_FishingGuideTensionSteps[SELF(FishingState)->step_index].animation_id & 0x7F) == 9) {
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0x1A;
                g_SpawnedActors[slot].header.mode  = 0x10;
                g_SpawnedActors[slot].header.step  = 2;
                g_SpawnedActors[slot].sub_step     = 2;
                g_SpawnedActors[slot].screen_x     = 0xF2;
                g_SpawnedActors[slot].screen_y     = 0x9E;
            }
        }
        SELF(FishingState)->timer      = g_FishingGuideTensionSteps[SELF(FishingState)->step_index].next_step;
        SELF(FishingState)->step_index = SELF(FishingState)->step_index + 1;
    } else {
        SELF(FishingState)->timer = steps - 1;
        if (!(g_FishingGuideTensionSteps[SELF(FishingState)->step_index - 1].animation_id & 0x80)) {
            Script_AnimStepLoop();
        }
    }
    SELF(FishingState)->pos_x += g_FishingGuideTensionSteps[SELF(FishingState)->step_index - 1].delta_x;
    SELF(FishingState)->cursor_10 += g_FishingGuideTensionSteps[SELF(FishingState)->step_index - 1].delta_y;
    SELF(FishingState)->cue_index -= g_FishingGuideTensionSteps[SELF(FishingState)->step_index - 1].delta_x;
    direction = 1;
    if (g_FishingGuideTensionSteps[SELF(FishingState)->step_index - 1].delta_y < 0) {
        /* FAKE: keeps GCC from turning the flag into sge (nor/srl); 7 pure-C spellings stayed at 96.24%. */
        FAKE_BARRIER();
        direction = 0;
    }
    Fishing_ClampHUDMarkers(direction);
    if (!(g_FrameCount & 0xF)) {
        if (g_FishingGuideTensionSteps[SELF(FishingState)->step_index - 1].delta_y > 0) {
            SELF(FishingState)->saved_index = SELF(FishingState)->saved_index + 1;
            if (SELF(FishingState)->saved_index >= 0x3D) {
                SELF(FishingState)->saved_index = 0x3C;
            }
        }
    }
    TEXT_Format(g_UITextFormatBuffer, g_FishingTwoDigitFormat, SELF(FishingState)->saved_index);
    if (g_FrameCount & 0x4) {
        UI_TextDrawASCII(172, 176, UI_TEXT_HIGHLIGHT, g_UITextFormatBuffer);
    } else {
        UI_TextDrawASCII(172, 176, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    }
}

/* Draws the area-030 party bars: the actor's own bar row, the
 * member bars and the name text. */
/* func_801D72E4 */
MATCH static void Fishing_DrawRecordWindow(s16 panel_x, s16 panel_y) {
    u16 value;
    u16 health;
    u8  bar_index;
    u8  bar_count;
    u8  bar_slot;
    s16 row_y;
    s32 offset;
    s32 count;
    s32 scroll_pos;
    s32 member;
    u8* text;
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    UI_WindowDraw(panel_x & HALF_MASK, panel_y & HALF_MASK, 242, 159, UI_WINDOW_OPEN_ALL, (s32)g_SaveData.window_style);
    if (SELF(FishingState)->counter_08 != 0) {
        if (SELF(FishingState)->timer == 0) {
            health = COORD_FRAC(SELF(FishingState)->bounce);
            if (COORD_INT(SELF(FishingState)->bounce) != health) {
                SELF(FishingState)->bounce_accel      = (s32)(health * 9);
                COORD_INT(SELF(FishingState)->bounce) = (s16)COORD_FRAC(SELF(FishingState)->bounce);
            }
            if ((s8)SELF(FishingState)->counter_08 > 0) {
                if (--SELF(FishingState)->bounce_speed < 0) {
                    SELF(FishingState)->bounce_speed = 0x35;
                }
            }
            SELF(FishingState)->timer      = (u8)(SELF(FishingState)->timer + 1);
            SELF(FishingState)->step_index = (u8)(SELF(FishingState)->step_index + 1);
        }
        if (SELF(FishingState)->step_index == 0) {
            scroll_pos = SELF(FishingState)->bounce_speed;
            if (scroll_pos == SELF(FishingState)->bounce_accel) {
                SELF(FishingState)->timer            = 0U;
                SELF(FishingState)->counter_08       = 0U;
                member                               = Actor_FindFreeSpawned() & BYTE_MASK;
                g_SpawnedActors[member].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[member].type         = 0x1A;
                g_SpawnedActors[member].header.mode  = 0x10;
                g_SpawnedActors[member].header.step  = (u8)COORD_INT(SELF(FishingState)->bounce);
            } else {
                if ((s8)SELF(FishingState)->counter_08 > 0) {
                    SELF(FishingState)->bounce_speed = scroll_pos - 1;
                    if (SELF(FishingState)->bounce_speed < 0) {
                        SELF(FishingState)->bounce_speed = 0x35;
                    }
                }
                SELF(FishingState)->step_index = (u8)(SELF(FishingState)->step_index + 1);
            }
        } else {
            SELF(FishingState)->step_index = (u8)(SELF(FishingState)->step_index + 1);
            if (SELF(FishingState)->step_index == 4) {
                SELF(FishingState)->step_index = 0U;
                if ((s8)SELF(FishingState)->counter_08 < 0) {
                    if (++SELF(FishingState)->bounce_speed >= 0x36) {
                        SELF(FishingState)->bounce_speed = 0;
                    }
                }
            }
        }
    }
    bar_slot = (u8)SELF(FishingState)->step_index;
    row_y    = panel_y + 25;
    if (bar_slot != 0) {
        if (SELF(FishingState)->counter_08 == 1) {
            offset = bar_slot * 3 + 12;
            row_y  = panel_y + offset;
        } else {
            offset = bar_slot * 3 - 25;
            row_y  = panel_y - offset;
        }
        bar_count = 10;
    } else {
        bar_count = 9;
    }
    bar_index = (u8)SELF(FishingState)->bounce_speed;
    if (bar_count != 0) {
        /* FAKE: the loop weight lifts the row counter over the stepped row y in the allocator (s1 above s2); pure C best 6 rows. */
        do {
            count = 0;
        } while (0);
        do {
            value = g_FishingGuideLines[bar_index & BYTE_MASK];
            if (value != 0xFFFF) {
                UI_TextDraw(panel_x + 6, row_y + count * 13, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, value));
            }
            bar_index += 1;
            if ((u32)(bar_index & BYTE_MASK) >= 0x36U) {
                bar_index = 0;
            }
            count += 1;
        } while (count < bar_count);
    }
    UI_WindowDraw(panel_x & HALF_MASK, (panel_y + 6) & HALF_MASK, 242, 14, UI_WINDOW_STYLE_PLAIN,
                  CHARACTER_BLOCK->window_style);
    UI_WindowDraw(panel_x & HALF_MASK, (panel_y + 148) & HALF_MASK, 242, 11,
                  UI_WINDOW_OPEN_BOTTOM_LEFT | UI_WINDOW_OPEN_BOTTOM_RIGHT, CHARACTER_BLOCK->window_style);
    UI_TextDraw((s16)(panel_x + 61), (s16)(panel_y + 6), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, g_FishingGuideTitles[COORD_FRAC(SELF(FishingState)->bounce)]));
    Fishing_DrawRecordHeader(panel_x, panel_y);
    text = (u8*)g_UITextFormatBuffer;
    TEXT_Format(text, g_FishingGuidePageFormat, COORD_FRAC(SELF(FishingState)->bounce) + 1);
    UI_TextDrawGlyphString((s16)(panel_x + 202), (s16)(panel_y + 146), UI_TEXT_NORMAL, text);
}

/* Draws the 0x17-cell work list at (list_x, list_y) with its 0x78-wide
 * frames, the 0x17-cell gauge row at list_y + 0x90, and the three-cell tail,
 * then closes the frame. */
/* func_801D7784 */
MATCH static void Fishing_DrawRecordHeader(s16 list_x, s16 list_y) {
    s32 i;
    s32 offset;
    s16 x;
    s16 y;

    Fishing_SetDrawMode(9, GFX_LAYER_UI);
    Fishing_DrawSprite(37, GFX_LAYER_UI, list_x, list_y);

    for (i = 0; i < 23; i++) {
        offset = i * 8 + 32;
        Fishing_DrawSprite(38, GFX_LAYER_UI, (list_x + offset), list_y);
    }

    Fishing_DrawSprite(39, GFX_LAYER_UI, (list_x + 216), list_y);

    x = list_x + 240;
    Fishing_DrawSprite(40, GFX_LAYER_UI, x, list_y);

    y = list_y + 24;
    Fishing_DrawWindowFill(list_x, y, 120, 0);
    Fishing_DrawWindowFill(x, y, 120, 1);

    Fishing_DrawSprite(42, GFX_LAYER_UI, list_x, (list_y + 144));

    i      = 0;
    offset = 8;
    do {
        Fishing_DrawSprite(43, GFX_LAYER_UI, (list_x + offset), (list_y + 144));
        i += 1;
        offset += 8;
    } while (i < 23);

    Fishing_DrawSprite(44, GFX_LAYER_UI, (list_x + 192), (list_y + 144));

    i      = 0;
    offset = 200;
    do {
        Fishing_DrawSprite(45, GFX_LAYER_UI, (list_x + offset), (list_y + 144));
        i += 1;
        offset += 8;
    } while (i < 3);

    Fishing_DrawSprite(46, GFX_LAYER_UI, (list_x + 224), (list_y + 144));
    Fishing_DrawSprite(47, GFX_LAYER_UI, (list_x + 231), (list_y + 144));
}

/* Draws a 0x28-byte textured quad at (x, y): the graph type selects
 * the tpage bits and the style-selected texture entry fills the UV and size
 * fields of the primitive. */
/* func_801D799C */
MATCH void Fishing_DrawWindowFill(s16 x, s16 y, u8 height, u8 style) {
    POLY_FT4* prim;
    u16       tpage;
    u16       x1;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);

    tpage       = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, g_FishingWindowFills[style].tpage, 256);
    prim->tpage = tpage;

    prim->clut = getClut(112, 482);
    prim->x0   = x;
    x1         = x + g_FishingWindowFills[style].width;
    prim->x1   = x1;
    prim->x2   = prim->x0;
    prim->y0   = y;
    prim->y1   = y;
    prim->y2   = prim->y0 + height;
    prim->y3   = prim->y2;
    prim->x3   = prim->x1;
    prim->u0   = g_FishingWindowFills[style].u;
    prim->u1   = prim->u0 + g_FishingWindowFills[style].width;
    prim->u2   = prim->u0;
    prim->u3   = prim->u1;
    prim->v0   = g_FishingWindowFills[style].v;
    prim->v1   = prim->v0;
    prim->v2   = prim->v0 + g_FishingWindowFills[style].v_span;
    prim->v3   = prim->v2;
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* Draws the AREA030 counter panel: formats the current sub-state
 * count into the shared UI character buffer and queues both text rows. */
/* func_801D7B64 */
MATCH static void Fishing_DrawPageNumber(void) {
    FishingState* record;
    u8*           buffer;

    Fishing_SetDrawMode(0, GFX_LAYER_UI);
    Fishing_DrawSprite(18, GFX_LAYER_UI, 240, 66);
    UI_TextDrawASCII(284, 69, UI_TEXT_NORMAL, g_FishingSpeciesCountText);

    buffer = g_UITextFormatBuffer;
    record = SELF(FishingState);
    TEXT_Format(buffer, g_FishingTwoDigitFormat, COORD_INT(record->bounce) + 1);

    if (buffer[0] == ' ') {
        buffer[0] = STRING_SPACE;
    }

    UI_TextDraw(250, 69, UI_TEXT_NORMAL, 2, buffer);
}

/* Draws the three shop columns from x, lit by the bits of flags (all lit when none is set), and their captions. */
/* func_801D7C10 */
MATCH void Fishing_DrawTabs(s32 x, s32 y, s32 flags) {
    u8  slots[FISHING_MENU_TAB_COUNT];
    s32 mask;
    s32 i;
    s32 seven;
    u8* strip;
    s16 left;
    s16 top;

    left = x;
    top  = y;
    i    = 0;
    mask = flags & BYTE_MASK;
    for (; i < 3; i++) {
        slots[i] = (mask >> i) & 1;
        Fishing_DrawTab(left + i * 48, top, slots[i]);
        slots[i] += (mask == 0);
    }
    seven = 7;
    strip = g_FishingGearRule;
    UI_TextDraw((s16)(left + 6), (s16)(top + 4), (seven - slots[0] * 7) & BYTE_MASK, 4, strip);
    UI_TextDraw((s16)(left + 54), (s16)(top + 4), (seven - slots[1] * 7) & BYTE_MASK, 4, strip + 4);
    UI_TextDraw((s16)(left + 102), (s16)(top + 4), (seven - slots[2] * 7) & BYTE_MASK, 4, strip + 8);
}

/* Draws one status-panel column at (x, y): the panel frame, two
 * label rows, four row icons and the footer; column_mode (the caller passes one bit of
 * its mask) selects the second set of sprite ids, 4 apart. */
/* func_801D7D68 */
MATCH static void Fishing_DrawTab(s16 x, s16 y, u8 column_mode) {
    s32 i;

    UI_WindowDraw((x + 2), (y + 2), 40, 16, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    Fishing_SetDrawMode(8, GFX_LAYER_UI);
    Fishing_DrawSprite((u8)(column_mode * 4 + 0x1D), GFX_LAYER_UI, x, y);
    Fishing_DrawSprite((u8)(column_mode * 4 + 0x1E), GFX_LAYER_UI, x, y + 16);
    for (i = 0; i < 4; i++) {
        Fishing_DrawSprite((u8)(column_mode * 4 + 0x1F), GFX_LAYER_UI, x + (i + 1) * 8, y + 16);
    }
    Fishing_DrawSprite((u8)(column_mode * 4 + 0x20), GFX_LAYER_UI, x + 40, y + 16);
}

/* Draws the accessory slot list: two icon rows per accessory with
 * its quantity, then the footer and the selection cursor clamp. */
/* func_801D7EB0 */
MATCH void Fishing_ShopDrawRodList(s16 x, u16 y) {
    FishingState* work;
    u8*           buffer;
    u8*           slot_list;
    s32           row;
    s32           slot;
    u8            qty;
    u8*           style;

    style = (u8*)&g_SaveData.window_style;
    UI_WindowDraw(x, (y + 1) & HALF_MASK, 139, 158, UI_WINDOW_OPEN_ALL, *style);
    slot      = 0;
    row       = 0;
    buffer    = g_UITextFormatBuffer;
    slot_list = style + FISHING_ACCESSORY_SLOT_OFFSET;
    for (; slot < FISHING_ACCESSORY_SLOT_COUNT; slot++, slot_list++) {
        if (g_Accessories[*slot_list].type != ITEM_TYPE_FISHING_ROD) {
            continue;
        }
        work = SELF(FishingState);
        if (work->pos_x == row) {
            work->motion.half.cursor = slot;
        }
        if (g_Game.members[0].pick.vars == 2 && !(((work = SELF(FishingState))->counter_07) & 1) &&
            work->pos_x == row) {
            UI_TextDraw(x + 5, (s16)(y + 25 + row * FISHING_ACCESSORY_ROW_HEIGHT), UI_TEXT_DIM, ITEM_NAME_LENGTH,
                        (u8*)&g_Accessories[*slot_list]);
            UI_TextDraw(x + 5, (s16)(y + 23 + row * FISHING_ACCESSORY_ROW_HEIGHT), UI_TEXT_NORMAL, ITEM_NAME_LENGTH,
                        (u8*)&g_Accessories[*slot_list]);
            qty = g_SaveData.inventory_counts[3][slot];
            if (qty >= 2) {
                TEXT_Format(buffer, g_FishingCountFormat, qty);
                UI_TextDrawGlyphString(x + 104, (s16)(y + 29 + row * FISHING_ACCESSORY_ROW_HEIGHT), UI_TEXT_DIM,
                                       buffer);
                UI_TextDrawGlyphString(x + 104, (s16)(y + 27 + row * FISHING_ACCESSORY_ROW_HEIGHT), UI_TEXT_NORMAL,
                                       buffer);
            }
        } else {
            UI_TextDraw(x + 5, (s16)(y + 25 + row * FISHING_ACCESSORY_ROW_HEIGHT), UI_TEXT_NORMAL, ITEM_NAME_LENGTH,
                        (u8*)&g_Accessories[*slot_list]);
            qty = g_SaveData.inventory_counts[3][slot];
            if (qty >= 2) {
                TEXT_Format(buffer, g_FishingCountFormat, qty);
                UI_TextDrawGlyphString(x + 104, (s16)(y + 29 + row * FISHING_ACCESSORY_ROW_HEIGHT), UI_TEXT_NORMAL,
                                       buffer);
            }
        }
        row += 1;
    }
    work             = SELF(FishingState);
    work->step_delta = row;
    if (work->pos_x >= row) {
        if (row == 0) {
            work->pos_x = 0;
        } else {
            work->pos_x = row - 1;
        }
    }
    Fishing_ShopDrawListHeader(x, y);
    Fishing_ShopDrawMarker(x + 128, y + 28, 114);
    UI_TextDraw(x + 58, y + 7, UI_TEXT_NORMAL, 3, g_FishingRodLabel);
}

/* Draws the AREA030 menu icon: sets the FT4 header, picks the tpage
 * from the GPU graph type, maps the 0x58/0x9A texture cell over both halves of
 * the quad, and queues the 0x28-byte primitive. */
/* func_801D8248 */
MATCH static void Fishing_ShopDrawMarker(s16 x, s16 y, u8 height) {
    POLY_FT4* prim;
    s32       tpage;
    s16       bottom;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    tpage       = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256);
    prim->x0    = x;
    prim->tpage = tpage;
    prim->clut  = getClut(112, 482);
    prim->x1    = x + 8;
    prim->u0    = 88;
    prim->u1    = 96;
    prim->v0    = 154;
    prim->v1    = 154;
    prim->y0    = y;
    PSX_SET_NEUTRAL_RGB(prim);
    bottom   = prim->y0;
    prim->y1 = y;
    prim->x2 = prim->x0;
    prim->x3 = prim->x1;
    prim->y2 = bottom + height;
    prim->y3 = bottom + height;
    prim->u2 = prim->u0;
    prim->u3 = prim->u1;
    prim->v2 = prim->v0 + 4;
    prim->v3 = prim->v2;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* Draws the area-030 accessory rows: the accessory icons of every
 * slot with their count text and the frame behind them. */
/* func_801D8364 */
MATCH void Fishing_ShopDrawLureList(s16 panel_x, s16 panel_y) {
    s32 slot;
    s32 row;
    s32 index;
    s32 height;
    u8  offset_y;
    u8  max_count;
    u8  max_rows;
    s32 last;

    UI_WindowDraw(panel_x, panel_y + 1, 139, 158, UI_WINDOW_OPEN_TOP_LEFT, g_SaveData.window_style);
    if (SELF(FishingState)->step_index != 0) {
        SELF(FishingState)->step_index--;
        if (SELF(FishingState)->counter_08 != 0) {
            max_rows = SELF(FishingState)->y_38.slot.low.row_count;
        } else {
            max_rows = SELF(FishingState)->y_38.slot.low.row_count - 1;
        }
        max_count = 10;
        if (SELF(FishingState)->counter_08 != 0) {
            offset_y = 25 - SELF(FishingState)->step_index * 4;
        } else {
            offset_y = 25 - (3 - SELF(FishingState)->step_index) * 4;
        }
    } else {
        max_rows  = SELF(FishingState)->y_38.slot.low.row_count;
        max_count = 9;
        offset_y  = 25;
    }
    slot  = 0;
    row   = 0;
    index = 0;
    do {
        if (g_Accessories[g_SaveData.inventory_ids[3][slot]].type == ITEM_TYPE_FISHING_LURE) {
            if (row >= max_rows && index < max_count) {
                if (g_Game.members[0].pick.vars == 2 && (SELF(FishingState)->counter_07 & 1) &&
                    SELF(FishingState)->cursor_10 == index) {
                    UI_TextDraw(panel_x + 5, panel_y + offset_y + (s16)(index * 13), UI_TEXT_DIM, ITEM_NAME_LENGTH,
                                (u8*)&g_Accessories[g_SaveData.inventory_ids[3][slot]]);
                    UI_TextDraw(panel_x + 5, panel_y + offset_y + (s16)(index * 13 - 2), UI_TEXT_NORMAL,
                                ITEM_NAME_LENGTH, (u8*)&g_Accessories[g_SaveData.inventory_ids[3][slot]]);
                    if (g_SaveData.inventory_counts[3][slot] >= 2) {
                        TEXT_Format(g_UITextFormatBuffer, g_FishingCountFormat, g_SaveData.inventory_counts[3][slot]);
                        UI_TextDrawGlyphString(panel_x + 104, panel_y + offset_y + (s16)(index * 13 + 4), UI_TEXT_DIM,
                                               g_UITextFormatBuffer);
                        UI_TextDrawGlyphString(panel_x + 104, panel_y + offset_y + (s16)(index * 13 + 2),
                                               UI_TEXT_NORMAL, g_UITextFormatBuffer);
                    }
                } else {
                    UI_TextDraw(panel_x + 5, panel_y + offset_y + (s16)(index * 13), UI_TEXT_NORMAL, ITEM_NAME_LENGTH,
                                (u8*)&g_Accessories[g_SaveData.inventory_ids[3][slot]]);
                    if (g_SaveData.inventory_counts[3][slot] >= 2) {
                        TEXT_Format(g_UITextFormatBuffer, g_FishingCountFormat, g_SaveData.inventory_counts[3][slot]);
                        UI_TextDrawGlyphString(panel_x + 104, panel_y + offset_y + (s16)(index * 13 + 4),
                                               UI_TEXT_NORMAL, g_UITextFormatBuffer);
                    }
                }
                if (SELF(FishingState)->cursor_10 == index) {
                    SELF(FishingState)->y_38.slot.slot = slot;
                }
                index++;
            }
            row++;
        }
        slot++;
    } while (slot < 128);
    last                           = row - 1;
    SELF(FishingState)->counter_1C = last;
    if (SELF(FishingState)->cursor_10 >= index) {
        SELF(FishingState)->cursor_10 = (last != 0 && index != 0) ? (index - 1) : 0;
    }
    Fishing_ShopDrawListHeader(panel_x, panel_y);
    slot  = 0;
    index = 0;
    do {
        if (g_Accessories[g_SaveData.inventory_ids[3][slot]].type == ITEM_TYPE_FISHING_LURE) {
            index++;
        }
        slot++;
    } while (slot < 128);
    if (index < 10) {
        height   = 114;
        offset_y = 28;
    } else {
        index -= 9;
        height   = 114 - index * 6;
        offset_y = (u16)SELF(FishingState)->y_38.slot.low.pos_low * 6 + 28;
        if (SELF(FishingState)->step_index != 0) {
            if (SELF(FishingState)->counter_08 != 0) {
                offset_y += SELF(FishingState)->step_index * 2;
            } else {
                offset_y -= SELF(FishingState)->step_index * 2;
            }
        }
    }
    Fishing_ShopDrawMarker(panel_x + 128, panel_y + offset_y, height & 0xFE);
    UI_TextDraw(panel_x + 55, panel_y + 7, UI_TEXT_NORMAL, 4, (u8*)&g_FishingLureLabel);
}

/* Draws the equipment column of the area030 status screen: the two equipment
 * rows' icons and names and the guide message. */
/* func_801D88E0 */
MATCH void Fishing_ShopDrawEquipment(s16 x, s16 y) {
    s16 x0;
    s16 y0;
    u16 guide;

    x0 = x;
    y0 = y;
    Fishing_ShopDrawPanelFrame(x, y);
    UI_TextDraw((s16)(x + 51), (s16)(y + 7), UI_TEXT_NORMAL, 5U, g_FishingMenuLabels.equip);
    if (SELF(Actor)->option_flags & 0x80) {
        u8* rod;

        rod = &g_SaveData.fishing_equipment.rod_id;
        Fishing_ShopDrawItemIcon((s16)(x + 16), (s16)(y + 28), *rod, 3, 0);
        UI_TextDraw((s16)(x + 28), (s16)(y + 26), UI_TEXT_NORMAL, ITEM_NAME_LENGTH, (u8*)&g_Accessories[*rod]);
        Fishing_ShopDrawItemIcon((s16)(x + 16), (s16)(y + 44), g_SaveData.fishing_equipment.lure_id, 3, 0);
        UI_TextDraw((s16)(x + 28), (s16)(y + 42), UI_TEXT_NORMAL, ITEM_NAME_LENGTH,
                    (u8*)&g_Accessories[g_SaveData.fishing_equipment.lure_id]);
    } else if ((SELF(Actor)->option_flags & 1) == 0) {
        u8* rod;

        rod = &g_SaveData.fishing_equipment.rod_id;
        Fishing_ShopDrawItemIcon((s16)(x + 16), (s16)(y + 28), *rod, 3, 1);
        UI_TextDraw((s16)(x + 28), (s16)(y + 26), UI_TEXT_DIM, ITEM_NAME_LENGTH, (u8*)&g_Accessories[*rod]);
        Fishing_ShopDrawItemIcon((s16)(x + 16), (s16)(y + 26), *rod, 3, 0);
        UI_TextDraw((s16)(x + 28), (s16)(y + 24), SELF(Actor)->option_flags, ITEM_NAME_LENGTH,
                    (u8*)&g_Accessories[*rod]);
        Fishing_ShopDrawItemIcon((s16)(x + 16), (s16)(y + 44), g_SaveData.fishing_equipment.lure_id, 3, 0);
        UI_TextDraw((s16)(x + 28), (s16)(y + 42), UI_TEXT_NORMAL, ITEM_NAME_LENGTH,
                    (u8*)&g_Accessories[g_SaveData.fishing_equipment.lure_id]);
    } else {
        u8* rod;

        rod = &g_SaveData.fishing_equipment.rod_id;
        Fishing_ShopDrawItemIcon((s16)(x + 16), (s16)(y + 28), *rod, 3, 0);
        UI_TextDraw((s16)(x + 28), (s16)(y + 26), UI_TEXT_NORMAL, ITEM_NAME_LENGTH, (u8*)&g_Accessories[*rod]);
        Fishing_ShopDrawItemIcon((s16)(x + 16), (s16)(y + 44), g_SaveData.fishing_equipment.lure_id, 3, 1);
        UI_TextDraw((s16)(x + 28), (s16)(y + 42), UI_TEXT_DIM, ITEM_NAME_LENGTH,
                    (u8*)&g_Accessories[g_SaveData.fishing_equipment.lure_id]);
        Fishing_ShopDrawItemIcon((s16)(x + 16), (s16)(y + 42), g_SaveData.fishing_equipment.lure_id, 3, 0);
        UI_TextDraw((s16)(x + 28), (s16)(y + 40), SELF(Actor)->option_flags & ACTOR_OPT_KEEP_FACING, ITEM_NAME_LENGTH,
                    (u8*)&g_Accessories[g_SaveData.fishing_equipment.lure_id]);
    }
    UI_TextDraw((s16)(x0 + 51), (s16)(y0 + 71), UI_TEXT_NORMAL, 5U, g_FishingMenuLabels.guide);
    guide = SELF(Actor)->script_section;
    if (guide != 0xFFFF) {
        UI_TextDraw(25, 154, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, guide));
    }
}

/* Each item icon is one cell wide. */
#define FISHING_ICON_STRIDE     8
/* The item icons in a section, and the labelled column rows beside them. */
#define FISHING_ICON_ROW_COUNT  10
#define FISHING_LABEL_ROW_COUNT 16
/* The panel frame is this wide, and the labelled column sits this far right. */
#define FISHING_PANEL_WIDTH     138
#define FISHING_LABEL_COLUMN_X  136

/* Draws the two-line AREA030 panel: a 0x8A-wide frame per section,
 * the item icon rows, and the two labelled columns. */
/* func_801D8D70 */
MATCH static void Fishing_ShopDrawPanelFrame(s32 x, s32 y) {
    u16 panel_x;
    u16 panel_y;
    u8* palette;
    s16 label_y;
    s32 i;
    s32 offset;

    panel_x = x;
    panel_y = y;
    palette = &g_SaveData.window_style;
    UI_WindowDraw(panel_x, ((y + 2)), FISHING_PANEL_WIDTH, 58, UI_WINDOW_OPEN_TOP_LEFT, *palette);
    UI_WindowDraw(panel_x, ((y + 66)), FISHING_PANEL_WIDTH, 92, UI_WINDOW_OPEN_TOP_LEFT, *palette);
    Fishing_SetDrawMode(9, GFX_LAYER_UI);
    Fishing_DrawSprite(37, GFX_LAYER_UI, panel_x, panel_y);
    for (i = 0; i < FISHING_ICON_ROW_COUNT; i++) {
        offset = (i * FISHING_ICON_STRIDE) + 32;
        Fishing_DrawSprite(38, GFX_LAYER_UI, (panel_x + offset), panel_y);
    }
    Fishing_DrawSprite(39, GFX_LAYER_UI, (panel_x + 112), panel_y);
    Fishing_DrawSprite(40, GFX_LAYER_UI, panel_x + FISHING_LABEL_COLUMN_X, panel_y);
    label_y = panel_y + 24;
    Fishing_DrawWindowFill(panel_x, label_y, 30, 0);
    Fishing_DrawWindowFill(panel_x + FISHING_LABEL_COLUMN_X, label_y, 30, 1);
    label_y = panel_y + 54;
    Fishing_DrawSprite(60, GFX_LAYER_UI, panel_x, label_y);
    for (i = 0; i < FISHING_LABEL_ROW_COUNT; i++) {
        offset = (i * FISHING_ICON_STRIDE) + FISHING_ICON_STRIDE;
        Fishing_DrawSprite(61, GFX_LAYER_UI, (panel_x + offset), label_y);
    }
    Fishing_DrawSprite(62, GFX_LAYER_UI, panel_x + FISHING_LABEL_COLUMN_X, (panel_y + 54));
    Fishing_DrawSprite(37, GFX_LAYER_UI, panel_x, panel_y + 64);
    for (i = 0; i < FISHING_ICON_ROW_COUNT; i++) {
        offset = (i * FISHING_ICON_STRIDE) + 32;
        Fishing_DrawSprite(38, GFX_LAYER_UI, (panel_x + offset), panel_y + 64);
    }
    Fishing_DrawSprite(39, GFX_LAYER_UI, (panel_x + 112), panel_y + 64);
    Fishing_DrawSprite(40, GFX_LAYER_UI, panel_x + FISHING_LABEL_COLUMN_X, panel_y + 64);
    label_y = panel_y + 88;
    Fishing_DrawWindowFill(panel_x, label_y, 64, 0);
    Fishing_DrawWindowFill(panel_x + FISHING_LABEL_COLUMN_X, label_y, 64, 1);
    label_y = panel_y + 152;
    Fishing_DrawSprite(60, GFX_LAYER_UI, panel_x, label_y);
    for (i = 0; i < FISHING_LABEL_ROW_COUNT; i++) {
        offset = (i * FISHING_ICON_STRIDE) + FISHING_ICON_STRIDE;
        Fishing_DrawSprite(61, GFX_LAYER_UI, (panel_x + offset), label_y);
    }
    Fishing_DrawSprite(62, GFX_LAYER_UI, panel_x + FISHING_LABEL_COLUMN_X, (panel_y + 152));
}

/* Draws the area status panel and its borders at (x, y + 2). */
/* func_801D90FC */
MATCH static void Fishing_ShopDrawListHeader(s32 x, s16 y) {
    u16 panel_x;
    s16 sx = x;
    s16 sy = y;
    s32 i;

    panel_x = x;
    UI_WindowDraw(panel_x, (y + 2), 139, 20, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    Fishing_SetDrawMode(9, GFX_LAYER_UI);
    Fishing_DrawSprite(63, GFX_LAYER_UI, sx, sy);
    Fishing_DrawSprite(64, GFX_LAYER_UI, (sx + 8), sy);
    Fishing_DrawSprite(65, GFX_LAYER_UI, (sx + 16), sy);
    for (i = 0; i < 8; i++) {
        Fishing_DrawSprite(38, GFX_LAYER_UI, (sx + 40 + i * 8), sy);
    }
    Fishing_DrawSprite(66, GFX_LAYER_UI, (sx + 104), sy);
    Fishing_DrawSprite(67, GFX_LAYER_UI, (sx + 120), sy);
    Fishing_DrawSprite(68, GFX_LAYER_UI, (sx + 128), sy);
    Fishing_DrawWindowFill(sx, (sy + 24), 120, 0);
    Fishing_DrawSprite(70, GFX_LAYER_UI, (sx + 128), (sy + 24));
    Fishing_DrawWindowFill((sx + 128), (sy + 40), 104, 4);
    Fishing_DrawSprite(42, GFX_LAYER_UI, sx, (sy + 144));
    for (i = 0; i < 15; i++) {
        Fishing_DrawSprite(43, GFX_LAYER_UI, (sx + 8 + i * 8), (sy + 144));
    }
    Fishing_DrawSprite(69, GFX_LAYER_UI, (sx + 128), (sy + 136));
}

/* func_801D934C */
MATCH static void Fishing_DrawWindowBody(u16 x, u16 y, u16 width, u16 height) {
    POLY_F4* poly;
    TILE*    tile;
    u32      palette_offset;
    u16      color;
    s8       style;
    u8       red;
    u8       green;
    u8       blue;

    style          = (s8)g_SaveData.window_style;
    palette_offset = (style << 6) | 0x20;
    color          = g_AreaPaletteArena[1][4 + (palette_offset >> 1)];
    red            = PSX_COLOR_R(color) << 3;
    green          = PSX_COLOR_G(color) << 3;
    blue           = PSX_COLOR_B(color) << 3;
    Fishing_SetDrawMode(6, GFX_LAYER_EFFECT_FRONT);

    poly = GFX_CURSOR(POLY_F4);
    SetPolyF4(poly);
    poly->x0 = x + 2;
    poly->x1 = x + width - 2;
    poly->x2 = x;
    poly->x3 = x + width;
    poly->y0 = y;
    poly->y1 = y;
    poly->y2 = y + 2;
    poly->y3 = y + 2;
    setRGB0(poly, red, green, blue);
    PSX_SET_SEMI_TRANSPARENT(poly);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F4));

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x, y + 2);
    setWH(tile, width, height - 4);
    setRGB0(tile, red, green, blue);
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE));

    poly = GFX_CURSOR(POLY_F4);
    SetPolyF4(poly);
    poly->x0 = x;
    poly->x1 = x + width;
    poly->x2 = x + 2;
    poly->x3 = x + width - 2;
    poly->y0 = y + height - 2;
    poly->y1 = y + height - 2;
    poly->y2 = y + height;
    poly->y3 = y + height;
    setRGB0(poly, red, green, blue);
    PSX_SET_SEMI_TRANSPARENT(poly);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F4));
}

/* Draws the AREA030 window frame at the given rectangle, then the
 * inset shadow rectangle two pixels in and five pixels up. */
/* func_801D9534 */
MATCH void Fishing_DrawWindowFrame(s16 frame_x, u16 frame_y, s16 frame_width, s16 frame_height, u8 frame_mode) {
    Fishing_DrawWindowBody((u16)frame_x, frame_y, (u16)frame_width, (u16)frame_height);
    Fishing_DrawWindowOutline((frame_x + 2), (frame_y + 2), (frame_width - 5), (frame_height - 5), frame_mode);
}

/* Palette row table: 0x40-byte rows selected by the panel palette byte. */

/* Two semi-transparent outline corners in the palette row colour, the draw modes crossed by the shade flag. */
/* func_801D95C4 */
MATCH static void Fishing_DrawWindowOutline(u16 x, u16 y, u16 w, u16 h, u8 shade) {
    LINE_F3* prim;
    u32      palette_offset;
    u16      color;
    s8       style;
    u8       red;
    u8       green;
    u8       blue;

    style          = (s8)g_SaveData.window_style;
    palette_offset = (style << 6) | 0x20;
    color          = g_AreaPaletteArena[1][4 + (palette_offset >> 1)];
    red            = PSX_COLOR_R(color) << 3;
    green          = PSX_COLOR_G(color) << 3;
    blue           = PSX_COLOR_B(color) << 3;

    if (shade) {
        Fishing_SetDrawMode(7, GFX_LAYER_EFFECT_FRONT);
    } else {
        Fishing_SetDrawMode(6, GFX_LAYER_EFFECT_FRONT);
    }
    prim = GFX_CURSOR(LINE_F3);
    SetLineF3(prim);
    prim->x0 = x;
    prim->x1 = x + w;
    prim->x2 = x + w;
    prim->y0 = y + h;
    prim->y1 = y + h;
    prim->y2 = y;
    setRGB0(prim, red, green, blue);
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_F3));

    if (shade) {
        Fishing_SetDrawMode(6, GFX_LAYER_EFFECT_FRONT);
    } else {
        Fishing_SetDrawMode(7, GFX_LAYER_EFFECT_FRONT);
    }
    prim = GFX_CURSOR(LINE_F3);
    SetLineF3(prim);
    prim->x0 = x;
    prim->x1 = x;
    prim->x2 = x + w;
    prim->y0 = y + h;
    prim->y1 = y;
    prim->y2 = y;
    setRGB0(prim, red, green, blue);
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_F3));
}

/* Draws one character in the fishing interface. */
/* func_801D9740 */
MATCH static void Fishing_DrawGlyph(u8 color, u8* pixels, u8 mask, s16 value) {
    POLY_FT4* quad;
    s16       top;

    quad = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(quad);
    switch (*pixels) {
        case 0x15:
            pixels++;
            quad->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
            setUV0(quad, ((*pixels + 91) % 21) * 12, ((*pixels + 91) / 21) * 12);
            break;
        case 0x12:
        case 0x13:
            quad->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, 256);
            if (*pixels == 0x12) {
                pixels++;
                setUV0(quad, (u8)(*pixels % 21) * 12, (u8)(*pixels / 21) * 12);
            } else {
                pixels++;
                setUV0(quad, ((*pixels + 256) % 21) * 12, ((*pixels + 256) / 21) * 12);
            }
            break;
        default:
            quad->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
            setUV0(quad, ((*pixels - 48) % 31) * 8, ((*pixels - 48) / 31) * 12 + 72);
            break;
    }
    if (mask & 0x80) {
        quad->u0 += 8;
        quad->u0 -= (mask & 0x7F);
    }
    quad->x0 = value;
    quad->x1 = value + (mask & 0x7F);
    /* setUVWH would also store u0 and v0, which the original does not. */
    quad->u1 = quad->u0 + (mask & 0x7F);
    quad->u2 = quad->u0;
    quad->u3 = quad->u1;
    quad->v1 = quad->v0;
    quad->v2 = quad->v0 + 12;
    quad->v3 = quad->v2;
    quad->x2 = quad->x0;
    quad->x3 = quad->x1;
    top      = g_SpawnedActors[3].screen_y + 3;
    PSX_SET_NEUTRAL_RGB(quad);
    quad->y0   = top;
    quad->clut = getClut((color & 0xF) * 16, 480);
    quad->y1   = top;
    quad->y2   = quad->y0 + 12;
    quad->y3   = quad->y2;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* Reads the byte at offset 0x02 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingSceneModeHandlers dispatch table. */

/* func_801D9B14 */
MATCH static void Fishing_SceneRun(void) {
    Callback handler = g_FishingSceneModeHandlers[SELF(Actor)->header.step];
    handler();
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingEntryStepHandlers dispatch table. */

/* func_801D9B58 */
MATCH void Fishing_EntryRun(void) {
    Callback handler = g_FishingEntryStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Resets the AREA030 anchor flags, stores the probe height from the
 * scratch position pair and arms either the long or the short settle step before
 * stepping the work state. */
/* func_801D9B9C */
MATCH void Fishing_EntryBegin(void) {
    FishingState* work;
    FishingState* state;
    PartyMember*  panel;
    s16           distance;
    u8            flag;

    g_FishingSplashActive    = 0;
    g_FishingFullNoticeShown = 0;
    g_FishingNewRecord       = 0;

    work           = SELF(FishingState);
    work->state_29 = 5;

    state    = SELF(FishingState);
    distance = Area_HeightSample(state->motion.fixed, state->y_38.pos_y);

    panel                                 = g_Game.current;
    COORD_INT(SELF(FishingState)->bounce) = distance;
    flag                                  = ((Actor*)panel)->target_direction;
    if (flag == 0) {
        Script_Begin(0xA, 2);
    } else {
        Script_Select(0xB);
    }

    work            = SELF(FishingState);
    work->sub_index = (work->sub_index + 1);
}

/* When halfword `g_UIWindowEffectBusy` is clear, clears byte `g_SpawnedActors[4].area_slot`,
 * increments byte `g_SpawnedActors[4].header.mode`, then increments byte 0x03 of the scratchpad
 * work object. */
/* func_801D9C4C */
MATCH void Fishing_EntryWait(void) {
    u8* p;

    if (WINDOW_EFFECT_IDLE()) {
        p                            = &g_SpawnedActors[4].header.mode;
        g_SpawnedActors[4].area_slot = 0;
        *p                           = (*p + 1);
        SELF(FishingState)->sub_index += 1;
    }
}

/* When byte `g_SpawnedActors[4].header.mode` equals 4, increments byte `g_SpawnedActors[1].header.mode`,
 * then advances the scratchpad work object: byte 0x02 += 1, byte 0x03 = 0. */
/* func_801D9C9C */
MATCH void Fishing_EntryDone(void) {
    if (g_SpawnedActors[4].header.mode == 4) {
        g_SpawnedActors[1].header.mode += 1;
        SELF(FishingState)->mode_index += 1;
        SELF(FishingState)->sub_index = 0;
    }
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingReadyStepHandlers dispatch table. */

/* func_801D9CF4 */
MATCH void Fishing_ReadyRun(void) {
    Callback handler = g_FishingReadyStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Resets the AREA030 panel scratch record and sub-state, starts the
 * panel cue selected by the loaded-scene flags, and advances the state byte. */
/* func_801D9D38 */
MATCH void Fishing_ReadyBegin(void) {
    u8* record;
    s32 mode;

    Fishing_SelectGear();

    g_FishingHookedFish  = GAME_NONE;
    SELF(Actor)->vel.x   = 0;
    SELF(Actor)->vel.y   = 0;
    SELF(Actor)->vel.z   = 0;
    SELF(Actor)->args[0] = 0;
    SELF(Actor)->args[1] = 0;
    SELF(Actor)->gravity = 0;
    SELF(Actor)->timer   = 0;

    mode = (g_SaveData.fishing_equipment.lure_id && g_SaveData.fishing_equipment.rod_id) ? 0 : 6;
    Fishing_BannerRequest(mode);

    if (g_Game.current->chr.character_id == CHAR_ID_RYU_YOUNG) {
        Script_Begin(0xA, 2);
    } else {
        Script_Select(0xB);
    }

    record    = SELF(u8);
    record[3] = (record[3] + 1);
}

/* Increments scratch byte 0x03 when the shared state byte is 6. */
/* func_801D9E08 */
MATCH void Fishing_ReadyWait(void) {
    u8* work;

    if (g_SpawnedActors[3].header.mode == 6) {
        work = SELF(u8);
        work[3]++;
    }
}

/* Translates the frame's pad state into the panel mode: the 0x10
 *           case advances the step counter, 0x80/0x4 select the next panel
 *           step, and 0x40 either arms or clears the fishing prompt depending
 *           on the lure/rod and the area query. */
/* func_801D9E40 */
MATCH void Fishing_ChooseAction(void) {
    switch (g_PadStates[0].pressed & (PADRup | PADRdown | PADRleft | PADL1)) {
        case PADRup:
            g_SpawnedActors[3].header.mode = 7;
            g_SpawnedActors[1].header.mode = 4;
            SELF(FishingState)->sub_index++;
            break;
        case PADRleft:
            g_SpawnedActors[3].header.mode = 7;
            g_SpawnedActors[1].header.mode = 4;
            SELF(FishingState)->mode_index = FISHING_SCENE_MENU;
            SELF(FishingState)->sub_index  = 0;
            break;
        case PADRdown:
            g_SpawnedActors[3].header.mode = 7;
            if (g_SaveData.fishing_equipment.lure_id == 0 || g_SaveData.fishing_equipment.rod_id == 0) {
                g_SpawnedActors[1].header.mode = 4;
                SELF(FishingState)->mode_index = FISHING_SCENE_MENU;
                SELF(FishingState)->sub_index  = 0;
                break;
            }
            if (Fishing_FishStacksFull() & BYTE_MASK) {
                if (g_FishingFullNoticeShown == 0) {
                    g_FishingFullNoticeShown       = 1;
                    g_SpawnedActors[1].header.mode = 4;
                    SELF(FishingState)->sub_index  = 7;
                    break;
                }
            } else {
                g_FishingFullNoticeShown = 0;
            }
            SELF(FishingState)->mode_index = FISHING_SCENE_CAST;
            /* FAKE: the block steers regalloc */
            do {
                SELF(FishingState)->sub_index = 0;
            } while (0);
            break;
        case PADL1:
            g_SpawnedActors[3].header.mode = 7;
            g_SpawnedActors[1].header.mode = 4;
            SELF(FishingState)->mode_index = FISHING_SCENE_SURVEY;
            SELF(FishingState)->sub_index  = 0;
            break;
    }
}

/* When the state byte is clear and the flag byte is 1, seeds the
 * work counter, queues SE 0x102, and bumps the work phase. */
/* func_801D9FE8 */
MATCH void Fishing_ReadyPrompt(void) {
    if (g_SpawnedActors[3].header.mode == 0 && g_SpawnedActors[1].header.mode == 1) {
        SELF(FishingState)->timer = 4;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SELF(FishingState)->sub_index += 1;
    }
    Fishing_DrawDimScreen();
}

/* Decrements the scratchpad byte at g_Self+0x9 and passes the
 * 0x50-scaled row it selects to Fishing_DrawPromptBox with 0x56; when that byte reaches
 * zero it sets the byte at +0x6 to 1 and increments the byte at +0x3; the frame
 * then redraws through Fishing_DrawDimScreen, Fishing_DrawWindowFrame and func_8014F800 (the
 * quit prompt message). */
/* func_801DA058 */
MATCH void Fishing_QuitSlideIn(void) {
    SELF(FishingState)->timer = (SELF(FishingState)->timer - 1);
    Fishing_DrawPromptBox((s16)((SELF(FishingState)->timer * 80) + 0x6C), 86);
    if (SELF(FishingState)->timer == 0) {
        SELF(FishingState)->cue_index = 1;
        SELF(FishingState)->sub_index = (SELF(FishingState)->sub_index + 1);
    }
    Fishing_DrawDimScreen();
    Fishing_DrawWindowFrame(MENU_HEADER_X, (MENU_HEADER_Y - (SELF(FishingState)->timer * 8)) & 0xFFFE,
                            MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0U);
    UI_TextDraw(29, 21 - (SELF(FishingState)->timer * 8), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_QUIT_PROMPT));
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Draws the AREA030 prompt frame for the caret row, queues the cue the
 * pad pair selects and advances the panel step, then re-arms the panel window
 * and the prompt row. */
/* func_801DA168 */
MATCH void Fishing_QuitInput(void) {
    u16*          pad;
    FishingState* work;

    pad = &g_PadStates[0].pressed;
    Fishing_DrawPromptBox(108, 86);

    if ((*pad & (PADLup | PADLdown)) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        work            = SELF(FishingState);
        work->cue_index = (work->cue_index ^ 0x1);
    }

    if ((*pad & (PADRup | PADRdown)) != 0) {
        if ((*pad & PADRup) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            SELF(FishingState)->cue_index = 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        }
        work            = SELF(FishingState);
        work->sub_index = (work->sub_index + 1);
    }

    UI_CursorDraw(112, (130 - SELF(FishingState)->cue_index * 16) & 0xFFFE, 0);
    Fishing_DrawDimScreen();
    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    UI_TextDraw(29, 21, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_QUIT_PROMPT));
}

/* Advances the menu row counter, passes the row's 0x50-scaled window
 * position to the row redraw, and on the last row resets the counter and bumps
 * the state counter selected by the record flag; the frame then redraws the
 * panel and the address-based cursor. */
/* func_801DA2A0 */
MATCH void Fishing_QuitSlideOut(void) {
    u8*  work;
    u8*  byte_counter;
    u16* word_counter;

    SELF(FishingState)->timer = (SELF(FishingState)->timer + 1);
    Fishing_DrawPromptBox((s16)(0x6C - (SELF(FishingState)->timer * 80)), 86);
    work = SELF(u8);
    if (work[9] == 5) {
        work[9] = 0;
        work    = SELF(u8);
        if (work[6] == 0) {
            word_counter = &g_GameEntrySubstate;
            *word_counter += 1;
        } else {
            byte_counter = &g_SpawnedActors[1].header.mode;
            *byte_counter += 1;
            work[3] = 0;
        }
    }
    Fishing_DrawDimScreen();
    if (SELF(FishingState)->timer != 0) {
        Fishing_DrawWindowFrame(MENU_HEADER_X, (MENU_HEADER_Y - (SELF(FishingState)->timer * 8)) & 0xFFFE,
                                MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
        UI_TextDraw(29, 21 - (SELF(FishingState)->timer * 8), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_QUIT_PROMPT));
    }
}

/* Decrements the panel animation counter, draws the current
 * sub-state cell through the later helper, and advances the panel state once
 * the counter reaches zero. */
/* func_801DA3F4 */
MATCH void Fishing_CautionSlideIn(void) {
    FishingState* record;

    record        = SELF(FishingState);
    record->timer = (record->timer - 1);

    Fishing_DrawCautionBox((s16)(SELF(FishingState)->timer * 80 + 68), 78);

    record = SELF(FishingState);
    if (record->timer == 0) {
        record->cue_index = 1;
        record            = SELF(FishingState);
        record->sub_index = (record->sub_index + 1);
    }

    Fishing_DrawDimScreen();
}

/* Scans the table range, bumps the work phase when either mask is
 * set, then calls the shared tail with the second mask. */
/* func_801DA498 */
MATCH void Fishing_CautionInput(void) {
    Fishing_DrawCautionBox(68, 78);
    if (g_PadStates[0].pressed & (g_InputMasks[FISHING_INPUT_CAST] | g_InputMasks[FISHING_INPUT_CANCEL])) {
        SELF(FishingState)->sub_index += 1;
    }
    Fishing_DrawDimScreen();
}

/* Increments the panel animation counter, draws the current
 * sub-state cell through the later helper, and advances the panel state once
 * the counter reaches four. */
/* func_801DA508 */
MATCH void Fishing_CautionSlideOut(void) {
    FishingState* record;

    record        = SELF(FishingState);
    record->timer = (record->timer + 1);

    Fishing_DrawCautionBox((s16)(68 - SELF(FishingState)->timer * 80), 78);

    if (SELF(FishingState)->timer == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        record            = SELF(FishingState);
        record->cue_index = 1;
        record            = SELF(FishingState);
        record->sub_index = 4;
    }

    Fishing_DrawDimScreen();
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingCastStepHandlers dispatch table. */

/* func_801DA5B4 */
MATCH void Fishing_CastRun(void) {
    Callback handler = g_FishingCastStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Increments the shared state byte at 0x801440B1, reports it through
 * func_8014D8D4 with argument 1, and sets byte 0x03 of the local-work block
 * selected by the non-volatile scratchpad pointer cell at 0x1F800044. */

/* func_801DA5F8 */
MATCH void Fishing_CastStart(void) {
    u8* state_byte = &g_SpawnedActors[2].header.mode;

    (*state_byte)++;
    Script_Request(1);
    SELF(Actor)->vars[0] = 1;
}

/* Reacts to the confirm/cancel pad bits for the AREA030 prompt: the
 * confirm path clears the pending flag, queues SE 0x200, raises both sprite
 * bytes, retires the panel and steps the work state to 2 with the probe height
 * reset; the cancel path clears the sub-state. Both paths then run the shared
 * per-frame tail. */
/* func_801DA638 */
MATCH void Fishing_CastInput(void) {
    FishingState* work;
    FishingState* tail;
    FishingState* state;
    FishingState* next;

    if ((g_PadStates[0].pressed & g_InputMasks[FISHING_INPUT_CAST]) != 0) {
        g_SpawnedActors[2].counter_18 = 0;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        g_FishingReelPrevState = 0xFF;
        g_FishingReelState     = 0xFF;
        Script_Request(2);

        work             = SELF(FishingState);
        work->y_38.pos_y = TO_COORD(65);
        work->timer      = 0;

        tail            = SELF(FishingState);
        tail->sub_index = 2;
    } else if ((g_PadStates[0].pressed & g_InputMasks[FISHING_INPUT_CANCEL]) != 0 &&
               g_SpawnedActors[3].header.mode == 0) {
        state                          = SELF(FishingState);
        g_SpawnedActors[2].header.mode = 0;
        state->mode_index              = FISHING_SCENE_READY;

        next            = SELF(FishingState);
        next->sub_index = 0;
    }
    Script_AnimStepLoop();
}

/* When the AREA030 work object's 0x58 halfword is 6, advances the
 * world phase and resets the work-object bytes for the next state. */
/* func_801DA714 */
MATCH void Fishing_CastWaitAnim(void) {
    FishingState* record;

    Script_AnimStepLoop();
    record = SELF(FishingState);
    if (record->flags_58 == 6) {
        g_SpawnedActors[0].header.mode = (g_SpawnedActors[0].header.mode + 1);
        record->saved_index            = 0;
        SELF(FishingState)->counter_07 = 0;
        SELF(FishingState)->sub_index  = 3;
    }
}

/* Advances the area's entry state: while the record's state byte is
 * not 3, the held d-pad direction nudges the record's selection word, and the work area either
 * latches the pressed 0xA000 direction into its 0x0C word and the record's
 * speed word, or releases the record once the direction is no longer held and
 * its 0x34 word leaves the accepted range; it then runs the shared refresh. */
/* func_801DA78C */
MATCH void Fishing_CastSteerLure(void) {
    SpawnedActor* record;
    FishingState* work;
    s32           direction;
    s32           speed;

    record = g_SpawnedActors;
    if (g_SpawnedActors[0].header.mode == 3) {
        SELF(FishingState)->mode_index = FISHING_SCENE_WAIT;
        SELF(FishingState)->sub_index  = 0;
    } else {
        if ((g_SpawnedActors[0].vz == 0) && (g_PadStates[0].pressed & PADRdown) &&
            (g_SpawnedActors[0].selection > 0x110000)) {
            g_SpawnedActors[0].selection -= 0x4000;
        }
        work = SELF(FishingState);
        if (work->saved_index == 0) {
            if (work->counter_07 == 0) {
                direction = g_PadStates[0].held & (PADLright | PADLleft);
                if (direction != 0) {
                    work->pos_x = direction;
                    if (direction == PADLleft) {
                        record->vx = -0x800;
                    } else {
                        record->vx = 0x800;
                    }
                    SELF(FishingState)->counter_07 = 1;
                }
            } else if (!(g_PadStates[0].held & work->pos_x) || ((record->pos.x.fixed + 0xFFF9FFFF) > 0xEFFFEU)) {
                record->vx        = 0;
                work->saved_index = 1;
            }
        }
    }
    Script_AnimStepLoop();
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingWaitStepHandlers dispatch table. */

/* Fishing_WaitRun */
/* Fishing_WaitRun */
/* func_801DA8E8 */
MATCH void Fishing_WaitRun(void) {
    Callback handler = g_FishingWaitStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Advances the AREA030 progress counters and clears the four settle
 * flags before arming the area load step and stepping the work state. */
/* func_801DA92C */
MATCH void Fishing_WaitStart(void) {
    u8*           counter;
    u8*           flags;
    FishingState* state;
    FishingState* work;
    FishingState* tail;
    s32           i;

    i     = 3;
    flags = &g_FishingTechSteps[3];

    counter                      = &g_SpawnedActors[1].header.step;
    g_SpawnedActors[4].area_slot = 1;
    (*counter)++;
    g_SpawnedActors[4].header.mode++;
    SELF(FishingState)->cue_index = 1;

    do {
        *flags = 0;
        i--;
        flags--;
    } while (i >= 0);

    state             = SELF(FishingState);
    state->counter_07 = 0;

    work              = SELF(FishingState);
    work->saved_index = 0;
    Script_Request(3);

    tail            = SELF(FishingState);
    tail->sub_index = (tail->sub_index + 1);
}

/* Runs the area-030 actor's aim: picks the facing from the target
 * record, moves the actor's aim box and keeps the follow distance in range. */
/* func_801DA9DC */
MATCH void Fishing_WaitInput(void) {
    s32           chance;
    s32           capped;
    Coord*        target;
    SpawnedActor* actor;

    if ((SELF(FishingState)->cue_index != 0) && (g_SpawnedActors[4].header.mode == 3)) {
        SELF(FishingState)->cue_index = 0;
        Fishing_BannerRequest(1);
    }
    if ((g_PadStates[0].pressed & PADRup) && (g_SpawnedActors[4].header.mode == 0)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        SELF(FishingState)->sub_index++;
        g_SpawnedActors[2].header.mode = 0;
        g_SpawnedActors[0].header.mode = 0;
        g_SpawnedActors[3].header.mode = 7;
        return;
    }
    actor = g_SpawnedActors;
    if (g_SpawnedActors[0].pos.y.fixed >= FISHING_CATCH_HEIGHT) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        g_SpawnedActors[2].header.mode = 0;
        g_SpawnedActors[0].header.mode = 0;
        SELF(FishingState)->mode_index = FISHING_SCENE_READY;
        SELF(FishingState)->sub_index  = 0;
        return;
    }
    if (Area_HeightSample(g_SpawnedActors[0].pos.x.fixed, g_SpawnedActors[0].pos.y.fixed) >=
        COORD_INT(g_SpawnedActors[0].pos.z)) {
        chance = g_FishingLureRow->chance;
        if ((RANDOM_MASK(0xF) < chance) && !(g_FrameCount & 0xF)) {
            s32* scroll_y;

            g_SpawnedActors[0].vx        = 0;
            g_SpawnedActors[0].selection = 0;
            g_SpawnedActors[0].vz        = 0;
            scroll_y                     = &g_AreaScrollTargetY;
            if (*scroll_y < g_SpawnedActors[0].pos.y.fixed) {
                *scroll_y = g_SpawnedActors[0].pos.y.fixed;
            }
            g_AreaCameraSpeed              = 0x10;
            SELF(FishingState)->mode_index = FISHING_SCENE_SNAGGED;
            SELF(FishingState)->sub_index  = 0;
            return;
        }
        COORD_INT(actor->pos.z) = Area_HeightSample(actor->pos.x.fixed, actor->pos.y.fixed);
    }
    Fishing_UpdateDownFlash();
    Fishing_StepLabelSlots();
    g_FishingReelPrevState = g_FishingReelState;
    if (actor->link == 0) {
        if (g_PadStates[0].held & PADLleft) {
            actor->vx          = -ONE;
            actor->selection   = ONE;
            actor->vz          = g_FishingLureRow->sideways_vz;
            g_FishingReelState = FISHING_REEL_SLOW;
            Script_Request(6);
        } else if (g_PadStates[0].held & PADLright) {
            actor->vx          = ONE;
            actor->selection   = ONE;
            g_FishingReelState = FISHING_REEL_SLOW;
            actor->vz          = g_FishingLureRow->sideways_vz;
            Script_Request(5);
        } else if (g_PadStates[0].held & PADRdown) {
            actor->vx = 0;
            if (g_ScratchPad.cells.bytes[0] != 0) {
                actor->selection   = 0x2000;
                g_FishingReelState = FISHING_REEL_FAST;
                actor->vz          = g_FishingLureRow->sideways_vz;
                Script_Request(4);
            } else {
                actor->selection   = ONE;
                g_FishingReelState = FISHING_REEL_SLOW;
                actor->vz          = g_FishingLureRow->reel_vz;
                Script_Request(3);
            }
        } else if (g_ScratchPad.cells.bytes[0] != 0) {
            actor->vx          = 0;
            actor->selection   = ONE;
            g_FishingReelState = FISHING_REEL_FAST;
            actor->vz          = g_FishingLureRow->sideways_vz;
            Script_Request(4);
        } else {
            actor->vx          = 0;
            actor->selection   = 0;
            actor->vz          = g_FishingLureRow->idle_vz;
            g_FishingReelState = FISHING_REEL_IDLE;
            Script_Request(3);
        }
    }
    Fishing_ReelPlaySE();
    g_AreaScrollTargetY = actor->pos.y.fixed;
    if (actor->selection != 0) {
        g_AreaCameraSpeed = actor->selection >> 8;
    } else {
        g_AreaCameraSpeed = 0x10;
    }
    target = &g_AreaScrollTargetCoordY;
    if (target->fixed >= FISHING_CAMERA_Y_MIN) {
        if (target->fixed <= FISHING_CAMERA_Y_MAX) {
            capped = target->fixed;
        } else {
            capped = FISHING_CAMERA_Y_MAX;
        }
    } else {
        capped = FISHING_CAMERA_Y_MIN;
    }
    target->fixed = capped;
    if (((actor->pos.x.fixed <= TO_COORD(8)) && (actor->vx < 0)) ||
        ((actor->pos.x.fixed > 0x11FFFF) && (actor->vx > 0))) {
        actor->vx = 0;
    }
    if (actor->selection > 0) {
        Script_AnimStepLoop();
    }
}

/* When flag `g_AreaCameraMoving` is clear, arms the spin state: writes 0x40
 * to halfword `g_AreaCameraSpeed` and 0x3C0000 to word `g_AreaScrollTargetY`, then increments
 * byte 0x03 of the scratchpad work object. */
/* func_801DAE3C */
MATCH void Fishing_WaitCameraBack(void) {
    if (g_AreaCameraMoving == 0) {
        g_AreaCameraSpeed              = 0x40;
        g_AreaScrollTargetCoordY.fixed = TO_COORD(60);
        SELF(Actor)->vars[0] += 1;
    }
}

/* When flag `g_AreaCameraMoving` and flag `g_SpawnedActors[3].header.mode` are both clear,
 * writes 1 to byte 0x02 and 0 to byte 0x03 of the scratchpad work object. */
/* func_801DAE84 */
MATCH void Fishing_WaitEnd(void) {
    if (g_AreaCameraMoving == 0 && g_SpawnedActors[3].header.mode == 0) {
        SELF(FishingState)->mode_index = FISHING_SCENE_READY;
        SELF(FishingState)->sub_index  = 0;
    }
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingHookedStepHandlers dispatch table. */

/* func_801DAED4 */
MATCH void Fishing_HookedRun(void) {
    Callback handler = g_FishingHookedStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Advances the AREA030 sub-state counter, seeds the battle
 * parameters from the current slot, and enters the next mode. */
/* func_801DAF18 */
MATCH void Fishing_HookedStart(void) {
    u8 counter;

    g_SpawnedActors[4].area_slot   = 2;
    counter                        = g_SpawnedActors[4].header.mode;
    g_SpawnedActors[2].header.mode = 0;
    g_SpawnedActors[4].header.mode = (counter + 1);

    g_AreaScrollTargetCoordY.fixed = g_Actors[g_FishingHookedFish].pos.y.fixed;
    SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 8);
    g_SpawnedActors[3].header.mode = 7;
    SELF(FishingState)->sub_index += 1;
}

/* When the AREA030 state byte is 3, arms the alternate selection cue
 * and advances the sub-state to 2, then runs the shared world update. */
/* func_801DAFBC */
MATCH void Fishing_HookedWaitBanner(void) {
    if (g_SpawnedActors[4].header.mode == 3) {
        SND_SeqStop(0, 0);
        SND_BGMPlay(0x29, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        Fishing_BannerRequest(2);
        g_SpawnedActors[5].header.mode += 1;
        SELF(FishingState)->timer = 0;
        SELF(FishingState)->sub_index += 1;
    }
    Script_AnimStepLoop();
}

/* Latches the rod row's +0x07 speed while the step timer counts down and its
 * cursor return speed otherwise. */
/* func_801DB04C */
MATCH static void Fishing_ReelSetSpeed(void) {
    if (SELF(FishingState)->timer != 0) {
        g_FishingReelState           = FISHING_REEL_FAST;
        g_SpawnedActors[5].selection = g_FishingRodRow->cursor_fast_return_speed;
    } else {
        g_FishingReelState           = FISHING_REEL_SLOW;
        g_SpawnedActors[5].selection = g_FishingRodRow->cursor_return_speed;
    }
}

/* Clears the AREA030 slot's timer word when the current sub-state's
 * mask bit is set in the world state word, and fills it otherwise. */
/* func_801DB0AC */
MATCH static void Fishing_FlashHookedFish(void) {
    if ((g_FrameCount & (3 >> g_FishingRodRow->reel_cursor_size)) == 0) {
        g_Actors[g_FishingHookedFish].args[1] = -1;
    } else {
        g_Actors[g_FishingHookedFish].args[1] = 0;
    }
}

/* The world state word and the pad word share the PsyQ button bits:
 * PADLleft|PADLdown is 0xC000, PADLup|PADLright is 0x3000 and PADRdown is
 * 0x40. */

/* D_80146889 and D_801468A4 are two views of the 0x98-byte world-state row
 * table at 0x80146888, so both are stepped with the row size. */

/* Updates the world panel's selection state from the pad and the
 * world state word: it latches the new mode, steps the row timer, refreshes
 * the slot timer word and counts the state changes. */
/* func_801DB140 */
MATCH void Fishing_HookedReel(void) {
    FishingState* work;
    u8*           counter;

    g_FishingReelPrevState = g_FishingReelState;
    if (g_SpawnedActors[0].pos.y.fixed >= FISHING_CATCH_HEIGHT) {
        g_SpawnedActors[4].header.mode            = 1;
        g_SpawnedActors[4].area_slot              = 4;
        g_SpawnedActors[1].header.mode            = 4;
        g_SpawnedActors[3].header.mode            = 7;
        g_SpawnedActors[0].header.mode            = 0;
        g_SpawnedActors[5].header.mode            = 0;
        g_Actors[g_FishingHookedFish].header.mode = 6;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        SND_SeqStop(0, 1);
        SND_BGMPlay(0x2A, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        Script_Request(0xA);
        SELF(FishingState)->sub_index = 3;
        return;
    }
    if (g_PadStates[0].held & (PADLleft | PADLdown)) {
        if (g_PadStates[0].pressed & (PADLleft | PADLdown)) {
            g_FishingReelState           = FISHING_REEL_FAST;
            SELF(FishingState)->timer    = 8;
            g_SpawnedActors[5].selection = g_FishingRodRow->cursor_left_speed;
            Script_Request(8);
            goto counted; /* the pad press counts as one state change */
        }
        work = SELF(FishingState);
        if (work->timer != 0) {
            work->timer -= 1;
            Script_AnimStepLoop();
        counted:
            g_FishingReelCounter += 1;
        } else {
            g_SpawnedActors[5].selection = 0;
            g_FishingReelState           = FISHING_REEL_IDLE;
            Script_Request(7);
        }
        if (g_PadStates[0].pressed & PADRdown) {
            g_Actors[g_FishingHookedFish].args[1] =
                (s8)(g_Actors[g_FishingHookedFish].args[1] - (g_FishingRodRow->reel_cursor_size + 2));
            Script_Request(7);
            Fishing_ReelSetSpeed();
            goto counted_again;
        }
        if (g_PadStates[0].held & PADRdown) {
            Fishing_FlashHookedFish();
            Fishing_ReelSetSpeed();
            Script_AnimStepLoop();
        counted_again:
            counter = &g_SpawnedActors[5].counter;
            *counter += 1;
        }
    } else if (g_PadStates[0].held & (PADLup | PADLright)) {
        g_FishingReelState                    = FISHING_REEL_IDLE;
        g_SpawnedActors[5].selection          = g_FishingRodRow->cursor_right_speed;
        g_Actors[g_FishingHookedFish].args[1] = 0;
        Script_Request(0);
        g_SpawnedActors[5].counter -= 1;
    } else if (g_PadStates[0].held & PADRdown) {
        if (g_PadStates[0].pressed & PADRdown) {
            g_Actors[g_FishingHookedFish].args[1] =
                (s8)(g_Actors[g_FishingHookedFish].args[1] - (g_FishingRodRow->reel_cursor_size + 2));
        } else {
            Fishing_FlashHookedFish();
        }
        g_FishingReelState           = FISHING_REEL_SLOW;
        g_SpawnedActors[5].selection = g_FishingRodRow->cursor_return_speed;
        Script_Request(7);
        Script_AnimStepLoop();
        g_SpawnedActors[5].counter += 1;
    } else {
        g_FishingReelState                    = FISHING_REEL_IDLE;
        g_SpawnedActors[5].selection          = 0;
        g_Actors[g_FishingHookedFish].args[1] = 0;
        Script_Request(7);
    }
    Fishing_ReelPlaySE();
}

/* On the final counter state raises the per-slot gauge to its limit
 * and arms the panel cue, then refreshes the shared panel helper. */
/* func_801DB554 */
MATCH void Fishing_CatchRecord(void) {
    FishingState* record;
    u8            fish_type;
    u16           limit;

    if (g_SpawnedActors[4].header.mode == 4) {
        fish_type = g_Actors[g_FishingHookedFish].vars[3];
        limit     = g_Actors[g_FishingHookedFish].roll_90;
        if (g_SaveData.fish_best_catch[fish_type] < limit) {
            g_SaveData.fish_best_catch[fish_type] = limit;
            g_FishingNewRecord                    = 1;
        }

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));

        record        = SELF(FishingState);
        record->timer = 8;

        record            = SELF(FishingState);
        record->sub_index = (record->sub_index + 1);
    }

    Script_AnimStepLoop();
}

/* Decrements the scratchpad panel counter, shifts the panel by the
 * counter's remaining pixels, and once the counter reaches zero queues cue
 * 0x20B or 0x20C according to the current slot's stored type, reloads the
 * counter to 4 and advances the panel state before the world step passes. */
/* func_801DB620 */
MATCH void Fishing_CatchBarSlideIn(void) {
    FishingState* record;
    u8            slot;
    u16           cue;

    record        = SELF(FishingState);
    record->timer = (record->timer - 1);
    Fishing_DrawCatchBar((-(SELF(FishingState)->timer * TO_COORD(40)) >> 16), FISHING_CATCH_BAR_Y);
    if (SELF(FishingState)->timer == 0) {
        slot = g_Actors[g_FishingHookedFish].vars[3];
        cue  = 0x20B;
        if (FISHING_ENTRY(slot)->size_grade >= 2) {
            cue = 0x20C;
        }
        SND_SEPlay(cue);
        SELF(FishingState)->timer = 4;
        record                    = SELF(FishingState);
        record->sub_index         = (record->sub_index + 1);
    }
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Ticks the panel animation counter down, redraws the two panel
 * rows, and advances the panel state once the counter reaches zero. */
/* func_801DB738 */
MATCH void Fishing_CatchIconSlideIn(void) {
    FishingState* record;

    record        = SELF(FishingState);
    record->timer = (record->timer - 1);
    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);

    Fishing_DrawCatchIcon((SELF(FishingState)->timer * FISHING_CATCH_ICON_STEP) + FISHING_CATCH_ICON_X,
                          FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);

    record = SELF(FishingState);
    if (record->timer == 0) {
        record->timer     = 4;
        record            = SELF(FishingState);
        record->sub_index = (record->sub_index + 1);
    }

    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Declared file-locally: this module's shared header omits the callees. */

/* Counts the AREA030 prompt timer down while the slot row scrolls,
 * then steps the work state once the timer expires and runs the shared tails. */
/* func_801DB808 */
MATCH void Fishing_CatchRowSlideIn(void) {
    s32 offset;

    SELF(FishingState)->timer = (SELF(FishingState)->timer - 1);

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);

    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], 0, SELF(FishingState)->timer);

    if (SELF(FishingState)->timer == 0) {
        SELF(FishingState)->sub_index = (SELF(FishingState)->sub_index + 1);
    }
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Drives the AREA030 prompt row cursor from the pad pair and, when it
 * reaches the slot's row limit, queues the confirm cue and advances the panel
 * step. */
/* func_801DB8F0 */
MATCH void Fishing_CatchCountLength(void) {
    s32 offset;

    if ((g_PadStates[0].pressed & PADRdown) != 0) {
        SELF(FishingState)->timer = g_Actors[g_FishingHookedFish].roll_90;
    } else {
        SELF(FishingState)->timer = (SELF(FishingState)->timer + 1);
    }

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);

    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], SELF(FishingState)->timer, 0);

    if (SELF(FishingState)->timer == g_Actors[g_FishingHookedFish].roll_90) {
        if (g_FishingNewRecord != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 13));
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SELF(FishingState)->timer     = 4;
        SELF(FishingState)->sub_index = (SELF(FishingState)->sub_index + 1);
    }
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Scrolls the AREA030 prompt rows down with the timer and advances
 * the panel step once the timer expires. */
/* func_801DBA94 */
MATCH void Fishing_CatchRankSlideIn(void) {
    FishingState* work;
    FishingState* state;
    s32           offset;

    work        = SELF(FishingState);
    work->timer = (work->timer - 1);

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);

    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], (u8)g_Actors[g_FishingHookedFish].roll_90, 0);
    Fishing_DrawRank(FISHING_CATCH_RANK_X, SELF(FishingState)->timer * FISHING_CATCH_ROW_STEP + FISHING_CATCH_RANK_Y);
    Fishing_DrawNewRecord();

    state = SELF(FishingState);
    if (state->timer == 0) {
        state->sub_index = (state->sub_index + 1);
    }
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Draws the catch page for pond slot g_FishingHookedFish (fish id and
 * length) and, on a 0x50 pad press, resolves the catch: fish 0x16 sets
 * message 1, a failed inventory add of item fish + 0x38 sets message 2,
 * and a successful add jumps the state (unk_03) to 0xD; then queues cue
 * 0x102 and advances the state. */
/* func_801DBBAC */
MATCH void Fishing_CatchPage(void) {
    u16 fish;
    s32 offset;

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);
    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], (u8)g_Actors[g_FishingHookedFish].roll_90, 0);
    Fishing_DrawRank(FISHING_CATCH_RANK_X, FISHING_CATCH_RANK_Y);
    Fishing_DrawNewRecord();

    if (g_PadStates[0].pressed & (PADRup | PADRdown)) {
        g_FishingNewRecord              = 0;
        SELF(FishingState)->saved_index = 0;
        fish                            = g_Actors[g_FishingHookedFish].vars[3];
        if ((u8)fish == 0x16) {
            SELF(FishingState)->timer       = 4;
            SELF(FishingState)->saved_index = 1;
        } else if (!(Item_Add(ITEM_CATEGORY_ITEM, (fish + ITEM_JELLYFISH) & BYTE_MASK,
                              HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_FISHING, ITEM_CATEGORY_ITEM,
                                         (fish + ITEM_JELLYFISH) & BYTE_MASK),
                              0) &
                     BYTE_MASK)) {
            SELF(FishingState)->timer       = 4;
            SELF(FishingState)->saved_index = 2;
        } else {
            SELF(FishingState)->sub_index = 0xD;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SELF(FishingState)->sub_index++;
    }
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Draws the AREA030 prompt rows for the current slot and, at the end
 * of the fade, retires or advances the sub-state selected by the work byte. */
/* func_801DBD6C */
MATCH void Fishing_CatchPromptSlideIn(void) {
    FishingState* work;
    s32           offset;
    u16           cue;
    u8            state;

    work        = SELF(FishingState);
    work->timer = (work->timer - 1);

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);

    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], (u8)g_Actors[g_FishingHookedFish].roll_90, 0);
    Fishing_DrawRank(FISHING_CATCH_RANK_X, FISHING_CATCH_RANK_Y);

    work  = SELF(FishingState);
    state = work->saved_index;
    if (state == 1) {
        cue = 0x43;
        Fishing_DrawIconRow(8, work->timer * FISHING_CATCH_ROW_STEP + FISHING_CATCH_ROW_Y, cue);
    } else if (state == 2) {
        cue = 0x42;
        Fishing_DrawIconRow(8, work->timer * FISHING_CATCH_ROW_STEP + FISHING_CATCH_ROW_Y, cue);
    }

    work = SELF(FishingState);
    if (work->timer == 0) {
        state = work->saved_index;
        if (state == 1) {
            work->cue_index = 0;
            work            = SELF(FishingState);
            work->sub_index = 0xC;
        } else if (state == 2) {
            work->sub_index = (work->sub_index + 1);
        }
    }
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Declared file-locally: this module's shared header omits the callees. */

/* Draws the AREA030 prompt rows for the current slot, arms the cursor
 * and caption rows, and retires the panel when the confirm bits arrive. */
/* func_801DBEDC */
MATCH void Fishing_CatchWaitConfirm(void) {
    s32 offset;

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);

    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], (u8)g_Actors[g_FishingHookedFish].roll_90, 0);
    Fishing_DrawRank(FISHING_CATCH_RANK_X, FISHING_CATCH_RANK_Y);
    Fishing_DrawIconRow(8, FISHING_CATCH_ROW_Y, 66);

    if ((g_PadStates[0].pressed & (PADRup | PADRdown)) != 0) {
        SELF(FishingState)->sub_index = 0xE;
    }
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Declared file-locally: this module's shared header omits the callee. */

/* Draws the AREA030 prompt rows for the current slot, arms the cursor
 * and caption rows and, on any pad input, retires the caret and advances the
 * panel step. */
/* func_801DBFC8 */
MATCH void Fishing_CatchWaitAnyButton(void) {
    FishingState* work;
    s32           offset;

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);

    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], (u8)g_Actors[g_FishingHookedFish].roll_90, 0);
    Fishing_DrawRank(FISHING_CATCH_RANK_X, FISHING_CATCH_RANK_Y);
    Fishing_DrawIconRow(8, FISHING_CATCH_ROW_Y, 67);

    if (g_PadStates[0].pressed != 0) {
        SELF(FishingState)->cue_index = 0;
        work                          = SELF(FishingState);
        work->sub_index               = (work->sub_index + 1);
    }
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Declared file-locally: this module's shared header omits the callees. */

/* Draws the AREA030 prompt rows for the current slot, queues the cue
 * the pad pair selects, toggles the caret and advances the panel step, then
 * places the caret row and runs the shared per-frame tails. */
/* func_801DC0CC */
MATCH void Fishing_CatchChoose(void) {
    FishingState* work;
    s32           offset;
    u16           cue;

    Fishing_DrawCatchBar(0, FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon(FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y, g_Actors[g_FishingHookedFish].vars[3]);

    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], (u8)g_Actors[g_FishingHookedFish].roll_90, 0);
    Fishing_DrawRank(FISHING_CATCH_RANK_X, FISHING_CATCH_RANK_Y);
    Fishing_DrawIconRow(8, FISHING_CATCH_ROW_Y, 68);

    if ((g_PadStates[0].pressed & (PADLup | PADLdown)) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        work            = SELF(FishingState);
        work->cue_index = (work->cue_index ^ 0x1);
    } else if ((g_PadStates[0].pressed & PADRdown) != 0) {
        cue = 0x103;
        SND_SEPlay(cue);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        work            = SELF(FishingState);
        work->sub_index = (work->sub_index + 1);
    } else if ((g_PadStates[0].pressed & PADRup) != 0) {
        cue             = 0x106;
        work            = SELF(FishingState);
        work->cue_index = 1;
        SND_SEPlay(cue);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        work            = SELF(FishingState);
        work->sub_index = (work->sub_index + 1);
    }
    UI_CursorDraw(32, SELF(FishingState)->cue_index * 12 + 182, 0);
    Script_AnimStepLoop();
    Fishing_DrawDimScreen();
}

/* Panel page fields of the scratchpad work record. */
#define FISHING_PAGE_STEP     (SELF(FishingState)->timer)
#define FISHING_PAGE_CATEGORY (SELF(FishingState)->saved_index)
#define FISHING_PAGE_FLAG     (SELF(FishingState)->cue_index)
#define FISHING_SLOT_HANDLER  (SELF(FishingState)->mode_index)
#define FISHING_PAGE_HANDLER  (SELF(FishingState)->sub_index)

/* Advances the AREA030 selection page: slides the page counter,
 * draws the page/selection rows for the current category entry, and on the
 * fourth step resets the counter, registers the chosen entry with the page
 * flags, and queues the 0x203 cue before the world step passes. */
/* func_801DC248 */
MATCH void Fishing_CatchSlideOut(void) {
    s32 offset;
    u8* counter;

    FISHING_PAGE_STEP += 1;
    Fishing_DrawCatchBar((-(FISHING_PAGE_STEP * TO_COORD(80)) >> 16), FISHING_CATCH_BAR_Y);
    Fishing_DrawCatchIcon((FISHING_PAGE_STEP * FISHING_CATCH_ICON_STEP) + FISHING_CATCH_ICON_X, FISHING_CATCH_ICON_Y,
                          g_Actors[g_FishingHookedFish].vars[3]);

    Fishing_DrawCatchRow(g_Actors[g_FishingHookedFish].vars[3], (u8)g_Actors[g_FishingHookedFish].roll_90,
                         FISHING_PAGE_STEP);
    Fishing_DrawRank(FISHING_CATCH_RANK_X, (FISHING_PAGE_STEP * FISHING_CATCH_ROW_STEP) + FISHING_CATCH_RANK_Y);

    if (FISHING_PAGE_CATEGORY == 1) {
        Fishing_DrawIconRow(8, (FISHING_PAGE_STEP * FISHING_CATCH_ROW_STEP) + FISHING_CATCH_ROW_Y, 68);
    } else if (FISHING_PAGE_CATEGORY == 2) {
        Fishing_DrawIconRow(8, (FISHING_PAGE_STEP * FISHING_CATCH_ROW_STEP) + FISHING_CATCH_ROW_Y, 66);
    }

    if (FISHING_PAGE_STEP == 4) {
        FISHING_PAGE_STEP = 0;
        if (FISHING_PAGE_CATEGORY == 1 && FISHING_PAGE_FLAG == 0) {
            FISHING_SLOT_HANDLER = 0xB;
            FISHING_PAGE_HANDLER = 0;
        } else {
            FISHING_SLOT_HANDLER = 1;
            counter              = &g_SpawnedActors[1].header.mode;
            FISHING_PAGE_HANDLER = 0;
            *counter += 1;
        }
        SND_SeqStop(0, 1);
        SND_BGMPlay(0x28, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
    Script_AnimStepLoop();
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingFailStepHandlers dispatch table. */

/* Fishing_RunFailStep */
/* Fishing_RunFailStep */
/* func_801DC474 */
MATCH void Fishing_RunFailStep(void) {
    Callback handler = g_FishingFailStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Submits the equipped lure to `Item_Remove` as mode 3; when it
 * reports failure, clears the lure and its count. Always refreshes the
 * state through `Fishing_FailStart`. */
/* func_801DC4B8 */
MATCH void Fishing_LureConsume(void) {
    u8* flags;

    flags = &g_SaveData.fishing_equipment.lure_id;
    if (Item_Remove(ITEM_CATEGORY_ACCESSORY, *flags, 1, 0) == 0) {
        *flags                                  = 0;
        g_SaveData.fishing_equipment.lure_count = 0;
    }
    Fishing_FailStart();
}

/* When the AREA030 state byte is 3, advances the sub-state and bumps
 * the scratchpad step byte, then runs the shared world update. */
/* func_801DC514 */
MATCH void Fishing_FailWaitBanner(void) {
    if (g_SpawnedActors[4].header.mode == 3) {
        Fishing_BannerRequest(3);
        SELF(FishingState)->sub_index += 1;
    }
    Script_AnimStepLoop();
}

/* Gates the shared state mask 0x50 then refreshes display state. */

/* func_801DC568 */
MATCH void Fishing_EndWait(void) {
    Fishing_EndOnButton(0x50);
    Script_AnimStepLoop();
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingLineBrokeHandlers dispatch table. */

/* Fishing_LineBrokeRun */
/* Fishing_LineBrokeRun */
/* func_801DC590 */
MATCH void Fishing_LineBrokeRun(void) {
    Callback handler = g_FishingLineBrokeHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* func_801DC5D4 */
MATCH void Fishing_ShowLineBroke(void) {
    Fishing_AdvanceSubState(4);
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingEscapedHandlers dispatch table. */

/* Fishing_EscapedRun */
/* Fishing_EscapedRun */
/* func_801DC64C */
MATCH void Fishing_EscapedRun(void) {
    Callback handler = g_FishingEscapedHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* func_801DC690 */
MATCH void Fishing_ShowCatchEscaped(void) {
    Fishing_AdvanceSubState(5);
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingResetHandlers dispatch table. */

/* Fishing_ResetRun */
/* Fishing_ResetRun */
/* func_801DC708 */
MATCH void Fishing_ResetRun(void) {
    Callback handler = g_FishingResetHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Initializes the AREA030 field when the gate halfword is clear:
 * sets the two world scale words, resets the object records, arms the field
 * effect, and starts the matching field cue. */
/* func_801DC74C */
MATCH void Fishing_EntryStart(void) {
    if (WINDOW_EFFECT_IDLE()) {
        SYS_ThreadWait(1);
        g_AreaCamera.scroll_x.fixed = TO_COORD(15);
        g_AreaCamera.scroll_y.fixed = TO_COORD(60);
        Area_InitMapRenderer();
        Fishing_ActorsReset();
        UI_ModeSet(UI_MODE_FAST_FADE_IN);
        if (g_Game.current->chr.character_id == CHAR_ID_RYU_YOUNG) {
            Script_Begin(0xA, 2);
        } else {
            Script_Select(0xB);
        }
        SELF(FishingState)->sub_index = 1;
    }
}

/* When halfword `g_UIWindowEffectBusy` is clear, initializes the scratchpad
 * work object: byte 0x02 = 1, byte 0x03 = 0, byte 0x04 = 0. */
/* func_801DC7EC */
MATCH void Fishing_EntryEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        SELF(FishingState)->mode_index = FISHING_SCENE_READY;
        SELF(FishingState)->sub_index  = 0;
        SELF(FishingState)->flag_04    = 0;
    }
}

/* Calls `Fishing_DrawDimScreen`, then calls the handler stored at index
 * byte 0x03 of the scratchpad work object in the g_FishingMenuStepHandlers dispatch table. */
/* func_801DC838 */
MATCH void Fishing_MenuRun(void) {
    Callback handler;

    Fishing_DrawDimScreen();
    handler = g_FishingMenuStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* On the AREA030 entry frame (state byte 0) arms the opening cue,
 * advances the world selector and clears the work object's step byte. */
/* func_801DC888 */
MATCH void Fishing_MenuOpen(void) {
    if (g_SpawnedActors[3].header.mode == 0) {
        SND_StartDecrescendo(0, 0, 0x14, 0x10);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        g_SpawnedActors[6].header.mode += 1;
        SELF(FishingState)->cue_index = 0;
        SELF(FishingState)->sub_index += 1;
    }
}

/* Steps the fishing sub-index while slot 6's mode is 3. */
/* func_801DC904 */
MATCH void Fishing_MenuWaitOpen(void) {
    if (g_SpawnedActors[6].header.mode == 3) {
        SELF(FishingState)->sub_index++;
    }
}

/* A three-row menu: left and right move the row, cancel and confirm set the menu state; at step 2 the row message and cursor. */
/* func_801DC93C */
MATCH void Fishing_MenuTabSelect(void) {
    s32 pad;
    u8  mode;

    pad = INPUT_REPEATED(g_PadStates[0].pressed, (PADLright | PADLleft));
    if (pad & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if ((s8)--g_SpawnedActors[6].area_slot < 0) {
            g_SpawnedActors[6].area_slot = 2;
        }
    } else if (pad & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (++g_SpawnedActors[6].area_slot >= 3) {
            g_SpawnedActors[6].area_slot = 0;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[FISHING_INPUT_CANCEL]) {
        SND_SeqFadeIn(0, 0, 0x14, 0x10);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        mode = g_SpawnedActors[6].header.mode;
        if (mode == 3 || mode == 4) {
            g_SpawnedActors[6].header.mode = 5;
        } else if (mode == 8) {
            g_SpawnedActors[6].header.mode = 0xB;
        } else if (mode == 0xE) {
            g_SpawnedActors[6].header.mode = 0xF;
        }
        g_SpawnedActors[6].link = 0;
        SELF(Actor)->vars[0]    = 4;
    } else if (g_PadStates[0].pressed & g_InputMasks[FISHING_INPUT_CAST]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        if (g_SpawnedActors[6].area_slot == 0) {
            if (g_SpawnedActors[6].header.mode == 8) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                g_SpawnedActors[6].header.mode = 0xB;
            } else if (g_SpawnedActors[6].header.mode == 0xE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                g_SpawnedActors[6].header.mode = 0xF;
            }
        } else if (g_SpawnedActors[6].area_slot == 1) {
            if (g_SpawnedActors[6].header.mode == 3 || g_SpawnedActors[6].header.mode == 4) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                g_SpawnedActors[6].header.mode = 5;
            } else if (g_SpawnedActors[6].header.mode == 0xE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                g_SpawnedActors[6].header.mode = 0xF;
            }
        } else {
            if (g_SpawnedActors[6].header.mode == 3 || g_SpawnedActors[6].header.mode == 4) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                g_SpawnedActors[6].header.mode = 5;
            } else if (g_SpawnedActors[6].header.mode == 8) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                g_SpawnedActors[6].header.mode = 0xB;
            }
        }
        SELF(Actor)->vars[0]++;
    }
    if (SELF(Actor)->vars[0] == 2) {
        switch (g_SpawnedActors[6].area_slot & 3) {
            case 0:
                UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_EQUIP_ROD_LURE));
                break;
            case 1:
                UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MSG_DATA_TITLE));
                break;
            case 2:
                UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_HOW_TO_FISH));
                break;
        }
        UI_CursorDraw((g_SpawnedActors[6].area_slot * 48) + 88, 46U, 0);
    }
}

/* Dispatches through the AREA030 state handler table selected by
 * slot 6's state index byte. */
/* func_801DCC74 */
MATCH void Fishing_MenuTabUpdate(void) {
    g_FishingMenuTabHandlers[g_SpawnedActors[6].area_slot]();
}

/* Reads the byte at offset 0x04 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingMenuEquipStepHandlers dispatch table. */

/* Fishing_MenuEquipRun */
/* Fishing_MenuEquipRun */
/* func_801DCCB0 */
MATCH void Fishing_MenuEquipRun(void) {
    Callback handler = g_FishingMenuEquipStepHandlers[SELF(Actor)->vars[1]];
    handler();
}

/* On the two gate states, clamps the shared selection byte and
 * repositions the cursor, then queues the panel icon selected by the low bit. */
/* func_801DCCF4 */
MATCH void Fishing_MenuEquipCategory(void) {
    FishingState* record;
    s32           row;

    if ((u8)(g_SpawnedActors[6].header.mode - 3) < 2) {
        row                           = g_SpawnedActors[6].owner_slot & 0x7F;
        g_SpawnedActors[6].owner_slot = row;
        UI_CursorDraw(28, ((row << 4) + 88), 0);

        record          = SELF(FishingState);
        record->flag_04 = (record->flag_04 + 1);
    }

    if ((g_SpawnedActors[6].owner_slot & 0x1) == 0) {
        UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_EQUIP_ROD));
    } else {
        UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_EQUIP_LURE));
    }
}

/* Reacts to the pad repeat decode: closes or reopens the panel,
 * advances the panel cursor through the scratchpad work record, and redraws the
 * two panel lines with the selected record word and fishing-rod/lure id. */
/* func_801DCDB8 */
MATCH void Fishing_MenuEquipList(void) {
    u16* pad_state;
    u16  pad;
    s32  input;
    u16  value;

    pad_state = &g_PadStates[0].pressed;
    input     = INPUT_REPEATED(*pad_state, (PADLup | PADLdown));
    pad       = *pad_state;

    if (pad & g_InputMasks[FISHING_INPUT_CANCEL]) {
        u8* owner;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        owner                             = &g_SpawnedActors[6].owner_slot;
        g_SpawnedActors[6].script_section = 0xFFFF;
        *owner |= 0x80;
        SELF(FishingState)->sub_index -= 1;
        SELF(FishingState)->flag_04 = 0;
        return;
    }
    if (pad & g_InputMasks[FISHING_INPUT_CAST]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_SpawnedActors[6].owner_slot |= 2;
        SELF(FishingState)->flag_04 += 1;
    } else if (input & (PADLup | PADLdown)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_SpawnedActors[6].owner_slot ^= 1;
        g_SpawnedActors[6].header.mode ^= 7;
        SELF(FishingState)->flag_04 -= 1;
    }

    if (!(g_SpawnedActors[6].owner_slot & 0x1)) {
        UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_EQUIP_ROD));
    } else {
        UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_EQUIP_LURE));
    }

    if (!(g_SpawnedActors[6].owner_slot & 0x80)) {
        if (!(g_SpawnedActors[6].owner_slot & 0x1)) {
            value = g_SaveData.fishing_equipment.rod_id;
            value = (value != 0) ? value + 4 : 0xFFFF;
        } else {
            value = g_SaveData.fishing_equipment.lure_id;
            value = (value != 0) ? value + 4 : 0xFFFF;
        }
        g_SpawnedActors[6].script_section = value;
    }
    UI_CursorDraw(28, (g_SpawnedActors[6].owner_slot & 0x1) * 16 + 88, 0);
}

/* One accessory slot of the slot list: the accessory id the row holds. */
#define FISHING_ACCESSORY_SLOT(slot) (g_SaveData.inventory_ids[ITEM_CATEGORY_ACCESSORY][(slot)])

/* The rod and lure equip panels: the pad repeat walks the cursor row, the page
 * keys step the lure page, and the pick button swaps the selected accessory with
 * the equipped one through the item tables. */
/* func_801DCFD0 */
MATCH void Fishing_MenuEquipConfirm(void) {
    u16* pad_state;
    s32  input;
    s32  item;
    s32  count;
    s32  i;
    u16  old;
    u8   saved;

    pad_state = &g_PadStates[0].pressed;
    input     = INPUT_REPEATED(*pad_state, (PADLup | PADLdown));

    if (*pad_state & g_InputMasks[FISHING_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_SpawnedActors[6].owner_slot &= ~2;
        SELF(FishingState)->flag_04 -= 1;
        return;
    }

    if (!(g_SpawnedActors[6].owner_slot & 1)) {
        UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_PICK_ROD));
        if (*pad_state & g_InputMasks[FISHING_INPUT_CAST]) {
            item = FISHING_ACCESSORY_SLOT(COORD_INT(g_SpawnedActors[6].pos.x));
            if (g_Accessories[(u8)item].type == ITEM_TYPE_FISHING_ROD) {
                saved = item;
                Item_Remove(ITEM_CATEGORY_ACCESSORY, item, 1, 0);
                if (g_SaveData.fishing_equipment.rod_id != 0) {
                    Item_Add(ITEM_CATEGORY_ACCESSORY, g_SaveData.fishing_equipment.rod_id, 1, 0);
                }
                g_SaveData.fishing_equipment.rod_id = saved;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_SpawnedActors[6].owner_slot &= ~2;
            SELF(FishingState)->flag_04 -= 1;
            return;
        }
        if (input & PADLup) {
            if (g_SpawnedActors[6].vx != 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                g_SpawnedActors[6].vx -= 1;
            }
        } else if (input & PADLdown) {
            if (g_SpawnedActors[6].vx < g_SpawnedActors[6].counter_18 - 1) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                g_SpawnedActors[6].vx += 1;
            }
        }
        item = FISHING_ACCESSORY_SLOT(COORD_INT(g_SpawnedActors[6].pos.x));
        if (g_Accessories[(u8)item].type == ITEM_TYPE_FISHING_ROD) {
            g_SpawnedActors[6].script_section = item + 4;
        } else {
            g_SpawnedActors[6].script_section = 0xFFFF;
        }
        UI_CursorDraw(168, (u16)(g_SpawnedActors[6].vx * FISHING_ACCESSORY_ROW_HEIGHT + 90), 0);
        return;
    }

    UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_PICK_LURE));
    if (g_SpawnedActors[6].counter == 0) {
        if (*pad_state & g_InputMasks[FISHING_INPUT_CAST]) {
            item = FISHING_ACCESSORY_SLOT(COORD_INT(g_SpawnedActors[6].pos.y));
            if (g_Accessories[(u8)item].type == ITEM_TYPE_FISHING_LURE) {
                if (g_SaveData.fishing_equipment.lure_id != (u8)item) {
                    saved = item;
                    Item_Remove(ITEM_CATEGORY_ACCESSORY, item, 1, 0);
                    if (g_SaveData.fishing_equipment.lure_id != 0) {
                        Item_Add(ITEM_CATEGORY_ACCESSORY, g_SaveData.fishing_equipment.lure_id, 1, 0);
                    }
                    g_SaveData.fishing_equipment.lure_id    = saved;
                    g_SaveData.fishing_equipment.lure_count = 1;
                    for (i = 0, count = 0; i < FISHING_ACCESSORY_SLOT_COUNT; i++) {
                        if (g_Accessories[FISHING_ACCESSORY_SLOT(i)].type == ITEM_TYPE_FISHING_LURE) {
                            count++;
                        }
                    }
                    if (g_SpawnedActors[6].counter_1C >= count) {
                        if (COORD_FRAC(g_SpawnedActors[6].pos.y) != 0 &&
                            count - 9 < COORD_FRAC(g_SpawnedActors[6].pos.y)) {
                            COORD_FRAC(g_SpawnedActors[6].pos.y) -= 1;
                        }
                    }
                }
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_SpawnedActors[6].owner_slot &= ~2;
            SELF(FishingState)->flag_04 -= 1;
            return;
        }
        if (input & PADLup) {
            if (g_SpawnedActors[6].selection == 0) {
                if (COORD_FRAC(g_SpawnedActors[6].pos.y) != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                    g_SpawnedActors[6].direction = 4;
                    g_SpawnedActors[6].counter   = 3;
                    COORD_FRAC(g_SpawnedActors[6].pos.y) -= 1;
                }
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                g_SpawnedActors[6].selection -= 1;
            }
        } else if (input & PADLdown) {
            if (g_SpawnedActors[6].selection == 8) {
                if (COORD_FRAC(g_SpawnedActors[6].pos.y) + 8 < g_SpawnedActors[6].counter_1C) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                    g_SpawnedActors[6].direction = 0;
                    g_SpawnedActors[6].counter   = 3;
                    COORD_FRAC(g_SpawnedActors[6].pos.y) += 1;
                }
            } else if (g_SpawnedActors[6].selection < g_SpawnedActors[6].counter_1C) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                g_SpawnedActors[6].selection += 1;
            }
        } else if (*pad_state & PADL1) {
            old                                  = COORD_FRAC(g_SpawnedActors[6].pos.y);
            COORD_FRAC(g_SpawnedActors[6].pos.y) = old - 9;
            if ((s16)COORD_FRAC(g_SpawnedActors[6].pos.y) >= 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
            } else {
                COORD_FRAC(g_SpawnedActors[6].pos.y) = 0;
                if (old != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                } else if (g_SpawnedActors[6].selection != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                    g_SpawnedActors[6].selection = 0;
                }
            }
        } else if (*pad_state & PADR1) {
            if (g_SpawnedActors[6].counter_1C >= 9) {
                old                                  = COORD_FRAC(g_SpawnedActors[6].pos.y);
                COORD_FRAC(g_SpawnedActors[6].pos.y) = old + 9;
                if (COORD_FRAC(g_SpawnedActors[6].pos.y) + 8 < g_SpawnedActors[6].counter_1C) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                } else {
                    COORD_FRAC(g_SpawnedActors[6].pos.y) = g_SpawnedActors[6].counter_1C - 8;
                    if (COORD_FRAC(g_SpawnedActors[6].pos.y) == old) {
                        if (g_SpawnedActors[6].selection < 8) {
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                            g_SpawnedActors[6].selection = 8;
                        }
                    } else {
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                    }
                }
            } else if (g_SpawnedActors[6].selection < g_SpawnedActors[6].counter_1C) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
                g_SpawnedActors[6].selection = g_SpawnedActors[6].counter_1C;
            }
        }
    }

    item = FISHING_ACCESSORY_SLOT(COORD_INT(g_SpawnedActors[6].pos.y));
    if (g_Accessories[(u8)item].type == ITEM_TYPE_FISHING_LURE) {
        g_SpawnedActors[6].script_section = item + 4;
    } else {
        g_SpawnedActors[6].script_section = 0xFFFF;
    }
    UI_CursorDraw(168, (u16)(g_SpawnedActors[6].selection * FISHING_ACCESSORY_ROW_HEIGHT + 90), 0);
}

/* Draws the AREA030 prompt row, then steps the panel cursor from the
 * pad pair: right/left wrap the entry index and move the caret, confirm queues
 * the accept cue and steps the panel state back. */
/* func_801DD664 */
MATCH void Fishing_MenuRecordPage(void) {
    u8* panel;
    u16 index;

    UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MSG_DATA_PAGE_HINT));

    panel = &g_SpawnedActors[6].header.mode;
    if (*panel != 8) {
        return;
    }

    if ((g_PadStates[0].pressed & PADLright) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        index                                = g_SpawnedActors[6].pos.z.part.integer + 1;
        COORD_FRAC(g_SpawnedActors[6].pos.z) = index;
        if ((index & HALF_MASK) >= 0x17) {
            COORD_FRAC(g_SpawnedActors[6].pos.z) = 0;
        }
        g_SpawnedActors[6].direction = 0;
        *panel                       = (*panel + 1);
        return;
    }

    if ((g_PadStates[0].pressed & PADLleft) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        index                                = g_SpawnedActors[6].pos.z.part.integer - 1;
        COORD_FRAC(g_SpawnedActors[6].pos.z) = index;
        if ((s16)index < 0) {
            COORD_FRAC(g_SpawnedActors[6].pos.z) = 0x16;
        }
        g_SpawnedActors[6].direction = 1;
        *panel                       = (*panel + 1);
        return;
    }

    if ((g_PadStates[0].pressed & g_InputMasks[FISHING_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SELF(FishingState)->flag_04   = 0;
        SELF(FishingState)->sub_index = (SELF(FishingState)->sub_index - 1);
    }
}

/* Draws the AREA030 panel row, then moves the panel state when the
 * prompt page and frame state allow it: the accept cue steps the caret back,
 * right/left step the selected index with wraparound. */
/* func_801DD7CC */
MATCH void Fishing_MenuHowToPage(void) {
    UI_TextDraw(29, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_HOW_TO_PAGE_HINT));
    if ((g_SpawnedActors[6].header.mode == 0xE) && (g_SpawnedActors[6].direction == 0)) {
        if (g_PadStates[0].pressed & g_InputMasks[FISHING_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            SELF(FishingState)->flag_04   = 0;
            SELF(FishingState)->sub_index = (SELF(FishingState)->sub_index - 1);
            return;
        }
        if (g_PadStates[0].pressed & PADLdown) {
            g_SpawnedActors[6].direction         = 0xFF;
            COORD_FRAC(g_SpawnedActors[6].pos.z) = COORD_FRAC(g_SpawnedActors[6].pos.z) + 1;
            if ((COORD_FRAC(g_SpawnedActors[6].pos.z) & HALF_MASK) >= 6U) {
                COORD_FRAC(g_SpawnedActors[6].pos.z) = 0;
            }
        } else if (g_PadStates[0].pressed & PADLup) {
            g_SpawnedActors[6].direction         = 1;
            COORD_FRAC(g_SpawnedActors[6].pos.z) = COORD_FRAC(g_SpawnedActors[6].pos.z) - 1;
            if ((s16)COORD_FRAC(g_SpawnedActors[6].pos.z) < 0) {
                COORD_FRAC(g_SpawnedActors[6].pos.z) = 5;
            }
        }
    }
}

/* When slot 6's mode is clear, increments slot 1's mode,
 * writes 1 to byte 0x02 and 0 to byte 0x03 of the scratchpad work object. */
/* func_801DD90C */
MATCH void Fishing_MenuClose(void) {
    if (g_SpawnedActors[6].header.mode == 0) {
        g_SpawnedActors[1].header.mode += 1;
        SELF(FishingState)->mode_index = FISHING_SCENE_READY;
        SELF(FishingState)->sub_index  = 0;
    }
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingSurveyHandlers dispatch table. */
/* Fishing_SurveyRun */
/* Fishing_SurveyRun */
/* func_801DD95C */
MATCH void Fishing_SurveyRun(void) {
    Callback handler;

    handler = g_FishingSurveyHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* Draw the fishing depth gauge. */
/* func_801DD9A0 */
MATCH void Fishing_SurveyPond(void) {
    SVECTOR  pos;
    s16      sxy[FISHING_SURVEY_COORD_COUNT];
    s32      depth;
    s32      flag;
    s32*     flag_out;
    s32*     depth_out;
    s32*     sxy_out;
    s32      y;
    s32      line_offset;
    s32      i;
    s32      gray;
    LINE_F2* line;

    if (g_AreaCameraMoving == 0) {
        if (((PADRup & g_PadStates[0].held) || (g_AreaScrollTargetCoordY.fixed == TO_COORD(21))) &&
            (g_SpawnedActors[3].header.mode == 0)) {
            g_AreaCameraSpeed              = 0x40;
            g_AreaScrollTargetCoordY.fixed = TO_COORD(60);
            SELF(FishingState)->sub_index  = 1;
        } else {
            g_AreaCameraSpeed = 0x20;
            g_AreaScrollTargetCoordY.fixed -= COORD_HALF;
        }
    }
    i = 1;
    if (0x4 & g_FrameCount) {
        sxy_out     = (s32*)sxy;
        depth_out   = &depth;
        flag_out    = &flag;
        gray        = 0x80;
        line_offset = TO_COORD(10);
        do {
            line = GFX_CURSOR(LINE_F2);
            i += 1;
            SetLineF2(line);
            pos.vx = -0x4000;
            y      = ((TO_COORD(62) - line_offset) >> 9) - AREA_CELL_ORIGIN;
            pos.vy = y;
            pos.vz = 0;
            RotTransPers(&pos, sxy_out, depth_out, flag_out);
            setXY0(line, sxy[0], sxy[1]);
            setVector(&pos, -0x3100, y, 0);
            RotTransPers(&pos, sxy_out, depth_out, flag_out);
            line->x1 = sxy[0];
            line->y1 = sxy[1];
            setRGB0(line, gray, gray, gray);
            GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_F2));
            line_offset += TO_COORD(10);
        } while (i < 6);
    }
}

/* When flag `g_AreaCameraMoving` is clear, increments counter `g_SpawnedActors[1].header.mode`
 * and arms the scratchpad work object: byte 0x02 = 1, byte 0x03 = 0. */
/* func_801DDB74 */
MATCH void Fishing_ResumeWhenCameraStops(void) {
    u8* counter;

    if (g_AreaCameraMoving == 0) {
        counter = &g_SpawnedActors[1].header.mode;
        *counter += 1;
        SELF(FishingState)->mode_index = FISHING_SCENE_READY;
        SELF(FishingState)->sub_index  = 0;
    }
}

/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingExitStepHandlers dispatch table. */
/* Fishing_RunExitStep */
/* Fishing_RunExitStep */
/* func_801DDBC8 */
MATCH void Fishing_RunExitStep(void) {
    Callback handler;

    handler = g_FishingExitStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* When flag `g_SpawnedActors[3].header.mode` is clear, calls `UI_ModeSet` with 0 and
 * increments byte 0x03 of the scratchpad work object. */
/* func_801DDC0C */
MATCH void Fishing_StartFadeOut(void) {
    if (g_SpawnedActors[3].header.mode == 0) {
        UI_ModeSet(UI_MODE_FADE_OUT);
        SELF(Actor)->vars[0] += 1;
    }
}

/* When the state halfword is clear, clears the four companion
 * overlay flags and the mode byte, arms the state halfword with 3, then
 * advances byte 0x03 of the scratchpad work object. */
/* func_801DDC54 */
MATCH void Fishing_ExitToEntry(void) {
    FishingState* spad;

    if (WINDOW_EFFECT_IDLE()) {
        spad                = SELF(FishingState);
        s_ShopMode          = 0;
        g_FishingShopStep   = 0;
        D_800F724E          = 0;
        D_800F724F          = 0;
        g_AreaDrawFlags     = 0;
        g_GameEntrySubstate = 3;
        spad->sub_index     = (spad->sub_index + 1u);
    }
}

/* Dispatches local-mode 1 update, writes 31 to the AREA030
 * flag at `0x8014832E`, then increments byte `3` of the buffer referenced by
 * the scratch-pad pointer cell at `0x1F800044`. */
/* func_801DDCB8 */
MATCH void Fishing_FadeInScene(void) {
    UI_ModeSet(UI_MODE_FADE_IN);
    g_AreaDrawFlags      = AREA_DRAW_SORTED_RECORDS | 0x2 | AREA_DRAW_CELL_LAYERS | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                           AREA_DRAW_APPEND_AREA_PRIMITIVES;
    SELF(Actor)->vars[0] = (SELF(Actor)->vars[0] + 1u);
}

/* When halfword `g_UIWindowEffectBusy` is clear, increments byte `g_SpawnedActors[1].header.mode`
 * and arms the scratchpad work object: byte 0x02 = 1, byte 0x03 = 0. */
/* func_801DDCF8 */
MATCH void Fishing_ResumeWhenWindowIdle(void) {
    u8* counter;

    if (WINDOW_EFFECT_IDLE()) {
        counter = &g_SpawnedActors[1].header.mode;
        *counter += 1;
        SELF(FishingState)->mode_index = FISHING_SCENE_READY;
        SELF(FishingState)->sub_index  = 0;
    }
}

/* Queues a mode-specific cue when the current local mode changed. */
/* func_801DDD4C */
MATCH static void Fishing_ReelPlaySE(void) {
    if (g_FishingReelState != g_FishingReelPrevState) {
        switch (g_FishingReelState) {
            case FISHING_REEL_IDLE:
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                break;
            case FISHING_REEL_SLOW:
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                break;
            case FISHING_REEL_FAST:
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                break;
        }
    }
}

/* Starts the AREA030 leave transition: selects the destination
 * palette, sets the state bytes, advances the sub-state and the scratchpad step
 * byte, then runs the shared world update. */
/* func_801DDDBC */
MATCH void Fishing_FailStart(void) {
    Script_Request(9);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    g_SpawnedActors[3].header.mode = 7;
    g_SpawnedActors[4].area_slot   = 3;
    g_SpawnedActors[4].header.mode += 1;
    SELF(FishingState)->sub_index += 1;
    Script_AnimStepLoop();
}

/* Points the two character record cursors at the selected table rows
 * (20-byte and 10-byte strides) when their selector bytes are set. */
/* func_801DDE2C */
MATCH static void Fishing_SelectGear(void) {
    if (g_SaveData.fishing_equipment.lure_id != 0) {
        g_FishingLureRow = &g_FishingLures[g_SaveData.fishing_equipment.lure_id - ACCESSORY_WORM];
    }
    if (g_SaveData.fishing_equipment.rod_id != 0) {
        g_FishingRodRow = &g_FishingRods[g_SaveData.fishing_equipment.rod_id - ACCESSORY_WOODEN_ROD];
    }
}

/* INFERRED: D_8014412A and D_8014412B are spimdisasm-inferred labels for the
 * bytes stored at 0x8014412A and 0x8014412B, seen only as sb targets here;
 * promote once a second accessor or a map entry confirms the width and role. */

/* Latches the request byte, and when the area state byte holds 4,
 * 6, or 0, flags the transition byte and advances the state byte by one. */
/* func_801DDE94 */
MATCH void Fishing_BannerRequest(s8 request) {
    u8* counter;
    u8  state;
    s8  saved;

    saved = request;
    state = g_SpawnedActors[3].header.mode;
    if ((state == 4) || (state == 6) || (state == 0)) {
        counter                       = &g_SpawnedActors[3].header.mode;
        g_SpawnedActors[3].owner_slot = 1;
        *counter += 1;
    }
    g_SpawnedActors[3].area_slot = saved;
}

#define WORLD00_FISHING_DRAW_ENABLE g_ScratchPad.cells.bytes[0]

/* Holds the AREA030 fade flag: a pad-1 input bit forces the flag on
 * and refills the fade counter, otherwise a pad-2 bit drains the counter and
 * keeps the flag on until it reaches zero. */
/* func_801DDEEC */
MATCH static void Fishing_UpdateDownFlash(void) {
    FishingState* record;

    if (g_PadStates[0].pressed & PADLdown) {
        record                      = SELF(FishingState);
        WORLD00_FISHING_DRAW_ENABLE = 1;
        record->step_index          = 8;
    } else if (g_PadStates[0].held & PADLdown) {
        record = SELF(FishingState);
        if (record->step_index != 0) {
            record->step_index -= 1;
            WORLD00_FISHING_DRAW_ENABLE = 1;
        } else {
            WORLD00_FISHING_DRAW_ENABLE = 0;
        }
    } else {
        WORLD00_FISHING_DRAW_ENABLE = 0;
    }
}

/* Returns 1 and arms the scratchpad work object (byte 0x02 = 8,
 * byte 0x03 = 0) after entering local mode 2 when mask `request` intersects the
 * state halfword `g_PadStates[0].pressed`; returns 0 otherwise. */
/* func_801DDF7C */
MATCH static s32 Fishing_EndOnButton(u16 request) {
    if ((g_PadStates[0].pressed & request) != 0) {
        UI_ModeSet(UI_MODE_FAST_FADE_OUT);
        SELF(FishingState)->mode_index = FISHING_SCENE_RESET;
        SELF(FishingState)->sub_index  = 0;
        return 1;
    }
    return 0;
}

/* Snapshots flag byte `g_FishingTechPressed` into `g_FishingTechPrevPressed`, then sets
 * `g_FishingTechPressed` from mask 0xE040 on halfword `g_PadStates[0].pressed`: 1 when any masked
 * bit is set, 0 otherwise. */
/* func_801DDFD4 */
MATCH static void Fishing_UpdateButtonFlag(void) {
    g_FishingTechPrevPressed = g_FishingTechPressed;
    if ((g_PadStates[0].pressed & (PADRdown | PADLright | PADLdown | PADLleft)) != 0) {
        g_FishingTechPressed = 1;
    } else {
        g_FishingTechPressed = 0;
    }
}

/* Advances the four AREA030 label slots for one frame.  Each slot
 * reloads its row byte and the masked byte its row selects in the slot table;
 * a live row first decrements its dwell counter, then a per-slot mode is chosen
 * from the refresh flag and that counter.  A retiring slot folds its signed
 * growth byte plus the character's height into the shared bar value once the
 * sum reaches the bar limit (also refreshing the bar's clear value), a growing
 * slot advances its row byte and reloads a 12-frame dwell, and any other slot
 * clears both of its bytes.
 *
 * Row bytes and dwell counters live in the byte planes at 0x801E31E0 and
 * 0x801E31E4 (four slots each, one byte per slot); the slot table at 0x801E28F4
 * has 8-byte entries whose leading word points at the row's byte string, and
 * the signed growth byte shared with that stride lives at 0x801E28F8. */
/* func_801DE018 */
MATCH static void Fishing_StepLabelSlots(void) {
    s32 i;
    s32 mode;
    u8  v;
    u8  m;
    s8  grow;
    s8  limit;
    s8  span;

    Fishing_UpdateButtonFlag();
    for (i = 0; i < 4; i++) {
        v    = g_FishingTechSteps[i];
        m    = g_FishingTechPatterns[i].frames[v] & 0x7F;
        mode = 0;
        if (v != 0) {
            g_FishingTechTimers[i] = (g_FishingTechTimers[i] - 1);
        }
        if (g_FishingTechPressed == 1) {
            if (g_FishingTechSteps[i] != 0) {
                if (g_FishingTechTimers[i] < 4) {
                    mode = (m == 1) ? 1 : 2;
                } else {
                    mode = 2;
                }
            } else {
                mode = 1;
            }
        } else if (g_FishingTechPressed == 0 && g_FishingTechTimers[i] == 0) {
            mode = 2;
            if (m == 0) {
                mode = 1;
            }
        }
        if (mode == 1) {
            v = g_FishingTechSteps[i];
            if ((g_FishingTechPatterns[i].frames[v] & 0x80) != 0) {
                grow  = g_FishingTechPatterns[i].growth;
                limit = g_SpawnedActors[0].owner_slot;
                span  = g_FishingLureRow->depth_level;
                if (grow + span >= limit) {
                    g_SpawnedActors[0].owner_slot = (grow + span);
                    g_SpawnedActors[0].counter    = g_FishingLureRow->step_index;
                }
                g_FishingTechSteps[i]  = 0;
                g_FishingTechTimers[i] = 0;
            } else {
                g_FishingTechSteps[i]  = (v + 1);
                g_FishingTechTimers[i] = 0xC;
            }
        } else if (mode == 2) {
            g_FishingTechTimers[i] = 0;
            g_FishingTechSteps[i]  = 0;
        }
    }
}

/* The spawn count table for each pond. */
#define COUNT_TABLE           ((u8*)g_FishingSpawnCounts)

/* The spawn column count, the type row stride and the state row stride. */
#define FISHING_SPAWN_COLUMNS 0x17
#define FISHING_TYPE_STRIDE   0x24

/* Fields of the row published through g_CurrentActor. */
#define ROW_ROLL              FISHING_ROW->roll_90
#define ROW_VALUE             FISHING_ROW->ext.fishing.stamina_max
#define ROW_VALUE2            FISHING_ROW->ext.fishing.stamina

/* Spawns the area-030 state rows for the active spawn columns, rolling and clamping each row's hit value into
 * the type table words. */
/* func_801DE1C0 */
MATCH void Fishing_SpawnFish(void) {
    s32 column;
    s32 row_index;
    s32 count;
    s32 row_offset;
    s32 walk;
    s32 offset;
    /* FAKE: these pins keep the retry and clamp operands in the retail registers. */
    FAKE_REG(u32, roll, "a1");
    u32 masked;
    FAKE_REG(u32, value, "v1");
    FAKE_REG(u32, next, "v0");
    u32    half;
    Actor* fish;
    Actor* row;
    Actor* task;
    u8     limit;
    u8     type;
    u8*    table;

    column    = 0;
    row_index = 0;
    for (; column < FISHING_SPAWN_COLUMNS; column++) {
        table = COUNT_TABLE;
        count = (table + g_GameEntryFacing * FISHING_SPAWN_COLUMNS)[column];
        while (count > 0) {
            SELF_SET(&g_Actors[row_index]);
            g_CurrentActor            = &g_Actors[row_index];
            FISHING_ROW->header.flags = 0x21;
            SELF(Actor)->vars[2]      = row_index;
            SELF(Actor)->vars[3]      = column;
            FISHING_ROW->roll_90      = RANDOM_MASK(BYTE_MASK);
            fish                      = FISHING_ROW;
            task                      = SELF(Actor);
        retry:
            roll   = fish->roll_90;
            offset = task->vars[3] * FISHING_TYPE_STRIDE;
            limit  = g_FishingSpeciesCatchLimits[offset];
            masked = roll & 0xFFFF;
            if (limit < masked) {
                next          = roll - (limit >> 1);
                fish->roll_90 = next;
                goto retry;
            }
            half = limit >> 1;
            FAKE_ORDER_FENCE(); /* FAKE: preserves the retail register allocation. */
            value = roll;
            if (masked < half) {
                value = half;
            }
            fish->roll_90 = value;
            FAKE_ORDER_FENCE(); /* FAKE: keep the clamp store before the row and task loads. */
            row = FISHING_ROW;
            /* FAKE: assigning the type offset to walk preserves the 0x30-byte frame. */
            ROW_VALUE =
                g_FishingSpeciesStamina[SELF(Actor)->vars[3] * FISHING_TYPE_STRIDE] *
                (row->roll_90 * 10 / g_FishingSpeciesCatchLimits[walk = SELF(Actor)->vars[3] * FISHING_TYPE_STRIDE]) /
                10;
            ROW_VALUE2 = ROW_VALUE;
            type       = SELF(Actor)->vars[3];
            if (type != 0x15 && ROW_ROLL == g_FishingSpeciesCatchLimits[type * FISHING_TYPE_STRIDE]) {
                table = &g_FishingSpeciesCatchLimits[type * FISHING_TYPE_STRIDE];
                limit = *table;
                for (walk = 0; walk <= (u8)(limit / 10); walk++) {
                    if (!RANDOM_MASK(1)) {
                        break;
                    }
                    ROW_ROLL++;
                }
            }
            SELF(Actor)->header.mode = 0;
            ACTOR_CLEAR_STEP();
            SELF(Actor)->vars[0] = 0;
            row_index++;
            SELF(Actor)->vars[1] = 0;
            count--;
            SELF(Actor)->tint.rgb.flags = 0;
        }
    }
}

/* Walks the 30 state records (stride 0x98) at g_Actors; for every
 * live record it publishes the record pointer to the scratch work slot
 * g_Self and to g_CurrentActor, dispatches through the handler table
 * g_FishingFishStepHandlers with the record's type byte, then rebuilds the record's blend byte
 * 0x5D from flag 0x20 and the signed halfword 0x3E and copies it to 0x5E and
 * 0x5F. */
/* func_801DE4AC */
MATCH static void Fishing_UpdateFish(void) {
    PORT(const) Callback* table;
    s32                   i;
    s32                   off;
    s32                   base;

    i     = 0;
    table = g_FishingFishStepHandlers;
    base  = -0x40;
    off   = 0;
    for (; i < 30; i++, off += sizeof(Actor)) {
        FishingState* record;
        Actor*        current;

        if (g_Actors[i].header.flags == 0) {
            continue;
        }

        current = &g_Actors[i];
        SELF_SET(current);
        g_CurrentActor = current;
        table[current->header.mode]();

        record = SELF(FishingState);
        if ((record->flags & ACTOR_FLAG_SEMI_TRANSPARENT) != 0) {
            s16 value = COORD_INT(record->bounce);

            if (value > 0) {
                record->tint.r = base;
            } else if (value < -0x200) {
                record->tint.r = 0;
            } else {
                record->tint.r = base - value / 8;
            }
        } else {
            record->tint.r = 0;
        }

        SELF(FishingState)->tint.g = SELF(FishingState)->tint.r;
        SELF(FishingState)->tint.b = SELF(FishingState)->tint.r;
    }
}

/* Picks the spawn row, randomises the work record's facing and position from its cue row and the
 * play clock, then bumps the step counter. */
/* func_801DE5EC */
MATCH void Fishing_FishAppear(void) {
    s16 limit;
    s32 coord;

    Area_SceneSelectRecord(FISHING_ENTRY(SELF(FishingState)->cue_index)->scene_id);
    SELF(FishingState)->active_flags = 0;
    SELF(FishingState)->counter_48   = 2;
    SELF(FishingState)->state_29     = 5;
    SELF(FishingState)->timer        = 0;
    SELF(FishingState)->saved_index  = 0;
    FISHING_ROW->fish_row            = (u8)RANDOM_MASK(3);
    if ((u32)FISHING_ROW->fish_row < (u32)g_FishingSpeciesMinRows[SELF(FishingState)->cue_index][0]) {
        FISHING_ROW->fish_row = g_FishingSpeciesMinRows[SELF(FishingState)->cue_index][0];
    }
    FISHING_ROW->fish_row &= 3;
    coord                            = TO_COORD(20);
    SELF(FishingState)->motion.fixed = coord - (RANDOM_MASK(0xF) << 0x10);
    coord                            = TO_COORD(62);
    coord -= FISHING_ROW->fish_row * TO_COORD(12);
    coord -= RANDOM_MASK(0xF) << 0x10;
    SELF(FishingState)->y_38.pos_y        = coord;
    coord                                 = -(g_FishingSpeciesMinRows[SELF(FishingState)->cue_index][0] << 0x18);
    COORD_INT(SELF(FishingState)->bounce) = (s16)((coord >> 0x10) - (RANDOM_MASK(7) << 5));
    limit = Area_HeightSample(SELF(FishingState)->motion.fixed, SELF(FishingState)->y_38.pos_y);
    if (COORD_INT(SELF(FishingState)->bounce) == 0) {
        COORD_INT(SELF(FishingState)->bounce) = -0x20;
    } else if (COORD_INT(SELF(FishingState)->bounce) < limit) {
        COORD_INT(SELF(FishingState)->bounce) = limit;
    }
    SELF(FishingState)->counter_08   = 4;
    SELF(FishingState)->bounce_speed = 0;
    Script_Select(0);
    SELF(FishingState)->handler_index += 1;
}

/* The cue the actor plays when it enters its idle roll. */
#define FISHING_IDLE_CUE 0x16

/* Runs the area-030 actor AI: rolls the idle action, steps the animation, steers the actor toward its target
 * and fires the attack when aligned. */
/* func_801DE82C */
MATCH void Fishing_FishSwim(void) {
    FishingState* work;
    u8            roll; /* random bits; only the low seven are tested */
    s32           delta;
    s16           turn;

    if (SELF(FishingState)->timer == 0) {
        if (Fishing_LureInRange() & BYTE_MASK) {
            SELF(FishingState)->handler_index = 3;
        } else {
            roll = rand();
            if (g_FishingSplashActive == 0) {
                work = SELF(FishingState);
                if (COORD_INT(work->bounce) == 0 && !(roll & 0x3) &&
                    g_Game.members[0].header.step != FISHING_SCENE_HOOKED && work->cue_index != FISHING_IDLE_CUE) {
                    g_FishingSplashActive = 1;
                    Area_SceneSelectRecord(FISHING_ENTRY(work->cue_index)->hook_scene_id);
                    if (!(*SELF(u8) & ACTOR_FLAG_OFFSCREEN)) {
                        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
                    }
                    SELF(FishingState)->flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
                    SELF(FishingState)->state_2A   = 0;
                    SELF(FishingState)->counter_48 = 0;
                    Script_Select(0);
                    SELF(FishingState)->handler_index++;
                    return;
                }
            }
            if (roll & 0x4) {
                if (roll & 0x8) {
                    SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 + 1) & 0x7;
                } else {
                    SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 - 1) & 0x7;
                }
            }
            Fishing_FishStepHeading();
            SELF(FishingState)->state_2A = g_FishingPanelRows.heading[SELF(FishingState)->counter_08].state;
            Script_Request(g_FishingPanelRows.heading[SELF(FishingState)->counter_08].script);
            turn = Area_HeightSample(SELF(FishingState)->motion.fixed + SELF(FishingState)->pos_x * 0x10,
                                     SELF(FishingState)->y_38.pos_y + SELF(FishingState)->cursor_10 * 0x10);
            work = SELF(FishingState);
            if (COORD_INT(work->bounce) < turn) {
                work->bounce_speed = (turn - COORD_INT(work->bounce)) / 16;
            } else {
                work->bounce_speed = 0;
                if (roll & 0x10) {
                    if (roll & 0x20) {
                        if (COORD_INT(work->bounce) != 0 &&
                            -(FISHING_ENTRY(work->cue_index)->count << 8) >= COORD_INT(work->bounce) + 0x20) {
                            work->bounce_speed = 2;
                        }
                    } else {
                        delta = COORD_INT(work->bounce) - 0x20;
                        if (delta >= turn && delta >= -((FISHING_ENTRY(work->cue_index)->count + 1) << 8)) {
                            work->bounce_speed = -2;
                        }
                    }
                }
            }
            if (roll & 0x40) {
                SELF(FishingState)->pos_x        = 0;
                SELF(FishingState)->cursor_10    = 0;
                SELF(FishingState)->bounce_speed = 0;
            }
            SELF(FishingState)->timer = 16;
        }
    }
    Fishing_MoveFish();
    Script_AnimStepLoop();
}

/* Declared file-locally: this module's shared header omits the callee. */

/* When the pending flag is set, clears the anchor flag, starts the
 * scene selected by the work row, latches the cursor height and direction and
 * arms the panel step. */
/* func_801DEBC4 */
MATCH void Fishing_FishTurn(void) {
    FishingState* work;
    FishingState* panel;
    FishingState* state;

    if ((Script_AnimStepLoop() & BYTE_MASK) != 0) {
        g_FishingSplashActive = 0;
        Area_SceneSelectRecord(FISHING_ENTRY(SELF(FishingState)->cue_index)->scene_id);

        work        = SELF(FishingState);
        work->flags = (work->flags | ACTOR_FLAG_SEMI_TRANSPARENT);

        panel                          = SELF(FishingState);
        panel->state_2A                = g_FishingPanelRows.heading[panel->counter_08].state;
        SELF(FishingState)->counter_48 = 2;

        Script_Select(g_FishingPanelRows.heading[SELF(FishingState)->counter_08].script);

        state                             = SELF(FishingState);
        state->bounce_speed               = -2;
        state->pos_x                      = 0;
        state->cursor_10                  = 0;
        state->timer                      = 16;
        SELF(FishingState)->handler_index = 1;
    }
}

/* The fish's reaction to the lure: faces the spawn point, rolls the swim sway,
 * and either hooks the fish or re-rolls the lure's swim. */
/* func_801DECDC */
MATCH void Fishing_FishChase(void) {
    s16 height;
    s32 dx;
    s32 dy;
    s32 roll;
    s8  size;

    if (SELF(FishingState)->timer == 0) {
        if (!(Fishing_LureInRange() & BYTE_MASK)) {
            SELF(FishingState)->handler_index = 1;
        } else {
            roll = rand();
            dx   = g_SpawnedActors[0].pos.x.fixed - SELF(FishingState)->motion.fixed;
            dy   = g_SpawnedActors[0].pos.y.fixed - SELF(FishingState)->y_38.pos_y;
            if (dx < 0 && dy < 0) {
                SELF(FishingState)->counter_08 = 0;
            } else if (dx == 0 && dy < 0) {
                SELF(FishingState)->counter_08 = 1;
            } else if (dx > 0 && dy < 0) {
                SELF(FishingState)->counter_08 = 2;
            } else if (dx > 0 && dy == 0) {
                SELF(FishingState)->counter_08 = 3;
            } else if (dx > 0 && dy > 0) {
                SELF(FishingState)->counter_08 = 4;
            } else if (dx == 0 && dy > 0) {
                SELF(FishingState)->counter_08 = 5;
            } else if (dx < 0 && dy > 0) {
                SELF(FishingState)->counter_08 = 6;
            } else if (dx < 0 && dy == 0) {
                SELF(FishingState)->counter_08 = 7;
            }

            {
                s32 cue_offset = SELF(FishingState)->cue_index * sizeof(FishingSceneCue);
                s32 kind       = g_FishingLureRow->type_flags & FISHING_LURE_TYPE_MASK;
                u8* row        = &g_FishingSpeciesLurePrefs[0][0] + cue_offset;
                size           = g_SpawnedActors[0].owner_slot - row[kind];
            }
            size = (size < -1) ? -1 : (size < 4) ? size : 3;

            switch ((s8)(size + 1)) {
                case 0:
                    SELF(FishingState)->counter_08 ^= 4;
                    if (roll & 0x1) {
                        if (roll & 0x2) {
                            SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 + 1) & 0x7;
                        } else {
                            SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 - 1) & 0x7;
                        }
                    }
                    break;
                case 1:
                    if (roll & 0xE0) {
                        if (roll & 0x8) {
                            SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 + (roll & 0x3)) & 0x7;
                        } else {
                            SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 - (roll & 0x3)) & 0x7;
                        }
                    }
                    break;
                case 2:
                    if (!(roll & 0xC0)) {
                        if (roll & 0x8) {
                            SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 + (roll & 0x3)) & 0x7;
                        } else {
                            SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 - (roll & 0x3)) & 0x7;
                        }
                    }
                    break;
                case 3:
                    if (!(roll & 0xC0)) {
                        if (roll & 0x8) {
                            SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 + 1) & 0x7;
                        } else {
                            SELF(FishingState)->counter_08 = (SELF(FishingState)->counter_08 - 1) & 0x7;
                        }
                    }
                    break;
                case 4:
                    break;
            }

            Fishing_FishStepHeading();
            height = Area_HeightSample(SELF(FishingState)->motion.fixed + SELF(FishingState)->pos_x * 0x10,
                                       SELF(FishingState)->y_38.pos_y + SELF(FishingState)->cursor_10 * 0x10);
            if (COORD_INT(SELF(FishingState)->bounce) < height) {
                SELF(FishingState)->bounce_speed = (height - COORD_INT(SELF(FishingState)->bounce)) / 16;
            } else {
                SELF(FishingState)->bounce_speed = 0;
                if (COORD_INT(g_SpawnedActors[0].pos.z) < COORD_INT(SELF(FishingState)->bounce)) {
                    SELF(FishingState)->bounce_speed = -2;
                } else if (COORD_INT(SELF(FishingState)->bounce) < COORD_INT(g_SpawnedActors[0].pos.z)) {
                    SELF(FishingState)->bounce_speed = 2;
                }
            }

            SELF(FishingState)->state_2A = g_FishingPanelRows.heading[SELF(FishingState)->counter_08].state;
            Script_Request(g_FishingPanelRows.heading[SELF(FishingState)->counter_08].script);

            if ((Fishing_CheckAnchorSettle() & BYTE_MASK) &&
                (g_FishingSpeciesBiteChances[SELF(FishingState)->cue_index][0] > (rand() & 0xF) ||
                 (g_FishingLureRow->type_flags & FISHING_LURE_ALWAYS_CHASE))) {
                s32 cue_offset = SELF(FishingState)->cue_index * sizeof(FishingSceneCue);
                s32 kind       = g_FishingLureRow->type_flags & FISHING_LURE_TYPE_MASK;
                u8* row        = &g_FishingSpeciesLurePrefs[0][0] + cue_offset;

                if ((s8)row[kind] != 9) {
                    g_FishingHookedFish              = SELF(Actor)->vars[2];
                    g_Game.members[0].header.step    = FISHING_SCENE_HOOKED;
                    g_PartyLeaderSubStep[0]          = 0;
                    g_SpawnedActors[0].header.mode   = 5;
                    g_SpawnedActors[0].vx            = 0;
                    g_SpawnedActors[0].selection     = 0;
                    g_SpawnedActors[0].vz            = 0;
                    SELF(FishingState)->pos_x        = 0;
                    SELF(FishingState)->cursor_10    = 0;
                    SELF(FishingState)->bounce_speed = 0;
                    SELF(FishingState)->timer        = 0;
                    SELF(FishingState)->step_index   = 0;
                    SELF(FishingState)->saved_index  = 0;
                    SELF(FishingState)->handler_index++;
                    SELF(FishingState)->counter_08 = 1;
                    SELF(FishingState)->state_2A   = g_FishingPanelRows.heading[SELF(FishingState)->counter_08].state;
                    Script_Request(g_FishingPanelRows.heading[SELF(FishingState)->counter_08].script);
                    Script_AnimStepLoop();
                    return;
                }
            }

            SELF(FishingState)->timer = 16;
            if (size == 3 && (rand() & 0x3) == 0) {
                FishingState* work = SELF(FishingState);
                work->timer        = 8;
                work->pos_x        = work->pos_x << 1;
                work->cursor_10    = work->cursor_10 << 1;
                work->bounce_speed = work->bounce_speed << 1;
            }
        }
    }
    Fishing_MoveFish();
    Script_AnimStepLoop();
}

/* The hooked fish's fight: reacts to the rod's reel window, rolls the fish's
 * next jerk and walks the depth-and-direction steps that raise or lower the
 * lure against it. */
/* The fish's depth against the reel window, held to -0x30..0x30. */
static inline u8 Fishing_ClampDepth(s8 depth) {
    u8 clamped;

    if (depth >= -0x30) {
        if (depth <= 0x30) {
            clamped = depth;
        } else {
            clamped = 0x30;
        }
    } else {
        clamped = -0x30;
    }
    return clamped;
}

/* func_801DF334 */
MATCH void Fishing_FishFight(void) {
    u8            grade;
    s32           span;
    s32           value;
    s32           height;
    s32           gap;
    s32           rise;
    s32           drift;
    FishingState* work;
    s32           sway;
    s32           sway_capped;
    s32           speed;
    s32           capped;
    u8            center;
    u8            lower;
    u8            upper;
    u8*           odds;

    center = g_SpawnedActors[5].screen_y;
    span   = g_FishingRodRow->reel_cursor_size * 4;
    lower  = center - span - 0xC;
    upper  = center + span + 0xC;
    odds   = PORT_EXPR(&g_FishingPullPatterns[SELF(FishingState)->cue_index * sizeof(FishingSceneCue)],
                       Fishing_GetPullOdds(SELF(FishingState)->cue_index));
    if (SELF(FishingState)->y_38.pos_y <= 0x8000) {
        g_SpawnedActors[5].selection   = -7;
        g_SpawnedActors[0].header.mode = 0;
        g_Game.members[0].header.step  = FISHING_SCENE_LINE_BROKE;
        g_PartyLeaderSubStep[0]        = 0;
        SELF(FishingState)->handler_index += 1;
        return;
    }

    if (SELF(FishingState)->flag_04 == 3) {
        if (Script_AnimStepLoop() & BYTE_MASK) {
            Area_SceneSelectRecord(FISHING_ENTRY(SELF(FishingState)->cue_index)->scene_id);
            SELF(FishingState)->flags |= 0x20;
            SELF(FishingState)->state_2A = g_FishingPanelRows.heading[SELF(FishingState)->counter_08].state;
            Script_Select(g_FishingPanelRows.heading[SELF(FishingState)->counter_08].script);
            COORD_INT(SELF(FishingState)->bounce) = -0x20;
            SELF(FishingState)->flag_04           = 0;
            SELF(FishingState)->counter_48        = 2;
            SELF(FishingState)->cursor_10         = 0;
            g_SpawnedActors[0].header.flags &= ~ACTOR_FLAG_HIDDEN;
        }
        if (SELF(FishingState)->flags_58 >= 0x15) {
            SELF(FishingState)->step_index += SELF(FishingState)->cursor_10;
            {
                FishingState* work = SELF(FishingState);
                work->step_index   = Fishing_ClampDepth(work->step_index);
            }
        }
        return;
    }

    if (g_SpawnedActors[4].header.mode == 0) {
        if ((s8)upper < (s8)SELF(FishingState)->step_index) {
            SELF(FishingState)->saved_index += 1;
            if (SELF(FishingState)->saved_index >= g_FishingRodRow->snap_left_tension) {
                SELF(FishingState)->saved_index = 0;
                if (g_SpawnedActors[5].selection < 0 && SELF(FishingState)->cursor_10 > 0 &&
                    (Fishing_CursorDistanceFlag(upper, 1) & BYTE_MASK)) {
                    g_SpawnedActors[5].selection   = -7;
                    g_SpawnedActors[0].header.mode = 0;
                    g_Game.members[0].header.step  = FISHING_SCENE_LINE_BROKE;
                    g_PartyLeaderSubStep[0]        = 0;
                    SELF(FishingState)->handler_index += 1;
                    return;
                }
            }
        } else if ((s8)SELF(FishingState)->step_index < (s8)lower) {
            SELF(FishingState)->saved_index += 1;
            if (SELF(FishingState)->saved_index >= g_FishingRodRow->snap_right_tension) {
                SELF(FishingState)->saved_index = 0;
                if (Fishing_CursorDistanceFlag(lower, 2) & BYTE_MASK) {
                    g_Game.members[0].header.step  = FISHING_SCENE_ESCAPED;
                    g_PartyLeaderSubStep[0]        = 0;
                    g_SpawnedActors[0].header.mode = 0;
                    SELF(FishingState)->handler_index += 1;
                    return;
                }
            }
        } else {
            SELF(FishingState)->saved_index = 0;
        }
    }

    if (SELF(FishingState)->timer == 0) {
        if (FISHING_ROW->ext.fishing.stamina < (FISHING_ROW->ext.fishing.stamina_max << 16 >> 18)) {
            grade = 3;
        } else if (FISHING_ROW->ext.fishing.stamina < (FISHING_ROW->ext.fishing.stamina_max << 16 >> 17)) {
            grade = 2;
        } else if (FISHING_ROW->ext.fishing.stamina < (FISHING_ROW->ext.fishing.stamina_max << 16 >> 18) * 3) {
            grade = 1;
        } else {
            grade = 0;
        }

        if (RANDOM_MASK(0xF) < odds[grade << 2] && COORD_INT(SELF(FishingState)->bounce) >= -0x3F &&
            (s8)SELF(FishingState)->step_index > 0) {
            g_SpawnedActors[0].header.flags |= ACTOR_FLAG_HIDDEN;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
            Area_SceneSelectRecord(FISHING_ENTRY(SELF(FishingState)->cue_index)->hook_scene_id);
            SELF(FishingState)->flags &= ~0x20;
            SELF(FishingState)->state_2A          = 0;
            SELF(FishingState)->counter_48        = 0;
            COORD_INT(SELF(FishingState)->bounce) = 0;
            Script_Select(0);
            SELF(FishingState)->cursor_10 = -3;
            Fishing_FishStaminaAdd(-5);
            SELF(FishingState)->flag_04 = 3;
            return;
        }
        if (RANDOM_MASK(0xF) < (&odds[grade << 2])[1]) {
            if (FISHING_ROW->ext.fishing.stamina > (FISHING_ROW->ext.fishing.stamina_max << 16 >> 20)) {
                SELF(FishingState)->cursor_10 =
                    (rand() & (FISHING_ENTRY(SELF(FishingState)->cue_index)->size_grade & 0x7)) + 1;
                if ((s8)SELF(FishingState)->step_index < 0) {
                    SELF(FishingState)->cursor_10 += RANDOM_MASK(1);
                }
                {
                    FishingState* work = SELF(FishingState);
                    speed              = work->cursor_10;
                    capped             = (speed < 0) ? 0 : ((speed > 5) ? 5 : speed);
                    work->cursor_10    = capped;
                }
                if (g_SpawnedActors[5].selection < 0) {
                    gap = (s8)SELF(FishingState)->step_index - g_SpawnedActors[5].screen_y;
                    if (gap < -0x30) {
                        FISHING_ROW->timer_75 = FISHING_PULL_STEP_FAST;
                    } else if (gap < -0x18) {
                        FISHING_ROW->timer_75 = FISHING_PULL_STEP_MEDIUM;
                    } else {
                        FISHING_ROW->timer_75 = FISHING_PULL_STEP_SLOW;
                    }
                }
            } else {
                SELF(FishingState)->cursor_10 = 0;
                FISHING_ROW->timer_75         = 0;
            }

            if (FISHING_ENTRY(SELF(FishingState)->cue_index)->side_pull_flag != 0) {
                if RANDOM_MASK (1) {
                    if RANDOM_MASK (1) {
                        SELF(FishingState)->pos_x = 0x1000;
                    } else {
                        SELF(FishingState)->pos_x = -0x1000;
                    }
                } else {
                    SELF(FishingState)->pos_x = 0;
                }
            } else {
                SELF(FishingState)->pos_x = 0;
            }
            SELF(FishingState)->counter_08 = 1;
            SELF(FishingState)->flag_04    = 0;
        } else if (RANDOM_MASK(0xF) < odds[(grade << 2) + 2]) {
            SELF(FishingState)->pos_x     = 0;
            SELF(FishingState)->cursor_10 = 0;
            FISHING_ROW->timer_75         = 1;
            SELF(FishingState)->flag_04   = 1;
        } else if (SELF(FishingState)->step_index != 0) {
            FISHING_ROW->timer_75         = 0;
            SELF(FishingState)->cursor_10 = -1;
            SELF(FishingState)->pos_x     = 0;
            SELF(FishingState)->flag_04   = 2;
        }
        SELF(FishingState)->timer = (8 - grade) * (RANDOM_MASK(3) + 1);
    } else {
        SELF(FishingState)->timer -= 1;
        if ((s8)FISHING_ROW->timer_75 > 0) {
            if ((g_FrameCount & 0xF) == 0 && SELF(FishingState)->cursor_10 >= 0 &&
                FISHING_ROW->ext.fishing.stamina < (FISHING_ROW->ext.fishing.stamina_max << 16 >> 17)) {
                Fishing_FishStaminaAdd(FISHING_ROW->timer_75);
            }
        } else if ((g_FrameCount & 1) != 0) {
            Fishing_FishStaminaAdd(FISHING_ROW->timer_75);
        }
        SELF(FishingState)->step_index += SELF(FishingState)->cursor_10 + SELF(FishingState)->counter_1C;
    }

    {
        FishingState* work = SELF(FishingState);
        work->step_index   = Fishing_ClampDepth(work->step_index);
    }

    if (g_AreaCameraMoving == 0) {
        g_AreaCameraSpeed = 0;
    }
    if (g_SpawnedActors[5].screen_y < (s8)SELF(FishingState)->step_index && SELF(FishingState)->cursor_10 > 0) {
        SELF(FishingState)->y_38.pos_y = SELF(FishingState)->y_38.pos_y - 0x1000;
        if (COORD_INT(SELF(FishingState)->bounce) < 0) {
            COORD_INT(SELF(FishingState)->bounce) += 8;
        }
        height = SELF(FishingState)->y_38.pos_y;
        if (height > 0x150000) {
            s32* scroll_y = &g_AreaScrollTargetY;

            g_AreaCameraSpeed = 0x10;
            *scroll_y         = height;
            if (height > 0x3C0000) {
                *scroll_y = 0x3C0000;
            }
        }
        if (SELF(FishingState)->pos_x < 0) {
            if (SELF(FishingState)->motion.fixed <= 0x60000) {
                SELF(FishingState)->pos_x = -SELF(FishingState)->pos_x;
            }
        } else if (SELF(FishingState)->pos_x > 0) {
            if (SELF(FishingState)->motion.fixed > 0x13FFFF) {
                SELF(FishingState)->pos_x = -SELF(FishingState)->pos_x;
            }
        } else {
            SELF(FishingState)->pos_x = 0;
        }
        SELF(FishingState)->motion.fixed += SELF(FishingState)->pos_x;
        if (SELF(FishingState)->pos_x < -0x800) {
            SELF(FishingState)->counter_08 = 0;
        } else if (SELF(FishingState)->pos_x > 0x800) {
            SELF(FishingState)->counter_08 = 2;
        } else {
            SELF(FishingState)->counter_08 = 1;
        }
    } else if ((s8)(work = SELF(FishingState))->step_index < g_SpawnedActors[5].screen_y &&
               g_SpawnedActors[5].selection < 0) {
        rise  = 0x3E - work->y_38.slot.slot;
        drift = (0xF0000 - work->motion.fixed) >> 4;
        if (rise != 0) {
            rise        = drift / rise;
            work->pos_x = rise;
            rise        = (rise < -0x1000) ? -0x1000 : ((rise > 0x1000) ? 0x1000 : rise);
            work->pos_x = rise;
        } else {
            work->pos_x = 0;
        }
        SELF(FishingState)->motion.fixed += SELF(FishingState)->pos_x;
        if (COORD_INT(SELF(FishingState)->bounce) < 0) {
            COORD_INT(SELF(FishingState)->bounce) += 8;
        }
        value                          = SELF(FishingState)->y_38.pos_y + 0x1000;
        SELF(FishingState)->y_38.pos_y = value;
        if (value > 0x150000) {
            g_AreaScrollTargetCoordY.fixed = value;
            g_AreaCameraSpeed              = 0x10;
            if (value > 0x3C0000) {
                g_AreaScrollTargetCoordY.fixed = 0x3C0000;
            }
        }
        if (SELF(FishingState)->flag_04 == 0) {
            SELF(FishingState)->counter_08 = 1;
        } else {
            SELF(FishingState)->counter_08 = 5;
        }
    }

    SELF(FishingState)->state_2A = g_FishingPanelRows.heading[SELF(FishingState)->counter_08].state;
    Script_Request(g_FishingPanelRows.heading[SELF(FishingState)->counter_08].script);
    Script_AnimStepLoop();
}

/* Reads the byte at offset 0x02 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingCellSnapStepHandlers dispatch table. */
/* Fishing_RunCellSnapStep */
/* Fishing_RunCellSnapStep */
/* func_801DFFA8 */
MATCH void Fishing_RunCellSnapStep(void) {
    Callback handler;

    handler = g_FishingCellSnapStepHandlers[SELF(Actor)->header.step];
    handler();
}

/* Writes the scratchpad work-object fields at 0x0C and 0x10 from the
 * words at 0x34 and 0x38: each becomes (word & 0xFFFF8000) - word, i.e. the
 * negated low 15 bits, shifted right 3. Also marks byte 0x09 as 8 and bumps
 * the work-object step byte 0x02. */
/* func_801DFFEC */
MATCH void Fishing_StartCellSnap(void) {
    u32* record;
    u32  x;
    u32  y;

    record                    = SELF(u32);
    x                         = record[13];
    y                         = record[14];
    SELF(FishingState)->timer = 8;
    record[3]                 = ((x & 0xFFFF8000u) - x) >> 3;
    record[4]                 = ((y & 0xFFFF8000u) - y) >> 3;
    SELF(FishingState)->mode_index += 1;
}

/* Integrates the AREA030 work record's two velocity pairs into its
 * position words and counts down the timer byte; when the timer reaches zero it
 * snaps both positions to the sign bit, clears the velocity words and raises the
 * work state. */
/* func_801E0044 */
MATCH void Fishing_StepCellSnap(void) {
    FishingState* work;
    FishingState* checked;
    u8            timer;
    u8            state;
    /* FAKE: retail reuses v0 as the halfword accumulator. */
    FAKE_REG(u16, value, "v0");
    FishingState* ended;

    work               = SELF(FishingState);
    work->motion.fixed = work->motion.fixed + work->pos_x;
    timer              = work->timer;
    work->timer        = timer - 1;
    checked            = SELF(FishingState);
    work->y_38.pos_y   = work->y_38.pos_y + work->cursor_10;
    state              = 1;
    if (checked->timer == 0) {
        checked->handler_index = state;
        ended                  = SELF(FishingState);
        value                  = checked->motion.half.frac;
        value &= 0x8000;
        checked->motion.half.frac = value;
        checked->pos_x            = 0;
        checked->cursor_10        = 0;
        value                     = checked->y_38.slot.low.pos_low;
        value &= 0x8000;
        checked->y_38.slot.low.pos_low = value;
        ended->mode_index              = 0;
    }
    Script_AnimStepLoop();
}

/* Reads the byte at offset 0x02 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingCueStepHandlers dispatch table. */
/* Fishing_RunCueStep */
/* Fishing_RunCueStep */
/* func_801E00E0 */
MATCH void Fishing_RunCueStep(void) {
    Callback handler;

    handler = g_FishingCueStepHandlers[SELF(Actor)->header.step];
    handler();
}

/* Resets the AREA030 panel scratch state and queues the cue selected
 * by the current sub-state table entry. */
/* func_801E0124 */
MATCH void Fishing_StartCueScene(void) {
    FishingState* record;

    SELF(FishingState)->bounce.fixed = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));

    Area_SceneSelectRecord(FISHING_ENTRY(SELF(FishingState)->cue_index)->hook_scene_id);

    record        = SELF(FishingState);
    record->flags = (record->flags & ~ACTOR_FLAG_SEMI_TRANSPARENT);

    SELF(FishingState)->state_2A = 0;

    SELF(FishingState)->counter_48 = 0;
    Script_Select(0);

    record             = SELF(FishingState);
    record->mode_index = (record->mode_index + 1);
}

/* Advances the scratchpad step byte when the work object's 0x58
 * halfword equals the table entry selected by its byte 6; otherwise runs the
 * shared world update. */
/* func_801E01DC */
MATCH void Fishing_WaitCueFlags(void) {
    FishingState* record;

    record = SELF(FishingState);
    if (record->flags_58 == g_FishingCueEndFlags[record->cue_index]) {
        record->mode_index += 1;
    } else {
        Script_AnimStepLoop();
    }
}

/* Clears the scratch-record flag when the AREA030 state byte is
 * >= 10. */
/* func_801E023C */
MATCH void Fishing_CueClear(void) {
    if (g_PartyLeaderSubStep[0] >= 10u) {
        *SELF(u8) = 0u;
    }
}

/* Adds the signed delta to the halfword at work+0x8E, then clamps
 * the result into [0, work+0x8C]. */
/* func_801E026C */
MATCH static void Fishing_FishStaminaAdd(s8 delta) {
    Actor* work;
    s32    stamina;
    s16    max;
    u16    clamped;

    stamina                          = (u16)FISHING_ROW->ext.fishing.stamina + delta;
    FISHING_ROW->ext.fishing.stamina = stamina;
    work                             = FISHING_ROW;
    clamped                          = (u16)work->ext.fishing.stamina;
    if ((s16)stamina >= 0) {
        max = (s16)work->ext.fishing.stamina_max;
        if (max < (s16)stamina) {
            clamped = max;
        }
    } else {
        /* FAKE: the block steers regalloc */
        do {
            clamped = 0;
        } while (0);
    }
    work->ext.fishing.stamina = clamped;
}

/* Picks a randomised reaction tier from the distance between the
 * scratch byte at 0x0A and current_byte, scaled by the per-state threshold, and returns
 * whether the drawn nibble falls below it. */
/* func_801E02D4 */
MATCH static bool Fishing_CursorDistanceFlag(u8 current_byte, u8 target_byte) {
    u32 raw;
    u32 threshold;
    s32 diff;
    s32 distance;
    s32 masked_flag;
    s32 flag;

    raw      = (g_FishingRodRow->reel_cursor_size * 8 + 0x18) * target_byte;
    /* FAKE: retail reads the byte at +0x0A signed (lb). */
    distance = (s8)SELF(Actor)->counter - current_byte;
    distance = ABS(distance);

    diff      = distance & BYTE_MASK;
    threshold = raw & BYTE_MASK;
    if (diff < (threshold >> 2)) {
        flag = 1;
    } else if (diff < (threshold >> 1)) {
        flag = 2;
    } else if (diff < threshold) {
        flag = 4;
    } else if (diff < (s32)(threshold << 2)) {
        flag = 8;
    } else {
        flag = 0xE;
    }

    masked_flag = flag & BYTE_MASK;
    return RANDOM_MASK(0xF) < masked_flag;
}

/* While the scratchpad work-object gate byte is set, decrements it
 * and integrates the object's three velocity components into its three
 * position accumulators. */
/* func_801E0394 */
MATCH static void Fishing_MoveFish(void) {
    FishingState* work;

    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->timer = (u8)(SELF(Actor)->timer - 1u);
        work               = SELF(FishingState);
        work->motion.fixed += work->pos_x;
        work->y_38.pos_y += work->cursor_10;
        COORD_INT(work->bounce) = (u16)(COORD_INT(work->bounce) + work->bounce_speed);
    }
}

/* Reflects the work velocity off the play-field bounds. */
/* func_801E03F8 */
MATCH static void Fishing_FishStepHeading(void) {
    s32 row_offset;
    s32 base;
    s32 face_offset;
    s32 upper_limit;
    s32 lower_limit;
    s32 index;
    s32 pos_x;
    s32 pos_y;
    u8  direction;

    SELF(FishingState)->pos_x     = g_FacingOffsets[SELF(FishingState)->counter_08].x;
    SELF(FishingState)->cursor_10 = g_FacingOffsets[SELF(FishingState)->counter_08].y;
    direction                     = SELF(FishingState)->counter_08;
    if (direction == 2 || direction == 6) {
        SELF(FishingState)->pos_x     = SELF(FishingState)->pos_x * 2;
        SELF(FishingState)->cursor_10 = SELF(FishingState)->cursor_10 * 2;
    }
    pos_x = SELF(FishingState)->motion.fixed;
    if (pos_x <= TO_COORD(8)) {
        if (SELF(FishingState)->pos_x < 0) {
            SELF(FishingState)->pos_x = -SELF(FishingState)->pos_x;
        }
    } else if (pos_x > 0x13FFFF && SELF(FishingState)->pos_x > 0) {
        SELF(FishingState)->pos_x = -SELF(FishingState)->pos_x;
    }
    row_offset  = FISHING_ROW->fish_row * TO_COORD(12);
    base        = TO_COORD(62) - row_offset;
    face_offset = FISHING_ENTRY(SELF(FishingState)->cue_index)->swim_range * TO_COORD(15);
    upper_limit = base + face_offset;
    lower_limit = TO_COORD(50) - face_offset - row_offset;
    upper_limit =
        upper_limit >= TO_COORD(26) ? (upper_limit > TO_COORD(62) ? TO_COORD(62) : upper_limit) : TO_COORD(26);
    lower_limit =
        lower_limit >= TO_COORD(17) ? (lower_limit > TO_COORD(50) ? TO_COORD(50) : lower_limit) : TO_COORD(17);
    pos_y = SELF(FishingState)->y_38.pos_y;
    if (pos_y >= upper_limit) {
        if (SELF(FishingState)->cursor_10 > 0) {
            SELF(FishingState)->cursor_10 = -SELF(FishingState)->cursor_10;
        }
    } else if (pos_y <= lower_limit) {
        if (SELF(FishingState)->cursor_10 < 0) {
            SELF(FishingState)->cursor_10 = -SELF(FishingState)->cursor_10;
        }
    }
    for (index = 0; index < 8; index++) {
        lower_limit = g_FacingOffsets[index].x;
        if (ABS(lower_limit) < 0x401) {
            lower_limit = lower_limit * 2;
        }
        upper_limit = g_FacingOffsets[index].y;
        if (ABS(upper_limit) < 0x401) {
            upper_limit = upper_limit * 2;
        }
        if (SELF(FishingState)->pos_x != lower_limit || SELF(FishingState)->cursor_10 != upper_limit) {
            continue;
        }
        break;
    }
    SELF(FishingState)->counter_08 = index;
}

/* Reports whether the first AREA030 entry is available to the work
 * slot: an entry in state 4 with a blank character index and area state 3
 * returns true when the work page byte is 0x16 and the target matches the entry
 * state, otherwise probes Actor_IsInRange at the work position with the entry's
 * range byte and the entry base; a closed probe steps the work slot and
 * returns false. */
/* func_801E0680 */
MATCH static bool Fishing_LureInRange(void) {
    FishingState*  work;
    FishingTarget* target;
    u8             entry_byte;
    s32            range;

    if (g_SpawnedActors[0].header.mode == 4) {
        if (g_FishingHookedFish == GAME_NONE && g_Game.members[0].header.step == FISHING_SCENE_WAIT) {
            if (SELF(FishingState)->cue_index == 0x16 &&
                (g_FishingLureRow->type_flags & 0xF) == g_SpawnedActors[0].header.mode) {
                return true;
            }
            target     = g_FishingLureRow;
            entry_byte = g_SpawnedActors[0].owner_slot;
            /* FAKE: keeps the unk_07 byte load ahead of the scratchpad
             * pointer load (retail +0x8C before +0x90). */
            FAKE_BARRIER();
            work  = SELF(FishingState);
            range = (entry_byte - target->depth_level + 3) & BYTE_MASK;
            /* FAKE: Actor_IsInRange reads the slot through the field actor layout. */
            if (Actor_IsInRange(work->motion.fixed, work->y_38.pos_y, COORD_INT(work->bounce), range,
                                (Actor*)g_SpawnedActors) &
                BYTE_MASK) {
                return true;
            }
        }
    }
    SELF(FishingState)->handler_index = 1;
    return false;
}

/* Reports whether the area030 anchor may settle: graphics mode 4 with
 * an exhausted sprite bank, no pending flag and area state 3, then the
 * scratchpad probe record within 0x7FFF of the anchor on x and y and within
 * 0x400 on z. */
/* func_801E0770 */
MATCH static s32 Fishing_CheckAnchorSettle(void) {
    FishingState* work;
    s32           d;
    s32           dz;
    /* FAKE: retail keeps the y anchor in $a0. */
    FAKE_REG(s32, anchor, "a0");
    s32 limit;
    /* FAKE: retail holds the failure status in $v0 across the guard chain. */
    FAKE_REG(s32, result, "v0");

    result = 0;
    if (4 != g_SpawnedActors[0].header.mode) {
        return result;
    }
    if (0xFF != g_FishingHookedFish) {
        return result;
    }
    if (0 != g_SpawnedActors[4].header.mode) {
        return result;
    }
    limit = 32767;
    if (FISHING_SCENE_WAIT != g_Game.members[0].header.step) {
        return result;
    }
    work = SELF(FishingState);
    d    = -g_SpawnedActors[0].pos.x.fixed + work->motion.fixed;
    if (d < 0) {
        d = -d;
    }
    if (d > 0x7FFF) {
        return result;
    }
    d      = work->y_38.pos_y;
    anchor = g_SpawnedActors[0].pos.y.fixed;
    d      = d - anchor;
    d      = ABS(d);
    if (d > limit) {
        return result;
    }
    dz = COORD_INT(work->bounce);
    dz = dz - COORD_INT(g_SpawnedActors[0].pos.z);
    dz = ABS(dz);
    return dz < 0x400;
}

/* func_801E084C */
MATCH static void Fishing_ActorDrawScaled(void) {
    Actor* saved;
    Actor* work;
    s32    save;

    saved              = SELF(Actor);
    save               = saved->pos.z.fixed;
    saved->pos.z.fixed = 0;
    Area_AddGridActor();
    work              = SELF(Actor);
    work->pos.z.fixed = save;
    if (work->screen_depth < 0) {
        work->scale.x = (0x4650000 / (work->screen_depth - COORD_INT(work->pos.z) * 2)) & ~0xFF;
        work->scale.y = (0x4650000 / (work->screen_depth - COORD_INT(work->pos.z) * 2)) & ~0xFF;
        return;
    }
    if (work->screen_depth > 0) {
        work->scale.x = (0x4650000 / work->screen_depth) & ~0xFF;
        work->scale.y = (0x4650000 / work->screen_depth) & ~0xFF;
        return;
    }
    work->scale.x = 0;
    work->scale.y = 0;
}

/* Walks the 30 AREA030 state records and runs the per-record update for each live one,
 * publishing the active record through the scratchpad pointer cell. */
/* func_801E09B4 */
MATCH static void Fishing_DrawActors(void) {
    u8* p;
    s32 i;
    s32 offset;

    i      = 0;
    p      = (u8*)g_Actors;
    offset = 0;
    for (; i < 30; i++) {
        if (((Actor*)((u8*)g_Actors + offset))->header.flags != 0) {
            SELF_SET(p);
            Fishing_ActorDrawScaled();
        }
        p += sizeof(Actor);
        offset += sizeof(Actor);
    }
}

/* Resets the seven AREA030 object records, re-arms the object slots
 * 7..19, and sets the work-object mode byte to 2. */
/* func_801E0A30 */
MATCH static void Fishing_ActorsReset(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        g_SpawnedActors[i].header.mode = 0;
        g_SpawnedActors[i].header.step = 0;
        g_SpawnedActors[i].sub_step    = 0;
        g_SpawnedActors[i].slot_index  = 0;
    }
    for (i = 7; i < 20; i++) {
        Actor_Free(i & BYTE_MASK);
    }
    g_SpawnedActors[1].header.mode = 2;
}

/* Maps a 0xFFFF-scaled value onto the 0x24-byte stride entry selected
 * by the row byte, returning the entry's pair when the value exceeds its limit
 * and otherwise the limit pair scaled by value * 10 / limit / 10. */
/* func_801E0ABC */
MATCH static s32 Fishing_CatchScore(u8 row_index, u16 value) {
    s32 limit;
    s32 q;

    limit = FISHING_ENTRY(row_index)->catch_limit;
    if (value >= (u32)limit) {
        return g_FishingSpeciesCatchScores[row_index].catch_score;
    }
    q = (value * 10) / limit;
    return (u16)(g_FishingSpeciesCatchScores[row_index].catch_score * q / 10);
}

/* Sums the per-slot results of the slot helper for every set byte of
 * the 32-entry table and returns the 16-bit total. */
/* func_801E0B6C */
MATCH static s32 Fishing_TotalScore(void) {
    s32 i;
    s32 total;

    total = 0;
    for (i = 0; i < FISHING_RECORD_COUNT; i++) {
        if (g_SaveData.fish_best_catch[i] != 0) {
            total += Fishing_CatchScore(i, g_SaveData.fish_best_catch[i]);
        }
    }
    return total & HALF_MASK;
}

/* Runs the AREA030 per-frame update chain. */
/* func_801E0BD0 */
MATCH void Fishing_RunFrame(void) {
    Party_RunFrame();
    Fishing_UpdateFish();
    Camera_Update();
    Area_QueuePartyDraw();
    Fishing_DrawActors();
    Actor_DispatchAll();
    Area_SceneDraw();
}

/* Invokes the AREA030 companion dispatch entry. */
/* func_801E0C20 */
MATCH void Fishing_RunShopStep(void) {
    Fishing_ShopUpdate();
}

/* Runs the AREA030 event step sequence: scene update, effect
 * update, local state update, audio cue flush, and controller poll. */

/* func_801E0C40 */
MATCH void Fishing_RunSceneFrame(void) {
    Camera_Update();
    Area_QueuePartyDraw();
    Fishing_DrawActors();
    Actor_DispatchAll();
    Area_SceneDraw();
}

/* Builds the texture-page word for the selected AREA030 graphic and
 * appends its draw-mode primitive to the current ordering-table stream. */
/* func_801E0C80 */
MATCH void Fishing_SetDrawMode(s32 graphic, s32 layer) {
    s32 tpage;

    tpage = getTPage(g_FishingDrawModes[graphic & BYTE_MASK].depth, g_FishingDrawModes[graphic & BYTE_MASK].blend,
                     g_FishingDrawModes[graphic & BYTE_MASK].x, g_FishingDrawModes[graphic & BYTE_MASK].y);

    GFX_ADD_LAYER_DRAW_MODE((u8)layer, tpage);
}

/* Draws the AREA030 panel sprite selected by icon_index at the position it
 * is given, sourcing its CLUT, size and texture coordinates from the panel
 * table, and appends it to the ordering-table layer layer names. */
/* func_801E0DCC */
MATCH SPRT* Fishing_DrawSprite(s32 icon_index, s32 layer, s16 sprite_x, s16 sprite_y) {
    SPRT* sprite;

    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    PSX_SET_NEUTRAL_RGB(sprite);
    setXY0(sprite, sprite_x, sprite_y);
    sprite->clut =
        getClut(g_FishingSprites[icon_index & BYTE_MASK].clut_x, g_FishingSprites[icon_index & BYTE_MASK].clut_y);
    setWH(sprite, g_FishingSprites[icon_index & BYTE_MASK].width, g_FishingSprites[icon_index & BYTE_MASK].height);
    setUV0(sprite, g_FishingSprites[icon_index & BYTE_MASK].u, g_FishingSprites[icon_index & BYTE_MASK].v);
    GFX_AddPrim((u8)layer, sizeof(SPRT));
    return sprite;
}

/* Submits the two AREA030 panel updates at the requested vertical
 * positions after selecting graphics mode 0. */
/* func_801E0ED0 */
MATCH static void Fishing_DrawCatchBar(s16 panel_x, s16 panel_y) {
    Fishing_SetDrawMode(0, GFX_LAYER_UI);
    Fishing_DrawSprite(0, GFX_LAYER_UI, (panel_x + 8), panel_y);
    Fishing_DrawSprite(1, GFX_LAYER_UI, (panel_x + 264), panel_y);
}

/* Configures the requested AREA030 sprite and its CLUT entry after
 * selecting graphics mode 1. */
/* func_801E0F4C */
MATCH static void Fishing_DrawCatchIcon(s16 sprite_x, s16 sprite_y, u8 icon_index) {
    u16   clut;
    u32   sprite_index;
    SPRT* sprite;

    Fishing_SetDrawMode(1, GFX_LAYER_UI);
    sprite       = Fishing_DrawSprite(2, GFX_LAYER_UI, sprite_x, sprite_y);
    sprite_index = icon_index & BYTE_MASK;
    if (sprite_index != GAME_NONE) {
        /* FAKE: base-hoist retains CLUT construction register order. */
        clut = (((icon_index >> 4) + 0x1EB) << 6);
        clut |= icon_index & 0xF;
        sprite->clut = clut;
        setUV0(sprite, ((sprite_index & 0x3) << 6), ((sprite_index >> 2) * 40));
    }
}

/* Draws the item name, count and label in one column. */
/* func_801E1004 */
MATCH static void Fishing_DrawCatchRow(s32 item, s32 count, s32 column) {
    FishingAnchors anchors;
    s32            i;
    u8*            dest;
    u8*            src;

    anchors = g_FishingCatchAnchors;
    Fishing_SetDrawMode(0, GFX_LAYER_UI);
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        s32 x;
        s32 y;
        if (i == 0) {
            x = (u8)anchors.anchor[0].x;
            y = (u8)anchors.anchor[0].y - ((column & BYTE_MASK) * 20);
        } else if (i == 1) {
            x = (u8)anchors.anchor[1].x - ((column & BYTE_MASK) * 25);
            y = (u8)anchors.anchor[1].y;
        } else {
            const u8* pair = (const u8*)&anchors + (i << 1);
            x              = pair[0] + ((column & BYTE_MASK) * 25);
            y              = pair[1];
        }
        Fishing_DrawSprite((i + 3) & BYTE_MASK, GFX_LAYER_UI, x, y);
    }

    dest = g_UITextFormatBuffer;
    if ((item & BYTE_MASK) == 0x16) {
        for (i = 0; i < 12; i++) {
            *dest++ = g_FishingManilloLabel[i];
        }
    } else if ((item & BYTE_MASK) == GAME_NONE) {
        for (i = 0; i < 12; i++) {
            *dest++ = g_FishingUnknownLabel[i];
        }
    } else {
        i   = 0;
        src = (u8*)g_Items + (((item & BYTE_MASK) + ITEM_JELLYFISH) * ITEM_STRIDE);
        while (i < 12) {
            *dest = *src;
            if (*src == 0) {
                i++;
                break;
            }
            i++;
            dest++;
            src++;
        }
    }
    *dest = 0;
    UI_TextDraw(112, 69 - ((u8)column * 20), UI_TEXT_NORMAL, 15, g_UITextFormatBuffer);

    if ((item & BYTE_MASK) != GAME_NONE) {
        TEXT_Format(g_UITextFormatBuffer, g_FishingCatchRowFormat, count & BYTE_MASK);
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (g_UITextFormatBuffer[i] == ' ') {
                g_UITextFormatBuffer[i] = STRING_SPACE;
            }
        }
        UI_TextDraw(47 - ((u8)column * 25), 115, UI_TEXT_NORMAL, 3, g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_FishingCatchRowFormat,
                    Fishing_CatchScore(item & BYTE_MASK, count & BYTE_MASK) & HALF_MASK);
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (g_UITextFormatBuffer[i] == ' ') {
                g_UITextFormatBuffer[i] = STRING_SPACE;
            }
        }
        UI_TextDraw(((u8)column * 25) + 239, 115, UI_TEXT_NORMAL, 3, g_UITextFormatBuffer);
    }
}

/* Draws the roster panel and count caption. */
/* func_801E1320 */
MATCH static void Fishing_DrawRank(s16 x, s16 y) {
    FishingIcons     icons;
    FishingThreshold thresholds;
    u32              value;
    u32              index;
    FishingIcon*     record;
    s32              i;

    icons      = g_FishingRankIcons;
    thresholds = g_FishingRankThresholds;

    Fishing_SetDrawMode(3, GFX_LAYER_UI);
    Fishing_DrawSprite(6, GFX_LAYER_UI, x, y);
    Fishing_DrawSprite(7, GFX_LAYER_UI, (x + 88), y);

    value = Fishing_TotalScore();
    index = 0;
    while (1) {
        if ((value & HALF_MASK) < thresholds.thresholds[index]) {
            break;
        }
        index++;
    }

    record        = &icons.records[index];
    g_FishingRank = index;
    Fishing_DrawSprite(record->icon, GFX_LAYER_UI, (x + 29), (y + 29));
    if (record->first != 0) {
        Fishing_DrawSprite(72, GFX_LAYER_UI, (record->offset + 29 + x), (y + 33));
        if (record->second != 0) {
            Fishing_DrawSprite(72, GFX_LAYER_UI, (record->offset + x + 36), (y + 33));
        }
    }

    TEXT_Format(g_UITextFormatBuffer, g_FishingPointsFormat, value & HALF_MASK);
    for (i = 0; i < 5; i++) {
        if (g_UITextFormatBuffer[i] == ' ') {
            g_UITextFormatBuffer[i] = STRING_SPACE;
        }
    }
    UI_TextDraw((x + 69), (y + 9), UI_TEXT_NORMAL, 5, g_UITextFormatBuffer);
}

/* Draws the AREA030 icon cell at the given position and queues the
 * sprite selected by the palette index, unless the index is the null value. */
/* func_801E162C */
MATCH static void Fishing_DrawIconRow(s16 cell_x, s16 cell_y, u16 icon_index) {
    Fishing_SetDrawMode(3, GFX_LAYER_UI);
    Fishing_DrawSprite(12, GFX_LAYER_UI, cell_x, cell_y);

    if (icon_index != 65535) {
        UI_TextDraw((cell_x + 10), (cell_y + 8), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, icon_index));
    }
}

/* Configures the dim semi-transparent AREA030 tile and appends it
 * after selecting graphics mode 4. */
/* func_801E16DC */
MATCH static void Fishing_DrawDimScreen(void) {
    TILE* prim;

    Fishing_SetDrawMode(4, GFX_LAYER_EFFECT_FRONT);
    prim = GFX_CURSOR(TILE);
    SetTile(prim);
    prim->b0 = 32;
    prim->g0 = 32;
    prim->r0 = 32;
    setXY0(prim, HOOK_VIEWPORT_LEFT(), 0);
    setWH(prim, HOOK_VIEWPORT_WIDTH(), SCREEN_HEIGHT);
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE));
}

/* Draws the AREA030 shop box, its 8/11-cell rows, the two selection strips and the three record words. */
/* func_801E1758 */
MATCH static void Fishing_DrawPromptBox(s32 x, s32 y) {
    s16 sx;
    s16 sy;
    s32 i;

    sy = y;
    sx = x;
    UI_WindowDraw(sx, y + 1, 100, 56, UI_WINDOW_OPEN_TOP_LEFT, g_SaveData.window_style);
    Fishing_SetDrawMode(9, GFX_LAYER_UI);
    Fishing_DrawSprite(37, GFX_LAYER_UI, sx, sy);
    for (i = 0; i < 8; i++) {
        Fishing_DrawSprite(38, GFX_LAYER_UI, sx + 32 + i * 8, sy);
    }
    Fishing_DrawSprite(39, GFX_LAYER_UI, sx + 72, sy);
    Fishing_DrawSprite(40, GFX_LAYER_UI, sx + 96, sy);
    Fishing_DrawWindowFill(sx, sy + 24, 32, 0);
    Fishing_DrawWindowFill(sx + 96, sy + 24, 32, 1);
    Fishing_DrawSprite(48, GFX_LAYER_UI, sx, sy + 56);
    for (i = 0; i < 11; i++) {
        Fishing_DrawSprite(49, GFX_LAYER_UI, sx + 8 + i * 8, sy + 56);
    }
    Fishing_DrawSprite(50, GFX_LAYER_UI, sx + 96, sy + 56);
    UI_TextDraw(sx + 35, sy + 6, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_FISH));
    UI_TextDraw(sx + 10, sy + 25, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_RETRY));
    UI_TextDraw(sx + 10, sy + 41, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_EXIT));
}

/* Draws the AREA030 selector box. */
/* func_801E19CC */
MATCH static void Fishing_DrawCautionBox(s32 x, s32 y) {
    u16 panel_x;
    s16 sx = x;
    s16 sy = y;
    s32 i;

    panel_x = x;
    UI_WindowDraw(panel_x, ((y + 1)), 179, 66, UI_WINDOW_OPEN_TOP_LEFT, g_SaveData.window_style);
    Fishing_SetDrawMode(9, GFX_LAYER_UI);
    Fishing_DrawSprite(37, GFX_LAYER_UI, sx, sy);
    for (i = 0; i < 15; i++) {
        Fishing_DrawSprite(38, GFX_LAYER_UI, (sx + 32 + i * 8), sy);
    }
    Fishing_DrawSprite(39, GFX_LAYER_UI, (sx + 152), sy);
    Fishing_DrawSprite(40, GFX_LAYER_UI, (sx + 176), sy);
    Fishing_DrawWindowFill(sx, (sy + 24), 40, 0);
    Fishing_DrawWindowFill((sx + 176), (sy + 24), 40, 1);
    Fishing_DrawSprite(48, GFX_LAYER_UI, sx, (sy + 64));
    for (i = 0; i < 21; i++) {
        Fishing_DrawSprite(49, GFX_LAYER_UI, (sx + 8 + i * 8), (sy + 64));
    }
    Fishing_DrawSprite(50, GFX_LAYER_UI, (sx + 176), (sy + 64));
    UI_TextDraw((sx + 62), (sy + 6), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_CAUTION));
    UI_TextDraw((sx + 6), (sy + 25), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FISHING_MESSAGE_TOO_MANY_ITEMS));
}

/* Whether every fish species is held at the stack limit: counts the item slots
 * of ITEM_JELLYFISH through ITEM_MACKEREL that are full. */
/* func_801E1C10 */
MATCH static bool Fishing_FishStacksFull(void) {
    s32 fish;
    s32 count;
    s32 i;

    fish  = ITEM_JELLYFISH;
    count = 0;
    while (fish <= ITEM_MACKEREL) {
        for (i = 0; i < INV_SLOTS_PER_CATEGORY; i++) {
            if (g_SaveData.inventory_ids[ITEM_CATEGORY_ITEM][i] == fish &&
                g_SaveData.inventory_counts[ITEM_CATEGORY_ITEM][i] == ITEM_STACK_MAX) {
                count++;
            }
        }
        fish++;
    }
    return count >= FISHING_FISH_SPECIES;
}

/* When the mode byte `g_FishingNewRecord` is set and bit 0x8 of the shared
 * state word `g_FrameCount` is set, selects graphics mode 3/1 and routes the
 * marker helper `Fishing_DrawSprite` for id 0x47 at (0x1A, 0x5C). */
/* func_801E1C7C */
MATCH static void Fishing_DrawNewRecord(void) {
    if (g_FishingNewRecord == 0) {
        return;
    }
    if ((g_FrameCount & 0x8) == 0) {
        return;
    }
    Fishing_SetDrawMode(3, GFX_LAYER_UI);
    Fishing_DrawSprite(71, GFX_LAYER_UI, 26, 92);
}
