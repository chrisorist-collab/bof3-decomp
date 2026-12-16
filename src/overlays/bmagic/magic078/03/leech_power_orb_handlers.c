#include "magic078_03.h"

/* D_801F089C */
s32 g_BMagicLeechPowerRingAngles[BMAGIC_LEECH_POWER_RING_ANGLE_COUNT] = {384,  1024, 1664, 2432, 3072,
                                                                         3712, 384,  384,  1024, 1664};

/* D_801F08C4 */
PORT(const)
Callback g_BMagicLeechPowerOrbStepHandlers[BMAGIC_LEECH_POWER_ORB_STEP_COUNT] = {
    BMagic_LeechPowerWaitOwner, Effect_PlayCueAtTick,      Effect_ApproachTarget,
    Effect_PlayCueOnTimeout,    BMagic_LeechPowerOrbMerge, BMagic_LeechPowerOrbEnd};
