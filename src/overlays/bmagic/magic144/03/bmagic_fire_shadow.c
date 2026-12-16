/* magic144: code that recurs in other battle magic overlays. */
#include "magic144_03.h"

#define BMAGIC_WALL_OF_FIRE_SLOT_MODE_COUNT  2
#define BMAGIC_WALL_OF_FIRE_FLAME_STEP_COUNT 4
#define BMAGIC_WALL_OF_FIRE_GLOW_STEP_COUNT  4

static Callback s_BMagicWallOfFireSlotModeHandlers[BMAGIC_WALL_OF_FIRE_SLOT_MODE_COUNT];
static Callback s_BMagicWallOfFireFlameStepHandlers[BMAGIC_WALL_OF_FIRE_FLAME_STEP_COUNT];
static Callback s_BMagicWallOfFireGlowStepHandlers[BMAGIC_WALL_OF_FIRE_GLOW_STEP_COUNT];

static void Effect_DrawFlameColumn(void);
static void BMagic_WallOfFireDrawGlow(void);

/* func_801EF294 */
MATCH void BMagic_WallOfFireDrawShadow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = 0x180;
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    if (SELF(PartyMember)->arg.count < 16) {
        g_ScratchPad.cells.halves[7] = SELF(PartyMember)->arg.count << 3;
    } else {
        g_ScratchPad.cells.halves[7] = 0x80;
    }

    for (i = 1; i < 9; i++) {
        prim                      = GFX_BeginPolyG3(1);
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF510 */
MATCH void BMagic_WallOfFireSlotUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicWallOfFireSlotModeHandlers, mode, g_Self);
}

/* func_801EF554 */
MATCH static void BMagic_WallOfFireFlameUpdate(void){
    BMAGIC_DISPATCH_PROJECT_AND_DRAW(s_BMagicWallOfFireFlameStepHandlers, Effect_DrawFlameColumn)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartAtTarget.inc.c"

/* func_801EF654 */
MATCH static void BMagic_WallOfFireFlameGrow(void) {
    EFFECT_ADVANCE_AT_COUNT(4, 0x11);
}

/* func_801EF818 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_FlameColumn.inc.c"

/* func_801EF818 */

/* func_801EFF74 */
MATCH static void BMagic_WallOfFireGlowUpdate(void) {
    PartyMember* work;
    u16          x;
    u16          y;

    SYS_DISPATCH_BYTE(s_BMagicWallOfFireGlowStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        work = SELF(PartyMember);
        if (work->param.timer == 1) {
            x = work->screen_x.value - BMAGIC_WALL_OF_FIRE_GLOW_DRIFT_X;
            y = work->screen_y.value;
        } else {
            x = work->screen_x.value + BMAGIC_WALL_OF_FIRE_GLOW_DRIFT_X;
            y = work->screen_y.value;
        }
        y -= BMAGIC_WALL_OF_FIRE_GLOW_RISE_Y;
        work->screen_x.value = x;
        work->screen_y.value = y;
        BMagic_WallOfFireDrawGlow();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_AppearAtTarget.inc.c"

/* func_801F00A0 */
MATCH static void BMagic_WallOfFireGlowGrow(void) {
    EFFECT_ADVANCE_AT_COUNT(2, 0x10);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickSteps.inc.c"

/* func_801F01D0 */
MATCH static void BMagic_WallOfFireDrawGlow(void) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    g_ScratchPad.cells.halves[0] = RANDOM_MASK(0xF) + 0x40;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->arg.count * 10;
    for (i = 0; i < 8; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), g_ScratchPad.cells.halves[0]));
        setRGB0(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7] / 5, g_ScratchPad.cells.halves[7] / 5);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* func_801F046C */

/* D_801F04D4 */
Callback g_BMagicWallOfFireTargetStepHandlers[BMAGIC_WALL_OF_FIRE_TARGET_STEP_COUNT] = {
    BMagic_WallOfFireTargetSpawn, BMagic_WallOfFireTargetHit, Effect_StepOnOwnTickFlag, BMagic_WallOfFireTargetEnd};

/* D_801F04E4 */
static Callback s_BMagicWallOfFireSlotModeHandlers[BMAGIC_WALL_OF_FIRE_SLOT_MODE_COUNT] = {BMagic_WallOfFireFlameUpdate,
                                                                                           BMagic_WallOfFireGlowUpdate};

/* D_801F04EC */
static Callback s_BMagicWallOfFireFlameStepHandlers[BMAGIC_WALL_OF_FIRE_FLAME_STEP_COUNT] = {
    Effect_StartAtTarget, BMagic_WallOfFireFlameGrow, Effect_FlameColumnRise, Effect_CountDownByTwoEndAtOne};

/* D_801F04FC */
static Callback s_BMagicWallOfFireGlowStepHandlers[BMAGIC_WALL_OF_FIRE_GLOW_STEP_COUNT] = {
    Effect_AppearAtTarget, BMagic_WallOfFireGlowGrow, Effect_StepOnTickFlag, Effect_TickCounter};

/* D_801F050C */
BattleEffect g_BMagicWallOfFireEffects[BMAGIC_WALL_OF_FIRE_EFFECT_COUNT] = {0};
