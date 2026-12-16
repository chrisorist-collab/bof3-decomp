#ifndef OVERLAY_BMAGIC_MAGIC123_03_H
#define OVERLAY_BMAGIC_MAGIC123_03_H

/* The bmagic/magic123/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_FROST_BREATH_EFFECT_COUNT    90
#define BMAGIC_FROST_BREATH_HEX_PHASE_COUNT 8

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicFrostBreathEffects[BMAGIC_FROST_BREATH_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicFrostBreathEffects
#define BMAGIC_EFFECT_COUNT 90

extern u8 g_BMagicFrostBreathHexPhases[BMAGIC_FROST_BREATH_HEX_PHASE_COUNT];

/* func_801EF108 */
void BMagic_FrostBreathSlotUpdate(void);

void BMagic_FrostBreathMoteLaunch(void);
void BMagic_FrostBreathMoteFly(void);
void BMagic_FrostBreathMoteFade(void);
void Effect_ClearEffect(void);

#define BMAGIC_FROST_BREATH_SLOT_STEP_COUNT 4
/* D_801EFD5C */
extern Callback g_BMagicFrostBreathSlotStepHandlers[BMAGIC_FROST_BREATH_SLOT_STEP_COUNT];

#endif
