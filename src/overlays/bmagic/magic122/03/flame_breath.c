/* magic122: one source file; the bytes show no boundary inside this image. */
#include "magic122_03.h"

#define BMAGIC_FLAME_BREATH_BEAM_STEP_COUNT 5

static PORT(const) Callback s_BMagicFlameBreathBeamStepHandlers[BMAGIC_FLAME_BREATH_BEAM_STEP_COUNT];

static void BMagic_FlameBreathBeamDrawTextured(void);
static void BMagic_FlameBreathStart(void);

/* func_801EEC04 */
MATCH static void BMagic_FlameBreathTask(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_FlameBreathStart, Effect_PlayOnIdleTick};
    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EEC5C */
MATCH static void BMagic_FlameBreathStart(void) {
    PartyMember* battler;
    PartyMember* task;
    PartyMember* owner;
    u16*         dest;
    u16*         src;
    u16*         dest2;
    u16*         src2;
    u16*         dest3;
    u16*         src3;
    u32          slot;
    u32          i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    battler                   = g_BattleEffectBattler;
    task                      = SELF(PartyMember);
    WorldPos_Copy(&task->pos, &battler->pos);
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 56) & BYTE_MASK;
    owner                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 4;
    g_BattleEffects[slot].target.party = owner;
    i                                  = 1;
    dest                               = &g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][1];
    src                                = &g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][1];
    for (; i < 16; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    i     = 1;
    src2  = &g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][1];
    dest2 = &g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][1];
    for (; i < 16; i++) {
        dest2[16] = src2[16];
        dest2++;
        src2++;
    }
    i     = 1;
    src3  = &g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][1];
    dest3 = &g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][1];
    for (; i < 16; i++) {
        dest3[32] = src3[32] | PSX_COLOR_STP_BIT;
        dest3++;
        src3++;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0]  = 0;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][16] = 0;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][32] = 0;
    g_GfxPalettePending                              = 1;
    SELF(PartyMember)->param.timer                   = 0;
    SELF(PartyMember)->arg.count                     = 0;
    SELF(PartyMember)->header.mode++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PlayOnIdleTick.inc.c"

/* func_801EEE5C */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_FlameBreathBeamDrawGlow(void);

/* func_801EEEA0 */
MATCH static void BMagic_FlameBreathBeamUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicFlameBreathBeamStepHandlers, SELF(PartyMember)->header.step);
    if (g_BattleEffectBattler->param.timer != 0xFF) {
        if (SELF(PartyMember)->header.step != 0) {
            BMagic_FlameBreathBeamDrawGlow();
            BMagic_FlameBreathBeamDrawTextured();
        }
    }
}

/* func_801EEF2C */
MATCH static void BMagic_FlameBreathBeamAim(void) {
    PartyMember* battler;
    PartyMember* work;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
        Battle_CenterCamera();
        Battle_ProjectRange();
        work                         = SELF(PartyMember);
        battler                      = g_BattleEffectBattler;
        g_ScratchPad.cells.halves[6] = work->screen_x.value;
        g_ScratchPad.cells.halves[7] = work->screen_y.value;
        WorldPos_Copy(&work->pos, &battler->pos);
        Battle_ProjectRange();
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            Battle_SetDragonBreathOffset();
        } else {
            switch (SELF(PartyMember)->facing) {
                case 0:
                    SELF(PartyMember)->vars[0] = 41;
                    SELF(PartyMember)->vars[1] = -13;
                    break;
                case 1:
                    SELF(PartyMember)->vars[0] = -41;
                    SELF(PartyMember)->vars[1] = -13;
                    break;
                case 2:
                    SELF(PartyMember)->vars[0] = -38;
                    SELF(PartyMember)->vars[1] = -38;
                    break;
                default:
                    SELF(PartyMember)->vars[0] = 38;
                    SELF(PartyMember)->vars[1] = -38;
                    break;
            }
        }
        SELF(PartyMember)->screen_x.value += SELF(PartyMember)->vars[0];
        SELF(PartyMember)->screen_y.value += SELF(PartyMember)->vars[1];
        g_ScratchPad.cells.halves[4]   = SELF(PartyMember)->screen_x.value;
        g_ScratchPad.cells.halves[5]   = SELF(PartyMember)->screen_y.value;
        SELF(PartyMember)->vars[2]     = ratan2(g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[4],
                                                g_ScratchPad.cells.halves[7] - g_ScratchPad.cells.halves[5]);
        SELF(PartyMember)->pick.vars   = 16;
        SELF(PartyMember)->param.timer = 17;
        SELF(PartyMember)->arg.count   = 0;
        SELF(PartyMember)->timer       = 1;
        SELF(PartyMember)->header.step++;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
}

