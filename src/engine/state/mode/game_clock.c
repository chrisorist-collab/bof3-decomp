/* The game clock and the camera ease to rest. */
#include "engine/game/00/game_00.h"

/* func_80198CAC */
MATCH void Game_UpdateClock(void) {
    GameClock* clock;
    GameClock* timer1;
    GameClock* timer2;
    u8         next;
    u8         hours;

    if (g_GameRequest != GAME_REQUEST_SCENE_CAMERA) {
        clock = &g_SaveData.play_clock;
        if ((*(u32*)clock & 0xFFFFFFu) != GAME_CLOCK_STOPPED) {
            if (++clock->thirtieths >= GAME_CLOCK_THIRTIETHS_PER_SECOND) {
                clock->thirtieths = 0;
                if (++clock->seconds >= GAME_CLOCK_SECONDS_PER_MINUTE) {
                    clock->seconds = 0;
                    if (++clock->minutes >= GAME_CLOCK_MINUTES_PER_HOUR) {
                        hours = clock->hours;
                        if (hours < GAME_CLOCK_MAX_HOURS) {
                            clock->minutes = 0;
                            clock->hours   = hours + 1;
                        } else {
                            clock->minutes = GAME_CLOCK_MINUTES_PER_HOUR - 1;
                            clock->seconds = GAME_CLOCK_SECONDS_PER_MINUTE - 1;
                        }
                    }
                }
            }
        }
        timer1 = &g_SaveData.celerity_timer;
        if (*(u32*)timer1 != 0u) {
            next               = timer1->thirtieths - 1;
            timer1->thirtieths = next;
            if ((s8)next < 0) {
                timer1->thirtieths = GAME_CLOCK_THIRTIETHS_PER_SECOND - 1;
                next               = timer1->seconds - 1;
                timer1->seconds    = next;
                if ((s8)next < 0) {
                    timer1->seconds = GAME_CLOCK_SECONDS_PER_MINUTE - 1;
                    next            = timer1->minutes - 1;
                    timer1->minutes = next;
                    if ((s8)next < 0) {
                        next = timer1->hours;
                        if (next != 0u) {
                            timer1->minutes = GAME_CLOCK_MINUTES_PER_HOUR - 1;
                            timer1->hours   = next - 1;
                        } else {
                            timer1->minutes = 0;
                            timer1->seconds = 0;
                        }
                    }
                }
            }
        }
        timer2 = &g_SaveData.bonebreak_timer;
        if (*(u32*)timer2 != 0u) {
            next               = timer2->thirtieths - 1;
            timer2->thirtieths = next;
            if ((s8)next < 0) {
                timer2->thirtieths = GAME_CLOCK_THIRTIETHS_PER_SECOND - 1;
                next               = timer2->seconds - 1;
                timer2->seconds    = next;
                if ((s8)next < 0) {
                    timer2->seconds = GAME_CLOCK_SECONDS_PER_MINUTE - 1;
                    next            = timer2->minutes - 1;
                    timer2->minutes = next;
                    if ((s8)next < 0) {
                        next = timer2->hours;
                        if (next != 0u) {
                            timer2->minutes = GAME_CLOCK_MINUTES_PER_HOUR - 1;
                            timer2->hours   = next - 1;
                        } else {
                            timer2->minutes = 0;
                            timer2->seconds = 0;
                        }
                    }
                }
            }
        }
    }
}

/* func_80198F1C */
MATCH void Game_CameraOrbitByPad(void) {
    if ((g_PadStates[0].held & g_InputMasks[FIELD_INPUT_VIEW]) == 0) {
        if (g_AreaCameraAngle.vz >= ANGLE_45 + 1) {
            g_SysThreads[0].tail.game_entry.pad_29[0] = 0;
        } else if (g_AreaCameraAngle.vz < ANGLE_45) {
            g_SysThreads[0].tail.game_entry.pad_29[0] = 1;
        }
        {
            u16* counter = &g_SysThreads[0].tail.game_entry.substate;
            *counter += 1;
        }
        return;
    }
    if ((g_PadStates[0].held & PADLdown) && (g_AreaCameraAngle.vx >= -0x2A9)) {
        u16* mirror = (u16*)&g_CameraOrbitAngle.vx;
        g_AreaCameraAngle.vx -= AREA_CAMERA_STEP;
        *mirror -= AREA_CAMERA_STEP;
    }
    if ((g_PadStates[0].held & PADLup) && (g_AreaCameraAngle.vx < -0x1C7)) {
        u16* mirror = (u16*)&g_CameraOrbitAngle.vx;
        g_AreaCameraAngle.vx += AREA_CAMERA_STEP;
        *mirror += AREA_CAMERA_STEP;
    }
    if ((g_PadStates[0].held & PADLright) && (g_AreaCameraAngle.vz < 853)) {
        u16* mirror = &g_CameraOrbitAngleZ;
        g_AreaCameraAngle.vz += AREA_CAMERA_STEP;
        *mirror += AREA_CAMERA_STEP;
    }
    if ((g_PadStates[0].held & PADLleft) && (g_AreaCameraAngle.vz >= 171)) {
        u16* mirror = &g_CameraOrbitAngleZ;
        g_AreaCameraAngle.vz -= AREA_CAMERA_STEP;
        *mirror -= AREA_CAMERA_STEP;
    }
}

/* func_801990D0 */
MATCH void Game_EaseCameraToRest(void) {
    s16* pos_x;
    u16* mirror_x;
    s16* pos_y;
    u16* mirror_y;
    s16  current;
    s16  clamp;
    u16  mirror_x_value;
    /* FAKE: pin the mirror halfword to v1 so the address keeps v0, as retail. */
    FAKE_REG(u16, mirror_y_value, "v1");

    pos_x   = &g_AreaCameraAngle.vx;
    current = *pos_x;
    if (current >= -0x2A9) {
        mirror_x       = (u16*)&g_CameraOrbitAngle.vx;
        mirror_x_value = *mirror_x;
        *pos_x         = current - AREA_CAMERA_STEP;
        *mirror_x      = mirror_x_value - AREA_CAMERA_STEP;
    } else {
        clamp                 = -682;
        *pos_x                = clamp;
        g_CameraOrbitAngle.vx = clamp;
    }
    pos_y   = &g_AreaCameraAngle.vz;
    current = *pos_y;
    if (current != ANGLE_45) {
        if (g_SysThreads[0].tail.game_entry.pad_29[0] == 0) {
            if (current >= ANGLE_45 + 1) {
                mirror_y       = &g_CameraOrbitAngleZ;
                mirror_y_value = *mirror_y;
                current -= AREA_CAMERA_STEP;
                *pos_y    = current;
                *mirror_y = mirror_y_value - AREA_CAMERA_STEP;
                return;
            }
        } else if (current < ANGLE_45) {
            mirror_y       = &g_CameraOrbitAngleZ;
            mirror_y_value = *mirror_y;
            current += AREA_CAMERA_STEP;
            *pos_y    = current;
            *mirror_y = mirror_y_value + AREA_CAMERA_STEP;
            return;
        }
        *pos_y              = ANGLE_45;
        g_CameraOrbitAngleZ = ANGLE_45;
    }
}
