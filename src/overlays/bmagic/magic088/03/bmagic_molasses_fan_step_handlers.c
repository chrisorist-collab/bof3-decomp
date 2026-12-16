#include "magic088_03.h"

/* D_801EFFE0 */
u8 g_BMagicMolassesWaveBandColors[BMAGIC_MOLASSES_WAVE_BAND_COLOR_SET_COUNT][BMAGIC_MOLASSES_WAVE_BAND_COLOR_STOP_COUNT]
                                 [BMAGIC_RGB_CHANNELS] = {
                                     {{10, 10, 0}, {5, 8, 0},  {3, 6, 0}, {2, 4, 0}, {1, 2, 0}, {0, 1, 0}},
                                     {{6, 0, 10},  {5, 0, 9},  {4, 0, 8}, {3, 0, 7}, {2, 0, 6}, {1, 0, 5}},
                                     {{10, 0, 10}, {8, 0, 5},  {6, 0, 3}, {4, 0, 2}, {2, 0, 1}, {1, 0, 0}},
                                     {{0, 12, 12}, {0, 10, 6}, {0, 8, 3}, {0, 6, 2}, {0, 4, 1}, {0, 2, 0}}
};

/* D_801F0028 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_MolassesFanUpdate, BMagic_MolassesWaveUpdate};

/* D_801F0030 */
PORT(const)
Callback g_BMagicMolassesFanStepHandlers[BMAGIC_MOLASSES_FAN_STEP_COUNT] = {
    Effect_CountUpAndStep, Effect_StepWhileTickUnderTwo, Effect_TickOnTimerZero};

/* D_801F003C */
s32 g_BMagicMolassesBandPhases[BMAGIC_MOLASSES_BAND_PHASE_COUNT] = {0, 0, 8, 8, 16, 16, 0, 0};

/* D_801F005C */
PORT(const)
Callback g_BMagicMolassesWaveStepHandlers[BMAGIC_MOLASSES_WAVE_STEP_COUNT] = {
    Effect_CountDownTimerStep, Effect_HoldWaveStep, BMagic_MolassesWaveWait, BMagic_MolassesWaveEnd};