/* func_801EF158 */
MATCH static void BMagic_FlameBreathBeamWiden(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->timer += 3;
    work = SELF(PartyMember);
    work->arg.count++;
    if (work->arg.count == 8) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpSteps.inc.c"

/* func_801EF324 */
MATCH static void BMagic_FlameBreathBeamDrawTextured(void) {
    POLY_GT4* prim;
    s32       tpage;
    s32       i;
    s32       inner;
    s32       outer;
    s32       swing;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[2];
    for (i = 1; i < SELF(PartyMember)->timer + 1; i++) {
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[2] =
            (g_ScratchPad.cells.halves[1] + FIXED_MUL(rsin(((i + SELF(PartyMember)->arg.count) & 0x3F) << 6), 0x100)) &
            ANGLE_MASK;
        g_ScratchPad.cells.halves[4] += FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), 16);
        g_ScratchPad.cells.halves[5] += FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), 16);
        prim  = GFX_CURSOR(POLY_GT4);
        inner = ((i - 1 - SELF(PartyMember)->arg.count) & 0x3F) << 6;
        outer = ((i - SELF(PartyMember)->arg.count) & 0x3F) << 6;
        SetPolyGT4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] + ANGLE_90) & ANGLE_MASK;
        swing                        = FIXED_MUL(rsin(inner), 2) + 4;
        g_ScratchPad.cells.halves[0] = (i - 1) * 9 + swing;
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] / SELF(PartyMember)->param.timer + 1;
        prim->x1 =
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        swing                        = FIXED_MUL(rsin(outer), 2) + 4;
        g_ScratchPad.cells.halves[0] = i * 9 + swing;
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] / SELF(PartyMember)->param.timer + 1;
        prim->x3 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y3 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setXY0(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        prim->x2    = g_ScratchPad.cells.halves[4];
        prim->y2    = g_ScratchPad.cells.halves[5];
        prim->clut  = GetClut(0, 0x1FA);
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100);
        setUV4(prim, 0x40, i * 8 - SELF(PartyMember)->arg.count * 16, 0x80, i * 8 - SELF(PartyMember)->arg.count * 16,
               0x40, i * 8 - SELF(PartyMember)->arg.count * 16 + 8, 0x80,
               i * 8 - SELF(PartyMember)->arg.count * 16 + 8);
        g_ScratchPad.cells.halves[3] = SELF(PartyMember)->pick.vars * 8;
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        g_ScratchPad.cells.halves[3] = SELF(PartyMember)->pick.vars;
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_GT4));
        prim = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] - ANGLE_90) & ANGLE_MASK;
        swing                        = FIXED_MUL(rsin(inner), 2) + 4;
        g_ScratchPad.cells.halves[0] = (i - 1) * 9 + swing;
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] / SELF(PartyMember)->param.timer + 1;
        setXY0(
            prim,
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        swing                        = FIXED_MUL(rsin(outer), 2) + 4;
        g_ScratchPad.cells.halves[0] = i * 9 + swing;
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] / SELF(PartyMember)->param.timer + 1;
        prim->x2 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y2 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x1    = g_ScratchPad.cells.halves[6];
        prim->y1    = g_ScratchPad.cells.halves[7];
        prim->x3    = g_ScratchPad.cells.halves[4];
        prim->y3    = g_ScratchPad.cells.halves[5];
        prim->clut  = GetClut(0, 0x1FA);
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100);
        setUV4(prim, 0, i * 8 - SELF(PartyMember)->arg.count * 16, 0x40, i * 8 - SELF(PartyMember)->arg.count * 16, 0,
               i * 8 - SELF(PartyMember)->arg.count * 16 + 8, 0x40, i * 8 - SELF(PartyMember)->arg.count * 16 + 8);
        g_ScratchPad.cells.halves[3] = SELF(PartyMember)->pick.vars * 8;
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        g_ScratchPad.cells.halves[3] = SELF(PartyMember)->pick.vars;
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_GT4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* Draws the trail: for each step, two Gouraud quads either side of a path that swings on a sine, widening with the step. */
/* func_801EFBA8 */
MATCH static void BMagic_FlameBreathBeamDrawGlow(void) {
    POLY_G4* prim;
    s32      iteration;
    s32      inner_angle;
    s32      outer_angle;
    s32      radius;
    s32      previous_iteration;

    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[2];
    iteration                    = 1;
    if (iteration < SELF(PartyMember)->timer + 1) {
        do {
            g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
            g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
            g_ScratchPad.cells.halves[2] =
                (g_ScratchPad.cells.halves[1] +
                 FIXED_MUL(rsin(((iteration + SELF(PartyMember)->arg.count) & 0x3F) << 6), 0x100)) &
                ANGLE_MASK;
            g_ScratchPad.cells.halves[4] += FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), 16);
            g_ScratchPad.cells.halves[5] += FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), 16);
            prim        = GFX_CURSOR(POLY_G4);
            inner_angle = ((iteration - 1 - SELF(PartyMember)->arg.count) & 0xF) << 8;
            outer_angle = ((iteration - SELF(PartyMember)->arg.count) & 0xF) << 8;
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] + ANGLE_90) & ANGLE_MASK;
            radius                       = rsin(inner_angle);
            previous_iteration           = iteration - 1;
            radius                       = FIXED_MUL((radius * 3) << 1, previous_iteration) + 4;
            g_ScratchPad.cells.halves[0] = previous_iteration * 18 + radius;
            g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] / SELF(PartyMember)->param.timer + 1;
            prim->x1                     = g_ScratchPad.cells.halves[6] +
                                           FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
            prim->y1                     = g_ScratchPad.cells.halves[7] +
                                           FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
            radius                       = rsin(outer_angle);
            radius                       = FIXED_MUL((radius * 3) << 1, iteration) + 4;
            g_ScratchPad.cells.halves[0] = iteration * 18 + radius;
            g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] / SELF(PartyMember)->param.timer + 1;
            prim->x3                     = g_ScratchPad.cells.halves[4] +
                                           FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
            prim->y3                     = g_ScratchPad.cells.halves[5] +
                                           FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
            setXY0(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
            prim->x2                     = g_ScratchPad.cells.halves[4];
            prim->y2                     = g_ScratchPad.cells.halves[5];
            g_ScratchPad.cells.halves[3] = SELF(PartyMember)->pick.vars * 4;
            setRGB0(prim, SELF(PartyMember)->pick.vars * 8, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
            setRGB1(prim, 1, 1, 1);
            setRGB2(prim, SELF(PartyMember)->pick.vars * 8, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
            setRGB3(prim, 1, 1, 1);
            GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] - ANGLE_90) & ANGLE_MASK;
            radius                       = rsin(inner_angle);
            radius                       = FIXED_MUL((radius * 3) << 1, previous_iteration) + 4;
            g_ScratchPad.cells.halves[0] = previous_iteration * 18 + radius;
            g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] / SELF(PartyMember)->param.timer + 1;
            setXY0(prim,
                   g_ScratchPad.cells.halves[6] +
                       FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
                   g_ScratchPad.cells.halves[7] +
                       FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
            radius                       = rsin(outer_angle);
            radius                       = FIXED_MUL((radius * 3) << 1, iteration) + 4;
            g_ScratchPad.cells.halves[0] = iteration * 18 + radius;
            g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] / SELF(PartyMember)->param.timer + 1;
            prim->x2                     = g_ScratchPad.cells.halves[4] +
                                           FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
            prim->y2                     = g_ScratchPad.cells.halves[5] +
                                           FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
            iteration++;
            prim->x1                     = g_ScratchPad.cells.halves[6];
            prim->y1                     = g_ScratchPad.cells.halves[7];
            prim->x3                     = g_ScratchPad.cells.halves[4];
            prim->y3                     = g_ScratchPad.cells.halves[5];
            g_ScratchPad.cells.halves[3] = SELF(PartyMember)->pick.vars * 4;
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, SELF(PartyMember)->pick.vars * 8, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, SELF(PartyMember)->pick.vars * 8, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
            GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
        } while (iteration < SELF(PartyMember)->timer + 1);
    }
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* D_801F02CC */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_FlameBreathBeamUpdate};

/* D_801F02D0 */
static PORT(const) Callback s_BMagicFlameBreathBeamStepHandlers[BMAGIC_FLAME_BREATH_BEAM_STEP_COUNT] = {
    BMagic_FlameBreathBeamAim, BMagic_FlameBreathBeamWiden, Effect_CountUpTimerCallSelector, Effect_HoldBreathStream,
    Effect_FadeBreathStream};
