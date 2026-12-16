#include "magic150_03.h"

static EMIModuleId s_BMagicModuleId                                                  = 0x1A9;
/* D_801EEC04 */
Callback           g_BMagicOverlayModeHandlers[BMAGIC_BATTLER_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_EyeBeamStart, (Callback)BMagic_EyeBeamCharge, (Callback)BMagic_EyeBeamWaitSparks,
    (Callback)BMagic_EyeBeamWiden, (Callback)BMagic_EyeBeamFire,   (Callback)BMagic_EyeBeamShrink,
    (Callback)Effect_StartPlaying};
