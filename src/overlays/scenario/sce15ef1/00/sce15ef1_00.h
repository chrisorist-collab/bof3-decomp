#ifndef OVERLAY_SCENARIO_SCE15EF1_00_H
#define OVERLAY_SCENARIO_SCE15EF1_00_H

/* The scenario/sce15ef1/00 overlay's local declarations. */

#define SCENE_ENTITY_DISPATCH_COUNT 9
#include "overlays/scenario/scenario.h"

enum {
    SCE15EF1_SCENARIO15_RING_MODES_COUNT     = 4,
    SCE15EF1_SCENARIO15_DISSOLVE_MODES_COUNT = 6,
    SCE15EF1_SCENARIO15_REFORM_MODES_COUNT   = 11,
    SCE15EF1_SHARD_ORDER_COUNT               = 16,
    SCE15EF1_WORLD_SPINS_COUNT               = 32,
};

#define AREA_SPIN_RADIUS     16
#define AREA_SPIN_PITCH      (RANDOM_MASK(0x7FF) - 0x400)
#define AREA_SPIN_SCALE_MASK 0x2
#define AREA_SPIN_SCALE_BASE 3
#define AREA_SPIN_FADE       0x40

/* D_801D3954 */
extern PORT(const) Callback g_Scenario15DissolveModes[SCE15EF1_SCENARIO15_DISSOLVE_MODES_COUNT];
/* D_801D396C */
extern PORT(const) Callback g_Scenario15RingModes[SCE15EF1_SCENARIO15_RING_MODES_COUNT];
/* D_801D397C */
extern PORT(const) Callback g_Scenario15ReformModes[SCE15EF1_SCENARIO15_REFORM_MODES_COUNT];

/* One of the sixteen effect slots in g_Scenario15EffectSlots. */
#define EFFECT_SLOT_COUNT             16
#define SCENARIO15_CAPTURE_RECT_COUNT 3

/* D_801D39A8 */
extern AreaSpawnSlot g_Scenario15EffectSlots[EFFECT_SLOT_COUNT];

/* The captured image is 96 x 120 pixels (the larger rect of g_Scenario15CaptureRects); g_Scenario15TrailDotCount dots of 10 bytes follow it. */
#define SCENE_CAPTURE_PIXELS 96 * 120
#define SCENE_DOT_TRAIL      AREA_CAPTURE_PARTICLES(TrailDot, SCENE_CAPTURE_PIXELS)

/* D_801D393C */
extern RECT g_Scenario15CaptureRects[SCENARIO15_CAPTURE_RECT_COUNT];

/* D_801D3B28 */
extern SpinEffect g_WorldSpins[SCE15EF1_WORLD_SPINS_COUNT];
/* D_801D40A8 */
extern u16        g_Scenario15TrailDotCount;
/* D_801D40AC */
extern u8         g_Scenario15CaptureRectIndex;
/* D_801D40B0 */
extern u16*       g_Scenario15CapturePixel;
/* D_801D40B4 */
extern TrailDot*  g_Scenario15TrailDotCursor;

/* func_801D147C */
void GFX_DrawColorFan(s32* pos, s16 origin, s32 flags);
/* func_801D1678 */
void Scene_Scenario15OrbDrawTrail(s32* from, s32* to, u8 intensity);

void Scene_Scenario15OrbSpawnSpark(void);
/* func_801D1A60 */
s32  Scene_Scenario15OrbDrawSparks(void);
void Scene_Scenario15OrbDrawShards(void);
void Scene_Scenario15OrbClearSparks(void);
/* func_801D2138 */
void Scene_SwapWords(s32* first, s32* second);

void Scene_ClearActor(void);
void Scene_Scenario15DissolveCapture(void);
void Scene_Scenario15DissolveSampleDots(void);
void Scene_Scenario15DissolveScatterDots(void);
void Scene_Scenario15DissolveSpawnCopy(void);
void Scene_Scenario15DissolveStepDots(void);
void Scene_Scenario15RingGrow(void);
void Scene_Scenario15RingRewind(void);
void Scene_Scenario15RingShrink(void);
void Scene_Scenario15RingStart(void);

void Scene_Scenario15ReformClear(void);
void Scene_Scenario15ReformCapture(void);
void Scene_Scenario15ReformGatherDots(void);
void Scene_Scenario15ReformSampleDots(void);
void Scene_Scenario15ReformScatterDots(void);
void Scene_Scenario15ReformSpawnCopy(void);

void Area_InitSpin(SpinEffect* spin);

void Scene_Scenario15OrbStart(void);
void Scene_Scenario15OrbGrow(void);
void Scene_Scenario15OrbHold(void);
void Scene_Scenario15OrbRise(void);
void Scene_Scenario15OrbSparkle(void);
void Scene_Scenario15OrbLaunch(void);
void Scene_Scenario15OrbFly(void);
void Scene_Scenario15OrbFlyWait(void);
void Scene_Scenario15OrbFade(void);

#endif
