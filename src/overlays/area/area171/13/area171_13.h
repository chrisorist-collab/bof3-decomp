#ifndef OVERLAY_WORLD04_AREA171_13_H
#define OVERLAY_WORLD04_AREA171_13_H

/* The world04/area171/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The scratchpad cell holding this mode's work pointer. */

/* The payload's per-state handler table. */
extern Callback D_801F3F5C[];
extern u8       D_801F3F70[];

/* The signed step scale the quad's height sample uses. */
extern u8         D_801F3F84[];
/* The quad's blue level by step, in units of 8. */
/* D_801F3F88 */
extern u8         g_AreaPlantPulseShades[4];
extern TriggerBox D_801F4188[2];
/* The resident field-step helpers the party sync calls. */
void              Area_StartEntryCell(void);
void              Area_PlantDoorWait(void);
void              Area_PlantDoorOpen(void);
void              func_801F2F5C(void);
void              Area_PlantDoorClose(void);
void              func_801F3868(void);

void Area_AnswerStartInn(void);
void Area_ClearCellEventFlag(void);
void func_801F3558(void);
void func_801F3650(void);

#endif
