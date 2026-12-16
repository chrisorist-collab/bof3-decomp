#include "scena04_00.h"

/* D_801FA224 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    (SceneActorCallback)(void (*)(void))Scene_MarkTowerIntro};
/* D_801FA228 */
u8       g_ScenePositions[SCENA04_POSITIONS_COUNT] ALIGNED(4) = {0x30, 0x83, 0x06, 0x05, 0x02, 0x00, 0x00, 0x00};
/* D_801FA230 */
Callback g_ScenePositionDispatch[SCENA04_POSITION_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_BeginRocketLaunch,
};

/* D_801FA234 */
PORT(const)
Callback g_Scenario04RunHandlers[SCENARIO_04_RUN_HANDLER_COUNT] = {
    Party_ResetToRyuNinaYoung,
    Scene_SetPartyRyuYoungNinaYoungMomo,
};

/* D_801FA23C */
PORT(const)
Callback g_Scenario04DispatchHandlers[SCENARIO_04_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
/* D_801FA240 */
ScenePathPoint g_SceneLaserCorners[SCENA04_LASER_CORNERS_COUNT] ALIGNED(4) = {{0}};
/* D_801FA2C0 */
SceneLaserRay  g_SceneLaserRays[SCENE_LASER_RAY_COUNT] ALIGNED(4)          = {{0}};
