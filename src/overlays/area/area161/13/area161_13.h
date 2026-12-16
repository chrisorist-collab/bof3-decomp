#ifndef OVERLAY_WORLD04_AREA161_13_H
#define OVERLAY_WORLD04_AREA161_13_H

/* The world04/area161/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The party position in 16.16 fixed point. */
/* The payload's per-state handler table and its entry coordinate pairs. */
extern Callback g_AreaSample4DoorStepHandlers[];
extern u8       g_AreaSample4DoorCells[];

/* func_801F2C48 */
void Area_SampleDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenOffBottom(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenUp(void);

/* The scratchpad cell holding this mode's work pointer. */
/* The overlay's frame handler. */
#endif
