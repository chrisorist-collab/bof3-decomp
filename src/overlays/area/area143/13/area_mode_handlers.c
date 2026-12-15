#include "area143_13.h"

/* D_801F4308 */
Callback g_AreaModeHandlers[3] = {Area_SparksStart, Area_SparksPour, Area_SparksEnd};
/* D_801F4314 */
Callback g_AreaStepHandlers[3] = {Area_DragnierRingWait, Area_DragnierRingSweep, Area_DragnierRingExpand};
