#include "magic060_00.h"

#define BMAGIC_HEADER_PAD_BYTES 4

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x165};

/* D_801EEC04 */
BMagicIdentifyStepHandlers g_BMagicIdentifyStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_IdentifyStart, (Callback)BMagic_IdentifyWaitOpen, (Callback)BMagic_IdentifyShowTimed,
     (Callback)BMagic_IdentifyShowUntilInput, (Callback)BMagic_IdentifyEnd}
};
u8 D_801EEC18[BMAGIC_HEADER_PAD_BYTES] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
