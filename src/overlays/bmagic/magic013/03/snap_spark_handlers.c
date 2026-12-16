#include "magic013_03.h"

/* D_801F03DC */
PORT(const)
Callback g_BMagicSnapSparkStepHandlers[BMAGIC_SNAP_SPARK_STEP_COUNT] = {BMagic_SnapSparkLaunch, BMagic_SnapSparkFly};

/* D_801F03E4 */
BattleEffect g_BMagicSnapEffects[BMAGIC_SNAP_EFFECT_COUNT] = {0};
