#include "magic103_03.h"

/* D_801F07C4 */
PORT(const)
Callback g_BMagicSimoonGlowStepHandlers[BMAGIC_SIMOON_GLOW_STEP_COUNT] = {BMagic_SimoonGlowPlace, BMagic_SimoonGlowGrow,
                                                                          BMagic_SimoonGlowRise, BMagic_SimoonGlowEnd};

/* D_801F07D4 */
PORT(const)
Callback g_BMagicSimoonShadowStepHandlers[BMAGIC_SIMOON_SHADOW_STEP_COUNT] = {
    BMagic_SimoonShadowPlace, BMagic_SimoonShadowGrow, Effect_HoldShadowStep, Effect_CountDownTimerCapped};
