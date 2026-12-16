#ifndef OVERLAY_BMAGIC_MAGIC106_03_H
#define OVERLAY_BMAGIC_MAGIC106_03_H

/* The bmagic/magic106/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_DEATH_MODE_COUNT              1
#define BMAGIC_DEATH_SPARK_STEP_COUNT        4
#define BMAGIC_DEATH_WEDGE_END_ANGLE_COUNT   4
#define BMAGIC_DEATH_WEDGE_INNER_COUNT       4
#define BMAGIC_DEATH_WEDGE_OUTER_COUNT       4
#define BMAGIC_DEATH_WEDGE_PHASE_COUNT       4
#define BMAGIC_DEATH_WEDGE_START_ANGLE_COUNT 4

extern void (*g_BMagicDeathModeHandlers[BMAGIC_DEATH_MODE_COUNT])(void);
extern PORT(const) Callback g_BMagicDeathSparkStepHandlers[BMAGIC_DEATH_SPARK_STEP_COUNT];
/* Per blade of the four-blade fan: the two corner radii, the two corner angles and the phase of the height wave. */
extern s16            g_BMagicDeathWedgeInner[BMAGIC_DEATH_WEDGE_INNER_COUNT];
extern s16            g_BMagicDeathWedgeOuter[BMAGIC_DEATH_WEDGE_OUTER_COUNT];
extern s16            g_BMagicDeathWedgeStartAngles[BMAGIC_DEATH_WEDGE_START_ANGLE_COUNT];
extern s16            g_BMagicDeathWedgeEndAngles[BMAGIC_DEATH_WEDGE_END_ANGLE_COUNT];
extern u8             g_BMagicDeathWedgePhases[BMAGIC_DEATH_WEDGE_PHASE_COUNT];
/* The effect work rows the module runner walks (stride 0x20). */
extern BMagicOrbitRow g_BMagicDeathOrbits[BMAGIC_ORBIT_ROW_COUNT];

/* func_801EF52C */
void Effect_SetOrbitModelMatrix(void);
/* func_801EF5F4 */
void BMagic_DeathDrawSpark(void);

u32 BMagic_DeathSparkAlloc(void);

void BMagic_DeathUpdateStep(void);

#endif
