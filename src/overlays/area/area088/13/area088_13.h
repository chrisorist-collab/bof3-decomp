#ifndef OVERLAY_WORLD02_AREA088_13_H
#define OVERLAY_WORLD02_AREA088_13_H

/* The world02/area088/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "overlays/area/shared/world_cloud.h"

enum {
    AREA088_MODE_HANDLER_COUNT    = 9,
    AREA088_KEY_COUNT             = 7,
    AREA088_MAP_POINT_COUNT       = 3,
    AREA088_EXIT_BYTES            = 156,
    AREA088_SETUP_STREAM_BYTES    = 112,
    AREA088_CELL_STEP_COUNT       = 5,
    AREA088_SCREEN_MODE_COUNT     = 2,
    AREA088_STEP_HANDLER_COUNT    = 4,
    AREA088_SUB_STEP_COUNT        = 4,
    AREA088_FLOCK_MODE_COUNT      = 3,
    AREA088_DISPATCH_MODE_COUNT   = 2,
    AREA088_REGION_ROW_COUNT      = 7,
    AREA088_REGION_COL_COUNT      = 16,
    AREA088_FISHING_SPOT_COUNT    = 3,
    AREA088_MANILLO_NAME_BYTES    = 12,
    AREA088_SCRIPT_COUNT          = 1,
    AREA088_SCRIPT14_STREAM_BYTES = 44,
    AREA088_SCRIPTS14_COUNT       = 5,
    AREA088_CAMERA_STREAM_BYTES   = 20,
    AREA088_CAMERA_SCRIPT_COUNT   = 3,
    AREA088_DEF_QUAD_BYTES        = 1440,
    AREA088_DEF_ROW_COUNT         = 2,
    AREA088_AREA_STEP_COUNT       = 1,
};

/* D_801F58DC */
extern PORT(const) Callback g_AreaModeHandlers[AREA088_MODE_HANDLER_COUNT];
/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey   g_UrkanTapaMapKeys[AREA088_KEY_COUNT];
/* D_801F591C */
extern WorldMapPoint g_AreaMapPoints[AREA088_MAP_POINT_COUNT];
extern PORT(const) Callback g_UrkanTapaMapCellStepHandlers[AREA088_CELL_STEP_COUNT];
extern PORT(const) Callback g_UrkanTapaMapScreenModeHandlers[AREA088_SCREEN_MODE_COUNT];
/* D_801F61CC */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA088_SUB_STEP_COUNT];
extern u8 g_UrkanTapaMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES];
#define AREA_HUD_SPRITE_CELLS g_UrkanTapaMapHUDSpriteCells
extern PORT(const) Callback g_UrkanTapaMapFlockModeHandlers[AREA088_FLOCK_MODE_COUNT];
/* The signed spawn focus offsets, one (x, y) pair per spawn row. */
/* D_801F6258 */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F6268 */
/* D_801F6270 */
extern PORT(const) Callback g_AreaDispatchModeHandlers[AREA088_DISPATCH_MODE_COUNT];

/* func_801F411C */
void Area_Update(void);
/* func_801F4664 */

/* The value of area update step in the shared Area_Update body. */

/* D_801F6234 */
extern WorldMapMarker g_UrkanTapaMapHUDMarkers[AREA_HUD_MARKER_COUNT];
#define AREA_HUD_MASK_TABLE g_UrkanTapaMapHUDMarkers

/* D_800E4B3E declared in area/area.h. */
/* g_SceneEventState.step read unsigned: Fishing_ShowLocation steps it with a byte load. */
/* Key rows: column 0 is matched against g_GameEntryAreaId; column g_ScenarioState is the message Fishing_ShowLocation
 * starts. */
extern u16                  g_UrkanTapaMapRegionMessages[AREA088_REGION_ROW_COUNT][AREA088_REGION_COL_COUNT];
/* Three fishing spots of 12 bytes: the spot id, then the 11 fish ids its board lists (0xFF ends the list). */
extern FishingLocationRow11 g_UrkanTapaMapFishingSpots[AREA088_FISHING_SPOT_COUNT];
extern u8                   g_UrkanTapaMapManilloName[AREA088_MANILLO_NAME_BYTES]; /* the "Manillo" text at +0x10 */

/* func_801F2F28 */
void Area_TrailUpdate(Trail* trail);

void Area_TrailDraw(Trail* trail);

void Area_SetScreenBottom(void);
void Area_SlideScreenLeft(void);
void Area_SlideScreenX(void);
void Area_CountHUDBannerHold(void);
void Area_RaiseHUDBanner(void);
void Area_RequestRestartOnEntryChange(void);
void Area_UpdateHUD(void);
void Area_SlideHUDBannerLeft(void);
void Area_StepHUDBannerDown(void);
void Area_WidenActor(void);
/* func_801F3BC4 */
void Area_WorldMapMarkerInit(void);
/* func_801F3C50 */
void Area_WorldMapSelectKeyScript(void);
void Area_ActorSpawnFlock(void);
void Area_ActorStartFlying(void);

void UI_MessageClearOnCancel(void);
/* func_801F5170 */
void Area_StartCellActor(void);
void Area_StepStreamSetDrawMode(void);

extern void* g_UrkanTapaMapScripts[AREA088_SCRIPT_COUNT];

extern PORT(const) Callback g_AreaStepHandlers[AREA088_STEP_HANDLER_COUNT];

void GFX_DrawFan(Pos2* point, s16 radius, u16 angle, u8 color);
u32  MATH_AverageAngle(u16 a, u16 b);

#endif
