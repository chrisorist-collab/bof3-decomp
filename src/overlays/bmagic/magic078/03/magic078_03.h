#ifndef OVERLAY_BMAGIC_MAGIC078_03_H
#define OVERLAY_BMAGIC_MAGIC078_03_H

/* The bmagic/magic078/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 9

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_LEECH_POWER_ORB_STEP_COUNT   6
#define BMAGIC_LEECH_POWER_RING_ANGLE_COUNT 10

#define BMAGIC_LEECH_POWER_BAND_ANGLE_COUNT 3

/* The ring angles the leech bands step through. */
extern s32 g_BMagicLeechPowerRingAngles[BMAGIC_LEECH_POWER_RING_ANGLE_COUNT];
extern PORT(const) Callback g_BMagicLeechPowerOrbStepHandlers[BMAGIC_LEECH_POWER_ORB_STEP_COUNT];
/* D_801F08B8 */
extern s32 g_BMagicLeechPowerBandAngles[BMAGIC_LEECH_POWER_BAND_ANGLE_COUNT];

/* func_800AF0F8 */
void Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);

void Effect_CountDownAndStep(void);
void BMagic_LeechPowerOrbEnd(void);
void BMagic_LeechPowerOrbMerge(void);
void BMagic_LeechPowerWaitOwner(void);
void Effect_PlayCueAtTick(void);
void Effect_PlayCueOnTimeout(void);
/* func_801F014C */
void Effect_ApproachTarget(void);

#endif
