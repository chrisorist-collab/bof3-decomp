#ifndef OVERLAY_BMAGIC_MAGIC056_03_H
#define OVERLAY_BMAGIC_MAGIC056_03_H

/* The bmagic/magic056/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 4

#include "overlays/bmagic/bmagic.h"

/* The effects the task starts: header.mode picks the routine g_BMagicEffectModeHandlers runs; mode 1 runs the dome too. */
typedef enum BMagicSacrificeEffectMode {
    BMAGIC_SACRIFICE_EFFECT_DOME   = 0,
    BMAGIC_SACRIFICE_EFFECT_SHADOW = 2,
    BMAGIC_SACRIFICE_EFFECT_CLONE  = 3
} BMagicSacrificeEffectMode;

/* func_800AFB48 */
u32 Battle_CopyCellPalette(PartyMember* battler);

void Effect_PrimeTintOnScriptReady(void);
void Effect_CopyBattlerCoords(void);
void Effect_CountDownTimerCapped(void);
void Effect_HoldShadowStep(void);

void BMagic_SacrificeInit(void);
void BMagic_SacrificeEnd(void);

#endif
