/* area115: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area115_13.h"

#define AREA115_EXITS_BYTES        84
#define AREA115_SETUP_STREAM_BYTES 88
#define AREA115_SCRIPTS_COUNT      1
#define AREA115_STEPS_COUNT        1

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

static void Area_UpdateSubStepByWork0(void);

#include "overlays/area/shared/Area_ShowWorldMapSpot.inc.c"

/* func_801F2C38 */
MATCH void Fishing_ShowLocation(void) {
    AREA_SHOW_WORLDMAP_SPOT_RECORDS(g_AreaDaunaWorldMapSpots, 5, g_AreaMapPoints, g_AreaDaunaWorldMapFishingLocations,
                                    2, 6, g_AreaDaunaWorldMapManilloName);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunCellTypeStep.inc.c"

/* func_801F2EF0 */
MATCH void Area_RunCellTypeStep(void) {
    AREA_RUN_CELL_TYPE_STEP(g_AreaCellTypeStepHandlers);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

/* func_801F3064 */
MATCH void Area_WorldMapMarkerInit(void) {
    SELF(Actor)->active_flags = 0x80;
    Area_SceneSelectRecord(0x1C7);
    SELF(Actor)->draw_layer = 5;
    SELF(Actor)->mirror     = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->header.mode = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F30F0 */
MATCH static void Area_WorldMapSelectKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaDaunaWorldMapKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_NarrowActorOrClear.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F3420 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* func_801F34CC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F3690 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The world-map entry keys: g_GameEntryAreaId and the script mode it selects. */
/* D_801F4D7C */
WorldMapKey g_AreaDaunaWorldMapKeys[AREA115_DAUNA_WORLD_MAP_KEYS_COUNT] = {
    {0x0001, 0x04, 0x00},
    {0x0015, 0x05, 0x00},
    {0x002B, 0x06, 0x00},
    {0x0074, 0x02, 0x00},
    {0x0023, 0x07, 0x00}
};

/* The map points: x, y, area and type; the rows after the first hold other records at the same stride. */
/* D_801F4D90 */
WorldMapPoint g_AreaMapPoints[AREA115_MAP_POINT_COUNT] = {
    {0x2D, 0x25, 0x81, 0x09},
    {0x1F, 0x3D, 0x81, 0x0A},
};

u8 g_AreaExits[AREA115_EXITS_BYTES] = {
    0x1A, 0x20, 0x01, 0x00, 0x00, 0x33, 0x80, 0x27, 0x01, 0x03, 0x07, 0x00, 0x30, 0x3B, 0x15, 0x00, 0x80,
    0x29, 0x00, 0x0A, 0x01, 0x02, 0x05, 0x00, 0x1A, 0x35, 0x2B, 0x00, 0x80, 0x23, 0x00, 0x02, 0x00, 0x01,
    0x05, 0x00, 0x27, 0x1B, 0x74, 0x00, 0x00, 0x10, 0x00, 0x2E, 0x00, 0x01, 0x01, 0x00, 0x37, 0x29, 0x23,
    0x00, 0x80, 0x03, 0x00, 0x0E, 0x00, 0x01, 0x03, 0x00, 0x3C, 0x2B, 0x23, 0x00, 0x00, 0x4F, 0x00, 0x38,
    0x00, 0x01, 0x07, 0x00, 0x41, 0x2B, 0x10, 0x00, 0x00, 0x19, 0x00, 0x3B, 0x00, 0x01, 0x03, 0x00,
};

u8 g_AreaSetupStream[AREA115_SETUP_STREAM_BYTES] = {
    0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x0E, 0x00, 0x2F, 0x00, 0x25, 0x00, 0xE0, 0x0E, 0x00, 0x1F,
    0x00, 0x3F, 0x01, 0xE0, 0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x18, 0x00, 0x14, 0x00, 0x14, 0x02, 0xE0,
    0x18, 0x00, 0x1C, 0x00, 0x28, 0x03, 0xE0, 0x18, 0x00, 0x22, 0x00, 0x1E, 0x02, 0xE0, 0x18, 0x00, 0x2D, 0x00,
    0x46, 0x02, 0xE0, 0x18, 0x00, 0x37, 0x00, 0x32, 0x02, 0xF0, 0x00, 0x08, 0xF1, 0x02, 0x08, 0x15, 0x00, 0x52,
    0x00, 0x03, 0x03, 0x00, 0x3A, 0x00, 0x2A, 0x06, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFE, 0xFE, 0xFF,
};

u8* g_AreaScripts[AREA115_SCRIPTS_COUNT] = {(u8*)g_AreaScripts};

Callback g_AreaSteps[AREA115_STEPS_COUNT] = {UI_MessageClearOnCancel};

/* D_801F4E4C */
AreaLoad g_AreaLoad = {
    g_AreaSetupStream,
    NULL,
    g_AreaSteps,
    NULL,
    g_AreaScripts,
    NULL,
    NULL,
    NULL,
    g_AreaExits,
    NULL,
    NULL,
    NULL,
    6,
    0,
    1,
    0,
    g_AreaSteps,
    NULL,
    NULL,
    NULL,
};

/* D_801F4E90 */
u16 g_AreaDaunaWorldMapSpots[AREA115_DAUNA_WORLD_MAP_SPOTS_ROWS][AREA115_DAUNA_WORLD_MAP_SPOTS_COLS] = {
    {1,   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {116, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2},
    {43,  3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3},
    {21,  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4},
    {35,  5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5},
};

/* D_801F4F30 */
FishingLocationRow g_AreaDaunaWorldMapFishingLocations[AREA115_DAUNA_WORLD_MAP_FISHING_LOCATIONS_COUNT] = {
    {0x09, {0x05, 0x06, 0x07, 0xFF, 0xFF}},
    {0x0A, {0x01, 0x03, 0x04, 0x09, 0x16}},
};

/* D_801F4F3C */
u8 g_AreaDaunaWorldMapManilloName[AREA115_DAUNA_WORLD_MAP_MANILLO_NAME_BYTES] = {
    0x4D, 0x61, 0x6E, 0x69, 0x6C, 0x6C, 0x6F, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* D_801F4F48 */
Callback g_AreaCellTypeStepHandlers[AREA115_CELL_TYPE_STEP_HANDLERS_COUNT] = {
    Area_WorldMapMarkerInit, Area_WorldMapSelectKeyScript, Area_WidenActor, Area_RequestRestartOnEntryChange,
    Area_NarrowActorOrClear};

/* D_801F4F5C */
Callback g_AreaModeHandlers[AREA115_MODE_HANDLERS_COUNT] = {Area_ActorNextStep, Area_UpdateHUD};

/* Shared code, placed here for link order. */
#include "overlays/area/shared/g_AreaStepHandlers.inc.c"

/* D_801F4F74 */
Callback g_AreaSubStepHandlers[AREA115_SUB_STEP_HANDLERS_COUNT] = {Area_SetScreenBottom, Area_RaiseHUDBanner,
                                                                   Area_CountHUDBannerHold, Area_StepHUDBannerDown};

/* D_801F4F84 */
u8 g_AreaDaunaWorldMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES] ALIGNED(4) = {
    0x70, 0x30, 0x00, 0x00, 0x38, 0x10, 0x08, 0x50, 0x38, 0x08, 0x08, 0x60, 0x38, 0x10, 0x08, 0x68, 0x80, 0x18,
    0x00, 0x38, 0x08, 0x18, 0x00, 0x50, 0x08, 0x08, 0x40, 0x50, 0x08, 0x08, 0x48, 0x50, 0x08, 0x08, 0x40, 0x58,
    0x08, 0x08, 0x48, 0x58, 0x08, 0x08, 0x40, 0x60, 0x08, 0x08, 0x48, 0x60, 0x08, 0x08, 0x40, 0x68, 0x08, 0x08,
    0x48, 0x68, 0x08, 0x08, 0x50, 0x50, 0x08, 0x08, 0x58, 0x50, 0x08, 0x08, 0x50, 0x58, 0x08, 0x08, 0x58, 0x58,
    0x08, 0x08, 0x50, 0x60, 0x08, 0x08, 0x58, 0x60, 0x08, 0x08, 0x50, 0x68, 0x08, 0x08, 0x58, 0x68,
};

/* D_801F4FDC */
WorldMapMarker g_AreaDaunaWorldMapHUDMarkers[AREA_HUD_MARKER_COUNT] ALIGNED(4) = {
    {0x0010, 6,  0x00},
    {0x0080, 8,  0x00},
    {0x0020, 10, 0x00},
    {0x0040, 12, 0x00},
    {0x0008, 14, 0x00},
    {0x0004, 18, 0x00},
};
