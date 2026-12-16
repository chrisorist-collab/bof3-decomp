#ifndef OVERLAY_BMAGIC_MAGIC063_03_H
#define OVERLAY_BMAGIC_MAGIC063_03_H

/* The bmagic/magic063/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_SUDDEN_DEATH_BURST_STEP_COUNT        4
#define BMAGIC_SUDDEN_DEATH_WEDGE_END_ANGLE_COUNT   4
#define BMAGIC_SUDDEN_DEATH_WEDGE_INNER_COUNT       4
#define BMAGIC_SUDDEN_DEATH_WEDGE_OUTER_COUNT       4
#define BMAGIC_SUDDEN_DEATH_WEDGE_PHASE_COUNT       4
#define BMAGIC_SUDDEN_DEATH_WEDGE_START_ANGLE_COUNT 4

typedef StepHandlers5 BMagicSuddenDeathStepHandlers;

ASSERT_PSX_SIZE(BMagicSuddenDeathStepHandlers, 0x14);

/* D_801EEC04 */
extern BMagicSuddenDeathStepHandlers g_BMagicSuddenDeathStepHandlers;
extern Callback                      g_BMagicSuddenDeathBurstStepHandlers[BMAGIC_SUDDEN_DEATH_BURST_STEP_COUNT];

extern BMagicOrbitRow g_BMagicSuddenDeathOrbits[BMAGIC_ORBIT_ROW_COUNT];

/* The four sparkle wedges of BMagic_SuddenDeathMoteDraw: the radius and angle of their two outer corners. */
extern s16 g_BMagicSuddenDeathWedgeInner[BMAGIC_SUDDEN_DEATH_WEDGE_INNER_COUNT];
extern s16 g_BMagicSuddenDeathWedgeOuter[BMAGIC_SUDDEN_DEATH_WEDGE_OUTER_COUNT];
extern s16 g_BMagicSuddenDeathWedgeStartAngles[BMAGIC_SUDDEN_DEATH_WEDGE_START_ANGLE_COUNT];
extern s16 g_BMagicSuddenDeathWedgeEndAngles[BMAGIC_SUDDEN_DEATH_WEDGE_END_ANGLE_COUNT];
/* The phase each wedge adds to the effect tick. */
extern u8  g_BMagicSuddenDeathWedgePhases[BMAGIC_SUDDEN_DEATH_WEDGE_PHASE_COUNT];
/* func_801EEF74 */
void       BMagic_SuddenDeathTargetRun(void);
/* func_801EF190 */
void       BMagic_SuddenDeathTargetEnd(void);
/* func_801EF994 */
void       Effect_SetOrbitModelMatrix(void);
/* func_801EFA5C */
void       BMagic_SuddenDeathMoteDraw(void);
u32        BMagic_SuddenDeathMoteAlloc(void);
/* func_801F03B0 */
void       BMagic_SuddenDeathOrbitClear(void);

void BMagic_SuddenDeathTargetStart(void);
void BMagic_SuddenDeathTargetWait(void);
void BMagic_SuddenDeathBurstSpawn(void);
void Effect_EndOnZeroTick(void);
void BMagic_SuddenDeathBurstUpdate(void);
void BMagic_SuddenDeathOrbitUpdate(void);

#define BMAGIC_SUDDEN_DEATH_SLOT_MODE_COUNT 2
/* D_801F0404 */
extern Callback g_BMagicSuddenDeathSlotModeHandlers[BMAGIC_SUDDEN_DEATH_SLOT_MODE_COUNT];

#endif
