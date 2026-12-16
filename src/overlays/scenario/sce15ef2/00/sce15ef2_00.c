/* sce15ef2: one source file; the bytes show no boundary inside this image. */
#include "sce15ef2_00.h"

/* D_801D0C00 */
const u32 g_SceneOverlayHeader = 0X011C;

static void Scene_Scenario15GlowDraw(WorldPos* pos, s16 y, s32 mode);
static void Scene_ClearScanBars(void);
static void Scene_ClaimScanBar(void);
static u8   Scene_UpdateScanBars(s32 y);
static void Scene_Scenario15EllipseDraw(s16 half_width, s16 half_height, u8 shade);

/* func_801D0C04 */
MATCH static void Scene_Scenario15GlowUpdate(void) {
    g_SceneEntityDispatch[SELF(Actor)->header.mode]();
    if (SELF(Actor)->header.mode != 0) {
        Scene_Scenario15GlowDraw(&SELF(Actor)->pos, (s16)SELF(Actor)->vel.x, 7);
    }
}

/* func_801D0C70 */
MATCH void Scene_Scenario15GlowStart(void) {
    Actor* work;
    Actor* step;

    work        = SELF(Actor);
    work->timer = 16;
    step        = SELF(Actor);
    work->vel.x = 0;
    step->header.mode++;
}

