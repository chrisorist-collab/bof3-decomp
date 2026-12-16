#include "area145_14.h"

/* D_801F544C */
PORT(const)
Callback g_AreaColonyFenceArcStepHandlers[AREA145_COLONY_FENCE_ARC_STEP_HANDLERS_COUNT] = {Area_FenceArcWaitIdle,
                                                                                           Area_PlaySEOnAreaChange};
/* D_801F5454 */
PORT(const)
Callback g_AreaColonyBeamBarrierModeHandlers[AREA145_COLONY_BEAM_BARRIER_MODE_HANDLERS_COUNT] = {Area_BeamBarrierStart,
                                                                                                 Area_ClearActor};
