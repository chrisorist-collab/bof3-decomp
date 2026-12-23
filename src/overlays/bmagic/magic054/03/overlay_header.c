#include "magic054_03.h"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x15F};

/* D_801EEC04 */
BMagicHowlingStepHandlers g_BMagicHowlingStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_HowlingStart, (Callback)Effect_Hit, (Callback)Effect_StartPlaying,
     (Callback)Effect_WaitThenDamage}
};
/* D_801EEC14 */
BMagicHowlingChildStepHandlers g_BMagicHowlingChildStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_HowlingChildStart, (Callback)BMagic_HowlingChildOut, (Callback)BMagic_HowlingChildHold,
     (Callback)BMagic_HowlingChildBack, (Callback)BMagic_HowlingChildEnd, (Callback)Effect_TickDownAndClear}
};
