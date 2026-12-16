#include "area143_13.h"

/* D_801F4308 */
PORT(const)
Callback g_AreaModeHandlers[AREA143_MODE_HANDLER_COUNT] = {Area_SparksStart, Area_SparksPour, Area_SparksEnd};
/* D_801F4314 */
PORT(const)
Callback g_AreaStepHandlers[AREA143_STEP_HANDLER_COUNT] = {Area_DragnierRingWait, Area_DragnierRingSweep,
                                                           Area_DragnierRingExpand};
