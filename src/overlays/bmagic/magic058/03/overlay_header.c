#include "magic058_03.h"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x163};

/* D_801EEC04 */
BMagicSanctuaryStepHandlers g_BMagicSanctuaryStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SanctuaryStart, (Callback)BMagic_SanctuaryMessage, (Callback)BMagic_SanctuaryEnd}
};
/* D_801EEC10 */
const BMagicSanctuaryStepHandlers g_BMagicSanctuaryWaveStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SanctuaryRingStart, (Callback)BMagic_SanctuaryWaveExpand, (Callback)Effect_TickDownAndClear}
};
/* D_801EEC1C */
const BMagicSanctuaryStepHandlers g_BMagicSanctuaryRippleStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SanctuaryMoteWait, (Callback)BMagic_SanctuaryMoteSlow, (Callback)BMagic_SanctuaryRippleFade}
};
