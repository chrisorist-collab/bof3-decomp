/* magic222: code that recurs in other battle magic overlays. */
#include "magic222_03.h"

#include "overlays/bmagic/shared/BMagic_FireSparkPlace.inc.c"

static void BMagic_CombustionDrawWave(void);

#include "overlays/bmagic/shared/BMagic_FireSparkExpand.inc.c"
#include "overlays/bmagic/shared/BMagic_FireSparkFade.inc.c"

/* func_801EFF7C */
MATCH void BMagic_CombustionSparkFly(void) {
    BMAGIC_FIRE_SPARK_EXPAND(1);
}

/* func_801F0070 */
MATCH void BMagic_CombustionSparkEnd(void) {
    BMAGIC_FIRE_SPARK_FADE(g_BattleEffectBattler->param.timer, Effect_Reset);
}

/* func_801F0168 */
MATCH void BMagic_CombustionSetSparkMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    BMAGIC_SET_ACTOR_MATRIX();
}

/* func_801F0218 */
MATCH void BMagic_CombustionDrawSpark(void) {
    POLY_FT4* prim;
    u16*      clut;
    s32       depth;
    s32       flag;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[0] = 0x100;
    g_ScratchPadHalf5            = SELF(PartyMember)->timer << 3;
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(1536), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(1536), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rcos(3584), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(3584), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(2560), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(2560), g_ScratchPad.cells.halves[0]), 0);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    clut  = &prim->clut;
    *clut = GetClut(0, 482);
    setUVWH(prim, 0, 128, 32, 32);
    setRGB0(prim, g_ScratchPadHalf5, g_ScratchPadHalf5, g_ScratchPadHalf5);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_FT4));
}

/* func_801F0504 */
MATCH void BMagic_CombustionWaveUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicCombustionWaveStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_CombustionDrawWave();
        BMagic_CombustionDrawWave();
    }
}

/* func_801F0584 */
MATCH void BMagic_CombustionWavePlace(void) {
    PartyMember* src;

    src                               = g_BattleEffectBattler;
    SELF(PartyMember)->screen_x.value = src->screen_x.value;
    SELF(PartyMember)->screen_y.value = src->screen_y.value;
    Battle_ApplyDamageFlags(g_Battle.target_selector, 16);
    SELF(PartyMember)->param.timer = 8;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 4;
    SELF(PartyMember)->header.step += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpByTwoAndStep.inc.c"

/* func_801F066C */
MATCH void BMagic_CombustionWaveWait(void) {
    u8 timer;

    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 0) {
        SELF(PartyMember)->timer       = 16;
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801F06C8 */
MATCH void BMagic_CombustionWaveRise(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->param.timer += 4;
    work = SELF(PartyMember);
    work->timer--;
    if (work->timer == 0) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801F0730 */
MATCH void BMagic_CombustionWaveEnd(void) {
    PartyMember* work;
    PartyMember* active;
    u8           count;

    work = SELF(PartyMember);
    work->param.timer += 4;
    work            = SELF(PartyMember);
    count           = work->arg.count - 1;
    work->arg.count = count;
    if (count == 0) {
        active = g_BattleEffectBattler;
        active->param.timer--;
        Effect_Reset();
    }
}

/* func_801F07A8 */
MATCH static void BMagic_CombustionDrawWave(void) {
    POLY_G4*     prim;
    PartyMember* work;
    s32          tpage;
    s32          i;
    s16          x;
    s16          y;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    work                         = SELF(PartyMember);
    g_ScratchPad.cells.halves[0] = work->param.timer;
    g_ScratchPad.cells.halves[1] = work->param.timer * 2;
    g_ScratchPad.cells.halves[5] = work->arg.count * 15;
    g_ScratchPad.cells.halves[6] = work->arg.count * 8;
    g_ScratchPad.cells.halves[7] = work->arg.count * 8;
    x                            = work->screen_x.value - 0x100;
    y                            = work->screen_y.value;
    for (i = 0; (u32)(i & BYTE_MASK) < 32; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x, y + FIXED_MUL(rsin((i & BYTE_MASK) << 6), g_ScratchPad.cells.halves[0]));
        prim->x2 = x;
        prim->y2 = y;
        prim->x1 = x + 16;
        prim->y1 = y + FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 6), g_ScratchPad.cells.halves[0]);
        prim->x3 = x + 16;
        prim->y3 = y;
        setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB1(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));

        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x, y + FIXED_MUL(rsin((i & BYTE_MASK) << 6), g_ScratchPad.cells.halves[1]));
        prim->x2 = x;
        prim->y2 = y + FIXED_MUL(rsin((i & BYTE_MASK) << 6), g_ScratchPad.cells.halves[0]);
        prim->x1 = x + 16;
        prim->y1 = y + FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 6), g_ScratchPad.cells.halves[1]);
        prim->x3 = x + 16;
        prim->y3 = y + FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 6), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));

        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x, y - FIXED_MUL(rsin((i & BYTE_MASK) << 6), g_ScratchPad.cells.halves[0]));
        prim->x2 = x;
        prim->y2 = y;
        prim->x1 = x + 16;
        prim->y1 = y - FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 6), g_ScratchPad.cells.halves[0]);
        prim->x3 = x + 16;
        prim->y3 = y;
        setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB1(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));

        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x, y - FIXED_MUL(rsin((i & BYTE_MASK) << 6), g_ScratchPad.cells.halves[1]));
        prim->x2 = x;
        prim->y2 = y - FIXED_MUL(rsin((i & BYTE_MASK) << 6), g_ScratchPad.cells.halves[0]);
        prim->x1 = x + 16;
        prim->y1 = y - FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 6), g_ScratchPad.cells.halves[1]);
        prim->x3 = x + 16;
        prim->y3 = y - FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 6), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));

        x += 16;
    }
}
