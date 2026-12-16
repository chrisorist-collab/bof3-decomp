#include "magic083_03.h"

/* D_801F0F04 */
Callback g_BMagicShieldGemModeHandlers[BMAGIC_SHIELD_GEM_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_ShieldGemUpdate};
/* D_801F0F08 */
Callback g_BMagicShieldGemStepHandlers[BMAGIC_SHIELD_GEM_STEP_COUNT] ALIGNED(4) = {
    (Callback)Effect_LaunchFromRing, (Callback)BMagic_ShieldGemRise, (Callback)BMagic_ShieldGemFall,
    (Callback)BMagic_ShieldGemSpinUp, (Callback)BMagic_ShieldGemOrbit};
/* D_801F0F1C */
BattleEffect g_BMagicShieldGems[BMAGIC_SHIELD_GEM_COUNT] ALIGNED(4) = {{0}};
