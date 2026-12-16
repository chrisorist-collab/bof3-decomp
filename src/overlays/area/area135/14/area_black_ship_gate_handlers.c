#include "area135_14.h"

/* D_801F6258 */
PORT(const)
Callback g_AreaBlackShipGateStepHandlers[AREA135_BLACK_SHIP_GATE_STEP_HANDLERS_COUNT] = {
    Area_BlackShipGateStart, Area_BlackShipGateWaitOpen, Area_BlackShipGateLower, Area_BlackShipGateWaitClose,
    Area_BlackShipGateRaise};
