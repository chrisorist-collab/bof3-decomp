#ifndef OVERLAY_WORLD04_AREA157_13_H
#define OVERLAY_WORLD04_AREA157_13_H

/* The world04/area157/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x30
#define ACTOR_SCREEN_X_STEP      0x20
#define ACTOR_SCREEN_X_THRESHOLD 0x100

/* The per-sprite-row screen scale of the quad's far edge: a signed byte a row. */
#define AREA_ROW_SCALE_OFFSET    0x40

/* The scratchpad cell holding this mode's work pointer. */

/* The party position in 16.16 fixed point. */
/* The payload's first words: the per-state handler pointers. */
extern Callback g_AreaCaerXhanLockDoorStepHandlers[];
extern u8       g_AreaCaerXhanLockDoorSpawns[];
extern Callback g_AreaCaerXhanLockTriggerStepHandlers[];
extern u8       g_AreaCaerXhanLockTriggerCells[];

/* func_801F2C48 */
void Area_LockDoorInit(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenDown(void);
/* func_801F3484 */
void Area_LockTriggerInit(void);
/* func_801F35E0 */
void Area_LockTriggerWaitNear(void);
/* func_801F3718 */
void Area_LockTriggerSlideOpen(void);
/* func_801F3760 */
void Area_LockTriggerWaitAway(void);
/* func_801F3864 */
void Area_LockTriggerSlideClose(void);

/* The target's final handler. */
#endif
