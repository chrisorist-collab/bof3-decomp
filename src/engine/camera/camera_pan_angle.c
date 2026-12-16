/* The camera pan to an angle: run, start, step and end. */
#include "engine/game/00/game_00.h"

/* func_8019A8B4 */
MATCH void Camera_PanAngleUpdate(void) {
    g_CameraAnglePanModeHandlers[SELF(Actor)->header.mode]();
    g_AreaCameraRefreshCount = 2;
}

/* func_8019A904 */
/* Sets the per-frame step from the camera angle to the actor's angle over its timer frames, then starts the step mode. */
/* func_8019A904 */
MATCH void Camera_PanAngleStart(void) {
    Actor* work;
    s32    start_x;
    s32    start_y;
    s32    start_z;

    work                     = SELF(Actor);
    start_x                  = g_AreaCameraAngle.vx;
    start_y                  = g_AreaCameraAngle.vy;
    start_z                  = g_AreaCameraAngle.vz;
    g_CameraOrbitOrigin.x    = start_x << 0x10;
    g_CameraOrbitOrigin.y    = start_y << 0x10;
    g_CameraOrbitOrigin.z    = start_z << 0x10;
    g_CameraOrbitStep.x      = ((work->angle.x - start_x) << 0x10) / work->timer;
    g_CameraOrbitStep.y      = ((work->angle.y - start_y) << 0x10) / work->timer;
    g_CameraOrbitStep.z      = ((work->angle.z - start_z) << 0x10) / work->timer;
    g_AreaCameraRefreshCount = work->timer;
    g_ScenarioState.flags_01 |= SCENARIO_STATE_CAMERA_MOVING;
    work->header.mode = CAMERA_ANGLE_PAN_MODE_STEP;
}

/* func_8019AA44 */
/* Adds the step to the camera angle for each of the timer frames, then moves to the end mode. */
/* func_8019AA44 */
MATCH void Camera_PanAngleStep(void) {
    Actor*  work;
    Angle3* angle;

    work = SELF(Actor);
    if (work->timer != 0) {
        angle = &g_CameraOrbitOrigin;
        angle->x += g_CameraOrbitStep.x;
        angle->y += g_CameraOrbitStep.y;
        angle->z += g_CameraOrbitStep.z;
        setVector(&g_AreaCameraAngle, FIX_INT(angle->x), FIX_INT(angle->y), FIX_INT(angle->z));
        work->timer--;
        return;
    }
    work->header.mode = CAMERA_ANGLE_PAN_MODE_END;
}

/* func_8019AAFC */
/* Sets the camera angle to the actor's angle, clears the camera-moving flag and frees the actor. */
/* func_8019AAFC */
MATCH void Camera_PanAngleEnd(void) {
    Actor* work;
    u8*    flags;

    work  = SELF(Actor);
    flags = &g_ScenarioState.flags_01;
    setVector(&g_AreaCameraAngle, work->angle.x, work->angle.y, work->angle.z);
    *flags &= ~SCENARIO_STATE_CAMERA_MOVING;
    Actor_Clear();
}
