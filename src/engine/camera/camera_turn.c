/* The camera turns and steps by axis. */
#include "engine/slus/slus.h"

/* Converts a degree target and a degree-per-frame step to the 4096-unit turn the rotation applier works in and hands them to the approach that owns the g_AreaCameraAngle.vx state cell; the returned status is masked to a byte. */
/* func_8015BBA4 */
MATCH s32 Camera_TurnX(s16 target_degrees, s8 step_degrees) {
    return Camera_StepX(DEG(target_degrees) & ANGLE_MASK, DEG(step_degrees)) & BYTE_MASK;
}

/* Otherwise it snaps to target and rebuilds g_CameraOrbitAngle from g_AreaCameraBias.vx + 0x2AA. The two arms spell the comparison with the masked accumulator on the left. */
/* func_8015BC14 */
MATCH u8 Camera_StepX(s16 target, s8 step) {
    s32  next_angle;
    u16* angle;
    s32  coord;

    if (step != 0) {
        angle      = &g_AreaCamera.angle.vx;
        next_angle = *angle + step;
        *angle     = next_angle;
        if (step > 0) {
            if ((next_angle & ANGLE_MASK) < target) {
                return 1;
            }
        } else {
            if ((next_angle & ANGLE_MASK) > target) {
                return 1;
            }
        }
    }
    g_AreaCamera.angle.vx = target;
    coord                 = (u16)g_AreaCameraBias.vx + 682;
    g_CameraOrbitAngle.vx = target + coord;
    return 0;
}

/* Converts a degree target and a degree-per-frame step to the 4096-unit turn the rotation applier works in and hands them to the approach that owns the g_AreaCameraAngle.vy state cell; the returned status is masked to a byte. */
/* func_8015BCA4 */
MATCH s32 Camera_TurnY(s16 target_degrees, s8 step_degrees) {
    return Camera_StepY(DEG(target_degrees) & ANGLE_MASK, DEG(step_degrees)) & BYTE_MASK;
}

/* Steps the scene angle g_AreaCameraAngle.vy by step and reports 1 once the masked accumulator has passed target; otherwise it snaps to target and rebuilds D_801481DA from g_AreaCameraBias.vy. */
/* func_8015BD14 */
MATCH u8 Camera_StepY(s16 target, s8 step) {
    s32  next_angle;
    u16* angle;

    if (step != 0) {
        angle      = &g_AreaCamera.angle.vy;
        next_angle = *angle + step;
        *angle     = next_angle;
        if (step > 0) {
            if ((next_angle & ANGLE_MASK) < target) {
                return 1;
            }
        } else {
            if ((next_angle & ANGLE_MASK) > target) {
                return 1;
            }
        }
    }
    g_AreaCamera.angle.vy = target;
    g_CameraOrbitAngleY   = target + g_AreaCameraBias.vy;
    return 0;
}

/* Converts a degree target and a degree-per-frame step to the 4096-unit turn the rotation applier works in and hands them to the approach that owns the g_AreaCameraAngle.vz state cell; the returned status is masked to a byte. */
/* func_8015BDA0 */
MATCH s32 Camera_TurnZ(s16 target_degrees, s8 step_degrees) {
    return Camera_StepZ(DEG(target_degrees) & ANGLE_MASK, DEG(step_degrees)) & BYTE_MASK;
}

/* Advances the 12-bit rotation position g_AreaCameraAngle.vz by the signed step step toward target and reports 1 once it has passed the target; otherwise it snaps to target and rebuilds D_801481DC from g_AreaCameraBias.vz - ANGLE_45. */
/* func_8015BE10 */
MATCH u8 Camera_StepZ(s16 target, s8 step) {
    s32  next_angle;
    u16* angle;
    s32  coord;

    if (step != 0) {
        angle      = (u16*)&g_AreaCameraAngle.vz;
        next_angle = *angle + step;
        *angle     = next_angle;
        if (step > 0) {
            if ((next_angle & ANGLE_MASK) < target) {
                return 1;
            }
        } else {
            if ((next_angle & ANGLE_MASK) > target) {
                return 1;
            }
        }
    }
    g_AreaCameraAngle.vz = target;
    coord                = (u16)g_AreaCameraBias.vz - ANGLE_45;
    g_CameraOrbitAngleZ  = target + coord;
    return 0;
}

/* Turns the camera towards an angle in degrees, one step a call, the step count scaled by the route speed; true while steps remain. */
/* func_8015BEA0 */
MATCH bool Camera_StepAngle(s16 degrees, s8 duration) {
    s32* remaining;
    s32  frames;
    u8   scale;
    u8   speed;

    scale     = 4;
    remaining = &g_CameraAngleStepFrames;
    speed     = g_RouteSpeedScale[g_ScrollActor.script_state.move_mode];
    if (*remaining == 0) {
        if (speed != 0) {
            if ((g_ScrollActor.base.direction != 2) && (g_ScrollActor.base.direction != 6)) {
                scale = 8;
            }
            scale *= speed;
            frames                  = duration * (128 / scale);
            g_CameraAngleStepValue  = TO_COORD(g_AreaCamera.angle.vz);
            g_CameraAngleStepFrames = frames;
            g_CameraAngleStepDelta  = (((DEG(degrees)) - (g_AreaCamera.angle.vz & 0x7FF)) << 16) / frames;
        } else {
            g_AreaCamera.angle.vz = DEG(degrees);
        }
    } else {
        *remaining -= 1;
        g_CameraAngleStepValue += g_CameraAngleStepDelta;
        g_AreaCamera.angle.vz = FIX_INT(g_CameraAngleStepValue);
    }
    return g_CameraAngleStepFrames != 0;
}
