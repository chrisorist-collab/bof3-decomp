#ifndef OVERLAY_BMAGIC_MAGIC088_03_H
#define OVERLAY_BMAGIC_MAGIC088_03_H

/* The bmagic/magic088/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"
#include "overlays/battle/battle/15/battle_15.h"

#define BMAGIC_MOLASSES_BAND_PHASE_COUNT           8
#define BMAGIC_MOLASSES_FAN_STEP_COUNT             3
#define BMAGIC_MOLASSES_WAVE_BAND_COLOR_SET_COUNT  4
#define BMAGIC_MOLASSES_WAVE_BAND_COLOR_STOP_COUNT 6
#define BMAGIC_MOLASSES_WAVE_STEP_COUNT            4

/* D_801EEC04 */
extern Callback g_BMagicOverlayModeHandlers[BMAGIC_BATTLER_MODE_COUNT];

/* The red, green and blue weight of each of the six bands, one table per effect index (byte 0x04). */
/* D_801EFFE0 */
extern u8 g_BMagicMolassesWaveBandColors[BMAGIC_MOLASSES_WAVE_BAND_COLOR_SET_COUNT]
                                        [BMAGIC_MOLASSES_WAVE_BAND_COLOR_STOP_COUNT][BMAGIC_RGB_CHANNELS];
/* D_801F0030 */
extern PORT(const) Callback g_BMagicMolassesFanStepHandlers[BMAGIC_MOLASSES_FAN_STEP_COUNT];
extern s32 g_BMagicMolassesBandPhases[BMAGIC_MOLASSES_BAND_PHASE_COUNT];
/* D_801F005C */
extern PORT(const) Callback g_BMagicMolassesWaveStepHandlers[BMAGIC_MOLASSES_WAVE_STEP_COUNT];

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
