#include "magic091_03.h"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x17D};

/* D_801EEC04 */
BMagicRingModeHandlers g_BMagicRingModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_RingStart, (Callback)BMagic_RingExpand, (Callback)BMagic_RingEnd}
};
