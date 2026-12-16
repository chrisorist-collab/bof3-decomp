/* magic083: code that recurs in other battle magic overlays. */
#include "magic083_03.h"

#define BMAGIC_MAGIC083_DEPTH_COUNT 16

/* func_801EF844 */
MATCH void BMagic_ShieldDrawDisc(void) {
    POLY_G3* poly;
    s32      tpage;
    s32      i;
    s32      depth;
    s32      flag;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 5;
    g_ScratchPad.cells.halves[4] =
        g_BMagicShieldDiscTints[SELF(PartyMember)->pick.variant].r * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] =
        g_BMagicShieldDiscTints[SELF(PartyMember)->pick.variant].g * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] =
        g_BMagicShieldDiscTints[SELF(PartyMember)->pick.variant].b * SELF(PartyMember)->arg.count;
    g_ScratchPadVectors[2].vx = (u32)rsin(0) >> 5;
    g_ScratchPadVectors[2].vy = (u32)rcos(0) >> 5;
    for (i = 1; i < 17; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], (u32)rsin(i << 8) >> 5, (u32)rcos(i << 8) >> 5, 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        poly                      = GFX_CURSOR(POLY_G3);
        SetPolyG3(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&poly->x0,
                      (s32*)&poly->x1, (s32*)&poly->x2, &depth, &flag);
        setRGB0(poly, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFB24 */
MATCH void BMagic_ShieldDrawRing(void) {
    POLY_G4* poly;
    s32      tpage;
    s32      i;
    s32      depth;
    s32      flag;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[4] =
        g_BMagicShieldRingTints[SELF(PartyMember)->pick.variant].r * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] =
        g_BMagicShieldRingTints[SELF(PartyMember)->pick.variant].g * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] =
        g_BMagicShieldRingTints[SELF(PartyMember)->pick.variant].b * SELF(PartyMember)->arg.count;
    g_ScratchPadVectors[1].vx = (u32)rsin(0) >> 5;
    g_ScratchPadVectors[1].vy = (u32)rcos(0) >> 5;
    g_ScratchPadVectors[3].vx = (u32)rsin(0) >> 4;
    g_ScratchPadVectors[3].vy = (u32)rcos(0) >> 4;
    for (i = 1; i < 17; i++) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vx = (u32)rsin(i << 8) >> 5;
        g_ScratchPadVectors[1].vy = (u32)rcos(i << 8) >> 5;
        setVector(&g_ScratchPadVectors[3], (u32)rsin(i << 8) >> 4, (u32)rcos(i << 8) >> 4, 0);
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        poly                      = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                      &depth, &flag);
        setRGB0(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(poly, 1, 1, 1);
        setRGB3(poly, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFE54 */
MATCH void BMagic_ShieldGemDispatch(void) {
    SYS_DISPATCH_TASK(g_BMagicShieldGemModeHandlers, mode, g_Self);
}

/* func_801EFE98 */
MATCH void BMagic_ShieldGemUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicShieldGemStepHandlers, step, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_LaunchFromRing.inc.c"

static void BMagic_SetXFixed(s32 radius);
static void BMagic_ShieldDrawGem(void);

/* func_801F0010 */
#include "overlays/bmagic/shared/BMagic_BuffSpikeSteps.inc.c"

/* func_801F0010 */
MATCH void BMagic_ShieldGemRise(void) {
    BMAGIC_BUFF_SPIKE_DROP_BODY(BMagic_SetXFixed, BMagic_ShieldDrawGem);
}

/* func_801F0104 */
MATCH void BMagic_ShieldGemFall(void) {
    BMAGIC_BUFF_SPIKE_BOUNCE_BODY(BMagic_SetXFixed, BMagic_ShieldDrawGem);
}

/* func_801F01F8 */
MATCH void BMagic_ShieldGemSpinUp(void) {
    s32 spin_ticks;
    s32 radius;
    s32 sound;
    u8  remaining;
    u8  battler_index;

    Battle_ProjectRange();
    if ((SELF(PartyMember)->vars[0] == 4) && (SELF(PartyMember)->timer < 5U)) {
        radius = (RANDOM_MASK(3)) | 0x40;
    } else {
        radius = (RANDOM_MASK(3)) | 0x18;
    }
    BMagic_SetXFixed(radius);
    BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_ShieldDrawGem);
    if (SELF(PartyMember)->vars[0] < 4) {
        spin_ticks                 = SELF(PartyMember)->vars[1] + 1;
        SELF(PartyMember)->vars[1] = spin_ticks;
        if (!(spin_ticks & 0x7)) {
            SELF(PartyMember)->vars[0] += 1;
        }
    }
    SELF(PartyMember)->arg.count += SELF(PartyMember)->vars[0];
    if (SELF(PartyMember)->vars[0] == 4) {
        remaining                = SELF(PartyMember)->timer - 1;
        SELF(PartyMember)->timer = remaining;
        if (!(remaining & BYTE_MASK)) {
            battler_index = SELF(PartyMember)->sub.battler;
            if (!(battler_index & 0xF0)) {
                sound = EMI_SE_ID(SND_BANK_COMMON, 0x02);
                if (battler_index & 0x1) {
                    sound = EMI_SE_ID(SND_BANK_COMMON, 0x01);
                }
                SND_SEQueueSelection(sound);
            }
            SELF(PartyMember)->vars[1] = 8;
            SELF(PartyMember)->vars[2] = 8;
            SELF(PartyMember)->vars[5] = 8;
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801F038C */
#include "overlays/bmagic/shared/BMagic_BuffSpikeOrbitBody.inc.c"

/* func_801F038C */
MATCH void BMagic_ShieldGemOrbit(void) {
    BMAGIC_BUFF_SPIKE_ORBIT_BODY(BMagic_SetXFixed, BMagic_ShieldDrawGem, Actor_Clear);
}

/* func_801F050C */
MATCH static void BMagic_ShieldDrawGem(void) {
    POLY_G3* prim;
    u8*      start;
    s32      depths[BMAGIC_MAGIC083_DEPTH_COUNT];
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      i;
    s32      x;
    s32      y;
    s16      angle;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    start = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[1] = 0x50;
        g_ScratchPad.cells.halves[0] = 0x30;
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicShieldGemUpperShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicShieldGemUpperShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicShieldGemUpperShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = 0;
        g_ScratchPadVectors[0].vz    = g_ScratchPad.cells.halves[1];
        angle                        = i & 0x1F;
        g_ScratchPad.cells.halves[2] = angle << 7;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        angle                        = (i + 8) & 0x1F;
        g_ScratchPad.cells.halves[2] = angle << 7;
        g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        SetSemiTrans(prim, 0);
        depths[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, depths, start, 4, sizeof(POLY_G3), 0);
    start = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicShieldGemLowerShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicShieldGemLowerShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicShieldGemLowerShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = 0;
        g_ScratchPadVectors[0].vz    = -g_ScratchPad.cells.halves[1];
        angle                        = i & 0x1F;
        g_ScratchPad.cells.halves[2] = angle << 7;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        angle                        = (i + 8) & 0x1F;
        g_ScratchPad.cells.halves[2] = angle << 7;
        g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        SetSemiTrans(prim, 0);
        depths[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, depths, start, 4, sizeof(POLY_G3), 0);
}

/* func_801F0BA8 */
#include "overlays/bmagic/shared/BMagic_BuffSpikeGlowBody.inc.c"

/* func_801F0BA8 */
MATCH static void BMagic_SetXFixed(s32 radius) {
    BMAGIC_BUFF_SPIKE_GLOW_BODY(radius);
}

/* func_801F0DC0 */
