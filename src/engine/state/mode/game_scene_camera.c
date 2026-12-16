/* The scene camera: update, run, orbit and end. */
#include "engine/game/00/game_00.h"

/* func_80198AC4 */
MATCH void Game_SceneCameraUpdate(void) {
    PORT(const) Callback* entry;
    Callback              handler;

    entry   = &g_GameSceneCameraStepHandlers[g_GameEntrySubstate];
    handler = *entry;
    handler();
}

/* func_80198B00 */
MATCH void Game_RunScene(void) {
    Area_SceneDispatch();
    Game_RunSceneFrame();
    if (g_GameRequest == GAME_REQUEST_IDLE) {
        g_GameMode = GAME_MODE_FIELD;
    }
}

/* func_80198B44 */
MATCH void Game_SceneCameraOrbit(void) {
    Game_CameraOrbitByPad();
    Game_RunSceneFrame();
}

/* func_80198B6C */
MATCH void Game_SceneCameraEnd(void) {
    Game_EaseCameraToRest();
    Game_RunSceneFrame();
    if ((g_AreaCameraAngle.vx == -0x2AA) && (g_AreaCameraAngle.vz == 512)) {
        g_GameEntrySubstate = GAME_SCENE_CAMERA_STEP_RUN;
    }
}
