#ifndef OVERLAY_BMAGIC_MAGIC167_03_H
#define OVERLAY_BMAGIC_MAGIC167_03_H

/* The bmagic/magic167/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_LAST_RESORT_BEAM_STEP_COUNT 4

/* The spark trail depth word: the depth its rim points sit at. */

/* The spark trail angle word; the trail reads its radius and depth words before it. */
/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

extern PORT(const) Callback g_BMagicLastResortBeamStepHandlers[BMAGIC_LAST_RESORT_BEAM_STEP_COUNT];

void BMagic_LastResortStart(void);
void Effect_PreparePalette(void);
void Effect_BrightenPalette(void);
void Effect_Pause(void);
void BMagic_LastResortFadeDown(void);

#endif
