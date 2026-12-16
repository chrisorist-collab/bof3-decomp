#ifndef OVERLAY_BMAGIC_MAGIC219_03_H
#define OVERLAY_BMAGIC_MAGIC219_03_H

/* The bmagic/magic219/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_MAGMA_BREATH_EFFECT_COUNT 32

/* The ring radius, a word at scratch 0x00: the effect view names only halfwords there, so the word goes through the scratch math word view. */
#define MAGIC219_RING_RADIUS             g_ScratchPad.cells.words[0]
/* The orbit angle, the word after it. */
#define MAGIC219_ORBIT_ANGLE             g_ScratchPad.cells.words[1]

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
/* D_801EFA04 */
extern BattleEffect g_BMagicMagmaBreathEffects[BMAGIC_MAGMA_BREATH_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicMagmaBreathEffects
#define BMAGIC_EFFECT_COUNT 32
/* func_800AF720 */
u32 Battle_IsPointInRange(u32 start, u32 end, u32 value);

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

#endif
