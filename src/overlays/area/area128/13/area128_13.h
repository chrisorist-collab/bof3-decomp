#ifndef OVERLAY_WORLD03_AREA128_13_H
#define OVERLAY_WORLD03_AREA128_13_H

/* The world03/area128/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

/* One point of the glow ring: its position and the grey level of the ring edge there. */
typedef struct AreaGlowPoint {
    Vec3S16 pos;
    u8      shade;
    u8      unk_07;
} AreaGlowPoint;

ASSERT_OFFSET(AreaGlowPoint, shade, 0x06);
ASSERT_SIZE(AreaGlowPoint, 0x08);

/* How far out the glow reaches from a point, and the height it reaches there. */
typedef struct AreaGlowReach {
    s16 radius;
    s16 z;
} AreaGlowReach;

ASSERT_SIZE(AreaGlowReach, 0x4);

extern AreaGlowPoint D_801F32E0[];
extern AreaGlowReach D_801F3328[];
/* The glow quads Area_MachineDockDrawGlowRing draws. */
#define AREA128_GLOW_QUAD_COUNT 6
/* The first point of each glow quad: the quad spans it and the next one. */
extern u8 D_801F334C[AREA128_GLOW_QUAD_COUNT];

/* func_801F2C04 */
void Area_MachineDockDrawGlowRing(void);
/* func_801F2F84 */
void Area_AnswerBoardShip(void);
void Area_AnswerStartNow(void);
/* func_801F3030 */
void Area_MachineDockPlaceActor(void);
void Area_SkipIfGarr(void);
/* func_801F30BC */
void Area_MachineDockDepartEvent(void);
/* func_801F3184 */
void Area_MachineDockStartEvent38(void* entity);
/* func_801F31D0 */
void Area_MachineDockOnLoad(void);

#endif
