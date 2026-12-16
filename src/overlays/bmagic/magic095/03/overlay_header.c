#include "magic095_03.h"

static EMIModuleId s_BMagicModuleId                                                    = 0x181;
/* D_801EEC04 */
Callback           g_BMagicIceblastModeHandlers[BMAGIC_ICEBLAST_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_IceblastStart, (Callback)BMagic_IceblastChill, (Callback)BMagic_IceblastRise,
    (Callback)BMagic_IceblastSink, (Callback)BMagic_IceblastEnd};
