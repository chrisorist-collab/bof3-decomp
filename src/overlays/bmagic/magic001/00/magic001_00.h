#ifndef OVERLAY_BMAGIC_MAGIC001_00_H
#define OVERLAY_BMAGIC_MAGIC001_00_H

/* The bmagic/magic001/00 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

/* battle/battle/15: the sprite cell of a battle record, and its copies into the cell rows. */
/* func_800AFB48 */
u32  Battle_CopyCellPalette(PartyMember* battler);
/* func_800AFAB8 */
void Battle_ClearCellPaletteEntry(void* record);

static inline void BMagic_ClearWorkFlagsAndStep(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_CopyPalette();
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(PartyMember)->header.mode += 1;
    }
}

void Effect_PrimeTintOnScriptReady(void);
void BMagic_NueStompJumpStartPlay(void);

void BMagic_NueStompStart(void);
void BMagic_NueStompEndWhenChildDone(void);

#endif
