#ifndef OVERLAY_WORLD01_AREA068_13_H
#define OVERLAY_WORLD01_AREA068_13_H

/* The world01/area068/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

/* Frames without a press before a well minigame phase ends, and steps of the bucket swish. */
#define WELL_IDLE_FRAMES_MAX    0x1C
#define WELL_SWISH_STEPS        8
#define WELL_SWISH_DELAY_FRAMES 0xC

/* The lowering and raising phases each last one of 16 random times. */
#define WELL_TIME_LIMIT_COUNT   16
#define WELL_TIME_LIMIT_MASK    (WELL_TIME_LIMIT_COUNT - 1)

/* Task modes of the well minigame, the index of its handler table. Lowering and raising run the same
 * ready, count and repeat cycle: a press in "ready" goes to "count", which goes to "repeat"; a press in
 * "repeat" goes back to "ready". */
enum WellMode {
    WELL_MODE_BEGIN        = 0,
    WELL_MODE_LOWER_READY  = 1,
    WELL_MODE_LOWER_COUNT  = 3,
    WELL_MODE_LOWER_REPEAT = 4,
    WELL_MODE_LOWER_DONE   = 0xA,
    WELL_MODE_SWISH_INPUT  = 0xB,
    WELL_MODE_SWISH_DELAY  = 0xC,
    WELL_MODE_SWISH_STEP   = 0xD,
    WELL_MODE_RAISE_BEGIN  = 0xF,
    WELL_MODE_RAISE_READY  = 0x10,
    WELL_MODE_RAISE_COUNT  = 0x11,
    WELL_MODE_RAISE_REPEAT = 0x12,
    WELL_MODE_RAISE_CHECK  = 0x14,
    WELL_MODE_SUCCESS      = 0x15,
    WELL_MODE_FAIL         = 0x16,
};

/* Sound SE of the well minigame (bank 2). */
#define WELL_CUE_LOWER_END_READY     EMI_SE_ID(SND_BANK_AREA, 0)
#define WELL_CUE_LOWER_END_REPEAT    EMI_SE_ID(SND_BANK_AREA, 1)
#define WELL_CUE_SWISH               EMI_SE_ID(SND_BANK_AREA, 2)

#define AREA068_WELL_POSE_STEP_COUNT 4
#define AREA068_MODE_COUNT           23
#define AREA068_CHAR_SELECTION_COUNT 12
#define AREA068_ANSWER_MESSAGE_COUNT 2
#define AREA068_SLIDE_STEP_COUNT     2
#define AREA068_SLIDE_OFFSET_COUNT   16
#define AREA068_DEF_TARGET0_COUNT    8

extern u8       g_WellTimeLimits[WELL_TIME_LIMIT_COUNT];
extern Callback g_WellPoseStepHandlers[AREA068_WELL_POSE_STEP_COUNT];
/* D_801F4004 */
extern Callback g_AreaModeHandlers[AREA068_MODE_COUNT];
extern u8       g_AreaCafeType4ActorSelections[AREA068_CHAR_SELECTION_COUNT];
extern u8       g_AreaCafeType13ActorSelections[AREA068_CHAR_SELECTION_COUNT];
extern u16      g_AreaAnswerScriptMessages[AREA068_ANSWER_MESSAGE_COUNT];
extern u16      g_AreaCafeWellAnswerMessages[AREA068_ANSWER_MESSAGE_COUNT];
extern Callback g_AreaCafeSlideSmallStepHandlers[AREA068_SLIDE_STEP_COUNT];
extern s8       g_AreaCafeSlideSmallOffsets[AREA068_SLIDE_OFFSET_COUNT];

extern Callback g_AreaCafeSlideWideStepHandlers[AREA068_SLIDE_STEP_COUNT];
extern s8       g_AreaCafeSlideWideOffsets[AREA068_SLIDE_OFFSET_COUNT];
/* D_801F4DFC */
extern u8       g_WellLowerTimer;
/* D_801F4E00 */
extern u8       g_WellRaiseTimer;
/* D_801F4E04 */
extern u16      g_WellPressCount;
/* D_801F4E08 */
extern u16      g_WellLowerCount;
/* D_801F4E0C */
extern u8       g_WellIdleFrames;
/* D_801F4E10 */
extern u8       g_WellSwishStep;
/* D_801F4E14 */
extern u16      g_WellSwishButtons;

/* One tick of the lowering timer: running out stores the press count and ends the phase; a press counts
 * and takes press_mode, otherwise idle_mode. */
#define WELL_TICK_LOWER(end_cue, press_mode, idle_mode)  \
    if (--g_WellLowerTimer == 0) {                       \
        SND_SEPlay(end_cue);                             \
        g_WellLowerTimer         = 0;                    \
        g_WellLowerCount         = g_WellPressCount;     \
        SELF(Actor)->header.mode = WELL_MODE_LOWER_DONE; \
    } else if (g_PadStates[0].pressed == PADRup) {       \
        g_WellIdleFrames = 0;                            \
        g_WellPressCount += 1;                           \
        SELF(Actor)->header.mode = (press_mode);         \
    } else {                                             \
        SELF(Actor)->header.mode = (idle_mode);          \
    }

