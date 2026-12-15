/* magic121: one source file; the bytes show no boundary inside this image. */
#include "magic121_03.h"

static void BMagic_DragonBreathStart(void);
/* func_801F0198 */
static void BMagic_DragonBreathDrawLeftBolt(u8 count);
/* func_801F06E8 */
static void BMagic_DragonBreathDrawRightBolt(u8 count);
static void BMagic_DrawDragonBreath(void);

/* func_801EEC04 */
MATCH static void BMagic_DragonBreathTask(void) {
    Callback handlers[2] = {BMagic_DragonBreathStart, Effect_PlayOnIdleTick};
    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EEC5C */
MATCH static void BMagic_DragonBreathStart(void) {
    PartyMember* task;
    PartyMember* battler;
    u32          slot;
    u32          i;
    u16*         dest;
    u16*         src;

    SELF(PartyMember)->facing          = g_BattleEffectBattler->facing;
    battler                            = g_BattleEffectBattler;
    task                               = SELF(PartyMember);
    task->pos.x.fixed                  = battler->pos.x.fixed;
    task->pos.y.fixed                  = battler->pos.y.fixed;
    task->pos.z.fixed                  = battler->pos.z.fixed;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 90) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 4;
    /* Copies the first three colour rows of arena palette 26 into the work copy, STP set on rows 0 and 2. */
    dest                               = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src                                = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (i = 1; i < 16; i++) {
        dest[i] = src[i] | PSX_COLOR_STP_BIT;
    }
    dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (i = 1; i < 16; i++) {
        dest[i + 16] = src[i + 16];
    }
    dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (i = 1; i < 16; i++) {
        dest[i + 32] = src[i + 32] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0]  = 0;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][16] = 0;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][32] = 0;
    g_GfxPalettePending                              = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PlayOnIdleTick.inc.c"

/* func_801EEE68 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEEAC */
MATCH static void BMagic_UpdateDragonBreath(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 1), step, g_Self);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        if ((g_FrameCount & 0x7) == 0) {
            SELF(PartyMember)->tint.rgb.r = RANDOM_MASK(1);
            SELF(PartyMember)->tint.rgb.g = RANDOM_MASK(3);
            SELF(PartyMember)->tint.rgb.b = RANDOM_MASK(3);
        }
        BMagic_DragonBreathDrawLeftBolt(SELF(PartyMember)->tint.rgb.r + 3);
        BMagic_DragonBreathDrawLeftBolt(SELF(PartyMember)->tint.rgb.g + 7);
        BMagic_DragonBreathDrawLeftBolt(11 - SELF(PartyMember)->tint.rgb.b);
        BMagic_DragonBreathDrawRightBolt(4 - SELF(PartyMember)->tint.rgb.r);
        BMagic_DragonBreathDrawRightBolt(SELF(PartyMember)->tint.rgb.b + 8);
        BMagic_DragonBreathDrawRightBolt(12 - SELF(PartyMember)->tint.rgb.g);
        BMagic_DrawDragonBreath();
    }
}

