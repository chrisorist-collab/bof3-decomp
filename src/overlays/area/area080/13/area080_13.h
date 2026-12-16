#ifndef OVERLAY_WORLD02_AREA080_13_H
#define OVERLAY_WORLD02_AREA080_13_H

/* The world02/area080/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA_SPARK_TRAIL_POINTS     4u
#define AREA080_SPARK_PAD_02_BYTES  2
#define AREA080_SPARK_PAD_14_BYTES  4
#define AREA080_SPARK_PAD_24_BYTES  4
#define AREA080_SPARK_PAD_34_BYTES  0xC
#define AREA080_RING_MODE_COUNT     6
#define AREA080_SPARK_COLOR_COUNT   8
#define AREA080_CHOICE_COUNT        2
#define AREA080_SPARK_SCRATCH_BYTES 0x30

/* The frame count of one ring step: the timer the ring start and each step set. */
#define AREA_RING_STEP_FRAMES       16

/* One of the eight sparks the area keeps after the ring in its work area:
 * it drifts by its velocity and settles on the ground. */
typedef struct AreaSparkSlot {
    u8       active;                                /* 0x00 */
    u8       life;                                  /* 0x01 - frames left; the slot frees at 0 */
    u8       pad_02[AREA080_SPARK_PAD_02_BYTES];    /* 0x02 */
    CVECTOR  color;                                 /* 0x04 */
    s32      velocity_x;                            /* 0x08 */
    s32      velocity_y;                            /* 0x0C */
    s32      velocity_z;                            /* 0x10 */
    u8       pad_14[AREA080_SPARK_PAD_14_BYTES];    /* 0x14 */
    WorldPos origin;                                /* 0x18 - where the spark starts */
    u8       pad_24[AREA080_SPARK_PAD_24_BYTES];    /* 0x24 */
    WorldPos pos;                                   /* 0x28 */
    u8       pad_34[AREA080_SPARK_PAD_34_BYTES];    /* 0x34 */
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
extern PORT(const) Callback g_AreaContestGarrRingModeHandlers[AREA080_RING_MODE_COUNT];
extern CVECTOR g_AreaContestGarrSparkColors[AREA080_SPARK_COLOR_COUNT];
extern u16     g_AreaAnswerScriptMessages[AREA080_CHOICE_COUNT];
extern u16     g_AreaContestGarrChoiceMessages[AREA080_CHOICE_COUNT];

enum {
    AREA080_EXITS_SIZE         = 72,
    AREA080_UNK2C_SIZE         = 24,
    AREA080_SETUPSTREAM_SIZE   = 460,
    AREA080_SCRIPT0_SIZE       = 12,
    AREA080_SCRIPT1_SIZE       = 132,
    AREA080_SCRIPT2_SIZE       = 84,
    AREA080_SCRIPT3_SIZE       = 40,
    AREA080_SCRIPT4_SIZE       = 44,
    AREA080_SCRIPT5_SIZE       = 36,
    AREA080_SCRIPT6_SIZE       = 40,
    AREA080_SCRIPT7_SIZE       = 44,
    AREA080_SCRIPT8_SIZE       = 8,
    AREA080_SCRIPTS_SIZE       = 9,
    AREA080_SCRIPT14_0_SIZE    = 8,
    AREA080_SCRIPT14_1_SIZE    = 8,
    AREA080_SCRIPT14_2_SIZE    = 4,
    AREA080_SCRIPT14_3_SIZE    = 4,
    AREA080_SCRIPT14_4_SIZE    = 8,
    AREA080_SCRIPT14_5_SIZE    = 8,
    AREA080_SCRIPT14_6_SIZE    = 48,
    AREA080_SCRIPT14_7_SIZE    = 28,
    AREA080_SCRIPT14_8_SIZE    = 36,
    AREA080_SCRIPT14_9_SIZE    = 48,
    AREA080_SCRIPT14_10_SIZE   = 28,
    AREA080_SCRIPT14_11_SIZE   = 28,
    AREA080_SCRIPT14_12_SIZE   = 16,
    AREA080_SCRIPT14_13_SIZE   = 8,
    AREA080_SCRIPT14_14_SIZE   = 28,
    AREA080_SCRIPT14_15_SIZE   = 24,
    AREA080_SCRIPT14_16_SIZE   = 16,
    AREA080_SCRIPT14_17_SIZE   = 28,
    AREA080_SCRIPT14_18_SIZE   = 24,
    AREA080_SCRIPT14_19_SIZE   = 16,
    AREA080_SCRIPTS14_SIZE     = 20,
    AREA080_SETUPCHAIN0_SIZE   = 12,
    AREA080_SETUPCHAIN1_SIZE   = 16,
    AREA080_SETUPLISTS_SIZE    = 2,
    AREA080_CAMERASCRIPT0_SIZE = 48,
    AREA080_CAMERASCRIPTS_SIZE = 1,
    AREA080_STEPS_SIZE         = 7,
};

#endif
