#ifndef OVERLAY_BMAGIC_MAGIC104_03_H
#define OVERLAY_BMAGIC_MAGIC104_03_H

/* The bmagic/magic104/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicCastStepHandlers g_BMagicOverlayModeHandlers;

/* The x and y offset of each of the eight spawned effects. */
enum {
    SIROCCO_TARGET_COUNT = 8
};

/* D_801F08A8 */
extern Offset2 g_BMagicSiroccoTargetOffsets[SIROCCO_TARGET_COUNT];
/* D_801F08F0 */
/* The step handlers the draw step dispatches. */

void BMagic_SiroccoStart(void);
void BMagic_SiroccoWaitFirstRing(void);
void BMagic_SiroccoSecondRing(void);
void BMagic_SiroccoEnd(void);
void BMagic_SiroccoWhirl(void);
void BMagic_SiroccoBurst(void);

#endif
