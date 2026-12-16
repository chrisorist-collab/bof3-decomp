#include "magic015_00.h"

/* D_801F1630 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_ChargeLeadUpdate, (Callback)BMagic_ChargeTrailUpdate, (Callback)BMagic_ChargeImageUpdate,
    (Callback)BMagic_FlyingKickImageUpdate};
/* D_801F1640 */
FlyingKickTintStep g_BMagicChargeImageTintSteps[BMAGIC_CHARGE_IMAGE_TINT_STEP_COUNT] ALIGNED(4) = {
    {0x04, 0x03},
    {0x03, 0x02}
};