/* func_801EF03C */
MATCH static void BMagic_DragonBreathBeamAim(void) {
    PartyMember* task;
    PartyMember* battler;
    PartyMember* work;
    PartyMember* effect;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
        Battle_CenterCamera();
        Battle_ProjectRange();
        g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_x.value;
        g_ScratchPad.cells.halves[7] = SELF(PartyMember)->screen_y.value;
        Battle_SetDragonBreathOffset();
        battler           = g_BattleEffectBattler;
        task              = SELF(PartyMember);
        task->pos.x.fixed = battler->pos.x.fixed;
        task->pos.y.fixed = battler->pos.y.fixed;
        task->pos.z.fixed = battler->pos.z.fixed;
        Battle_ProjectRange();
        SELF(PartyMember)->screen_x.value += SELF(PartyMember)->vars[0];
        SELF(PartyMember)->screen_y.value += SELF(PartyMember)->vars[1];
        g_ScratchPad.cells.halves[4]   = SELF(PartyMember)->screen_x.value;
        g_ScratchPad.cells.halves[5]   = SELF(PartyMember)->screen_y.value;
        SELF(PartyMember)->vars[2]     = ratan2(g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[4],
                                                g_ScratchPad.cells.halves[7] - g_ScratchPad.cells.halves[5]);
        SELF(PartyMember)->tint.rgb.r  = RANDOM_MASK(1);
        SELF(PartyMember)->tint.rgb.g  = RANDOM_MASK(3);
        SELF(PartyMember)->tint.rgb.b  = RANDOM_MASK(3);
        effect                         = SELF(PartyMember);
        effect->pick.vars              = 0;
        effect->vars[0]                = 0;
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->arg.count   = 16;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF218 */
MATCH static void BMagic_DragonBreathBeamWiden(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(timer, 8, 32);
}

/* func_801EF268 */
MATCH static void BMagic_DragonBreathBeamHit(void) {
    u8 timer;

    timer                          = SELF(PartyMember)->param.timer + 1;
    SELF(PartyMember)->param.timer = timer;
    if (timer == 8) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpWorkByteAndStep.inc.c"

/* func_801EF324 */
MATCH static void BMagic_DragonBreathBeamHold(void) {
    PartyMember* member;

    member = SELF(PartyMember);
    if (++member->vars[0] == 0x2E) {
        member->header.step++;
    }
}

/* func_801EF35C */
MATCH static void BMagic_DragonBreathBeamWait(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->pick.vars - 2;
    SELF(PartyMember)->pick.vars = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF3A8 */
MATCH static void BMagic_DragonBreathBeamEnd(void) {
    u8 ticks;
    u8 count;

    ticks = SELF(PartyMember)->param.timer;
    if (ticks != 0) {
        SELF(PartyMember)->param.timer = ticks - 1;
    }
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* Lays the dragon breath on the caster's screen point. */
/* func_801EF414 */
MATCH static void BMagic_DrawDragonBreath(void) {
    POLY_G4* prim;
    s32      tpage;
    s16      i;
    s16      jitter;
    s16      prev_jitter;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    jitter                       = 0;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_y.value;
    for (i = 1; i < SELF(PartyMember)->timer + 1; i++) {
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[4] += FIXED_MUL(rsin(SELF(PartyMember)->vars[2]), 12);
        g_ScratchPad.cells.halves[5] += FIXED_MUL(rcos(SELF(PartyMember)->vars[2]), 12);
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * 4;
        if (i - 1 < 4) {
            g_ScratchPad.cells.halves[0] = SELF(PartyMember)->param.timer * (i - 1);
        }
        if (i < 4) {
            g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * i;
        }
        g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 15;
        prev_jitter                  = jitter;
        jitter                       = RANDOM_MASK(3);
        prim                         = GFX_CURSOR(POLY_G4);
        g_ScratchPad.cells.halves[0] += prev_jitter;
        g_ScratchPad.cells.halves[1] += jitter;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        /* Lit lip: the near side swings off both spine points at heading + 0x400. */
        g_ScratchPad.cells.halves[2] = (SELF(PartyMember)->vars[2] + ANGLE_90) & ANGLE_MASK;
        prim->x1 =
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y3 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        setXY0(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        prim->x2 = g_ScratchPad.cells.halves[4];
        prim->y2 = g_ScratchPad.cells.halves[5];
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
        /* Far lip: the same pair of widths swung the other way, heading - 0x400. */
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (SELF(PartyMember)->vars[2] - ANGLE_90) & ANGLE_MASK;
        setXY0(
            prim,
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y2 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->x1 = g_ScratchPad.cells.halves[6];
        prim->y1 = g_ScratchPad.cells.halves[7];
        prim->x3 = g_ScratchPad.cells.halves[4];
        prim->y3 = g_ScratchPad.cells.halves[5];
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
        /* Skirt: a ring four units thicker than the rib, white on its wide face. */
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (SELF(PartyMember)->vars[2] + ANGLE_90) & ANGLE_MASK;
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->param.timer + 4) * 4;
        if (i - 1 < 4) {
            g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->param.timer + 4) * (i - 1);
        }
        if (i < 4) {
            g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->param.timer + 4) * i;
        }
        g_ScratchPad.cells.halves[0] += prev_jitter;
        g_ScratchPad.cells.halves[1] += jitter;
        prim->x1 =
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y3 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * 4;
        if (i - 1 < 4) {
            g_ScratchPad.cells.halves[0] = SELF(PartyMember)->param.timer * (i - 1);
        }
        if (i < 4) {
            g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * i;
        }
        g_ScratchPad.cells.halves[0] += prev_jitter;
        g_ScratchPad.cells.halves[1] += jitter;
        setXY0(
            prim,
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y2 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        setRGB1(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
        /* Far skirt: the wide ring on the far side, heading - 0x400, mirrored across the rib. */
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (SELF(PartyMember)->vars[2] - ANGLE_90) & ANGLE_MASK;
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->param.timer + 4) * 4;
        if (i - 1 < 4) {
            g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->param.timer + 4) * (i - 1);
        }
        if (i < 4) {
            g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->param.timer + 4) * i;
        }
        g_ScratchPad.cells.halves[0] += prev_jitter;
        g_ScratchPad.cells.halves[1] += jitter;
        setXY0(
            prim,
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y2 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * 4;
        if (i - 1 < 4) {
            g_ScratchPad.cells.halves[0] = SELF(PartyMember)->param.timer * (i - 1);
        }
        if (i < 4) {
            g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * i;
        }
        g_ScratchPad.cells.halves[0] += prev_jitter;
        g_ScratchPad.cells.halves[1] += jitter;
        prim->x1 =
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y3 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        setRGB0(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801F0198 */
MATCH static void BMagic_DragonBreathDrawLeftBolt(u8 count) {
    LINE_F2* line;
    s32      tpage;
    s32      i;
    s32      run;
    s32      wave;

    MAGIC121_DRAW_BOLT(count, 0x400);
}

/* func_801F06E8 */
MATCH static void BMagic_DragonBreathDrawRightBolt(u8 count) {
    LINE_F2* line;
    s32      tpage;
    s32      i;
    s32      run;
    s32      wave;

    MAGIC121_DRAW_BOLT(count, -0x400);
}

/* D_801F0C38 */
Callback g_BMagicEffectModeHandlers[8] = {BMagic_UpdateDragonBreath,     BMagic_DragonBreathBeamAim,
                                          BMagic_DragonBreathBeamWiden,  BMagic_DragonBreathBeamHit,
                                          Effect_CountUpWorkByteAndStep, BMagic_DragonBreathBeamHold,
                                          BMagic_DragonBreathBeamWait,   BMagic_DragonBreathBeamEnd};
