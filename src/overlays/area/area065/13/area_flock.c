#include "area065_13.h"
#include "overlays/area/shared/world_cloud.h"

#include "overlays/area/shared/Area_DrawHUDValue.inc.c"

/* func_801F41B0 */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F4604 */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4648 */
MATCH static void Area_WorldMapStartPointActor(void){
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints)
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"

#include "overlays/area/shared/g_AreaFlockModeHandlers.inc.c"

/* D_801F532C */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] = {
    {0x0000, 0xE000},
    {0xE000, 0x0000},
    {0x0000, 0x2000},
    {0x2000, 0x0000},
};
/* D_801F533C */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01},
};

/* D_801F5344 */
PORT(const)
Callback g_AreaMode2ModeHandlers[AREA065_MODE_2_MODE_HANDLERS_COUNT] = {Area_WorldMapStartPointActor,
                                                                        Area_StepStreamSetDrawMode};

/* D_801F534C */
WorldCloudTexture g_WorldMapCloudTexture = {
    {0, 80, 0, 0},
    {160, 192, 0, 0},
    {10, 12},
};
