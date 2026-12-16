/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area121_14.h"
#include "overlays/area/shared/world_cloud.h"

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
    AREA_START_CELL_ACTOR(g_AreaSteelBeachMapCellActors, D_801F64E9);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateCloudPair.inc.c"

/* func_801F477C */
MATCH void Area_UpdateCloudPair(void) {
    AREA_WORLDMAP_UPDATE_CLOUD_PAIR();
}
