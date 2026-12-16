/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area115_13.h"
#include "overlays/area/shared/world_cloud.h"

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* func_801F4178 */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45CC */
MATCH static void Area_RunMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaMode2ModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4610 */
MATCH static void Area_StartMapPointActor(void){
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints)
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"

#include "overlays/area/shared/g_AreaFlockModeHandlers.inc.c"

/* D_801F5000 */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] = {
    {0x0000, 0xE000},
    {0xE000, 0x0000},
    {0x0000, 0x2000},
    {0x2000, 0x0000},
};
/* D_801F5010 */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01},
};

/* D_801F5018 */
PORT(const)
Callback g_AreaMode2ModeHandlers[AREA115_MODE_2_MODE_HANDLERS_COUNT] = {Area_StartMapPointActor,
                                                                        Area_StepStreamSetDrawMode};

/* D_801F5020 */
WorldCloudTexture g_WorldMapCloudTexture = {
    {0, 80, 0, 0},
    {160, 192, 0, 0},
    {10, 12},
};
