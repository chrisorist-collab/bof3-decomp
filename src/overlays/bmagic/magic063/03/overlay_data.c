#include "magic063_03.h"

/* D_801F0400 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_SuddenDeathTargetRun};
/* D_801F0404 */
Callback g_BMagicSuddenDeathSlotModeHandlers[BMAGIC_SUDDEN_DEATH_SLOT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_SuddenDeathBurstUpdate, (Callback)BMagic_SuddenDeathOrbitUpdate};
