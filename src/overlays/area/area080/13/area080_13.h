#ifndef OVERLAY_WORLD02_AREA080_13_H
#define OVERLAY_WORLD02_AREA080_13_H

/* The world02/area080/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA_SPARK_TRAIL_POINTS 4u

/* The frame count of one ring step: the timer the ring start and each step set. */
#define AREA_RING_STEP_FRAMES   16

/* One of the eight sparks the area keeps after the ring in its work area:
 * it drifts by its velocity and settles on the ground. */
typedef struct AreaSparkSlot {
    u8       active;                                /* 0x00 */
    u8       life;                                  /* 0x01 - frames left; the slot frees at 0 */
    u8       pad_02[2];                             /* 0x02 */
    CVECTOR  color;                                 /* 0x04 */
    s32      velocity_x;                            /* 0x08 */
    s32      velocity_y;                            /* 0x0C */
    s32      velocity_z;                            /* 0x10 */
    u8       pad_14[4];                             /* 0x14 */
    WorldPos origin;                                /* 0x18 - where the spark starts */
    u8       pad_24[4];                             /* 0x24 */
    WorldPos pos;                                   /* 0x28 */
    u8       pad_34[0xC];                           /* 0x34 */
    DVECTOR  origin_trail[AREA_SPARK_TRAIL_POINTS]; /* 0x40 */
    DVECTOR  pos_trail[AREA_SPARK_TRAIL_POINTS];    /* 0x50 */
} AreaSparkSlot;

ASSERT_OFFSET(AreaSparkSlot, color, 0x04);
ASSERT_OFFSET(AreaSparkSlot, velocity_x, 0x08);
ASSERT_OFFSET(AreaSparkSlot, velocity_z, 0x10);
ASSERT_OFFSET(AreaSparkSlot, origin, 0x18);
ASSERT_OFFSET(AreaSparkSlot, pos, 0x28);
ASSERT_OFFSET(AreaSparkSlot, origin_trail, 0x40);
ASSERT_OFFSET(AreaSparkSlot, pos_trail, 0x50);
ASSERT_SIZE(AreaSparkSlot, 0x60);

#define AREA_SPARK_SLOT_COUNT 8u
#define g_AreaSparks          MEM_PTR(AreaSparkSlot, AREA_WORK + sizeof(AreaRing))

/* D_80146954 declared in sys/actor.h. */
extern Callback       g_AreaContestGarrRingModeHandlers[];
extern CVECTOR        g_AreaContestGarrSparkColors[];
extern u16            g_AreaAnswerScriptMessages[2];
extern u16            g_AreaContestGarrChoiceMessages[];
extern u16            D_801F449C[];
extern AreaRing*      D_801F44A0;
extern AreaSparkSlot* D_801F44A4;

#endif
