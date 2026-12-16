#include "area135_14.h"

/* D_801F6B40 */
PORT(const)
Callback g_AreaBlackShipWalkHandlers[AREA135_BLACK_SHIP_WALK_HANDLERS_COUNT] = {Area_BlackShipWalkToCenterX,
                                                                                Area_BlackShipWalkToY20};
/* D_801F6B48 */
PORT(const)
Callback g_AreaBlackShipLiftHandlers[AREA135_BLACK_SHIP_LIFT_HANDLERS_COUNT] = {
    Area_BlackShipLiftRise,        Area_BlackShipCameraLowerStep, Area_BlackShipCameraLowerStep,
    Area_BlackShipLiftRise,        Area_BlackShipLiftRise,        Area_BlackShipCameraLowerStep,
    Area_BlackShipCameraLowerStep, Area_BlackShipLiftRise,        Area_BlackShipLiftCheckOrigin};
/* D_801F6B6C */
PORT(const)
Callback g_AreaBlackShipSpawnHandlers[AREA135_BLACK_SHIP_SPAWN_HANDLERS_COUNT] = {Area_BlackShipSpawnSearchSpot,
                                                                                  Area_BlackShipShatterStep};
