#include "magic169_03.h"

/* D_801F041C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_BenedictionRunStep};
/* D_801F0420 */
Callback g_BMagicBenedictionMemberModeHandlers[BMAGIC_BENEDICTION_MEMBER_MODE_COUNT] ALIGNED(4) = {
    (Callback)Effect_DrawRings};
/* D_801F0424 */
BattleEffect g_BMagicBenedictionEffects[BMAGIC_BENEDICTION_EFFECT_COUNT] ALIGNED(4) = {{0}};
