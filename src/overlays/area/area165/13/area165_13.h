#ifndef OVERLAY_WORLD04_AREA165_13_H
#define OVERLAY_WORLD04_AREA165_13_H

/* The world04/area165/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET        0x30
#define ACTOR_SCREEN_X_STEP       0x20
#define ACTOR_SCREEN_X_THRESHOLD  0x100

#define AREA165_DOOR_STEP_COUNT   5
#define AREA165_DOOR_CELLS_BYTES  8
#define AREA165_GATE_STEP_COUNT   4
#define AREA165_GATE_TARGET_COUNT 2

/* The party position in 16.16 fixed point. */
/* The scratchpad cell holding this mode's work pointer. */
/* The payload's first words: the per-state handler pointers and its entry coordinate pairs. */
extern PORT(const) Callback g_AreaSample9DoorStepHandlers[AREA165_DOOR_STEP_COUNT];
extern u8 g_AreaSample9DoorCells[AREA165_DOOR_CELLS_BYTES];
extern PORT(const) Callback g_AreaSample9GateStepHandlers[AREA165_GATE_STEP_COUNT];
/* The destination cell pairs the gate step pass reads. */
/* D_801F35C0 */
extern Cell2 g_AreaSample9GateTargets[AREA165_GATE_TARGET_COUNT];

/* The overlay's frame handler. */
/* func_801F2C48 */
void Area_SampleDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenDown(void);
/* func_801F345C */
void Area_SampleGateStart(void);
void Area_ActorAdvanceTimer(void);
/* func_801F3518 */
void Area_SampleGateClose(void);
#endif
