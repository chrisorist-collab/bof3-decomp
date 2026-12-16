#include "area135_14.h"

/* D_801F61F8 */
Callback g_AreaBlackShipBeamModeHandlers[2]    = {Area_BlackShipBeamStart, Area_BlackShipBeamDraw};
/* D_801F6200 */
Callback g_AreaBlackShipMarkersModeHandlers[4] = {Area_BlackShipMarkersPlaceFirst, Area_BlackShipMarkersWait,
                                                  Area_BlackShipMarkersStart, Area_BlackShipMarkersDraw};
