#ifndef OVERLAY_BMAGIC_MAGIC068_03_H
#define OVERLAY_BMAGIC_MAGIC068_03_H

/* The bmagic/magic068/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_FORETELL_ELEMENT_COLOR_COUNT 6

extern u8                       D_801EC2E4;
/* D_801EEC04 */
extern BMagicEffectStepHandlers g_BMagicOverlayModeHandlers;

/* The Foretell score bonus, indexed by the standing party count less the standing enemy count. */
enum {
    FORETELL_EVEN_INDEX = 7,
    FORETELL_BIAS_COUNT = 12
};

extern s8  g_BMagicForetellBiases[FORETELL_BIAS_COUNT];
extern u16 g_BMagicForetellElementColors[BMAGIC_FORETELL_ELEMENT_COLOR_COUNT][BMAGIC_RGB_CHANNELS];

void BMagic_ForetellStart(void);
void BMagic_ForetellRead(void);
void BMagic_ForetellReadWait(void);
void BMagic_ForetellShow(void);
void BMagic_ForetellEnd(void);
void BMagic_ForetellOrbUpdate(void);
void BMagic_ForetellOrbStart(void);
void BMagic_ForetellOrbGrow(void);
void BMagic_ForetellOrbCount(void);
void BMagic_ForetellOrbEnd(void);

#define BMAGIC_FORETELL_ORB_STEP_COUNT 4
/* D_801EFCCC */
extern Callback g_BMagicForetellOrbStepHandlers[BMAGIC_FORETELL_ORB_STEP_COUNT];

#endif
