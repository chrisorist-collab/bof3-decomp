#include "magic223_03.h"

/* D_801EFC40 */
PORT(const) Callback g_BMagicTempestGustModeHandlers[BMAGIC_TEMPEST_GUST_MODE_COUNT] = {BMagic_TempestGustStep};

/* D_801EFC44 */
PORT(const)
Callback g_BMagicTempestGustStepHandlers[BMAGIC_TEMPEST_GUST_STEP_COUNT] = {
    BMagic_TempestGustLaunch, BMagic_TempestGustDrift, BMagic_TempestGustSweep};

/* D_801EFC50 */
s32 g_BMagicTempestFacingAngles[BMAGIC_TEMPEST_FACING_ANGLE_COUNT] = {512, 3584, 2560, 1536};

/* D_801EFC60 */
BattleEffect g_BMagicTempestEffects[BMAGIC_TEMPEST_EFFECT_COUNT] = {0};
