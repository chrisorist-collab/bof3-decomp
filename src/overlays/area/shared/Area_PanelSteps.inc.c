/* Shared HUD banner slide-in, hold, and slide-out steps for area016 and area045. */
#include "overlays/area/shared/Area_HUDBannerSteps.inc.c"

/* func_801F3750 */
MATCH void Area_RaiseHUDBanner(void) {
    AREA_RAISE_HUD_BANNER_BODY(Area_DrawHUDValue);
}

/* func_801F3828 */
MATCH void Area_HoldHUDBanner(void) {
    AREA_COUNT_HUD_BANNER_HOLD_BODY(Area_DrawHUDValue);
}

/* func_801F3928 */
MATCH void Area_LowerHUDBanner(void) {
    AREA_STEP_HUD_BANNER_DOWN_BODY(Area_DrawHUDValue);
}
