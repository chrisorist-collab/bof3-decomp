#ifndef OVERLAY_WORLD02_AREA092_13_H
#define OVERLAY_WORLD02_AREA092_13_H

/* The world02/area092/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "sys/exe.h"

extern u8  g_AreaBeydTrainingType3Selections[];
extern u8  g_AreaBeydTrainingType1Selections[];
extern u16 g_AreaBeydTrainingScenarioMessages[];
extern u16 g_AreaBeydTrainingStep0Messages[];
extern u16 g_AreaBeydTrainingStartMessages[];
extern u16 g_AreaBeydTrainingFlag27Messages[];
extern u8  g_AreaBeydTrainingType4Selections[];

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
