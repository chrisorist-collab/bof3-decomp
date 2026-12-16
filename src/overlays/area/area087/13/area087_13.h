#ifndef OVERLAY_WORLD02_AREA087_13_H
#define OVERLAY_WORLD02_AREA087_13_H

/* The world02/area087/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "overlays/area/shared/world_cloud.h"

#define AREA087_RHAPALA_SCRIPTS_COUNT 1

#define AREA087_KEY_COUNT             10
#define AREA087_MAP_POINT_COUNT       3
#define AREA087_CELL_TYPE_COUNT       5
#define AREA087_MODE_COUNT            2
#define AREA087_STEP_COUNT            4
#define AREA087_SUB_STEP_COUNT        4
#define AREA087_FLOCK_MODE_COUNT      3
#define AREA087_SPOT_ROW_COUNT        10
#define AREA087_SPOT_COL_COUNT        16
#define AREA087_FISHING_SPOT_COUNT    3
#define AREA087_MANILLO_NAME_BYTES    12
#define AREA087_CELL_ACTOR_COUNT      2

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey         g_AreaRhapalaWorldMapKeys[AREA087_KEY_COUNT];
extern WorldMapPoint       g_AreaMapPoints[AREA087_MAP_POINT_COUNT];
extern u16                 g_AreaRhapalaWorldMapSpots[AREA087_SPOT_ROW_COUNT][AREA087_SPOT_COL_COUNT];
extern FishingLocationRow4 g_AreaRhapalaFishingLocations[AREA087_FISHING_SPOT_COUNT];
extern u8                  g_AreaRhapalaManilloName[AREA087_MANILLO_NAME_BYTES];
extern PORT(const) Callback g_AreaRhapalaCellTypeStepHandlers[AREA087_CELL_TYPE_COUNT];
/* D_801F5748 */
extern PORT(const) Callback g_AreaModeHandlers[AREA087_MODE_COUNT];
/* D_801F5760 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA087_SUB_STEP_COUNT];
extern u8 g_AreaRhapalaHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES];
#define AREA_HUD_SPRITE_CELLS g_AreaRhapalaHUDSpriteCells
extern WorldMapMarker g_AreaRhapalaHUDMarkers[AREA_HUD_MARKER_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaRhapalaHUDMarkers
extern PORT(const) Callback g_AreaRhapalaFlockModeHandlers[AREA087_FLOCK_MODE_COUNT];

/* func_801F35EC */
void Area_Update(void);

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
/* func_801F3094 */
void Area_SceneInitActor(void);
/* func_801F3120 */
void Area_SelectWorldMapKeyScript(void);
void Area_ActorSpawnFlock(void);
void Area_ActorStartFlying(void);

void UI_MessageClearOnCancel(void);
/* func_801F2C6C */
void Area_ShowWorldMapSpot(void);
/* func_801F2F20 */
void Area_RunCellTypeStep(void);
/* func_801F4640 */
void Area_StartCellActor(void);
void Area_StepStreamSetDrawMode(void);

extern void* g_AreaRhapalaScripts[AREA087_RHAPALA_SCRIPTS_COUNT];

/* D_801F5804 */
extern PORT(const) Callback g_AreaRhapalaCellActorModeHandlers[AREA087_CELL_ACTOR_COUNT];

extern PORT(const) Callback g_AreaStepHandlers[AREA087_STEP_COUNT];

#endif
