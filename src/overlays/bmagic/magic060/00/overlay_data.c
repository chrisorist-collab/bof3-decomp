#include "magic060_00.h"

/* D_801F0BDC */
Callback g_BMagicIdentifyFadeStepHandlers[BMAGIC_IDENTIFY_FADE_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_IdentifyFadeStart, (Callback)BMagic_IdentifyFadeUp, (Callback)BMagic_IdentifyFadeDown};
