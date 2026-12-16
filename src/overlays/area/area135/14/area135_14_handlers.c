#include "area135_14.h"

/* D_801F61F8 */
PORT(const)
Callback g_AreaBlackShipBeamModeHandlers[AREA135_BLACK_SHIP_BEAM_MODE_HANDLERS_COUNT] = {Area_BlackShipBeamStart,
                                                                                         Area_BlackShipBeamDraw};
/* D_801F6200 */
PORT(const)
Callback g_AreaBlackShipMarkersModeHandlers[AREA135_BLACK_SHIP_MARKERS_MODE_HANDLERS_COUNT] = {
    Area_BlackShipMarkersPlaceFirst, Area_BlackShipMarkersWait, Area_BlackShipMarkersStart, Area_BlackShipMarkersDraw};
