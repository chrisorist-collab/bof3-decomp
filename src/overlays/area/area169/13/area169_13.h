#ifndef OVERLAY_WORLD04_AREA169_13_H
#define OVERLAY_WORLD04_AREA169_13_H

/* The world04/area169/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET             0x30
#define ACTOR_SCREEN_X_STEP            0x10
#define ACTOR_SCREEN_X_THRESHOLD       0xC0

#define AREA169_DOOR_STEP_COUNT        5
#define AREA169_DOOR_SPAWNS_BYTES      8
#define AREA169_DOOR_QUAD_SCALES_BYTES 4
#define AREA169_PLANT_PULSE_SHADES     4
#define AREA169_TRIGGER_BOX_COUNT      2

/* The scratchpad cell holding this mode's work pointer. */

/* The mode byte the handler tests and the overlay's flag word. */
/* The party position in 16.16 fixed point. */
/* The payload's first words: the per-state handler pointers. */
extern PORT(const) Callback g_AreaHealDoorStepHandlers[AREA169_DOOR_STEP_COUNT];
/* D_801F3AA4 */
extern u8 g_AreaHealDoorSpawns[AREA169_DOOR_SPAWNS_BYTES];

/* The screen spread of the quad's far edge: a signed byte a sprite row. */
/* D_801F3AAC */
extern u8 g_AreaHealDoorQuadScales[AREA169_DOOR_QUAD_SCALES_BYTES];

/* The quad's blue level by step, in units of 8. */
/* D_801F3AB0 */
extern u8 g_AreaPlantPulseShades[AREA169_PLANT_PULSE_SHADES];

extern TriggerBox g_AreaHealRoomTriggerBoxes[AREA169_TRIGGER_BOX_COUNT];

/* The target's final handler. */

/* func_801F2C48 */
void Area_HealDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenDown16(void);
void Area_ClearCellEventFlag(void);

#endif
