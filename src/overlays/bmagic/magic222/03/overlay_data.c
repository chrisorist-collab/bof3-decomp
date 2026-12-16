#include "magic222_03.h"

/* D_801F0D54 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_CombustionActorUpdate, (Callback)BMagic_CombustionShadowUpdate,
    (Callback)BMagic_CombustionSparkUpdate, (Callback)BMagic_CombustionWaveUpdate};
