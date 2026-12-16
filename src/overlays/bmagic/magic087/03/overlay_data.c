#include "magic087_03.h"

/* D_801F0508 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_SilenceChildPhase};
/* D_801F050C */
Callback g_BMagicSilenceChildStepHandlers[BMAGIC_SILENCE_CHILD_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_SilenceChildSpawn, (Callback)BMagic_SilenceChildWait, (Callback)BMagic_SilenceChildRing,
    (Callback)BMagic_SilenceChildGrow, (Callback)BMagic_SilenceChildEnd};
/* D_801F0520 */
Callback g_BMagicSilenceSlotModeHandlers[BMAGIC_SILENCE_SLOT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_SilenceOrbitUpdate, (Callback)BMagic_SilenceOrbitUpdate, (Callback)BMagic_SilenceTriangleRun,
    (Callback)BMagic_SilenceTriangleRun};
