#ifndef OVERLAY_WORLD01_AREA045_13_H
#define OVERLAY_WORLD01_AREA045_13_H

/* The world01/area045/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "overlays/area/shared/world_cloud.h"

#define AREA045_CELL_CODE_STEP_HANDLERS_COUNT               5
#define AREA045_WYNDIA_WORLD_MAP_SCREEN_MODE_HANDLERS_COUNT 2
#define AREA045_WYNDIA_WORLD_MAP_STEP_HANDLERS_COUNT        4
#define AREA045_WYNDIA_WORLD_MAP_SUB_STEP_HANDLERS_COUNT    4
#define AREA045_MODE_HANDLERS_COUNT                         3
#define AREA045_WYNDIA_WORLD_MAP_CLOUD_MODE_HANDLERS_COUNT  2

#define AREA_SCENE_RECORD                                   0x3B

#define AREA_HUD_SPRITE_CELLS                               g_AreaWyndiaWorldMapHUDSpriteCells

#define AREA045_KEY_COUNT                                   10
#define AREA045_MAP_POINT_COUNT                             3
#define AREA045_SPOT_ROW_COUNT                              11
#define AREA045_SPOT_COL_COUNT                              16
#define AREA045_FISHING_SPOT_COUNT                          3
#define AREA045_MANILLO_NAME_BYTES                          12

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey         g_AreaWyndiaWorldMapKeys[AREA045_KEY_COUNT];
extern WorldMapPoint       g_AreaMapPoints[AREA045_MAP_POINT_COUNT];
extern u16                 g_AreaWyndiaWorldMapSpots[AREA045_SPOT_ROW_COUNT][AREA045_SPOT_COL_COUNT];
extern FishingLocationRow4 g_AreaWyndiaWorldMapSpotSelectors[AREA045_FISHING_SPOT_COUNT];
extern u8 g_AreaWyndiaWorldMapManilloName[AREA045_MANILLO_NAME_BYTES]; /* the "Manillo" text at +0x10 */
/* The spawn step handler table indexed by the record's step byte. */
/* D_801F5338 */
extern PORT(const) Callback g_AreaCellCodeStepHandlers[AREA045_CELL_CODE_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaWyndiaWorldMapScreenModeHandlers[AREA045_WYNDIA_WORLD_MAP_SCREEN_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaWyndiaWorldMapStepHandlers[AREA045_WYNDIA_WORLD_MAP_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaWyndiaWorldMapSubStepHandlers[AREA045_WYNDIA_WORLD_MAP_SUB_STEP_HANDLERS_COUNT];
extern u8             g_AreaWyndiaWorldMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES];
extern WorldMapMarker g_AreaWyndiaWorldMapHUDMarkers[AREA_HUD_MARKER_COUNT];
/* D_801F53E4 */
extern PORT(const) Callback g_AreaModeHandlers[AREA045_MODE_HANDLERS_COUNT];

/* The steppers that reload the cell after every store select the volatile
 * declaration. */

/* The value of func 801f2eec table in the shared Area_StepByCellCode body. */

/* The value of area update step in the shared Area_Update body. */

/* The signed spawn focus offsets, one (x, y) pair per spawn row. */
/* D_801F53F0 */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F5400 */
extern PORT(const) Callback g_AreaWyndiaWorldMapCloudModeHandlers[AREA045_WYNDIA_WORLD_MAP_CLOUD_MODE_HANDLERS_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaWyndiaWorldMapHUDMarkers

/* func_801F40C4 */
void Area_DrawHUDValue(s16 x, s16 y);
void Area_Update(void);

void UI_MessageClearOnCancel(void);
/* func_801F3060 */
void Area_InitSceneSpriteActor(void);
/* func_801F30EC */
void Area_SelectWorldMapKeyScript(void);
void Area_WidenActor(void);
void Area_RequestRestartOnEntryChange(void);
void Area_SlideScreenLeft(void);
void Area_SlideScreenX(void);
void Area_SlideHUDBannerLeft(void);
void Area_SetScreenBottom(void);
/* func_801F34A0 */
void Area_RunStepAndSubStep(void);
/* func_801F3750 */
void Area_RaiseHUDBanner(void);
/* func_801F3828 */
void Area_HoldHUDBanner(void);
/* func_801F3928 */
void Area_LowerHUDBanner(void);
void Area_ActorSpawnFlock(void);
void Area_ActorStartFlying(void);
/* func_801F4610 */
void Area_StartCellActor(void);
void Area_StepStreamSetDrawMode(void);

#endif
