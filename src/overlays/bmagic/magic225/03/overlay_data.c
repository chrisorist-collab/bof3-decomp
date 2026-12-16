#include "magic225_03.h"

/* D_801F0388 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_TemptationFlashUpdate};
/* D_801F038C */
RGBU8    g_BMagicTemptationGlowColors[BMAGIC_TEMPTATION_GLOW_COLOR_COUNT] ALIGNED(4) = {
    {6, 2, 0},
    {6, 6, 0},
    {0, 4, 0},
    {0, 6, 0}
};
/* D_801F0398 */
Callback g_BMagicTemptationFlashStepHandlers[BMAGIC_TEMPTATION_FLASH_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_TemptationFlashStart, (Callback)BMagic_TemptationFlashRise, (Callback)Effect_CountUpAndStep,
    (Callback)BMagic_TemptationFlashWait, (Callback)BMagic_TemptationFlashEnd};
/* D_801F03AC */
Callback g_BMagicTemptationActorStepHandlers[BMAGIC_TEMPTATION_ACTOR_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_TemptationActorUpdate, (Callback)BMagic_TemptationActorPlace, (Callback)BMagic_TemptationActorFly,
    (Callback)BMagic_TemptationActorEnd};
/* D_801F03BC */
BattleEffect g_BMagicTemptationActors[BMAGIC_TEMPTATION_ACTOR_COUNT] ALIGNED(4) = {{0}};
