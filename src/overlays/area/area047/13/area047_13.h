#ifndef OVERLAY_WORLD01_AREA047_13_H
#define OVERLAY_WORLD01_AREA047_13_H

/* The world01/area047/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA047_MODE_HANDLERS_COUNT 4

/* D_801F39C8 */
extern PORT(const) Callback g_AreaModeHandlers[AREA047_MODE_HANDLERS_COUNT];

/* The work window's sixteen ring effects, as the byte walks read them. */
#define AREA_RING_COUNT       16
#define AREA_RING_STRIDE      0x18
#define AREA_RING_FLAG_OFFSET 0x14

/* One ring effect of the work window: the ring the overlay leaves at the lead
 * member's position, its two projected sizes and the grey both ring passes
 * draw with. Area_DrawRingQuads reads +0x10 and +0x12 as signed halfwords and +0x17
 * as the grey. */
typedef struct AreaRingEffect {
    WorldPos pos;        /* 0x00 */
    s32      pad_0C;     /* 0x0C */
    s16      size;       /* 0x10 the size both ring passes project from */
    s16      size_delta; /* 0x12 what the second ring pass takes off the size */
    u8       active;     /* 0x14 nonzero while the ring is in use */
    u8       stage;      /* 0x15 the ring's trail stage */
    u8       timer;      /* 0x16 frames left; clears active at 0 */
    u8       shade;      /* 0x17 the grey both ring passes draw with */
} AreaRingEffect;

ASSERT_OFFSET(AreaRingEffect, pos, 0x00);
ASSERT_OFFSET(AreaRingEffect, size, 0x10);
ASSERT_OFFSET(AreaRingEffect, active, 0x14);
ASSERT_OFFSET(AreaRingEffect, shade, 0x17);
ASSERT_SIZE(AreaRingEffect, 0x18);

FAKE_ALIAS_DECL(s16 g_AreaCameraAngleZ);

/* func_801F34A0 */
void Area_BalconyDrawBanner(void);

#endif
