/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area152_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
void        Area_RunSubStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F2FB0 */
MATCH void Area_WorldMapSelectKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaDragnierWorldMapEntryKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F32E0 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_RunSubStep()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* func_801F338C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F3550 */
MATCH void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapSubStepHandlers, SELF(Actor)->vars[0]);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
