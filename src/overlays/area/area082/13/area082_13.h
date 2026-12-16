#ifndef OVERLAY_WORLD02_AREA082_13_H
#define OVERLAY_WORLD02_AREA082_13_H

/* The world02/area082/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* The work-window byte offset, row stride and row count this overlay clears. */
#define SCRATCH_COLUMN_OFFSET 0
#define SCRATCH_COLUMN_STRIDE 0x14
#define SCRATCH_COLUMN_COUNT  0x80

/* D_801F5734 */
extern Callback g_AreaAngelTowerRingModeHandlers[];
/* D_801F5750 */
extern Callback g_AreaAngelTowerSparkModeHandlers[];

/* One ring point: the x and y byte offsets from the effect origin. */
extern Vec2S8 g_AreaAngelTowerSpinCorners[];
/* D_801F576C */
#define AREA_ANGEL_TOWER_SPIN_STEP_COUNT 8
extern Callback g_AreaAngelTowerSpinStepHandlers[AREA_ANGEL_TOWER_SPIN_STEP_COUNT];
/* The same ring table's byte base: the spark effect reads its rows as s8 pairs. */
extern s8       g_AreaAngelTowerTrailProfile[];

u8 Area_StepSparks(void);

/* D_80145EED declared in game/state.h. */

/* Set while the ramp reaches its end colour. */

/* D_801F57D0 */
extern Callback g_AreaAngelTowerSkyStepHandlers[];

/* func_801F393C */
void Area_AddSpark(void);

void Area_AngelTowerSpinFade(void);
void Area_AngelTowerSkyStart(void);
void Area_AngelTowerSkyWaitDim(void);
void Area_AngelTowerSkyUndim(void);
void Area_AngelTowerSkyWarm(void);
void Area_DrawGradientWait(void);
/* func_801F4C90 */
void Area_AngelTowerSkyCool(void);
void Area_AngelTowerSkyWaitSound(void);
void Area_AngelTowerSkyDim(void);
void Area_AngelTowerSkyWaitTrail(void);
void Area_AngelTowerSkyTrail(void);
void Area_AngelTowerSkyWaitFlash(void);
void Area_AngelTowerSkyFlash(void);
void Area_AngelTowerSkySpin(void);
void Area_AngelTowerSkySpinFade(void);
void Area_AngelTowerSkyWaitWhiteOut(void);
void Area_AngelTowerSkyWhiteOut(void);
/* func_801F5594 */
void Area_AngelTowerBranchByChar(void);
/* func_801F55F4 */
void Area_AngelTowerSetVoiceFlags5(void);
/* func_801F5608 */
void Area_AngelTowerBranchPartyMember(void);
void Area_ShowEntryDenied(void);

#endif
