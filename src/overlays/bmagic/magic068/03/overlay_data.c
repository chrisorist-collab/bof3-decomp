#include "magic068_03.h"

/* D_801EFC98 */
s8  g_BMagicForetellBiases[FORETELL_BIAS_COUNT] ALIGNED(4) = {8, 4, 0, -2, -4, -6, -8, -8, -10, -12, 0, 0};
/* D_801EFCA4 */
u16 g_BMagicForetellElementColors[BMAGIC_FORETELL_ELEMENT_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x00C0, 0x0040, 0x0040},
    {0x0040, 0x0040, 0x00C0},
    {0x00C0, 0x00C0, 0x0040},
    {0x0040, 0x00C0, 0x0040},
    {0x00C0, 0x0058, 0x0010},
    {0x00C0, 0x00C0, 0x00C0}
};
/* D_801EFCC8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_ForetellOrbUpdate};
/* D_801EFCCC */
Callback g_BMagicForetellOrbStepHandlers[BMAGIC_FORETELL_ORB_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_ForetellOrbStart, (Callback)BMagic_ForetellOrbGrow, (Callback)BMagic_ForetellOrbCount,
    (Callback)BMagic_ForetellOrbEnd};
