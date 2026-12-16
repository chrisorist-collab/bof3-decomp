#include "magic120_03.h"

/* D_801F0CA8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_WhelpBreathStreamUpdate,
                                                                            (Callback)BMagic_UpdateStep};
