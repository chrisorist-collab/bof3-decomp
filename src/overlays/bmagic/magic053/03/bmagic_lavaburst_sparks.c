/* magic053: code that recurs in other battle magic overlays. */
#include "magic053_03.h"

#include "overlays/bmagic/shared/BMagic_FireSparkPlace.inc.c"

#include "overlays/bmagic/shared/BMagic_FireSparkExpand.inc.c"
#include "overlays/bmagic/shared/BMagic_FireSparkFade.inc.c"

/* func_801EFF24 */
MATCH void BMagic_LavaburstSparkExpand(void) {
    BMAGIC_FIRE_SPARK_EXPAND(2);
}

/* func_801F0018 */
MATCH void BMagic_LavaburstSparkFade(void) {
    BMAGIC_FIRE_SPARK_FADE(g_BattleEffectBattler->pick.vars, Actor_Clear);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801F01C0 */
MATCH void BMagic_LavaburstRecordDraw(void) {
    POLY_FT4* prim;
    u16*      clut;
    s32       depth;
    s32       flag;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[0] = 0x100;
    g_ScratchPadHalf5            = SELF(PartyMember)->timer * 6;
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
    GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_FT4));
}

/* func_801F0494 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F04F8 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"
