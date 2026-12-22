#include "magic021_03.h"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x151};

/* D_801EEC04 */
BMagicBonebreakStepHandlers g_BMagicBonebreakStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_BonebreakStart, (Callback)Effect_ReleaseActiveBattlerOnTickerZero,
     (Callback)Effect_StartPlaying}
};
/* D_801EEC10 */
BMagicBonebreakSequenceStepHandlers g_BMagicBonebreakHitStepHandlers ALIGNED(4) = {
    {(Callback)Effect_SetDuration, (Callback)BMagic_BonebreakSpawn, (Callback)BMagic_BonebreakWaitScript,
     (Callback)BMagic_BonebreakFade, (Callback)BMagic_BonebreakWaitTick, (Callback)Effect_End}
};
