#ifndef OVERLAY_WORLD04_AREA158_13_H
#define OVERLAY_WORLD04_AREA158_13_H

/* The world04/area158/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA158_SAMPLE_1_DOOR_STEP_HANDLERS_COUNT 5
#define AREA158_SAMPLE_1_DOOR_CELLS_BYTES         12

/* The global state byte the area update gates on. */

/* The party position in 16.16 fixed point. */
/* The payload's per-state handler table and its entry coordinate pairs. */
extern PORT(const) Callback g_AreaSample1DoorStepHandlers[AREA158_SAMPLE_1_DOOR_STEP_HANDLERS_COUNT];
extern u8 g_AreaSample1DoorCells[AREA158_SAMPLE_1_DOOR_CELLS_BYTES];

/* func_801F2C48 */
void Area_SampleDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenOffBottom(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenUp(void);

/* The scratchpad cell holding this mode's work pointer. */
/* The overlay's frame handler. */
#endif
