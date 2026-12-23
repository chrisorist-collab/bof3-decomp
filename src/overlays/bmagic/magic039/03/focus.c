#include "magic039_03.h"

typedef StepHandlers6 BMagicFocusAuraStepHandlers;

typedef StepHandlers3 BMagicFocusMoteStepHandlers;

static const BMagicFocusAuraStepHandlers s_BMagicFocusAuraStepHandlers;
static const BMagicFocusMoteStepHandlers s_BMagicFocusMoteStepHandlers;

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

static s32  BMagic_FocusSelectAbility(void);
static void BMagic_FocusAuraDrawRing(void);
static void BMagic_FocusAuraDrawDisc(void);

/* func_801EEC94 */
MATCH void BMagic_FocusStart(void) {
    u8   i;
    u8   slot;
    u16* dest;
    u16* src;

    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->pick.variant = BMagic_FocusSelectAbility();
    SELF(PartyMember)->param.timer  = 0;
    SELF(PartyMember)->header.mode += 1;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 59);
    {
        PartyMember* work;

        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant - 2;
    }
    SELF(PartyMember)->param.timer += 1;
    for (i = 0; i < 8; i++) {
        PartyMember* work;

        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 59);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant - 2;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = g_BMagicFocusMoteStartDelays[i] + 9;
        SELF(PartyMember)->param.timer += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_NextStepOnZeroTick.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEF3C */
MATCH static s32 BMagic_FocusSelectAbility(void) {
    switch (g_Battle.action_id) {
        case ABILITY_FOCUS:
        default:
            return 2;
        case ABILITY_MEDITATION:
            return 3;
    }
}

/* func_801EEF64 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_FocusMoteDraw(void);

/* func_801EEFA8 */
MATCH void BMagic_FocusAuraUpdate(void) {
    BMagicFocusAuraStepHandlers handlers;

    handlers = s_BMagicFocusAuraStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if ((SELF(PartyMember)->header.flags & 0x1) && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_FocusAuraDrawRing();
        BMagic_FocusAuraDrawDisc();
        PopMatrix();
    }
}

/* func_801EF070 */
MATCH static void BMagic_FocusAuraStart(void) {
    PartyMember* src;

    src                            = (PartyMember*)g_BattleEffectBattler;
    SELF(PartyMember)->pos.x.fixed = src->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = src->pos.y.fixed;
    SELF(PartyMember)->pos.z       = src->pos.z;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 1;
    SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
}

