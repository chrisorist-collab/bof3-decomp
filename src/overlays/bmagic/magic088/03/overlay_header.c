#include "magic088_03.h"

static EMIModuleId s_BMagicModuleId                                                  = 0x17C;
/* D_801EEC04 */
Callback           g_BMagicOverlayModeHandlers[BMAGIC_BATTLER_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_MolassesStart,  (Callback)BMagic_MolassesTintOn,  (Callback)BMagic_MolassesDarken,
    (Callback)Effect_Pause,          (Callback)BMagic_MolassesLighten, (Callback)BMagic_MolassesApply,
    (Callback)Effect_StartOnZeroTick};
