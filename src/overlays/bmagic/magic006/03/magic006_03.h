#ifndef OVERLAY_BMAGIC_MAGIC006_03_H
#define OVERLAY_BMAGIC_MAGIC006_03_H

/* The bmagic/magic006/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_MIND_SWORD_WIDTH_COUNT 4

/* D_801EEC28 */
/* The outer radius of each blade BMagic_MindSwordBladeDrawLead draws, indexed by half its angle step. */
extern s16 g_BMagicMindSwordWidths[BMAGIC_MIND_SWORD_WIDTH_COUNT];

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

void Effect_NextStepOnLastTick(void);
void Effect_TickOnTimerZero(void);

#endif
