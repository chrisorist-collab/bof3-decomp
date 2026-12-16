#include "magic092_03.h"

/* D_801F07BC */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_FireblastTargetUpdate};
