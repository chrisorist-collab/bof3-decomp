/* area175: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area175_13.h"

static void Area_DrawSpinTriangle(const SpinEffect* spin);

/* func_801F2C18 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFairyDolphinSpinModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C5C */
MATCH void Area_FairyVillageDolphinInitSpins(void) {
    SpinEffect* spin;
    s32         i;

    spin = AREA_SPIN_EFFECTS;
    i    = 0;
    do {
        Area_InitSpin(spin);
        i += 1;
        spin++;
    } while ((i & BYTE_MASK) < 0x20U);
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_UpdateSpin.inc.c"

/* func_801F2E0C */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

/* func_801F2E2C */
MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 1);
}
