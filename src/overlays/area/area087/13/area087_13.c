#include "area087_13.h"

/* area087: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

#include "overlays/area/shared/Fishing_ShowLocation.inc.c"

#include "overlays/area/shared/Area_ShowWorldMapSpot.inc.c"

/* func_801F2C6C */
MATCH void Area_ShowWorldMapSpot(void) {
    AREA_SHOW_WORLDMAP_SPOT_RECORDS(g_AreaRhapalaWorldMapSpots, AREA087_SPOT_ROW_COUNT, g_AreaMapPoints,
                                    g_AreaRhapalaFishingLocations, AREA087_FISHING_SPOT_COUNT, 5,
                                    g_AreaRhapalaManilloName);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunCellTypeStep.inc.c"

/* func_801F2F20 */
MATCH void Area_RunCellTypeStep(void) {
    AREA_RUN_CELL_TYPE_STEP(g_AreaRhapalaCellTypeStepHandlers);
}

/* func_801F3094 */
MATCH void Area_SceneInitActor(void) {
    Area_SetupSceneSpriteActor(0x156);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F3120 */
MATCH void Area_SelectWorldMapKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaRhapalaWorldMapKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3450 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F34FC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F36C0 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The flock of birds and the world map clouds shared by the area overlays. */

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F41A8 */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaRhapalaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45FC */
#define AREA_DISPATCH_MODE_HANDLERS g_AreaRhapalaCellActorModeHandlers
#include "overlays/area/shared/Area_DispatchMode.inc.c"

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4640 */
MATCH void Area_StartCellActor(void) {
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
