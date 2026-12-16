/* magic074: code that recurs in other battle magic overlays. */
#include "magic074_03.h"

/* func_801F03D4 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0440 */
MATCH void BMagic_VigorEffectClear(void) {
    BMAGIC_CLEAR_ORBIT_HEADER(g_BMagicVigorSparkle);
}
