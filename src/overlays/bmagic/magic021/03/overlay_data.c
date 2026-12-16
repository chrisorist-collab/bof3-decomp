#include "magic021_03.h"

/* D_801EFE00 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4)       = {(Callback)BMagic_BonebreakUpdateStep,
                                                                                  (Callback)BMagic_BonebreakMoteUpdate};
/* D_801EFE08 */
Callback g_BMagicBonebreakMoteHandlers[BMAGIC_BONEBREAK_MOTE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_BonebreakMoteLaunch, (Callback)Effect_CountUpByTwoAndStep, (Callback)BMagic_BonebreakEffectEnd};
/* D_801EFE14 */
BattleEffect g_BMagicBonebreakEffects[BMAGIC_BONEBREAK_EFFECT_COUNT] ALIGNED(4) = {{0}};
