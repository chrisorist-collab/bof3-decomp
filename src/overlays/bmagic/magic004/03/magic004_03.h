#ifndef OVERLAY_BMAGIC_MAGIC004_03_H
#define OVERLAY_BMAGIC_MAGIC004_03_H

/* The bmagic/magic004/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicEffectStepHandlers g_BMagicOverlayModeHandlers;

enum {
    ELEMENTAL_STRIKE_TINT_COUNT = 12
};

extern RGBU8 g_BMagicElementalStrikeTints[ELEMENTAL_STRIKE_TINT_COUNT];
/* D_801EFE34 */
extern u8    g_BMagicElementalStrikePlaceStepHandlers[];
/* D_801EFE40 */
extern u16   g_BMagicElementalStrikeHitCues[];

/* D_801EFE60 */
extern Callback BMagic_StepHandlers[];

void Effect_LowerTickerStepOnReady(void);
void Effect_SetDuration(void);

void BMagic_ElementalStrikeStart(void);
void BMagic_ElementalStrikeTint(void);
void BMagic_ElementalStrikeHit(void);
void BMagic_ElementalStrikeFade(void);
void BMagic_ElementalStrikeEnd(void);
void BMagic_ElementalStrikeCopyUpdate(void);
void BMagic_UpdateStep(void);
void Effect_StepWhileTickUnderTwo(void);
void BMagic_ElementalStrikePlaceAtActor(void);
void BMagic_ElementalStrikeBurst(void);

#endif
