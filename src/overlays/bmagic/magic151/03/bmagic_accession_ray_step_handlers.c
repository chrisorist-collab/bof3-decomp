#include "magic151_03.h"

/* D_801F24F0 */
PORT(const)
Callback g_BMagicAccessionRayStepHandlers[BMAGIC_ACCESSION_RAY_STEP_COUNT] = {
    BMagic_AccessionRayStart, BMagic_AccessionRayGrow, BMagic_AccessionRayFade};

/* D_801F24FC */
PORT(const)
Callback g_BMagicAccessionBandStepHandlers[BMAGIC_ACCESSION_BAND_STEP_COUNT] = {
    BMagic_AccessionBandStart, BMagic_AccessionBandGrow, Effect_Wait, Effect_CountDownByTwoAndEnd};

/* D_801F250C */
PORT(const)
Callback g_BMagicAccessionGlowStepHandlers[BMAGIC_ACCESSION_GLOW_STEP_COUNT] = {
    BMagic_AccessionGlowStart, BMagic_AccessionGlowGrow, Effect_RiseUntilTimerZero};
