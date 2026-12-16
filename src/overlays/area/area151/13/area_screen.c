/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area151_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);
static void Area_UpdateSubStepByWork0(void);

/* func_801F305C */
MATCH void Area_WorldMapSelectKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaKombinatWorldMapEntryKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F338C */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3438 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F35FC */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
