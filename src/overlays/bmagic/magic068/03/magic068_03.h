#ifndef OVERLAY_BMAGIC_MAGIC068_03_H
#define OVERLAY_BMAGIC_MAGIC068_03_H

/* The bmagic/magic068/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8                       D_801EC2E4;
/* D_801EEC04 */
extern BMagicEffectStepHandlers g_BMagicOverlayModeHandlers;

/* The Foretell score bonus, indexed by the standing party count less the standing enemy count. */
enum {
    FORETELL_EVEN_INDEX = 7,
    FORETELL_BIAS_COUNT = 12
};

extern s8  g_BMagicForetellBiases[FORETELL_BIAS_COUNT];
extern u16 g_BMagicForetellElementColors[][3];

void func_801DE8C0(s8 index, s8 record_type, u8* text);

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
