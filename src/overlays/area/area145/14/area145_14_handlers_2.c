#include "area145_14.h"

/* D_801F544C */
Callback g_AreaColonyFenceArcStepHandlers[2]    = {Area_FenceArcWaitIdle, Area_PlaySEOnAreaChange};
/* D_801F5454 */
Callback g_AreaColonyBeamBarrierModeHandlers[2] = {Area_BeamBarrierStart, Area_ClearActor};
