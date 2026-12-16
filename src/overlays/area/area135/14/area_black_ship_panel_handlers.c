#include "area135_14.h"

/* D_801F6218 */
PORT(const)
Callback g_AreaBlackShipPanelModeHandlers[AREA135_BLACK_SHIP_PANEL_MODE_HANDLERS_COUNT] = {
    Area_BlackShipPanelStart,   Area_BlackShipPanelOpen, Area_DrawBlackShipPanel,
    Area_BlackShipPanelDrawAlt, Area_BlackShipPanelDraw, Area_BlackShipPanelClose};
