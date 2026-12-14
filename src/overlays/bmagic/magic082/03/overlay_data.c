#include "magic082_03.h"

/* D_801F0D28 */
Callback g_BMagicSteroidsSpikeStepHandlers[BMAGIC_STEROIDS_SPIKE_STEP_COUNT] ALIGNED(4) = {
    (Callback)Effect_CountDownAndStep,    (Callback)Effect_LaunchFromRing, (Callback)BMagic_SteroidsSpikeDrop,
    (Callback)BMagic_SteroidsSpikeBounce, (Callback)BMagic_BuffSpikeSpin,  (Callback)BMagic_BuffSpikeOrbit};
