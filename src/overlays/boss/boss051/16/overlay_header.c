#include "boss051_16.h"

/* D_800C1800 */
OverlayHeader g_EmiOverlayHeader                                               = {0x13D};
/* D_800C1804 */
Callback      g_BossStrikeEffectStepHandlers[BOSS051_STRIKE_EFFECT_STEP_COUNT] = {
    Boss_InitStrikeEffect, Boss_StepStrikeEffect, Boss_EndStrikeEffect, Effect_StartPlaying};
