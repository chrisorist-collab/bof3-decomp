#include "boss050_16.h"

/* D_800C1800 */
OverlayHeader g_EmiOverlayHeader                                  = {0x13C};
/* D_800C1804 */
Callback      g_BossAttackEffectStepHandlers[BOSS_SUB_STEP_COUNT] = {Boss_StartAttackEffect, Boss_StepAttackEffect,
                                                                     Effect_PlayOnce};
