#include "sce15ef3_00.h"

/* D_801D27B0 */
Step2 g_SceneSparkEmitterOffsets[SPARK_EMITTER_COUNT] ALIGNED(4) = {
    {23, 18},
    {25, 19},
    {25, 17},
    {22, 17},
    {22, 20},
    {21, 17},
    {24, 20},
    {22, 20}
};
/* D_801D27C0 */
Callback g_SceneEntityDispatch[3] ALIGNED(4) = {(Callback)Scene_Scenario15SparksStart,
                                                (Callback)Scene_Scenario15SparksRun, (Callback)Scene_ClearActor};
