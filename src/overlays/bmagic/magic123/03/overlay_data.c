#include "magic123_03.h"

/* D_801EFD5C */
Callback g_BMagicFrostBreathSlotStepHandlers[BMAGIC_FROST_BREATH_SLOT_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_FrostBreathMoteLaunch, (Callback)BMagic_FrostBreathMoteFly, (Callback)BMagic_FrostBreathMoteFade,
    (Callback)Effect_ClearEffect};
u8           D_801EFD6C[8] ALIGNED(4)  = {0x07, 0x10, 0x19, 0x27, 0x30, 0x39, 0x07, 0x73};
BattleEffect D_801EFD74[90] ALIGNED(4) = {{0}};
