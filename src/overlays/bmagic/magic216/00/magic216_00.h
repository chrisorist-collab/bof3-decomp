#ifndef OVERLAY_BMAGIC_MAGIC216_00_H
#define OVERLAY_BMAGIC_MAGIC216_00_H

/* The bmagic/magic216/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_STEAL_ODDS_SCALE_COUNT 8

extern u8 D_801EC2E4;

/* The acting battler slot; the active_battler member of g_Battle under its own symbol. */
FAKE_ALIAS_DECL(volatile u8 g_BattleActiveBattler);

/* The steal chance of each drop rate index. */
extern s8 g_BMagicStealOddsScale[BMAGIC_STEAL_ODDS_SCALE_COUNT];

/* Battle_AddMessage */

#endif
