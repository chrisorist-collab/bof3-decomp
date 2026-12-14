#ifndef OVERLAY_BMAGIC_MAGIC123_03_H
#define OVERLAY_BMAGIC_MAGIC123_03_H

/* The bmagic/magic123/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EFD74[];
#define BMAGIC_EFFECT_SLOTS D_801EFD74
#define BMAGIC_EFFECT_COUNT 90

extern u8 D_801EFD6C[];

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
