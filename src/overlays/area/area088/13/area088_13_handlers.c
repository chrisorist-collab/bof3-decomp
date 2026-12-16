#include "area088_13.h"

/* D_801F61A0 */
PORT(const)
Callback g_UrkanTapaMapCellStepHandlers[AREA088_CELL_STEP_COUNT] = {
    Area_WorldMapMarkerInit, Area_WorldMapSelectKeyScript, Area_WidenActor, Area_RequestRestartOnEntryChange,
    Area_ActorZoomOut};
/* D_801F61B4 */
PORT(const) Callback g_UrkanTapaMapScreenModeHandlers[AREA088_SCREEN_MODE_COUNT] = {Area_ActorNextStep, Area_UpdateHUD};
/* D_801F61BC */
PORT(const)
Callback g_AreaStepHandlers[AREA088_STEP_HANDLER_COUNT] = {Area_SlideScreenLeft, Area_SlideScreenX, Area_Update,
                                                           Area_SlideHUDBannerLeft};
/* D_801F61CC */
PORT(const)
Callback g_AreaSubStepHandlers[AREA088_SUB_STEP_COUNT] = {Area_SetScreenBottom, Area_RaiseHUDBanner,
                                                          Area_CountHUDBannerHold, Area_StepHUDBannerDown};

/* D_801F61DC */
u8 g_UrkanTapaMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES] ALIGNED(4) = {
    0x70, 0x30, 0x00, 0x00, 0x38, 0x10, 0x08, 0x50, 0x38, 0x08, 0x08, 0x60, 0x38, 0x10, 0x08, 0x68, 0x80, 0x18,
    0x00, 0x38, 0x08, 0x18, 0x00, 0x50, 0x08, 0x08, 0x40, 0x50, 0x08, 0x08, 0x48, 0x50, 0x08, 0x08, 0x40, 0x58,
    0x08, 0x08, 0x48, 0x58, 0x08, 0x08, 0x40, 0x60, 0x08, 0x08, 0x48, 0x60, 0x08, 0x08, 0x40, 0x68, 0x08, 0x08,
    0x48, 0x68, 0x08, 0x08, 0x50, 0x50, 0x08, 0x08, 0x58, 0x50, 0x08, 0x08, 0x50, 0x58, 0x08, 0x08, 0x58, 0x58,
    0x08, 0x08, 0x50, 0x60, 0x08, 0x08, 0x58, 0x60, 0x08, 0x08, 0x50, 0x68, 0x08, 0x08, 0x58, 0x68};

/* D_801F6234 */
WorldMapMarker g_UrkanTapaMapHUDMarkers[AREA_HUD_MARKER_COUNT] ALIGNED(4) = {
    {0x0010, 6 },
    {0x0080, 8 },
    {0x0020, 10},
    {0x0040, 12},
    {0x0008, 14},
    {0x0004, 18},
};

/* D_801F624C */
PORT(const)
Callback g_UrkanTapaMapFlockModeHandlers[AREA088_FLOCK_MODE_COUNT] = {Area_ActorSpawnFlock, Area_ActorStartFlying,
                                                                      Area_ActorFly};
