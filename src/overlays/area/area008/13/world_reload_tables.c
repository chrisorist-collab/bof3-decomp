#include "area008_13.h"

/* Countdown reload values: the handlers pick one with RANDOM_MASK(7) and RANDOM_MASK(3). */
/* D_801F4674 */
u8 g_AreaCueDelays[AREA008_CUE_DELAYS_BYTES]           = {3, 5, 7, 7, 9, 13, 7, 3, 5, 0, 0, 0};
/* D_801F4680 */
u8 g_AreaCooldownDelays[AREA008_COOLDOWN_DELAYS_BYTES] = {4, 10, 14, 10, 8, 0, 0, 0};
