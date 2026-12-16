#ifndef OVERLAY_WORLD02_AREA092_13_H
#define OVERLAY_WORLD02_AREA092_13_H

/* The world02/area092/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "sys/exe.h"

#define AREA092_BEYD_TRAINING_TYPE_3_SELECTIONS_BYTES 8
#define AREA092_BEYD_TRAINING_TYPE_1_SELECTIONS_BYTES 8
#define AREA092_BEYD_TRAINING_SCENARIO_MESSAGES_COUNT 6
#define AREA092_BEYD_TRAINING_STEP_0_MESSAGES_COUNT   2
#define AREA092_BEYD_TRAINING_START_MESSAGES_COUNT    2
#define AREA092_BEYD_TRAINING_FLAG_27_MESSAGES_COUNT  2
#define AREA092_BEYD_TRAINING_TYPE_4_SELECTIONS_BYTES 7

extern u8  g_AreaBeydTrainingType3Selections[AREA092_BEYD_TRAINING_TYPE_3_SELECTIONS_BYTES];
extern u8  g_AreaBeydTrainingType1Selections[AREA092_BEYD_TRAINING_TYPE_1_SELECTIONS_BYTES];
extern u16 g_AreaBeydTrainingScenarioMessages[AREA092_BEYD_TRAINING_SCENARIO_MESSAGES_COUNT];
extern u16 g_AreaBeydTrainingStep0Messages[AREA092_BEYD_TRAINING_STEP_0_MESSAGES_COUNT];
extern u16 g_AreaBeydTrainingStartMessages[AREA092_BEYD_TRAINING_START_MESSAGES_COUNT];
extern u16 g_AreaBeydTrainingFlag27Messages[AREA092_BEYD_TRAINING_FLAG_27_MESSAGES_COUNT];
extern u8  g_AreaBeydTrainingType4Selections[AREA092_BEYD_TRAINING_TYPE_4_SELECTIONS_BYTES];

void Area_AnswerRunByFlag27(void);
void Area_AnswerRunStep0(void);
void Area_AnswerSetScenarioStep(void);
void Area_BeydPlayBGM3D(void);
void Area_BeydSpawnType1AtMember0(void);
void Area_BeydSpawnType1AtMember1(void);
void Area_BeydSpawnType1AtMember2(void);
void Area_BeydSpawnType3AtMember0(void);
void Area_BeydSpawnType3AtMember1(void);
void Area_BeydSpawnType3AtMember2(void);
void Area_BeydSpawnType4AtMember0(void);
/* func_801F2D54 */
void Area_AnswerBeydTrainingStart(void);

#endif
