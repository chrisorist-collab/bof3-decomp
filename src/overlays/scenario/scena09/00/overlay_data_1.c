#include "scena09_00.h"

/* D_801FE384 */
PORT(const)
Callback       g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {(Callback)Scene_SparkInit,
                                                                                (Callback)Scene_SparkUpdate};
/* D_801FE38C */
TriangleOffset g_SceneSparkOffsets[SCENA09_SPARK_OFFSETS_COUNT] ALIGNED(4)   = {
    {65534, 3, 4,     3},
    {0,     6, 5,     0},
    {4,     0, 65533, 4},
    {0,     7, 6,     2},
    {65531, 2, 1,     4},
    {0,     3, 2,     0},
    {8,     0, 65531, 7},
    {2,     6, 5,     4}
};
/* D_801FE3CC */
ScenarioHandlers g_Scenario09Handlers ALIGNED(4) = {
    Scene_RunFrame,
    Scene_DispatchActor,
    Scene_Scenario9TestStepTrigger,
    Scene_CheckNever,
    Scene_Scenario9TestCellTrigger,
};
