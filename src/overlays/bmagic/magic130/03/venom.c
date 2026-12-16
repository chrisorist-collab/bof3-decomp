/* magic130: one source file; the bytes show no boundary inside this image. */
#include "magic130_03.h"

#define BMAGIC_VENOM_SPRITE_STEP_COUNT 4
#define BMAGIC_VENOM_RING_STEP_COUNT   4

static PORT(const) Callback s_BMagicVenomSpriteStepHandlers[BMAGIC_VENOM_SPRITE_STEP_COUNT];
static PORT(const) Callback s_BMagicVenomRingStepHandlers[BMAGIC_VENOM_RING_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_VenomStart(void) {
    PartyMember* work;
    u32          slot;
    s32          i;
    u16*         dest;
    u16*         src;

    Battle_CenterCamera();
    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 30;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 102) & BYTE_MASK;
    work                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    for (i = 0; i < 6; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 102) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_GfxPalettePending                             = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEED4 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEF18 */
MATCH static void BMagic_VenomSpriteUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    s_BMagicVenomSpriteStepHandlers[SELF(PartyMember)->header.step]();
    if ((SELF(PartyMember)->header.flags & ACTOR_FLAG_IN_USE) && (SELF(PartyMember)->header.step != 0)) {
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EEFB4 */
MATCH static void BMagic_VenomSpriteStart(void) {
    PartyMember* work;
    PartyMember* next;
    u8           flag;
    s8           shade;

    flag                            = 1;
    shade                           = -0x80;
    work                            = SELF(PartyMember);
    work->screen_x.value            = 0xDC;
    work->sheet_page                = 0x1D;
    next                            = SELF(PartyMember);
    work->screen_y.value            = 0x6E;
    next->sheet_row                 = 0;
    SELF(PartyMember)->clut_select  = 0x1A;
    SELF(PartyMember)->palette_8bit = flag;
    SELF(PartyMember)->active_flags = 0x80;
    {
        PartyMember* task;

        task             = SELF(PartyMember);
        task->scale_flag = 0;
        task->scale.x    = COORD_ONE;
        task->scale.y    = COORD_ONE;
    }
    SELF(PartyMember)->header.flags |= 0x20;
    SELF(PartyMember)->tint.rgb.flags       = flag;
    SELF(PartyMember)->tint.rgb.r           = shade;
    SELF(PartyMember)->tint.rgb.g           = shade;
    SELF(PartyMember)->tint.rgb.b           = shade;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 3;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = flag;
    Script_Select(0);
    SELF(PartyMember)->arg.count = 0x3C;
    SELF(PartyMember)->timer     = 0xFF;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF10C */
MATCH static void BMagic_VenomSpriteShadeUp(void) {
    SELF(PartyMember)->tint.rgb.r += 8;
    SELF(PartyMember)->tint.rgb.g += 8;
    SELF(PartyMember)->tint.rgb.b += 8;
    if ((s8)SELF(PartyMember)->tint.rgb.r == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerStep.inc.c"

static void BMagic_VenomRingDrawFan(void);
static void BMagic_VenomRingDrawBand(void);

/* func_801EF1E0 */
MATCH void BMagic_VenomSpriteFade(void) {
    SELF(PartyMember)->tint.rgb.r -= 8;
    SELF(PartyMember)->tint.rgb.g -= 8;
    SELF(PartyMember)->tint.rgb.b -= 8;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x80) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF284 */
MATCH static void BMagic_VenomRingUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicVenomRingStepHandlers, SELF(PartyMember)->header.step);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_VenomRingDrawFan();
        BMagic_VenomRingDrawBand();
    }
}

/* func_801EF354 */
MATCH static void BMagic_VenomRingStart(void) {
    PartyMember* task;
    u16          value;

    task                     = SELF(PartyMember);
    task->screen_x.value     = task->param.timer * 26 + 0x98;
    value                    = g_BMagicVenomSpriteWidths[task->param.timer];
    task->vars[2]            = 0x20;
    task->arg.count          = 0x3C;
    task->screen_y.value     = value + 0x50;
    SELF(PartyMember)->timer = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF3DC */
MATCH static void BMagic_VenomRingGrow(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(timer, 1, 16);
}

/* func_801EF42C */
MATCH static void BMagic_VenomRingHold(void) {
    BMAGIC_COUNT_DOWN_TIMER_STEP();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_WaitThenEnd.inc.c"

/* func_801EF4D4 */
MATCH static void BMagic_VenomRingDrawFan(void) {
    POLY_G3* prim;
    s32      i;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[2];
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->timer * 8;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer * 8;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * 4;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 8;
    g_ScratchPadVectors[0].vx    = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[0].vy    = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    for (i = 1; i < 9; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value, g_ScratchPadVectors[0].vx,
               g_ScratchPadVectors[0].vy,
               g_ScratchPadVectors[0].vx =
                   SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
               g_ScratchPadVectors[0].vy =
                   SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]));
        setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G3));
    }
}

/* func_801EF730 */
MATCH static void BMagic_VenomRingDrawBand(void) {
    POLY_G4* prim;
    s32      i;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[2];
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[2] * 2 + RANDOM_MASK(7);
    g_ScratchPadVectors[0].vx    = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[0].vy    = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[1].vx    = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    for (i = 1; i < 9; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, g_ScratchPadVectors[0].vx, g_ScratchPadVectors[0].vy);
        prim->x2 = g_ScratchPadVectors[1].vx;
        prim->y2 = g_ScratchPadVectors[1].vy;
        prim->x1 = g_ScratchPadVectors[0].vx =
            SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[1]);
        prim->y1 = g_ScratchPadVectors[0].vy =
            SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[1]);
        prim->x3 = g_ScratchPadVectors[1].vx =
            SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]);
        prim->y3 = g_ScratchPadVectors[1].vy =
            SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
    }
}

/* D_801EFA44 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_VenomSpriteUpdate, BMagic_VenomRingUpdate};

/* D_801EFA4C */
static PORT(const) Callback s_BMagicVenomSpriteStepHandlers[BMAGIC_VENOM_SPRITE_STEP_COUNT] = {
    BMagic_VenomSpriteStart, BMagic_VenomSpriteShadeUp, Effect_CountDownTimerStep, BMagic_VenomSpriteFade};
/* D_801EFA5C */
static PORT(const) Callback s_BMagicVenomRingStepHandlers[BMAGIC_VENOM_RING_STEP_COUNT] = {
    BMagic_VenomRingStart, BMagic_VenomRingGrow, BMagic_VenomRingHold, Effect_WaitThenEnd};

/* D_801EFA6C */
u16 g_BMagicVenomSpriteWidths[BMAGIC_VENOM_SPRITE_WIDTH_COUNT] = {100, 108, 116, 116, 108, 100};
