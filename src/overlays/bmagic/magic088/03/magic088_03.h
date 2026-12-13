#ifndef OVERLAY_BMAGIC_MAGIC088_03_H
#define OVERLAY_BMAGIC_MAGIC088_03_H

/* The bmagic/magic088/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "overlays/battle/battle/15/battle_15.h"

/* D_801EEC04 */
extern Callback g_BMagicOverlayModeHandlers[7];

/* The red, green and blue weight of each of the six bands, one table per effect index (byte 0x04). */
/* D_801EFFE0 */
extern u8       g_BMagicMolassesWaveBandColors[][6][3];
/* D_801F0030 */
extern Callback g_BMagicMolassesFanStepHandlers[];
extern s32      g_BMagicMolassesBandPhases[];
/* D_801F005C */
extern Callback g_BMagicMolassesWaveStepHandlers[];

void Effect_CountUpAndStep(void);
void Effect_StepWhileTickUnderTwo(void);
void Effect_TickOnTimerZero(void);
void BMagic_MolassesWaveEnd(void);
void BMagic_MolassesWaveWait(void);
void Effect_CountDownTimerStep(void);
void Effect_HoldWaveStep(void);

void BMagic_MolassesFanUpdate(void);
void BMagic_MolassesWaveUpdate(void);

void BMagic_MolassesStart(void);
void BMagic_MolassesTintOn(void);
void BMagic_MolassesDarken(void);
void Effect_Pause(void);
void BMagic_MolassesLighten(void);
void BMagic_MolassesApply(void);

#endif
