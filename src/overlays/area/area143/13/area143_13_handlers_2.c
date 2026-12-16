#include "area143_13.h"

#define AREA143_DRAGNIER_SURFACE_PILLAR_MODE_HANDLERS_COUNT 2

/* D_801F5308 */
PORT(const)
Callback g_AreaDragnierSurfacePillarModeHandlers[AREA143_DRAGNIER_SURFACE_PILLAR_MODE_HANDLERS_COUNT] = {
    Area_ActorSnapToGround, Area_DrawActorLightPillar};

/* D_801F5310 */
u16 g_AreaDragnierSurfaceSparkCount = 0x0000;
