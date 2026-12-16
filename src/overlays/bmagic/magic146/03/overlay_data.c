#include "magic146_03.h"

/* D_801EF9B4 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_NotingTargetUpdate};
/* D_801EF9B8 */
PORT(const)
Callback g_BMagicNotingTargetStepHandlers[BMAGIC_NOTING_TARGET_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_NotingTargetStart, (Callback)Effect_EndOnZeroTick};
/* D_801EF9C0 */
Callback g_BMagicNotingQuadModeHandlers[BMAGIC_NOTING_QUAD_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_NotingQuadDraw};
/* D_801EF9C4 */
PORT(const)
Callback g_BMagicNotingQuadStepHandlers[BMAGIC_NOTING_QUAD_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_NotingQuadPlace, (Callback)Effect_CountUpTimersByTwoNextStep, (Callback)BMagic_NotingQuadEnd};
/* D_801EF9D0 */
Vec3S32 g_BMagicNotingTargetQuadOffsets[BMAGIC_NOTING_TARGET_QUAD_OFFSET_COUNT] ALIGNED(4) = {
    {0, 0,      0       },
    {0, 32768,  8388608 },
    {0, -32768, 16777216}
};
/* D_801EF9F4 */
BattleEffect g_BMagicNotingTargetEffects[BMAGIC_NOTING_TARGET_EFFECT_COUNT] ALIGNED(4) = {{0}};
