#include "magic146_03.h"

/* D_801EF9B4 */
Callback g_BMagicEffectModeHandlers[1] ALIGNED(4)       = {(Callback)BMagic_NotingTargetUpdate};
/* D_801EF9B8 */
Callback g_BMagicNotingTargetStepHandlers[2] ALIGNED(4) = {(Callback)BMagic_NotingTargetStart,
                                                           (Callback)Effect_EndOnZeroTick};
/* D_801EF9C0 */
Callback g_BMagicNotingQuadModeHandlers[1] ALIGNED(4)   = {(Callback)BMagic_NotingQuadDraw};
/* D_801EF9C4 */
Callback g_BMagicNotingQuadStepHandlers[3] ALIGNED(4)   = {
    (Callback)BMagic_NotingQuadPlace, (Callback)Effect_CountUpTimersByTwoNextStep, (Callback)BMagic_NotingQuadEnd};
/* D_801EF9D0 */
Vec3S32 g_BMagicNotingTargetQuadOffsets[3] ALIGNED(4) = {
    {0, 0,      0       },
    {0, 32768,  8388608 },
    {0, -32768, 16777216}
};
/* D_801EF9F4 */
BattleEffect g_BMagicNotingTargetEffects[64] ALIGNED(4) = {{0}};
