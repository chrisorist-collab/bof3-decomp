#include "area104_14.h"

#define AREA104_EXITS_BYTES                60
#define AREA104_SETUP_STREAM_BYTES         68
#define AREA104_SCRIPTS_COUNT              1
#define AREA104_TIDAL_CAVES_DEF_ROWS_COUNT 2
#define AREA104_ROUTE_POINTS_BYTES         8

u8 g_AreaExits[AREA104_EXITS_BYTES] = {62, 69, 121, 0,  0,  25,  0,  45,  0,   8,  7,   0,   69, 62,  121,
                                       0,  0,  25,  0,  45, 1,   7,  7,   0,   23, 60,  101, 0,  128, 28,
                                       0,  24, 0,   4,  5,  0,   23, 61,  101, 0,  128, 28,  0,  24,  0,
                                       1,  5,  0,   26, 61, 101, 0,  128, 28,  0,  24,  1,   2,  5,   0};

u8 g_AreaSetupStream[AREA104_SETUP_STREAM_BYTES] = {
    224, 0, 0,  0,   0,  0,   0, 224, 24,  0, 20, 0, 20, 2,   224, 92, 0,   0,  0,   0, 0,  224, 24,
    0,   0, 0,  0,   61, 144, 0, 75,  0,   0, 61, 0, 27, 107, 14,  1,  0,   0,  144, 0, 75, 0,   0,
    30,  0, 30, 108, 20, 2,   0, 0,   144, 0, 75, 0, 0,  43,  0,   67, 109, 59, 2,   0, 0,  255};

void* g_AreaScripts[AREA104_SCRIPTS_COUNT] = {g_AreaScripts};

/* D_801F6A08 */
AreaDefRow g_AreaTidalCavesDefRows[AREA104_TIDAL_CAVES_DEF_ROWS_COUNT] = {
    {{36, 0, 0, 0}, (PanelPiece*)AREA_PANEL_BASE},
    {{36, 0, 0, 0}, (PanelPiece*)AREA_PANEL_BASE},
};

u8 g_AreaRoutePoints[AREA104_ROUTE_POINTS_BYTES] = {0, 0, 240, 254, 208, 255, 0, 0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaTidalCavesDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       4,
                       0,
                       33,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       Area_TidalCavesInit};

/* D_801F6A64 */
PORT(const)
Callback g_AreaTidalCavesScreenModeHandlers[AREA104_TIDAL_CAVES_SCREEN_MODE_HANDLERS_COUNT] = {
    Area_SceneInitActor, Area_SelectWorldMapKeyScript, Area_WidenActor, Area_RequestRestartOnEntryChange,
    Area_ActorZoomOut};

/* D_801F6A78 */
PORT(const) Callback g_AreaModeHandlers[AREA104_MODE_HANDLERS_COUNT] = {Area_ActorNextStep, Area_UpdateHUD};

/* D_801F6A80 */
PORT(const)
Callback g_AreaStepHandlers[AREA_WORLD_STEP_HANDLER_COUNT] = {Area_SlideScreenLeft, Area_SlideScreenX, Area_Update,
                                                              Area_SlideHUDBannerLeft};

/* D_801F6A90 */
PORT(const)
Callback g_AreaSubStepHandlers[AREA104_SUB_STEP_HANDLERS_COUNT] = {Area_SetScreenBottom, Area_RaiseHUDBanner,
                                                                   Area_CountHUDBannerHold, Area_StepHUDBannerDown};

/* D_801F6AA0 */
u8 g_AreaTidalCavesHUDSpriteCells[AREA104_TIDAL_CAVES_HUD_SPRITE_CELLS_BYTES] = {
    112, 48, 0,  0,  56, 16, 8,  80,  56, 8,  8,  96,  56, 16, 8,  104, 128, 24,  0,  56, 8,  24,
    0,   80, 8,  8,  64, 80, 8,  8,   72, 80, 8,  8,   64, 88, 8,  8,   72,  88,  8,  8,  64, 96,
    8,   8,  72, 96, 8,  8,  64, 104, 8,  8,  72, 104, 8,  8,  80, 80,  8,   8,   88, 80, 8,  8,
    80,  88, 8,  8,  88, 88, 8,  8,   80, 96, 8,  8,   88, 96, 8,  8,   80,  104, 8,  8,  88, 104};

/* D_801F6AF8 */
WorldMapMarker g_AreaTidalCavesHUDMarkers[AREA104_TIDAL_CAVES_HUD_MARKERS_COUNT] = {
    {16,  6,  0},
    {128, 8,  0},
    {32,  10, 0},
    {64,  12, 0},
    {8,   14, 0},
    {4,   18, 0}
};

/* D_801F6B10 */
PORT(const)
Callback g_AreaTidalCavesWalkStepHandlers[AREA104_TIDAL_CAVES_WALK_STEP_HANDLERS_COUNT] = {
    (Callback)Area_TidalCavesWalkLeaderByPad, Area_TidalCavesStepLeaderMove};

/* D_801F6B18 */
PORT(const)
Callback g_AreaTidalCavesTorchModeHandlers[AREA104_TIDAL_CAVES_TORCH_MODE_HANDLERS_COUNT] = {
    Area_SpawnSpinEffect, Area_EndTurn, Area_UpdateTurn, Area_WaitAndDrawRisingQuad, Area_DrawRisingGroundQuad};

/* D_801F6B2C */
u16 g_AreaTidalCavesMinimapFrameTriangles[AREA104_TIDAL_CAVES_MINIMAP_FRAME_TRIANGLES_ROWS]
                                         [AREA104_TIDAL_CAVES_MINIMAP_FRAME_TRIANGLES_COLS] = {
                                             {210, 255, 210, 134, 134, 179},
                                             {255, 300, 300, 134, 134, 179},
                                             {210, 255, 210, 179, 224, 224},
                                             {300, 255, 300, 179, 224, 224}
};
