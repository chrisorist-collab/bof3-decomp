#ifndef OVERLAY_WORLD04_AREA163_13_H
#define OVERLAY_WORLD04_AREA163_13_H

/* The world04/area163/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x30
#define ACTOR_SCREEN_X_STEP      0x20
#define ACTOR_SCREEN_X_THRESHOLD 0x100

/* The overlay's frame handler. */
/* func_801F2C48 */
void Area_SampleDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenDown(void);
#endif
