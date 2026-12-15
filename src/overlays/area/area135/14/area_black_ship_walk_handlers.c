#include "area135_14.h"

/* D_801F6B40 */
Callback g_AreaBlackShipWalkHandlers[2] = {Area_BlackShipWalkToCenterX, Area_BlackShipWalkToY20};
/* D_801F6B48 */
Callback g_AreaBlackShipLiftHandlers[9] = {
    Area_BlackShipLiftRise,        Area_BlackShipCameraLowerStep, Area_BlackShipCameraLowerStep,
    Area_BlackShipLiftRise,        Area_BlackShipLiftRise,        Area_BlackShipCameraLowerStep,
    Area_BlackShipCameraLowerStep, Area_BlackShipLiftRise,        Area_BlackShipLiftCheckOrigin};
/* D_801F6B6C */
Callback g_AreaBlackShipSpawnHandlers[2] = {Area_BlackShipSpawnSearchSpot, Area_BlackShipShatterStep};
