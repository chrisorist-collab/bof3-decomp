#include "magic145_03.h"

/* D_801EF414 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_NotingQuadUpdate};
