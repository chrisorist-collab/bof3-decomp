#include "magic114_03.h"

#define BMAGIC_HEADER_PAD_BYTES 4

static EMIModuleId s_BMagicModuleId                                                     = 0x193;
/* D_801EEC04 */
Callback           g_BMagicFireWhipModeHandlers[BMAGIC_FIRE_WHIP_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_FireWhipStart,  (Callback)BMagic_FireWhipWaitTimer, (Callback)BMagic_FireWhipWaitCount,
    (Callback)BMagic_FireWhipLaunch, (Callback)BMagic_FireWhipRaysHold,  (Callback)BMagic_FireWhipCountdown,
    (Callback)Effect_WaitThenDamage};
u8 D_801EEC20[BMAGIC_HEADER_PAD_BYTES] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