/* func_801EF0D4 */
MATCH static void BMagic_FocusAuraGrow(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = timer;
    if ((timer & BYTE_MASK) == 16) {
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF134 */
MATCH static void BMagic_FocusAuraSwell(void) {
    u8            timer_next;
    PartyMember** selected;

    SELF(PartyMember)->arg.count += 1;
    timer_next               = SELF(PartyMember)->timer + 2;
    SELF(PartyMember)->timer = timer_next;
    if ((timer_next & BYTE_MASK) == 0x18) {
        selected = &g_Battle.selected_actor;
        GFX_PaletteFreeFadeTarget(*selected);
        SELF(PartyMember)->param.timer = GFX_PaletteAllocFade(*selected, 0, 0, 0, 1);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF1F4 */
MATCH static void BMagic_FocusAuraBrighten(void) {
    SELF(PartyMember)->arg.count += 1;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.r += 2;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.g += 2;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.b += 2;
    if (g_PaletteFades[SELF(PartyMember)->param.timer].offset.r == 0x10) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Counts the effect counter up and fades the palette row the effect claimed down to zero, then steps. */
/* func_801EF320 */
MATCH static void BMagic_FocusAuraFade(void) {
    SELF(PartyMember)->arg.count += 1;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.r -= 2;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.g -= 2;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.b -= 2;
    if (g_PaletteFades[SELF(PartyMember)->param.timer].offset.r == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF44C */
MATCH static void BMagic_FocusAuraEnd(void) {
    u8 timer_next;

    SELF(PartyMember)->arg.count += 1;
    timer_next               = SELF(PartyMember)->timer - 2;
    SELF(PartyMember)->timer = timer_next;
    if (!(timer_next & BYTE_MASK)) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF4E4 */
MATCH void BMagic_FocusMoteUpdate(void) {
    BMagicFocusMoteStepHandlers handlers;

    handlers = s_BMagicFocusMoteStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (ACTOR_IN_USE(*SELF(PartyMember)) && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        BMagic_FocusMoteDraw();
    }
}

/* func_801EF584 */
MATCH static void BMagic_FocusMoteStart(void) {
    PartyMember* work;
    s16*         angle_cell;
    u8           count;
    u8           phase;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        phase       = SELF(PartyMember)->param.timer;
        angle_cell  = &g_ScratchPad.cells.halves[5];
        *angle_cell = phase << 9;
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rcos((s16)(phase << 9)), 0xC000);
        (work = SELF(PartyMember))->pos.y.fixed =
            g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rsin(*angle_cell), 0xC000);
        work->pos.z.fixed        = g_BattleEffectBattler->pos.z.fixed;
        work->arg.count          = 0;
        SELF(PartyMember)->timer = 4;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF690 */
MATCH static void BMagic_FocusMoteGrow(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(arg.count, 16, 128);
}

/* func_801EF6E0 */
MATCH static void Effect_CountDownTimer(void) {
    BMagic_CountDownEffectTimer(8);
}

/* Draw the effect as a shaded box above its screen point, white at the top edge and tinted at the bottom by the colour row the effect picks. */
/* func_801EF758 */
MATCH static void BMagic_FocusMoteDraw(void) {
    POLY_G4* prim;
    s32      tpage;

    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[0] = g_BMagicFocusMoteColors[SELF(PartyMember)->pick.variant][0];
    g_ScratchPad.cells.halves[1] = g_BMagicFocusMoteColors[SELF(PartyMember)->pick.variant][1];
    g_ScratchPad.cells.halves[2] = g_BMagicFocusMoteColors[SELF(PartyMember)->pick.variant][2];
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[4],
           g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[3],
           g_ScratchPad.cells.halves[5] + g_ScratchPad.cells.halves[4],
           g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[3],
           g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[6],
           g_ScratchPad.cells.halves[5] + g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[6]);
    setRGB0(prim, 1, 1, 1);
    setRGB1(prim, 1, 1, 1);
    setRGB2(prim, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[2]);
    setRGB3(prim, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[2]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_G4));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* Draw the magic039 flame as 64 shaded quads round the effect. */
/* func_801EFAA4 */
MATCH static void BMagic_FocusAuraDrawRing(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      x;
    s32      y;
    s32      tpage;
    s32      wobble;

    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[5] = ((RANDOM_MASK(3) + SELF(PartyMember)->arg.count) & 0xF) * 256;
    g_ScratchPad.cells.halves[3] = FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]) << 1, g_ScratchPad.cells.halves[4]) -
                                   g_ScratchPad.cells.halves[4] * 6;
    g_ScratchPad.cells.halves[6] = 0x80;
    wobble = FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]) << 2, g_ScratchPad.cells.halves[4]) - 0x80;
    g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[4] * 8 - wobble;
    if (SELF(PartyMember)->arg.count < 16) {
        g_ScratchPad.cells.halves[0] =
            g_BMagicFocusAuraRingColors[SELF(PartyMember)->pick.variant][0] * SELF(PartyMember)->arg.count;
        g_ScratchPad.cells.halves[1] =
            g_BMagicFocusAuraRingColors[SELF(PartyMember)->pick.variant][1] * SELF(PartyMember)->arg.count;
        g_ScratchPad.cells.halves[2] =
            g_BMagicFocusAuraRingColors[SELF(PartyMember)->pick.variant][2] * SELF(PartyMember)->arg.count;
    } else {
        g_ScratchPad.cells.halves[0] = g_BMagicFocusAuraRingColors[SELF(PartyMember)->pick.variant][0] * 16;
        g_ScratchPad.cells.halves[1] = g_BMagicFocusAuraRingColors[SELF(PartyMember)->pick.variant][1] * 16;
        g_ScratchPad.cells.halves[2] = g_BMagicFocusAuraRingColors[SELF(PartyMember)->pick.variant][2] * 16;
    }
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[7]),
              FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[3]);
    g_ScratchPadVectors[3].vx = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[6]);
    g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[6]);
    g_ScratchPadVectors[2].vz = 0;
    g_ScratchPadVectors[3].vz = 0;
    for (i = 1; i <= 64; i++) {
        g_ScratchPad.cells.halves[5] = ((RANDOM_MASK(3) + i + SELF(PartyMember)->arg.count) & 0xF) * 256;
        g_ScratchPad.cells.halves[3] =
            FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]) << 1, g_ScratchPad.cells.halves[4]) -
            g_ScratchPad.cells.halves[4] * 6;
        wobble = FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]) << 2, g_ScratchPad.cells.halves[4]) - 0x80;
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[4] * 8 - wobble;
        g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz    = g_ScratchPadVectors[1].vz;
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(i << 6), g_ScratchPad.cells.halves[7]),
                  FIXED_MUL(rsin(i << 6), g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[3]);
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rcos(i << 6), g_ScratchPad.cells.halves[6]);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(i << 6), g_ScratchPad.cells.halves[6]);
        x                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[2]);
        setRGB3(prim, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[2]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
    }
}

