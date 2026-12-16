#include "magic044_03.h"

#define BMAGIC_EVIL_EYE_PAD_BYTES 4

u8       evil_eye_data_3[BMAGIC_EVIL_EYE_PAD_BYTES] ALIGNED(4)           = {0x02, 0x00, 0x06, 0x00};
/* D_801F0A14 */
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_EvilEyeBeamUpdate,
                                                                            (Callback)BMagic_EvilEyeSparkUpdate};
