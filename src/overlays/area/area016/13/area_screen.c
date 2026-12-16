/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area016_13.h"

#define AREA_WORLD_MAP_KEYS g_AreaYraalWorldMapKeys
#include "overlays/area/shared/Area_SelectWorldMapKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);

#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F341C */
MATCH static void Area_RunScreenMode(void) {
    SYS_DISPATCH_BYTE(g_AreaScreenModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#include "overlays/area/shared/Area_RunStepAndSubStep.inc.c"

/* func_801F34C8 */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F368C */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_PanelSteps.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
