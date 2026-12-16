#include "magic060_00.h"
#include "hooks/viewport.h"

#define BMAGIC_IDENTIFY_DIM_STEP_COUNT    4
#define BMAGIC_IDENTIFY_SQUARE_STEP_COUNT 4

static PORT(const) Callback s_BMagicIdentifyDimStepHandlers[BMAGIC_IDENTIFY_DIM_STEP_COUNT];
static PORT(const) Callback s_BMagicIdentifySquareStepHandlers[BMAGIC_IDENTIFY_SQUARE_STEP_COUNT];

/* func_801EFF44 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_IdentifyDimDraw(void);
static void BMagic_IdentifySquareDraw(void);

/* func_801EFF88 */
MATCH static void BMagic_IdentifyDimUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(s_BMagicIdentifyDimStepHandlers, BMagic_IdentifyDimDraw)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ClearTimerNextStep.inc.c"

/* func_801F0030 */
MATCH static void BMagic_IdentifyDimIn(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x10) {
        g_BattleEffectBattler->param.timer = 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0090 */
MATCH static void BMagic_IdentifyDimHold(void) {
    PartyMember* work;

    MAGIC060_ADVANCE_AT_EFFECT_PARAM(0x83);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* The shade the screen tile fades to. */
#define SCREEN_SHADE g_ScratchPad.cells.words[1]

/* func_801F012C */
MATCH static void BMagic_IdentifyDimDraw(void) {
    TILE* tile;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    tile->w      = HOOK_VIEWPORT_WIDTH();
    tile->y0     = 0;
    tile->x0     = HOOK_VIEWPORT_LEFT();
    tile->h      = SCREEN_HEIGHT;
    SCREEN_SHADE = SELF(PartyMember)->arg.count;
    setRGB0(tile, SCREEN_SHADE, SCREEN_SHADE, SCREEN_SHADE);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(TILE));
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801F0254 */
MATCH static void BMagic_IdentifySquareUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(s_BMagicIdentifySquareStepHandlers, BMagic_IdentifySquareDraw)}

/* func_801F02CC */
MATCH static void BMagic_IdentifySquareWait(void) {
    if (g_BattleEffectBattler->param.timer == 1) {
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F031C */
MATCH static void BMagic_IdentifySquareSpin(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x1E) {
        g_BattleEffectBattler->param.timer = 2;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F037C */
MATCH static void BMagic_IdentifySquareHold(void) {
    PartyMember* work;

    MAGIC060_ADVANCE_AT_EFFECT_PARAM(0x83);
}

/* func_801F03BC */
MATCH static void BMagic_IdentifyEffectEnd(void) {
    PartyMember* active;

    SELF(PartyMember)->arg.count = SELF(PartyMember)->arg.count - 2;
    if (SELF(PartyMember)->arg.count == 0) {
        active              = g_BattleEffectBattler;
        active->param.timer = active->param.timer - 1;
        Effect_Reset();
    }
}

/* Draws the turning grey square at the screen centre: four corners a quarter turn apart on a circle that grows with byte 0x09, shaded by a third of it. */
/* func_801F0428 */
MATCH static void BMagic_IdentifySquareDraw(void) {
    POLY_G4* prim;
    u8       shade;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    prim                        = GFX_BeginPolyG4(1);
    g_ScratchPad.cells.words[0] = SELF(PartyMember)->arg.count * 3 + 18;
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->arg.count + 6) & 0x1F) << 7;
    setXY0(prim, FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_WIDTH,
           FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_HEIGHT);
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->arg.count + 14) & 0x1F) << 7;
    prim->x1 = FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_WIDTH;
    prim->y1 = FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_HEIGHT;
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->arg.count + 30) & 0x1F) << 7;
    prim->x2 = FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_WIDTH;
    prim->y2 = FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_HEIGHT;
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->arg.count + 22) & 0x1F) << 7;
    prim->x3 = FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_WIDTH;
    prim->y3 = FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_HEIGHT;
    shade    = SELF(PartyMember)->arg.count / 3;
    g_ScratchPad.cells.words[1] = shade * 6;
    GFX_SET_RGB_ALL(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801F07E8 */
MATCH static void BMagic_IdentifyFadeUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicIdentifyFadeStepHandlers, step, g_Self);
}

/* func_801F082C */
MATCH void BMagic_IdentifyFadeStart(void) {
    PartyMember** actor;

    actor = &g_Battle.selected_actor;
    GFX_PaletteFreeFadeTarget(*actor);
    SELF(PartyMember)->param.timer = GFX_PaletteAllocFade(*actor, 0, 0, 0, 1);
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F08B8 */
MATCH void BMagic_IdentifyFadeUp(void) {
    if (g_FrameCount & 1) {
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.r += 1;
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.g += 1;
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.b += 1;
    }
    if (g_PaletteFades[SELF(PartyMember)->param.timer].offset.r == 8) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F09E0 */
MATCH void BMagic_IdentifyFadeDown(void) {
    if (g_FrameCount & 1) {
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.r -= 1;
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.g -= 1;
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.b -= 1;
    }
    if (g_PaletteFades[SELF(PartyMember)->param.timer].offset.r == 0) {
        SELF(PartyMember)->header.step = 1;
    }
    if (g_BattleEffectBattler->param.timer & 0x80) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* D_801F0BB0 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_IdentifyDimUpdate, BMagic_IdentifySquareUpdate,
                                                                 BMagic_IdentifyFadeUpdate};
/* D_801F0BBC */
static PORT(const) Callback s_BMagicIdentifyDimStepHandlers[BMAGIC_IDENTIFY_DIM_STEP_COUNT] = {
    Effect_ClearTimerNextStep, BMagic_IdentifyDimIn, BMagic_IdentifyDimHold, Effect_TickOnTimerZero};
/* D_801F0BCC */
static PORT(const) Callback s_BMagicIdentifySquareStepHandlers[BMAGIC_IDENTIFY_SQUARE_STEP_COUNT] = {
    BMagic_IdentifySquareWait, BMagic_IdentifySquareSpin, BMagic_IdentifySquareHold, BMagic_IdentifyEffectEnd};
