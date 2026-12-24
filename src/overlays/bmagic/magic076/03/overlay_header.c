#include "magic076_03.h"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x174};

/* D_801EEC04 */
BMagicReviveStepHandlers g_BMagicReviveModeHandlers = {
    {BMagic_ReviveStart, Effect_PreparePalette, Effect_BrightenPalette, Effect_NextStep, Effect_DarkenPalette,
     Effect_MarkDamagedOnZeroTick}
};

/* D_801EEC1C */
BMagicDrawRingsStepHandlers BMagic_EffectStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_ReviveSparkLaunch, (Callback)Effect_RingSpreadRise, (Callback)Effect_RingSpreadFade}
};
