#include "magic098_03.h"
#include "overlays/bmagic/shared/BMagic_SpawnAtTargets.h"
#include "overlays/bmagic/shared/BMagic_DrawFlickerRing.h"

/* func_801EEC5C */
static void BMagic_LightningStart(void);

/* func_801EEC04 */
MATCH static void BMagic_LightningTask(void) {
    BMagic_DispatchTaskPair(BMagic_LightningStart, Effect_StartOnZeroTick);
}

/* func_801EEC5C */
MATCH static void BMagic_LightningStart(void) {
    u32          i;
    u32          slot;
    PartyMember* work;

    BMAGIC_SPAWN_AT_TARGETS(14);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEF84 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEFC8 */
MATCH static void BMagic_LightningBoltUpdate(void) {
    SYS_DISPATCH_BYTE((g_BMagicEffectModeHandlers + 1), SELF(PartyMember)->header.step);
    Battle_ProjectRange();
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrixRolled();
        BMagic_LightningBoltDrawBand(24, 32, 3);
        SELF(PartyMember)->param.timer += 8;
        BMagic_LightningBoltDrawBand(16, 80, 0xF);
        SELF(PartyMember)->param.timer += 2;
        BMagic_LightningBoltDrawArcs();
        SELF(PartyMember)->param.timer += 6;
        BMagic_LightningBoltDrawBand(16, 128, 0x1F);
        SELF(PartyMember)->param.timer -= 16;
        SELF(PartyMember)->screen_x.value += 24;
        BMagic_LightningBoltDrawFlash();
        SELF(PartyMember)->screen_x.value -= 48;
        BMagic_LightningBoltDrawFlash();
        PopMatrix();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndPickRandom.inc.c"

/* Counts up and, at sixteen, swaps the target battler's palette fade for a black one. */
/* func_801EF1B4 */
MATCH static void BMagic_LightningBoltRise(void) {
    PartyMember* battler;

    SELF(PartyMember)->timer = SELF(PartyMember)->timer + 4;
    SELF(PartyMember)->param.timer += 1;
    if (SELF(PartyMember)->timer == 16) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = (PartyMember*)&g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags((u8)(SELF(PartyMember)->sub.battler + 3), 0x10);
        } else {
            battler = &g_Game.members[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags(SELF(PartyMember)->sub.battler, 0x10);
        }
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF334 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ReleaseTarget.inc.c"

/* D_801F0340 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_LightningBoltUpdate, Effect_CountDownAndPickRandom, BMagic_LightningBoltRise, Effect_ReleaseTarget,
    Effect_CountDownByTwoAndEnd};

#include "overlays/bmagic/shared/Effect_CountDownByTwoAndEnd.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrixRolled.inc.c"

/* func_801EF5D4 */
MATCH void BMagic_LightningBoltDrawBand(s16 band_height, u16 radius, u16 jitter_mask) {
    POLY_G4* prim;
    s32      p;
    s32      flag;
    s32      tpage;
    s32      i;

    g_ScratchPad.cells.halves[0] = radius;
    g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->param.timer & 0x1F) << 7;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->timer * 15;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer * 2;
    g_ScratchPad.cells.halves[6] = band_height - RANDOM_MASK(3);
    g_ScratchPadVectors[0].vy    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[1]), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[0].vz    = 0;
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    for (i = 1; i < 18; i++) {
        g_ScratchPad.cells.halves[1] = ((SELF(PartyMember)->param.timer + i) & 0x1F) << 7;
        if RANDOM_MASK (1) {
            g_ScratchPad.cells.halves[0] = radius + (jitter_mask & rand());
        } else {
            g_ScratchPad.cells.halves[0] = radius - (jitter_mask & rand());
        }
        g_ScratchPad.cells.halves[5] = g_ScratchPad.cells.halves[6];
        g_ScratchPad.cells.halves[6] = band_height - RANDOM_MASK(3);
        g_ScratchPadVectors[2].vx    = 0;
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz    = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx    = 0;
        g_ScratchPadVectors[3].vy    = g_ScratchPadVectors[0].vy - g_ScratchPad.cells.halves[5] * 2;
        g_ScratchPadVectors[3].vz    = g_ScratchPadVectors[0].vz;
        setVector(&g_ScratchPadVectors[0], 0,
                  FIXED_MUL(rsin(g_ScratchPad.cells.halves[1]), g_ScratchPad.cells.halves[0]), -(i << 6));
        g_ScratchPadVectors[1].vx = 0;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[0].vy - g_ScratchPad.cells.halves[6] * 2;
        g_ScratchPadVectors[1].vz = -(i << 6);
        prim                      = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[2]);
        setRGB2(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[2]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy -= g_ScratchPad.cells.halves[6] * 2;
        g_ScratchPadVectors[1].vy -= g_ScratchPad.cells.halves[6];
        g_ScratchPadVectors[2].vy -= g_ScratchPad.cells.halves[5] * 2;
        g_ScratchPadVectors[3].vy -= g_ScratchPad.cells.halves[5];
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[2]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[2]);
        setRGB3(prim, 1, 1, 1);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy += g_ScratchPad.cells.halves[6] * 4;
        g_ScratchPadVectors[1].vy += g_ScratchPad.cells.halves[6] * 3;
        g_ScratchPadVectors[2].vy += g_ScratchPad.cells.halves[5] * 4;
        g_ScratchPadVectors[3].vy += g_ScratchPad.cells.halves[5] * 3;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[2]);
        setRGB1(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[2]);
        setRGB3(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy += g_ScratchPad.cells.halves[6];
        g_ScratchPadVectors[1].vy += g_ScratchPad.cells.halves[6] * 2;
        g_ScratchPadVectors[2].vy += g_ScratchPad.cells.halves[5];
        g_ScratchPadVectors[3].vy += g_ScratchPad.cells.halves[5] * 2;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[2]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[2]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        g_ScratchPadVectors[0].vy -= g_ScratchPad.cells.halves[6] * 3;
    }
}

