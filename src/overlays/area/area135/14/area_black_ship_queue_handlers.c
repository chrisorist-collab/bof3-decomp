#include "area135_14.h"

/* D_801F6B34 */
PORT(const)
Callback g_AreaBlackShipQueueHandlers[AREA135_BLACK_SHIP_QUEUE_HANDLERS_COUNT] = {Area_BlackShipQueueMoveY,
                                                                                  Area_BlackShipQueueMoveX};
