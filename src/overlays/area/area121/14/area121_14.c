#include "area121_14.h"
#include "overlays/area/shared/world_cloud.h"
#include "hooks/viewport.h"
#include "overlays/area/shared/Area_UpdateTorchGauge.h"

/* area121: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C3C */
MATCH void Area_SteelBeachUpdateCamera(void) {
    SYS_DISPATCH_BYTE(g_AreaSteelBeachMapCameraStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F2C80 */
MATCH void Area_SteelBeachCameraStart(void) {
    g_AreaCameraOffsetZ  = -0x424;
    SELF(Actor)->vars[1] = 1;
    g_ScriptState->cursor -= 2;
}

/* func_801F2CBC */
MATCH void Area_SteelBeachCameraApproach(void) {
    if (g_AreaCameraOffsetZ < 0x5DC) {
        g_AreaCameraOffsetZ += 0x40;
        g_ScriptState->cursor -= 2;
    } else {
        g_AreaCameraOffsetZ  = 0x5DC;
        SELF(Actor)->vars[1] = 0;
    }
    g_AreaCameraRefreshCount = 2;
}

/* func_801F2D30 */
MATCH void Area_SteelBeachTriggerScenarioStep4(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    g_CurrentActor->script_index  = 0;
    g_CurrentActor->script_cursor = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x17));
    Game_SetScriptActive();
    *g_ScriptVars            = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 4;
}

/* func_801F2DC0 */
MATCH void Area_SteelBeachSpawnEffectBA(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0xBA;
}

/* func_801F2E1C */
MATCH void Area_SteelBeachShowRequestMessage(void) {
    s32 i;
    u16 seed;
    s8* step;
    u8* counter;

    step = &g_SaveData.scene_event.step;
    switch (*step) {
        case 0:
            Game_SetScriptActive();
            seed = g_GameArea.request_area_id;
            for (i = 0; i < 4; i++) {
                if (seed == g_AreaSteelBeachMapRequestAreas[i]) {
                    break;
                }
            }
            MESSAGE_START_WAIT((s16)(i + 1));
            counter = (u8*)&g_SaveData.scene_event.step;
            *counter += 1;
            break;

        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode      = 0;
                *step                            = 0;
                g_SaveData.scene_event.selection = 0;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunCellTypeStep.inc.c"

/* func_801F2F04 */
MATCH void Area_RunCellTypeStep(void) {
    AREA_RUN_CELL_TYPE_STEP(g_AreaSteelBeachMapCellTypeStepHandlers);
}

/* area121: code that recurs in other area overlays. */

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_SceneInitActor.inc.c"

/* The screen slide, zoom and HUD banner routines shared by the area overlays. */

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);

/* func_801F3104 */
MATCH void Area_SelectWorldMapKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaSteelBeachMapEntryKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_NarrowActorOrClear.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F3434 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* func_801F34E0 */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F36A4 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The flock of birds and the world map clouds shared by the area overlays. */

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* func_801F418C */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaSteelBeachMapFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45E0 */
MATCH static void Area_RunMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaSteelBeachMapCellActorModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4624 */
MATCH void Area_StartCellActor(void) {
    AREA_START_MAP_POINT_ACTOR(g_AreaSteelBeachMapCellActors);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateCloudPair.inc.c"

/* func_801F477C */
MATCH void Area_UpdateCloudPair(void) {
    AREA_WORLDMAP_UPDATE_CLOUD_PAIR();
}

/* area121: code that recurs in other area overlays. */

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
