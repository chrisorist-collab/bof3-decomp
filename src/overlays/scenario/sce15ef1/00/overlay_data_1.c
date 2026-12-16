#include "sce15ef1_00.h"

/* D_801D3918 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_Scenario15OrbStart, (Callback)Scene_Scenario15OrbGrow,    (Callback)Scene_Scenario15OrbHold,
    (Callback)Scene_Scenario15OrbRise,  (Callback)Scene_Scenario15OrbSparkle, (Callback)Scene_Scenario15OrbLaunch,
    (Callback)Scene_Scenario15OrbFly,   (Callback)Scene_Scenario15OrbFlyWait, (Callback)Scene_Scenario15OrbFade};
/* D_801D393C */
RECT g_Scenario15CaptureRects[SCENARIO15_CAPTURE_RECT_COUNT] ALIGNED(4) = {
    {16, 40,  32, 48 },
    {48, 100, 96, 120},
    {31, 50,  64, 64 }
};
