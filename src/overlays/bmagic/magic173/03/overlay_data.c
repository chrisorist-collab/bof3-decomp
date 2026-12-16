#include "magic173_03.h"

#define BMAGIC_INTIMIDATE_PAD_BYTES 4

u8       intimidate_data[BMAGIC_INTIMIDATE_PAD_BYTES] ALIGNED(4)         = {0x02, 0x00, 0x06, 0x00};
/* D_801F0988 */
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_IntimidateStreakUpdate,
                                                                            (Callback)BMagic_IntimidateImpactUpdate};
