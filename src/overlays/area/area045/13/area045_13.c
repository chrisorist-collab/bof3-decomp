#include "area045_13.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

#include "overlays/area/shared/Area_ShowWorldMapSpot.inc.c"

/* func_801F2C38 */
MATCH void Fishing_ShowLocation(void) {
    AREA_SHOW_WORLDMAP_SPOT_RECORDS(g_AreaWyndiaWorldMapSpots, AREA045_SPOT_ROW_COUNT, g_AreaMapPoints,
                                    g_AreaWyndiaWorldMapSpotSelectors, AREA045_FISHING_SPOT_COUNT, 5,
                                    g_AreaWyndiaWorldMapManilloName);
}

/* func_801F2EEC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepByCellCode.inc.c"

#include "overlays/area/shared/Area_InitSceneSpriteActor.inc.c"

#define AREA_WORLD_MAP_KEYS g_AreaWyndiaWorldMapKeys
#include "overlays/area/shared/Area_SelectWorldMapKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F341C */
MATCH static void Area_RunScreenMode(void) {
    SYS_DISPATCH_BYTE(g_AreaWyndiaWorldMapScreenModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorNextStep.inc.c"

static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);
#include "overlays/area/shared/Area_RunStepAndSubStep.inc.c"

/* func_801F34C8 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaWyndiaWorldMapStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F368C */
MATCH static void Area_UpdateSubStepByWork0(void) {
    SYS_DISPATCH_BYTE(g_AreaWyndiaWorldMapSubStepHandlers, SELF(Actor)->vars[0]);
}

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_PanelSteps.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

#include "overlays/area/shared/Area_DrawHUDValue.inc.c"

/* func_801F4178 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45CC */
MATCH static void Area_UpdateMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaWyndiaWorldMapCloudModeHandlers, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4610 */
MATCH void Area_StartCellActor(void) {
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
