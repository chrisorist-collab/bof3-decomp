#ifndef OVERLAY_BMAGIC_MAGIC150_03_H
#define OVERLAY_BMAGIC_MAGIC150_03_H

/* The bmagic/magic150/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EC2E0 */
extern BattleEffect* g_BattleActiveEffect;

/* D_801EEC04 */
extern Callback g_BMagicOverlayModeHandlers[BMAGIC_BATTLER_MODE_COUNT];

/* One sparkle the eye beam draws. */
typedef struct Magic150Spark {
    u16 active; /* 0x00 */
    s16 offset; /* 0x02 */
    u16 angle;  /* 0x04 */
    s16 life;   /* 0x06 */
} Magic150Spark;

ASSERT_OFFSET(Magic150Spark, active, 0x00);
ASSERT_OFFSET(Magic150Spark, offset, 0x02);
ASSERT_OFFSET(Magic150Spark, angle, 0x04);
ASSERT_OFFSET(Magic150Spark, life, 0x06);
ASSERT_SIZE(Magic150Spark, 0x08);

#define BMAGIC_EYE_BEAM_PAD_16_BYTES 2
#define BMAGIC_EYE_BEAM_SPARK_COUNT  8

/* The beam origin, the ring radius, the offset and angle that place the beam's path, and the eight sparks the cursor walks. */
typedef struct Magic150Beam {
    VECTOR        origin; /* 0x00 */
    s16           radius; /* 0x10 */
    s16           offset; /* 0x12 */
    u16           angle;  /* 0x14 */
    u8            pad_16[BMAGIC_EYE_BEAM_PAD_16_BYTES];
    Magic150Spark sparks[BMAGIC_EYE_BEAM_SPARK_COUNT]; /* 0x18 */
} Magic150Beam;

ASSERT_OFFSET(Magic150Beam, origin, 0x00);
ASSERT_OFFSET(Magic150Beam, radius, 0x10);
ASSERT_OFFSET(Magic150Beam, offset, 0x12);
ASSERT_OFFSET(Magic150Beam, angle, 0x14);
ASSERT_OFFSET(Magic150Beam, sparks, 0x18);
ASSERT_SIZE(Magic150Beam, 0x58);
/* D_801EFA9C */
extern Magic150Beam   g_BMagicEyeBeamState;
/* The cursor over the spark table. */
/* D_801EFAF4 */
extern Magic150Spark* g_BMagicEyeBeamSparkCursor;

#define PROJECTED_SPAN_POINT_COUNT 3

/* A world point and the screen cells its left, centre and right projections land in. */
typedef struct ProjectedSpan {
    VECTOR  pos;
    DVECTOR screen[PROJECTED_SPAN_POINT_COUNT]; /* 0x10 left, 0x14 centre, 0x18 right */
} ProjectedSpan;

ASSERT_SIZE(ProjectedSpan, 0x1c);

/* The two projected spans a beam segment joins. */
typedef struct Magic150SpanPair {
    ProjectedSpan previous; /* 0x00 */
    ProjectedSpan current;  /* 0x1C */
} Magic150SpanPair;

ASSERT_OFFSET(Magic150SpanPair, current, 0x1C);
ASSERT_SIZE(Magic150SpanPair, 0x38);
/* The beam segment the beam draw walks along its path. */
/* D_801EFAF8 */
extern Magic150SpanPair g_BMagicEyeBeamSpan;

void func_801AFE18(void);

void BMagic_EyeBeamStart(void);
void BMagic_EyeBeamCharge(void);
void BMagic_EyeBeamWaitSparks(void);
void BMagic_EyeBeamWiden(void);
void BMagic_EyeBeamFire(void);
void BMagic_EyeBeamShrink(void);

#endif
