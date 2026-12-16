#ifndef OVERLAY_WORLD04_AREA169_13_H
#define OVERLAY_WORLD04_AREA169_13_H

/* The world04/area169/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x30
#define ACTOR_SCREEN_X_STEP      0x10
#define ACTOR_SCREEN_X_THRESHOLD 0xC0

/* The scratchpad cell holding this mode's work pointer. */

/* The mode byte the handler tests and the overlay's flag word. */
/* The party position in 16.16 fixed point. */
/* The payload's first words: the per-state handler pointers. */
extern Callback g_AreaHealDoorStepHandlers[];
extern u8       D_801F3AA4[];

/* The screen spread of the quad's far edge: a signed byte a sprite row. */
extern volatile u8 D_801F3AAC[];

/* The quad's blue level by step, in units of 8. */
/* D_801F3AB0 */
extern u8 g_AreaPlantPulseShades[4];

extern TriggerBox g_AreaHealRoomTriggerBoxes[2];

/* The target's final handler. */

/* func_801F2C48 */
void Area_HealDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenDown16(void);
void Area_ClearCellEventFlag(void);

#endif