enum {
    AREA068_AREAEXITS_SIZE                 = 48,
    AREA068_AREAUNK2C_SIZE                 = 16,
    AREA068_AREASETUPSTREAM_SIZE           = 1284,
    AREA068_AREASCRIPT0_SIZE               = 44,
    AREA068_AREASCRIPT1_SIZE               = 20,
    AREA068_AREASCRIPT2_SIZE               = 12,
    AREA068_AREASCRIPT3_SIZE               = 4,
    AREA068_AREASCRIPT4_SIZE               = 4,
    AREA068_AREASCRIPT5_SIZE               = 4,
    AREA068_AREASCRIPTS_SIZE               = 6,
    AREA068_AREASCRIPT14_0_SIZE            = 8,
    AREA068_AREASCRIPT14_1_SIZE            = 8,
    AREA068_AREASCRIPT14_2_SIZE            = 8,
    AREA068_AREASCRIPT14_3_SIZE            = 8,
    AREA068_AREASCRIPT14_4_SIZE            = 8,
    AREA068_AREASCRIPT14_5_SIZE            = 8,
    AREA068_AREASCRIPT14_6_SIZE            = 8,
    AREA068_AREASCRIPT14_7_SIZE            = 8,
    AREA068_AREASCRIPT14_8_SIZE            = 8,
    AREA068_AREASCRIPT14_9_SIZE            = 8,
    AREA068_AREASCRIPT14_10_SIZE           = 152,
    AREA068_AREASCRIPT14_11_SIZE           = 240,
    AREA068_AREASCRIPT14_12_SIZE           = 116,
    AREA068_AREASCRIPT14_13_SIZE           = 16,
    AREA068_AREASCRIPT14_14_SIZE           = 4,
    AREA068_AREASCRIPT14_15_SIZE           = 84,
    AREA068_AREASCRIPT14_16_SIZE           = 40,
    AREA068_AREASCRIPT14_17_SIZE           = 52,
    AREA068_AREASCRIPT14_18_SIZE           = 64,
    AREA068_AREASCRIPT14_19_SIZE           = 20,
    AREA068_AREASCRIPT14_20_SIZE           = 32,
    AREA068_AREASCRIPT14_21_SIZE           = 24,
    AREA068_AREASCRIPT14_22_SIZE           = 12,
    AREA068_AREASCRIPT14_23_SIZE           = 12,
    AREA068_AREASCRIPT14_24_SIZE           = 16,
    AREA068_AREASCRIPT14_25_SIZE           = 8,
    AREA068_AREASCRIPT14_26_SIZE           = 12,
    AREA068_AREASCRIPT14_27_SIZE           = 28,
    AREA068_AREASCRIPT14_28_SIZE           = 12,
    AREA068_AREASCRIPT14_29_SIZE           = 12,
    AREA068_AREASCRIPT14_30_SIZE           = 12,
    AREA068_AREASCRIPT14_31_SIZE           = 4,
    AREA068_AREASCRIPT14_32_SIZE           = 24,
    AREA068_AREASCRIPT14_33_SIZE           = 12,
    AREA068_AREASCRIPT14_34_SIZE           = 12,
    AREA068_AREASCRIPT14_35_SIZE           = 12,
    AREA068_AREASCRIPTS14_SIZE             = 36,
    AREA068_AREACAMERASCRIPT0_SIZE         = 4,
    AREA068_AREACAMERASCRIPTS_SIZE         = 1,
    AREA068_AREASETUPCHAIN0_SIZE           = 16,
    AREA068_AREASETUPCHAIN1_SIZE           = 16,
    AREA068_AREASETUPCHAIN2_SIZE           = 16,
    AREA068_AREASETUPCHAIN3_SIZE           = 16,
    AREA068_AREASETUPCHAIN4_SIZE           = 16,
    AREA068_AREASETUPCHAIN5_SIZE           = 16,
    AREA068_AREASETUPCHAIN6_SIZE           = 32,
    AREA068_AREASETUPCHAIN7_SIZE           = 20,
    AREA068_AREASETUPCHAIN8_SIZE           = 12,
    AREA068_AREASETUPCHAIN9_SIZE           = 20,
    AREA068_AREASETUPLISTS_SIZE            = 10,
    AREA068_AREADEFROWS_SIZE               = 1,
    AREA068_AREAAREASCRIPTS_SIZE           = 9,
    AREA068_AREASTEPS_SIZE                 = 7,
    AREA068_AREACAFESLIDESMALLOFFSETS_SIZE = 16,
    AREA068_AREACAFESLIDEWIDEOFFSETS_SIZE  = 16,
};

#endif
