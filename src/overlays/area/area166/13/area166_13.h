#ifndef OVERLAY_WORLD04_AREA166_13_H
#define OVERLAY_WORLD04_AREA166_13_H

/* The world04/area166/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA166_DOOR_STEP_COUNT   5
#define AREA166_DOOR_CELLS_BYTES  12
#define AREA166_GATE_STEP_COUNT   4
#define AREA166_GATE_TARGET_COUNT 4
#define AREA166_ANSWER_COUNT      5

/* The party position in 16.16 fixed point. */
/* The scratchpad cell holding this mode's work pointer. */
/* The payload's first words: the per-state handler pointers and its entry coordinate pairs. */
extern PORT(const) Callback g_AreaSample10DoorStepHandlers[AREA166_DOOR_STEP_COUNT];
extern u8 g_AreaSample10DoorCells[AREA166_DOOR_CELLS_BYTES];
extern PORT(const) Callback g_AreaSample10GateStepHandlers[AREA166_GATE_STEP_COUNT];

/* The destination x and y byte pairs this pass indexes by the current x cell. */
extern Cell2              g_AreaSample10GateTargets[AREA166_GATE_TARGET_COUNT];
/* Menu choice selector pairs read by Area_AnswerSampleConfirm. */
/* D_801F3940 */
extern ScriptSelectorSpec g_AreaSample10AnswerArgs[AREA166_ANSWER_COUNT];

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
