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

enum {
    AREA128_GLOW_POINT_COUNT       = 9,
    AREA128_GLOW_REACH_COUNT       = 9,
    AREA128_GLOW_QUAD_BYTES        = 8,
    AREA128_EXIT_BYTES             = 96,
    AREA128_SETUP_STREAM_BYTES     = 948,
    AREA128_SCRIPT_STREAM_BYTES    = 552,
    AREA128_SCRIPT_COUNT           = 16,
    AREA128_SCRIPTS14_STREAM_BYTES = 788,
    AREA128_SCRIPTS14_COUNT        = 20,
    AREA128_CAMERA_STREAM_BYTES    = 44,
    AREA128_CAMERA_SCRIPT_COUNT    = 2,
    AREA128_SETUP_CHAIN_BYTES      = 40,
    AREA128_SETUP_LIST_COUNT       = 2,
    AREA128_STEP_HANDLER_COUNT     = 4,
};

/* D_801F32E0 */
extern AreaGlowPoint g_AreaMachineDockGlowPoints[AREA128_GLOW_POINT_COUNT];
/* D_801F3328 */
extern AreaGlowReach g_AreaMachineDockGlowReaches[AREA128_GLOW_REACH_COUNT];
/* The glow quads Area_MachineDockDrawGlowRing draws. */
#define AREA128_GLOW_QUAD_COUNT 6
/* The first point of each glow quad: the quad spans it and the next one. */
/* D_801F334C */
extern u8 g_AreaMachineDockGlowQuads[AREA128_GLOW_QUAD_BYTES];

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
