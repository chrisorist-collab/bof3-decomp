#ifndef OVERLAY_BMAGIC_MAGIC054_03_H
#define OVERLAY_BMAGIC_MAGIC054_03_H

/* The bmagic/magic054/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef StepHandlers4 BMagicHowlingStepHandlers;

ASSERT_PSX_SIZE(BMagicHowlingStepHandlers, 0x10);

typedef StepHandlers6 BMagicHowlingChildStepHandlers;

ASSERT_PSX_SIZE(BMagicHowlingChildStepHandlers, 0x18);

/* D_801EEC04 */
extern BMagicHowlingStepHandlers      g_BMagicHowlingStepHandlers;
/* D_801EEC14 */
extern BMagicHowlingChildStepHandlers g_BMagicHowlingChildStepHandlers;

void func_800A9610(u8 target_mask, u16 damage_flags);
u8   func_801DB524(u32 slot);
u32  func_801E590C(u32 mode, u32 effect_type);

void BMagic_HowlingStart(void);
void Effect_Hit(void);
void Effect_WaitThenDamage(void);
void BMagic_HowlingChildStart(void);
void BMagic_HowlingChildOut(void);
void BMagic_HowlingChildHold(void);
void BMagic_HowlingChildBack(void);
void BMagic_HowlingChildEnd(void);
void Effect_TickDownAndClear(void);
void BMagic_HowlingChildUpdate(void);

#endif
