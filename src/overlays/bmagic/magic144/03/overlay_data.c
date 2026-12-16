#include "magic144_03.h"

/* D_801F04D0 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_WallOfFireTargetUpdate};
