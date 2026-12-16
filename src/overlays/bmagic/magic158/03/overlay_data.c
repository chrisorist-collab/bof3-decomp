#include "magic158_03.h"

/* D_801EF76C */
u8 g_BMagicCharmTintColors[BMAGIC_CHARM_TINT_COLOR_COUNT] ALIGNED(4) = {0x0C, 0x02, 0x02, 0x0C, 0x08, 0x08, 0x0C, 0x0C,
                                                                        0x02, 0x06, 0x0C, 0x06, 0x06, 0x06, 0x0C, 0x0A,
                                                                        0x0C, 0x04, 0x0C, 0x02, 0x0B, 0x02, 0x0C, 0x06};
/* D_801EF784 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_CharmMoteRun};
