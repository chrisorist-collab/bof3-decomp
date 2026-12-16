/* area121: code that recurs in other area overlays. */
#include "hooks/viewport.h"
#include "area121_14.h"
#include "overlays/area/shared/Area_UpdateTorchGauge.h"

static void Area_UpdateRunGauge(void);
static void Area_SteelBeachWalkLeaderStep(void);
static u8   Area_StartTurn(s32 direction, s32 previous);
static void Area_InteractStep(void);
static bool Area_TryFreeFacingStep(void);
static bool Area_GameRequestMenuOnInput(void);
static void Area_ActorStopMoving(void);
static bool Area_ActorTurnByPad(void);
static void Area_UpdatePanelRun(void);

/* func_801F4B00 */
MATCH static void Area_UpdateStepGauge(void) {
    (*g_AreaStepGaugeStepHandlers[SELF(Actor)->header.step])();
    Area_UpdateRunGauge();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_WalkByPad.inc.c"

static bool Area_TestViewInput(void);

/* func_801F4B4C */
MATCH void Area_SteelBeachWalkLeaderByPad(s32 input) {
    AREA_WALK_BY_PAD(Area_TryFreeFacingStep, Area_TestViewInput, Area_InteractStep);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorFacingToward.inc.c"

/* func_801F5028 */
MATCH static u8 Area_TurnToFreeFacing(s32 x, s32 y, u8 dir) {
    s32 tries;

    if (dir != 0xFF) {
        tries                  = 0;
        SELF(Actor)->direction = Area_ActorFacingToward(x, y, dir);
        do {
            if (Actor_StepWalk() == 0 && Actor_FindInRange(x, y, 0) == -1) {
                break;
            }
            SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
            tries++;
        } while (tries < 8);
        if (tries < 8) {
            return 1;
        }
    }
    return 0;
}

/* func_801F50F4 */
/* func_801F5268 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_InteractSteps.inc.c"

/* func_801F50F4 */

/* func_801F5268 */

/* func_801F5324 */
MATCH void Area_SteelBeachStepLeaderMove(void) {
    u8     count;
    Actor* work;

    g_Game.current->u.field.mode.unsigned_value = 1;
    work                                        = SELF(Actor);
    count                                       = work->timer;
    if (count == 0) {
        Area_SteelBeachWalkLeaderStep();
    } else {
        work->timer = count - 1;
        Actor_MovementUpdate();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_WalkStep.inc.c"

/* func_801F5380 */
MATCH static void Area_SteelBeachWalkLeaderStep(void) {
    AREA_WALK_STEP(Area_SteelBeachWalkLeaderByPad);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_GameRequestMenuOnInput.inc.c"

/* func_801F55EC */
MATCH static bool Area_TestViewInput(void) {
    if (g_Game.flags & 0x2000) {
        return 0;
    }
    if ((g_Game.input & g_InputMasks[WORLD_INPUT_VIEW]) == 0) {
        return 0;
    }
    g_GameRequest            = GAME_REQUEST_CAMERA_LOOK;
    SELF(Actor)->header.step = 0;
    return 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunGauge.inc.c"

/* func_801F5918 */
MATCH static void Area_RunTorchMode(void) {
    SYS_DISPATCH_BYTE(g_AreaSteelBeachMapTorchModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_TorchGaugeDraw.inc.c"

/* func_801F5B90 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_TorchTurnUpdate.inc.c"

/* func_801F6068 */
MATCH void Area_WaitAndDrawRisingQuad(void) {
    u8 count;

    count = SELF(Actor)->counter;
    if (count == 0) {
        SELF(Actor)->pos.x.fixed = g_Game.members[0].pos.x.fixed;
        SELF(Actor)->pos.y.fixed = g_Game.members[0].pos.y.fixed;
        SELF(Actor)->pos.z.fixed = g_Game.members[0].pos.z.fixed + TO_COORD(128);
        Area_DrawRisingGroundQuad();
        SELF(Actor)->header.mode += 1;
        return;
    }
    SELF(Actor)->counter = count - 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawRisingGroundQuad.inc.c"

/* func_801F60F4 */
MATCH void Area_DrawRisingGroundQuad(void) {
    AREA_DRAW_RISING_GROUND_QUAD();
}

/* func_801F6390 */
MATCH void Area_SteelBeachDrawSkyGradient(void) {
    s32      tpage;
    POLY_G4* poly;

    if (g_AreaSceneMode == 0) {
        return;
    }
    if (g_AreaSceneMode >= 3) {
        return;
    }
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BACKDROP, tpage);
    poly = GFX_CURSOR(POLY_G4);
    SetPolyG4(poly);
    SetSemiTrans(poly, 0);
    setXY4(poly, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(),
           g_AreaSteelBeachMapSkyHeights[g_AreaSceneMode], HOOK_VIEWPORT_RIGHT(),
           g_AreaSteelBeachMapSkyHeights[g_AreaSceneMode]);
    poly->r1 = 0x48;
    poly->r0 = 0x48;
    poly->g1 = 0x38;
    poly->g0 = 0x38;
    poly->b1 = 0xFF;
    poly->b0 = 0xFF;
    poly->b3 = 0xFF;
    poly->b2 = 0xFF;
    poly->g3 = 0xFF;
    poly->g2 = 0xFF;
    poly->r3 = 0xFF;
    poly->r2 = 0xFF;
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}
