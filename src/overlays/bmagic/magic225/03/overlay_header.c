#include "magic225_03.h"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x1BD};

/* D_801EEC04 */
BMagicTemptationModeHandlers g_BMagicTemptationModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_TemptationInit, (Callback)BMagic_TemptationSpawnActors,
     (Callback)BMagic_TemptationSpawnTargetEffects, (Callback)Effect_MarkDamagedOnZeroTick}
};
