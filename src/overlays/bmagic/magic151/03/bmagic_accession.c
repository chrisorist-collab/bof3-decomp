/* magic151: code that recurs in other battle magic overlays. */
#include "magic151_03.h"

#include "overlays/bmagic/shared/Effect_SetActorMatrixQuarterRoll.inc.c"

static void BMagic_AccessionSetGlowMatrix(void);
static void BMagic_DrawGlowRingInner(void);
static void BMagic_DrawGlowRingOuter(void);

/* Draws seventeen steps of four quads: the ring sways with its phase (param byte 0x0B) and its radius jitters by jitter_mask. */
/* func_801F14D0 */
MATCH void BMagic_AccessionDrawBand(s16 band_height, s16 radius, u16 jitter_mask) {
    POLY_G4* prim;
    s32      p;
    s32      flag;
    s32      tpage;
    s32      i;

    g_ScratchPad.cells.halves[0] = radius / 2;
    g_ScratchPad.cells.halves[7] = (SELF(PartyMember)->param.timer & 0xF) * 256;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 15;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->timer * 13;
    g_ScratchPadVectors[0].vy    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[0].vz    = 0;
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    for (i = 1; i < 18; i++) {
        g_ScratchPad.cells.halves[7] = ((SELF(PartyMember)->param.timer + i) & 0xF) << 8;
        if RANDOM_MASK (1) {
            g_ScratchPad.cells.halves[0] = radius + (jitter_mask & rand());
        } else {
            g_ScratchPad.cells.halves[0] = radius - (jitter_mask & rand());
        }
        g_ScratchPadVectors[2].vx = 0;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx = 0;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[0].vy - band_height;
        g_ScratchPadVectors[3].vz = g_ScratchPadVectors[0].vz;
        setVector(&g_ScratchPadVectors[0], 0,
                  FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]), -(i << 6));
        setVector(&g_ScratchPadVectors[1], 0, g_ScratchPadVectors[0].vy - band_height, -(i << 6));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, g_ScratchPad.cells.halves[6], 1, g_ScratchPad.cells.halves[6]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
            setRGB3(prim, g_ScratchPad.cells.halves[6], 1, g_ScratchPad.cells.halves[6]);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy -= band_height;
        g_ScratchPadVectors[1].vy -= band_height;
        g_ScratchPadVectors[2].vy -= band_height;
        g_ScratchPadVectors[3].vy -= band_height;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.halves[6], 1, g_ScratchPad.cells.halves[6]);
        setRGB1(prim, 1, 1, 1);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, g_ScratchPad.cells.halves[6], 1, g_ScratchPad.cells.halves[6]);
            setRGB3(prim, 1, 1, 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy += band_height * 2;
        g_ScratchPadVectors[1].vy += band_height * 2;
        g_ScratchPadVectors[2].vy += band_height * 2;
        g_ScratchPadVectors[3].vy += band_height * 2;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.halves[6], 1, g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, g_ScratchPad.cells.halves[6], 1, g_ScratchPad.cells.halves[6]);
            setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy += band_height;
        g_ScratchPadVectors[1].vy += band_height;
        g_ScratchPadVectors[2].vy += band_height;
        g_ScratchPadVectors[3].vy += band_height;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, g_ScratchPad.cells.halves[6], 1, g_ScratchPad.cells.halves[6]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, g_ScratchPad.cells.halves[6], 1, g_ScratchPad.cells.halves[6]);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        g_ScratchPadVectors[0].vy -= band_height * 2;
    }
}

/* func_801F1C3C */
MATCH static void BMagic_AccessionGlowUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicAccessionGlowStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_AccessionSetGlowMatrix();
        BMagic_DrawGlowRingInner();
        BMagic_DrawGlowRingOuter();
        PopMatrix();
    }
}

/* func_801F1CCC */
MATCH void BMagic_AccessionGlowStart(void) {
    PartyMember* member = SELF(PartyMember);
    PartyMember* actor  = g_BattleEffectBattler;
    s32          z;

    member->pos.x.fixed = actor->pos.x.fixed;
    member->pos.y.fixed = actor->pos.y.fixed;
    z                   = actor->pos.z.fixed;
    member->arg.count   = 0x10;
    member->vars[2]     = 0x100;
    member->pos.z.fixed = z;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F1D28 */
MATCH void BMagic_AccessionGlowGrow(void) {
    PartyMember* member;
    s32          size;

    member          = SELF(PartyMember);
    size            = member->vars[2] + 0x80;
    member->vars[2] = size;
    if (size == 0x400) {
        member->header.step++;
    }
}

/* Best 7 differences: lui a0 at 0x801F1D60; adjust register allocation. */
/* func_801F1D60 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RiseUntilTimerZero.inc.c"

/* func_801F1DC0 */
MATCH static void BMagic_AccessionSetGlowMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    BMAGIC_SET_ACTOR_MATRIX();
}

