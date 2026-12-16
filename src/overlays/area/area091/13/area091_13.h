#ifndef OVERLAY_WORLD02_AREA091_13_H
#define OVERLAY_WORLD02_AREA091_13_H

/* The world02/area091/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA091_SUB_STEP_COUNT        7
#define AREA091_SHRINE_RING_DIR_COUNT 3

/* D_801F3B44 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA091_SUB_STEP_COUNT];

/* The spiral's signed rotation step of each of the three rings. */
extern s8 g_AreaScramasaxShrineRingDirections[AREA091_SHRINE_RING_DIR_COUNT];

void Area_AnswerMasterFlowerJewel(void);
void Area_AnswerMasterSubStep3(void);
void Area_AnswerMasterSubStep5(void);
void Area_AnswerMasterFarewell(void);
void Area_AnswerMeryleepFarewell(void);
void Area_RunSubStep(void);
/* func_801F2DB0 */
void Area_ShrineCheckLeaderAndTiara(void);
/* func_801F2E6C */
void Area_ShrineWaitLeaderStop(void);
/* func_801F312C */
void Area_ShrineExpandLightAndPan(void);
/* func_801F3228 */
void Area_ShrineClearPaletteAndReveal(void);
/* func_801F3318 */
void Area_ShrineFadeInPalette(void);
/* func_801F3504 */
void Area_ShrineShrinkLightAndEnd(void);
/* func_801F35F4 */
void Area_ShrineDrawRippleRings(void);

#endif
