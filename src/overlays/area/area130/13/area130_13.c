/* area130: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area130_13.h"

static void Area_DrawSpinTriangle(const SpinEffect* spin);

/* func_801F2C1C */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaParchSpinModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C60 */
MATCH void Area_SpinStart(void) {
    s32         i;
    SpinEffect* work;

    work = AREA_SPIN_EFFECTS;
    i    = 0;
    do {
        Area_InitSpin(work);
        i += 1;
        work++;
    } while ((i & BYTE_MASK) < 0x20U);
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_UpdateSpin.inc.c"

/* func_801F2E10 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

/* func_801F2E30 */
MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 1);
}
