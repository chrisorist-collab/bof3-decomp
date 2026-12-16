#ifndef OVERLAY_BMAGIC_MAGIC017_03_H
#define OVERLAY_BMAGIC_MAGIC017_03_H

/* The bmagic/magic017/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

/* The battle/battle/15 sprite-cell routines, called with a battler or the effect work record. */
/* func_800AFB48 */
u32 Battle_CopyCellPalette(PartyMember* battler);

void BMagic_AstralWarpStart(void);
void Effect_ReleaseActiveBattlerOnTickerZero(void);
void BMagic_AstralWarpEnd(void);

#endif
