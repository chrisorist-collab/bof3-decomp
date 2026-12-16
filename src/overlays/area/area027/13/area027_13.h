#ifndef OVERLAY_WORLD00_AREA027_13_H
#define OVERLAY_WORLD00_AREA027_13_H

/* The area027 world overlay's local declarations: the state selectors, the
 * reset sentinel and the work state handler table. Only this image includes
 * the file. */

#include "overlays/area/worlds/world00.h"

typedef struct AreaTrail {
    Vec3S32 pos;                     /* 0x00 - the head anchor */
    s32     pad_0C;                  /* 0x0C */
    s32     radius;                  /* 0x10 - the ring radius */
    u16     angle;                   /* 0x14 - the rotation angle */
    u16     pad_16;                  /* 0x16 */
    DVECTOR points[WORLD_TRAIL_MAX]; /* 0x18 - the trail points */
} AreaTrail;

ASSERT_OFFSET(AreaTrail, points, 0x18);
ASSERT_SIZE(AreaTrail, WORLD_TRAIL_SIZE);

/* Reset sentinel stored to g_UIMessageRequest by the request handlers. */
#define RESET_SENTINEL 0xFFFF

/* func_801F37E4 */
void Area_RunEastDropIn(void);
/* func_801F394C */
void Area_RunWestDropIn(void);

#define AREA027_STEP_HANDLER_COUNT 4
extern PORT(const) Callback g_AreaStepHandlers[AREA027_STEP_HANDLER_COUNT];

#endif