/* The glow ring scratch: the inner radius, the outer radius and the shade, then the quad corners (g_ScratchPadVectors). */
#define GLOW_RING_INNER g_ScratchPad.cells.halves[1]
#define GLOW_RING_OUTER g_ScratchPad.cells.halves[2]
#define GLOW_RING_SHADE g_ScratchPad.cells.halves[5]

/* func_801F1E70 */
MATCH static void BMagic_DrawGlowRingInner(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;

    GFX_AddDitheredDrawMode(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    GLOW_RING_INNER           = SELF(PartyMember)->vars[2];
    GLOW_RING_OUTER           = SELF(PartyMember)->vars[2] + 0x40;
    GLOW_RING_SHADE           = SELF(PartyMember)->arg.count * 15;
    g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), GLOW_RING_OUTER);
    g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), GLOW_RING_OUTER);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(0), GLOW_RING_INNER), FIXED_MUL(rcos(0), GLOW_RING_INNER), 0);
    g_ScratchPadVectors[2].vz = 0;
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 64; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 6), GLOW_RING_OUTER);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 6), GLOW_RING_OUTER);
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 6), GLOW_RING_INNER);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 6), GLOW_RING_INNER);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, GLOW_RING_SHADE, GLOW_RING_SHADE, GLOW_RING_SHADE);
        setRGB1(prim, GLOW_RING_SHADE, GLOW_RING_SHADE, GLOW_RING_SHADE);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_G4));
    }
}

/* The outer half of the glow ring: the ring from 64 to 128 past the effect radius, fading out at its outer edge. */
/* func_801F2188 */
MATCH static void BMagic_DrawGlowRingOuter(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;

    GFX_AddDitheredDrawMode(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    GLOW_RING_INNER           = SELF(PartyMember)->vars[2] + 0x40;
    GLOW_RING_OUTER           = SELF(PartyMember)->vars[2] + 0x80;
    GLOW_RING_SHADE           = SELF(PartyMember)->arg.count * 15;
    g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), GLOW_RING_OUTER);
    g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), GLOW_RING_OUTER);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(0), GLOW_RING_INNER), FIXED_MUL(rcos(0), GLOW_RING_INNER), 0);
    g_ScratchPadVectors[2].vz = 0;
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 64; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 6), GLOW_RING_OUTER);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 6), GLOW_RING_OUTER);
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 6), GLOW_RING_INNER);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 6), GLOW_RING_INNER);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, GLOW_RING_SHADE, GLOW_RING_SHADE, GLOW_RING_SHADE);
        setRGB3(prim, GLOW_RING_SHADE, GLOW_RING_SHADE, GLOW_RING_SHADE);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_G4));
    }
}

/* D_801F24A4 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_AccessionDomeUpdate, BMagic_AccessionRayUpdate,
                                                                 BMagic_AccessionBandUpdate, BMagic_AccessionGlowUpdate,
                                                                 BMagic_AccessionSequenceUpdate};

/* D_801F24B8 */
PORT(const)
Callback g_BMagicAccessionDomeStepHandlers[BMAGIC_ACCESSION_DOME_STEP_COUNT] = {
    BMagic_AccessionDomeStart, BMagic_AccessionDomeGrow, BMagic_AccessionDomeSpawnRays,
    Effect_StepOnZeroTick,     BMagic_AccessionDomeDim,  BMagic_AccessionDomeEnd};

/* D_801F24D0 */
AccessionRayAngles g_BMagicAccessionRayAngles[BMAGIC_ACCESSION_RAY_COUNT] = {
    {208, 80 },
    {64,  104},
    {224, 112},
    {16,  88 },
    {0,   96 },
    {32,  72 },
    {208, 88 },
    {48,  100},
    {208, 96 },
    {64,  72 },
    {24,  108},
    {220, 88 },
    {16,  96 },
    {208, 110},
    {32,  72 },
    {8,   112}
};
