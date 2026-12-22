#include "magic169_03.h"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x1B3};

/* D_801EEC04 */
BMagicBenedictionStepHandlers g_BMagicBenedictionStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_BenedictionStart, (Callback)BMagic_BenedictionSpawn, (Callback)BMagic_BenedictionWait,
     (Callback)Effect_StartPlaying}
};
/* D_801EEC14 */
BMagicBenedictionSequenceStepHandlers g_BMagicBenedictionRunStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_BenedictionChildStart, (Callback)BMagic_BenedictionMemberFadeStart,
     (Callback)BMagic_BenedictionMemberFadeUp, (Callback)Effect_NextStepUnderTickLimit,
     (Callback)BMagic_BenedictionChildFade, (Callback)BMagic_BenedictionMemberEnd}
};
/* D_801EEC2C */
BMagicDrawRingsStepHandlers BMagic_EffectStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_BenedictionMoteLaunch, (Callback)Effect_RingSpreadRise, (Callback)Effect_RingSpreadFade}
};