/* Draw the magic039 disc as a fan of sixteen shaded triangles. */
/* func_801F0054 */
MATCH static void BMagic_FocusAuraDrawDisc(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[3] = 0x88;
    if (SELF(PartyMember)->arg.count < 16) {
        g_ScratchPad.cells.halves[0] =
            g_BMagicFocusAuraDiscColors[SELF(PartyMember)->pick.variant][0] * SELF(PartyMember)->arg.count;
        g_ScratchPad.cells.halves[1] =
            g_BMagicFocusAuraDiscColors[SELF(PartyMember)->pick.variant][1] * SELF(PartyMember)->arg.count;
        g_ScratchPad.cells.halves[2] =
            g_BMagicFocusAuraDiscColors[SELF(PartyMember)->pick.variant][2] * SELF(PartyMember)->arg.count;
    } else {
        g_ScratchPad.cells.halves[0] = g_BMagicFocusAuraDiscColors[SELF(PartyMember)->pick.variant][0] * 16;
        g_ScratchPad.cells.halves[1] = g_BMagicFocusAuraDiscColors[SELF(PartyMember)->pick.variant][1] * 16;
        g_ScratchPad.cells.halves[2] = g_BMagicFocusAuraDiscColors[SELF(PartyMember)->pick.variant][2] * 16;
    }
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[3]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[3]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 16; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_STEP_TRIANGLE_FAN(i << 8, g_ScratchPad.cells.halves[3]);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[2]);
        setRGB2(prim, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[2]);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* D_801EEC10 */
static const BMagicFocusAuraStepHandlers s_BMagicFocusAuraStepHandlers = {
    {BMagic_FocusAuraStart, BMagic_FocusAuraGrow, BMagic_FocusAuraSwell, BMagic_FocusAuraBrighten, BMagic_FocusAuraFade,
     BMagic_FocusAuraEnd}
};
/* D_801EEC28 */
static const BMagicFocusMoteStepHandlers s_BMagicFocusMoteStepHandlers = {
    {BMagic_FocusMoteStart, BMagic_FocusMoteGrow, Effect_CountDownTimer}
};

/* D_801F0404 */
u8 g_BMagicFocusAuraDiscColors[BMAGIC_FOCUS_AURA_DISC_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x06, 0x02, 0x02},
    {0x06, 0x06, 0x02}
};
/* D_801F040C */
u8 g_BMagicFocusMoteColors[BMAGIC_FOCUS_MOTE_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x80, 0x20, 0x01},
    {0x80, 0x80, 0x01}
};
/* D_801F0414 */
u8 g_BMagicFocusAuraRingColors[BMAGIC_FOCUS_AURA_RING_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x0C, 0x03, 0x03},
    {0x0C, 0x0C, 0x03}
};
/* D_801F041C */
u8 g_BMagicFocusMoteStartDelays[BMAGIC_FOCUS_MOTE_START_DELAY_COUNT] ALIGNED(4) = {0x00, 0x0C, 0x03, 0x0F,
                                                                                   0x06, 0x12, 0x09, 0x15};
/* D_801F0424 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_FocusAuraUpdate,
                                                                            (Callback)BMagic_FocusMoteUpdate};
