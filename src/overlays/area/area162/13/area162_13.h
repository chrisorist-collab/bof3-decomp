#ifndef OVERLAY_WORLD04_AREA162_13_H
#define OVERLAY_WORLD04_AREA162_13_H

/* The world04/area162/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA_SAMPLE5_DOOR_STEP_COUNT 5
#define AREA_SAMPLE5_DOOR_CELL_BYTES 8
extern PORT(const) Callback g_AreaSample5DoorStepHandlers[AREA_SAMPLE5_DOOR_STEP_COUNT];
extern u8 g_AreaSample5DoorCells[AREA_SAMPLE5_DOOR_CELL_BYTES];
#define AREA_EVENT_STEP_HANDLERS g_AreaSample5DoorStepHandlers

/* The overlay's frame handler. */
/* func_801F2C48 */
void Area_SampleDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenOffBottom(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenUp(void);
#endif
