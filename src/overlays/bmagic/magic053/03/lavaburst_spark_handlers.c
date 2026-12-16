#include "magic053_03.h"

/* D_801F056C */
PORT(const)
Callback g_BMagicLavaburstSparkStepHandlers[BMAGIC_LAVABURST_SPARK_STEP_COUNT] = {
    BMagic_FireSparkPlace, BMagic_LavaburstSparkExpand, BMagic_LavaburstSparkFade};
