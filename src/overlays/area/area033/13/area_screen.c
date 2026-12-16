/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area033_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F3020 */
MATCH void Area_SelectWorldMapKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaYraalBeforeNueWorldMapKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F3350 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* func_801F33FC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F35C0 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_HUDBannerSteps.inc.c"

/* func_801F3684 */
MATCH void Area_HUDBoxSlideIn(void) {
    AREA_RAISE_HUD_BANNER_BODY(Area_WorldMapDrawHUD);
}

/* func_801F375C */
MATCH void Area_HUDBoxHold(void) {
    AREA_COUNT_HUD_BANNER_HOLD_BODY(Area_WorldMapDrawHUD);
}

/* func_801F385C */
MATCH void Area_HUDBoxSlideOut(void) {
    AREA_STEP_HUD_BANNER_DOWN_BODY(Area_WorldMapDrawHUD);
}

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