/* Draws the lightning bolt of the effect as LINE_G2 segments under one draw mode chosen by the graph type. */
/* func_801EFE24 */
MATCH void BMagic_LightningBoltDrawArcs(void) {
    LINE_G2* prim;
    s16*     d;
    s16*     cell;
    s16*     vec;
    s32      p;
    s32      flag;
    u8       page;
    s32      tpage;
    s32      i;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    d                            = &g_ScratchPadHalves;
    vec                          = g_ScratchPadVectorHalves;
    d[0]                         = 0x80;
    g_ScratchEntryWord           = ((SELF(PartyMember)->param.timer + 2) & 0xF) << 8;
    g_ScratchPadHalf4            = SELF(PartyMember)->timer;
    i                            = 1;
    g_ScratchPad.cells.halves[2] = RANDOM_MASK(0x3F);
    vec[0]                       = 0;
    g_ScratchPadVectors[0].vy    = FIXED_MUL(rsin(g_ScratchEntryWord), d[0]);
    g_ScratchPadVectors[0].vz    = 0;
    if (i < g_ScratchPadHalf4) {
        cell = d + 1;
        do {
            prim = GFX_CURSOR(LINE_G2);
            SetLineG2(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers(g_ScratchPadVectors, (s32*)&prim->x0, &p, &flag);
            if RANDOM_MASK (1) {
                g_ScratchPadHalves = RANDOM_MASK(0x1F) + 0xA0;
            } else {
                g_ScratchPadHalves = 0xA0 - RANDOM_MASK(0x1F);
            }
            page    = (SELF(PartyMember)->param.timer + i + 2) & 0xF;
            vec[0]  = 0;
            cell[0] = page << 8;
            vec[1]  = FIXED_MUL(rsin(page << 8), cell[-1]);
            vec[2]  = -(i << 6);
            RotTransPers((SVECTOR*)vec, (s32*)&prim->x1, &p, &flag);
            setRGB0(prim, cell[1], cell[1], 32);
            cell[1] = (rand() + 0x40) & 0x3F;
            setRGB1(prim, cell[1], cell[1], 32);
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(LINE_G2));
            i++;
        } while (i < cell[3]);
    }
}

/* func_801F00C4 */
MATCH void BMagic_LightningBoltDrawFlash(void) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    BMAGIC_DRAW_FLICKER_RING(15, 15, 12);
}
