#ifndef OVERLAY_WORLD04_AREA166_13_H
#define OVERLAY_WORLD04_AREA166_13_H

/* The world04/area166/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The party position in 16.16 fixed point. */
/* The scratchpad cell holding this mode's work pointer. */
/* The payload's first words: the per-state handler pointers and its entry coordinate pairs. */
extern Callback g_AreaSample10DoorStepHandlers[];
extern u8       g_AreaSample10DoorCells[];
extern Callback g_AreaSample10GateStepHandlers[];

/* The destination x and y byte pairs this pass indexes by the current x cell. */
extern Cell2 g_AreaSample10GateTargets[4];
/* The two step tables this pass indexes by the menu selection. */
extern u8    D_801F3940[];
extern u8    D_801F3941[];

/* The game-overlay state bytes the cancel path resets. */

/* The overlay's frame handler. */

/* func_801F2C48 */
void Area_SampleDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenOffBottom(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenUp(void);
/* func_801F345C */
void Area_SampleGateStart(void);
void Area_ActorAdvanceTimer(void);
/* func_801F35B8 */
void Area_SampleGateClose(void);
void UI_MessageClearRequest(void);
/* func_801F3674 */
void Area_AnswerSampleConfirm(void);

#endif
