#ifndef OVERLAY_WORLD04_AREA171_13_H
#define OVERLAY_WORLD04_AREA171_13_H

/* The world04/area171/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The scratchpad cell holding this mode's work pointer. */

/* The payload's per-state handler table. */
extern Callback g_AreaPlantRoomDoorStepHandlers[];
extern u8       g_AreaPlantRoomDoorSpawns[];

/* The signed step scale the quad's height sample uses. */
extern u8         g_AreaPlantRoomDoorSigns[];
/* The quad's blue level by step, in units of 8. */
/* D_801F3F88 */
extern u8         g_AreaPlantPulseShades[4];
extern TriggerBox g_AreaPlantRoomTriggerBoxes[2];
/* The resident field-step helpers the party sync calls. */
void              Area_StartEntryCell(void);
void              Area_PlantDoorWait(void);
void              Area_PlantDoorOpen(void);
/* func_801F2F5C */
void              Area_PlantDoorWaitAway(void);
void              Area_PlantDoorClose(void);
void              Area_AnswerStartInn(void);
/* func_801F3558 */
void              Area_PlantRoomCheckMomoOrRyu(void);
/* func_801F3650 */
void              Area_PlantRoomSpawnBarrier(void);
void              Area_ClearCellEventFlag(void);
/* func_801F3868 */
void              Area_TriggerWalkSync(void);
/* func_801F3CF0 */
u8                Area_PlantRoomCheckBlockedCells(s32 x, s32 y);
/* func_801F3F24 */
void              Area_PlantRoomActivateConsole(void);

#endif
