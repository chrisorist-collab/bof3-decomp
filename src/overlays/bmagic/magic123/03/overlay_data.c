#include "magic123_03.h"

/* D_801EFD5C */
Callback g_BMagicFrostBreathSlotStepHandlers[BMAGIC_FROST_BREATH_SLOT_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_FrostBreathMoteLaunch, (Callback)BMagic_FrostBreathMoteFly, (Callback)BMagic_FrostBreathMoteFade,
    (Callback)Effect_ClearEffect};
/* D_801EFD6C */
u8           g_BMagicFrostBreathHexPhases[BMAGIC_FROST_BREATH_HEX_PHASE_COUNT] ALIGNED(4) = {0x07, 0x10, 0x19, 0x27,
                                                                                             0x30, 0x39, 0x07, 0x73};
/* D_801EFD74 */
BattleEffect g_BMagicFrostBreathEffects[BMAGIC_FROST_BREATH_EFFECT_COUNT] ALIGNED(4)      = {{0}};
