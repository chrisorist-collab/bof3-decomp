#ifndef OVERLAY_BMAGIC_MAGIC065_00_H
#define OVERLAY_BMAGIC_MAGIC065_00_H

/* The bmagic/magic065/00 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_PILFER_ODDS_SCALE_COUNT 8

extern u8                     D_801EC2E4;
/* D_801EEC04 */
extern BMagicRingStepHandlers g_BMagicOverlayModeHandlers;
/* D_801EEC14 */
/* The drop chance of each rate index. */
extern s8                     g_BMagicPilferOddsScale[BMAGIC_PILFER_ODDS_SCALE_COUNT];

void Effect_SetDuration(void);

void BMagic_PilferStart(void);
void BMagic_PilferWait(void);
void BMagic_PilferReport(void);
void BMagic_PilferEndWhenIdle(void);

#endif
