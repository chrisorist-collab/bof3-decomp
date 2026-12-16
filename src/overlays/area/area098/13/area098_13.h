#ifndef OVERLAY_WORLD02_AREA098_13_H
#define OVERLAY_WORLD02_AREA098_13_H

/* The world02/area098/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* The work-window byte offset and row stride this overlay scans. */
#define SCRATCH_ROW_OFFSET             0x00
#define SCRATCH_ROW_STRIDE             0x1C

/* The work-window byte offset, row stride and row count this overlay clears. */
#define SCRATCH_COLUMN_OFFSET          0
#define SCRATCH_COLUMN_STRIDE          0x18
#define SCRATCH_COLUMN_COUNT           8

#define AREA_SPIN_RADIUS               16
#define AREA_SPIN_PITCH                (RANDOM_MASK(0x7FF) - 0x400)
#define AREA_SPIN_SCALE_MASK           0x2
#define AREA_SPIN_SCALE_BASE           3
#define AREA_SPIN_FADE                 0x20
#define AREA098_CAPTURE_RECT_COUNT     2
#define AREA098_DISSOLVE_MODE_COUNT    5
#define AREA098_RAY_MODE_COUNT         3
#define AREA098_BURST_MODE_COUNT       9
#define AREA098_MOTE_MODE_COUNT        4
#define AREA098_MOTE_TYPE_COUNT        3
#define AREA098_STREAK_PAD05_BYTES     3
#define AREA098_EXIT_BYTES             12
#define AREA098_EXIT_LIST0_BYTES       20
#define AREA098_EXIT_COUNT_BYTES       4
#define AREA098_EXIT_LIST_COUNT        1
#define AREA098_TILE_RUN_BYTES         8
#define AREA098_SETUP_STREAM_BYTES     80
#define AREA098_SCRIPT0_BYTES          4
#define AREA098_SCRIPT1_BYTES          184
#define AREA098_SCRIPT_COUNT           2
#define AREA098_SCRIPTS14_STREAM_BYTES 736
#define AREA098_SCRIPTS14_COUNT        11
#define AREA098_CAMERA_SCRIPT0_BYTES   8
#define AREA098_CAMERA_SCRIPT_COUNT    1
#define AREA098_SETUP_CHAIN_BYTES      128
#define AREA098_SETUP_LIST_COUNT       3
#define AREA098_AREA_SCRIPT_COUNT      7
#define AREA098_SHUFFLE_ORDER_COUNT    16
#define AREA098_CAMERA_SCRATCH_BYTES   32
#define AREA098_WALL_SCRATCH_BYTES     0x40

/* D_801F5F68 */
extern PORT(const) Callback g_AreaDeisDissolveModeHandlers[AREA098_DISSOLVE_MODE_COUNT];
/* D_801F5F7C */
extern PORT(const) Callback g_AreaDeisRayModeHandlers[AREA098_RAY_MODE_COUNT];
/* D_801F5F88 */
extern PORT(const) Callback g_AreaDeisBurstModeHandlers[AREA098_BURST_MODE_COUNT];
/* D_801F5FAC */
extern PORT(const) Callback g_AreaDeisMoteModeHandlers[AREA098_MOTE_MODE_COUNT];
extern void (*g_DeisRoomMoteTypeHandlers[AREA098_MOTE_TYPE_COUNT])(void* slot);

/* One 0x38-byte slot of the ray effect: a streak drawn between two points; the effect keeps 24 of them. */
typedef struct AreaStreakSlot {
    u8     active;     /* 0x00 - 0 marks a free slot */
    u8     type;       /* 0x01 */
    u8     life;       /* 0x02 */
    u8     head_shade; /* 0x03 - shade at the first point */
    u8     tail_shade; /* 0x04 - shade at the second point */
    u8     pad_05[AREA098_STREAK_PAD05_BYTES];
    VECTOR head;                 /* 0x08 */
    VECTOR tail;                 /* 0x18 */
    s32    vel[VEC3_AXIS_COUNT]; /* 0x28 */
    s32    pad_34;
} AreaStreakSlot;

ASSERT_SIZE(AreaStreakSlot, 0x38);

#define AREA_DEIS_RAYS AREA_WORK_AS(AreaStreakSlot)

extern u8 g_DeisRoomMoteHoldLatched;
extern u8 g_DeisRoomMoteFallLatched;

/* The dissolve effect's trail points: one per pixel after the captured image. */
/* The largest capture rect is 64 x 64 pixels. */
#define AREA_DEIS_PIXELS 64 * 64
#define AREA_TRAIL_DOTS  AREA_CAPTURE_PARTICLES(TrailDot, AREA_DEIS_PIXELS)

extern u16 g_DeisRoomDissolvePixelCount;

/* The per-image spawn step Area_UpdateSpawn runs between the slot claim and the slot pass. */
#define AREA_SPAWN_TICK             Area_DeisBurstDrawShards

#define AREA_SPAWN_SLOT_LIFE        0x10
#define AREA_SPAWN_SLOT_RADIUS      0x100
#define AREA_SPAWN_SLOT_CORE_SHADE  0x40
#define AREA_SPAWN_SLOT_RADIUS_STEP 0x10
void        GFX_DrawColorFan(s32* pos, s16 origin, s32 flags);
/* func_801F48E8 */
void        Area_DrawYellowLine(s32* from, s32* to, u8 intensity);
/* func_801F4D44 */
void        Area_DeisClearMotes(void);
/* func_801F4DBC */
void        Area_DeisInitMote(FallingSpark* slot);
/* func_801F4E7C */
s32         Area_DeisStepMotes(void);
/* func_801F5050 */
void        Area_DeisDrawWall(u8 shade);
/* func_801F5940 */
extern void Area_DeisBurstDrawShards(void);

/* One row of the screen-capture table: the region the trail dots copy from. */
extern RectU16 g_DeisRoomCaptureRects[AREA098_CAPTURE_RECT_COUNT];
extern u8      g_DeisRoomDissolvePartySlot;

void Area_UpdateSpawn(void);

/* func_801F4F60 */
void Area_DeisMoteFadeIn(Actor* actor);
/* func_801F4FB8 */
void Area_DeisMoteHold(u8* p);
void Area_DeisMoteFall(FallingSpark* slot);
void Area_DeisSpawnType37(void);
void Area_AnswerSetFlag9(void);
void Area_AnswerMasterSubStep3(void);
void Area_AnswerMasterSubStep5(void);
void Area_AnswerDeisComeBackSometime(void);
void Area_AnswerComeBackSometime(void);
void Area_StartEvent2D(void);
void Area_DeisInitCells(void);

#endif