/* func_801D0CA0 */
MATCH void Scene_Scenario15GlowGrow(void) {
    Actor* work;
    u8     timer;

    work        = SELF(Actor);
    timer       = work->timer - 1;
    work->vel.x = work->vel.x + 0x10;
    work->timer = timer;
    if (timer == 0) {
        SELF(Actor)->timer       = 32;
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801D0D00 */
MATCH void Scene_Scenario15GlowHold(void) {
    u8 timer;

    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        SELF(Actor)->timer       = 16;
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801D0D5C */
MATCH void Scene_Scenario15GlowShrink(void) {
    Actor* work;
    u8     timer;

    work        = SELF(Actor);
    timer       = work->timer - 1;
    work->vel.x = work->vel.x - 0x10;
    work->timer = timer;
    if (timer == 0) {
        Actor_Clear();
    }
}

/* func_801D0DA4 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_Scenario15Scan.inc.c"

/* func_801D0E30 */
MATCH void Scene_Scenario15ScanSpawn(void) {
    u8 timer;

    timer = SELF(Actor)->timer;
    if (timer == 0) {
        Scene_ClaimScanBar();
        SELF(Actor)->timer = RANDOM_MASK(0xF) + 24;
    } else {
        SELF(Actor)->timer = timer - 1;
    }
    Scene_UpdateScanBars(240);
    if (g_ScriptVars[0] == 14) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D0EC4 */
MATCH void Scene_Scenario15ScanDrain(void) {
    if (!(Scene_UpdateScanBars(240) & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801D0EF8 */
MATCH static void Scene_Scenario15EllipseUpdate(void) {
    SYS_DISPATCH_TASK(g_SceneScenario15EllipseModeHandlers, mode, g_Self);
    if (SELF(Actor)->header.mode != 0) {
        Scene_Scenario15EllipseDraw((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, 0x80);
    }
}

/* func_801D0F68 */
MATCH void Scene_Scenario15EllipseStart(void) {
    Actor* work;

    work                     = SELF(Actor);
    work->timer              = 10;
    work->screen_x           = 0;
    work->screen_y           = 0;
    SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
}

/* func_801D0F9C */
MATCH void Scene_Scenario15EllipseGrow(void) {
    Actor* work;
    u8     timer;

    work           = SELF(Actor);
    timer          = work->timer - 1;
    work->timer    = timer;
    work->screen_x = work->screen_x + 0x15;
    work->screen_y = work->screen_y + 9;
    if (timer == 0) {
        SELF(Actor)->timer       = 90;
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801D1008 */
MATCH void Scene_Scenario15EllipseHold(void) {
    if (g_ScriptVars[0] == 9) {
        SELF(Actor)->timer       = 30;
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801D1050 */
MATCH void Scene_Scenario15EllipseShrink(void) {
    Actor* work;
    u8     timer;

    work           = SELF(Actor);
    timer          = work->timer - 1;
    work->timer    = timer;
    work->screen_x = work->screen_x - 7;
    work->screen_y = work->screen_y - 3;
    if (timer == 0) {
        Actor_Clear();
    }
}

/* func_801D10A4 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_Scenario15RedGradientUpdate.inc.c"

/* func_801D10E8 */
MATCH void Scene_Scenario15RedGradientStart(void) {
    Actor* work;

    work        = SELF(Actor);
    work->timer = 16;
    work        = SELF(Actor);
    work->header.mode++;
}

/* func_801D1118 */
MATCH void Scene_Scenario15RedGradientFadeIn(void) {
    Scene_DrawRedGradient(-(SELF(Actor)->timer << 4) & BYTE_MASK);
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D11A4 */
MATCH void Scene_Scenario15RedGradientFadeOut(void) {
    u8 timer;

    SCENE_RED_GRADIENT_FADE(timer, 0x10, 4);
}

/* func_801D1218 */
MATCH static void Scene_Scenario15GlowDraw(WorldPos* pos, s16 y, s32 mode) {
    DVECTOR  screen;
    DVECTOR  point;
    DVECTOR  size;
    DVECTOR  scale;
    MATRIX   camera;
    POLY_G3* prim;
    s32      angle;
    s32      i;

    GFX_AddDitheredDrawMode(GFX_LAYER_BACKDROP, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x2C0, 0x100));
    Camera_SetMatrix(&camera);
    Camera_ProjectPoint((s32*)pos, &screen);
    size.vx = size.vy = y;
    Game_ProjectWorldPoint((s32*)pos, &size, &scale);
    scale.vx += g_FrameCount & 1;
    point.vx = screen.vx + scale.vx;
    point.vy = screen.vy;
    angle    = 0;
    i        = 0;
    do {
        prim = GFX_BeginPolyG3(0);
        setXY2(prim, screen.vx, screen.vy, point.vx, point.vy);
        angle += 128;
        point.vx = screen.vx + FIXED_MUL((s16)scale.vx, rcos((u16)angle));
        point.vy = screen.vy + FIXED_MUL((s16)scale.vx, rsin((u16)angle));
        prim->x2 = point.vx;
        prim->y2 = point.vy;
        setRGB0(prim, (mode & 4) << 5, (mode & 2) << 6, (mode & 1) << 7);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G3));
        i++;
    } while ((i & BYTE_MASK) < 32U);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_ScanBars.inc.c"

/* func_801D17A0 */
MATCH static void Scene_Scenario15EllipseDraw(s16 half_width, s16 half_height, u8 shade) {
    POLY_G3* prim;
    u16      tpage;
    s32      phase;
    u16      angle;
    u8       parity;
    u8       i;
    s16      next[VEC2_AXIS_COUNT];

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BACKDROP, tpage);
    parity  = (g_FrameCount & 1) << 2;
    phase   = 0x800;
    next[0] = FIXED_MUL(half_width, rcos(phase)) + 0xA0 + parity;
    next[1] = FIXED_MUL(half_height, rsin(phase)) + 0xF0 + parity;
    i       = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, 0xA0, 0xF0);
        phase += 0x40;
        prim->x1 = next[0];
        prim->y1 = next[1];
        angle    = phase;
        next[0]  = FIXED_MUL(half_width, rcos(angle)) + 0xA0 + parity;
        next[1]  = FIXED_MUL(half_height, rsin(angle)) + 0xF0 + parity;
        prim->x2 = next[0];
        prim->y2 = next[1];
        setRGB0(prim, shade, shade >> 2, shade >> 2);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G3));
        i++;
    } while (i < 0x20);
}

#include "overlays/scenario/shared/Scene_DrawRedGradient.inc.c"

/* D_801D1B1C */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] = {Scene_Scenario15GlowStart, Scene_Scenario15GlowGrow,
                                                               Scene_Scenario15GlowHold, Scene_Scenario15GlowShrink};
/* D_801D1B2C */
PORT(const)
Callback g_SceneScenario15ScanModeHandlers[SCE15EF2_SCENARIO15_SCAN_MODE_HANDLERS_COUNT] = {
    Scene_EndScan, Scene_Scenario15ScanSpawn, Scene_Scenario15ScanDrain};
/* D_801D1B38 */
PORT(const)
Callback g_SceneScenario15EllipseModeHandlers[SCE15EF2_SCENARIO15_ELLIPSE_MODE_HANDLERS_COUNT] = {
    Scene_Scenario15EllipseStart, Scene_Scenario15EllipseGrow, Scene_Scenario15EllipseHold,
    Scene_Scenario15EllipseShrink};
/* D_801D1B48 */
PORT(const)
Callback g_SceneScenario15RedGradientModeHandlers[SCE15EF2_SCENARIO15_RED_GRADIENT_MODE_HANDLERS_COUNT] = {
    Scene_Scenario15RedGradientStart, Scene_Scenario15RedGradientFadeIn, Scene_Scenario15RedGradientFadeOut};
