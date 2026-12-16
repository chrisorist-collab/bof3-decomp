#ifndef OVERLAY_WORLD00_AREA033_13_H
#define OVERLAY_WORLD00_AREA033_13_H

/* The world00/area033/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world00.h"
#include "overlays/area/shared/WorldMapMessage.h"
#include "overlays/area/shared/world_cloud.h"

/* The scratchpad quad vertices the map arrow draws through. */
/* The map step: 9 runs the area entry instead of the reset. */
/* The party focus point: the camera-scroll targets, x then y, in 16.16. */
#define AREA033_KEY_COUNT           6
#define AREA033_MAP_POINT_COUNT     3
#define AREA033_EXIT_BYTES          168
#define AREA033_TILE_RUN_BYTES      16
#define AREA033_SETUP_STREAM_BYTES  184
#define AREA033_SCRIPT_STREAM_BYTES 8
#define AREA033_SCRIPT_COUNT        2
#define AREA033_AREA_SCRIPT_COUNT   3
#define AREA033_STEP_HANDLER_COUNT  4
#define AREA033_FLOCK_MODE_COUNT    3
#define AREA033_MODE2_HANDLER_COUNT 2

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey   g_AreaYraalBeforeNueWorldMapKeys[AREA033_KEY_COUNT];
/* Kept as D_801F4CC8 for HOOK_WORLD_MAP_REF in game/00/data.c. */
extern WorldMapPoint D_801F4CC8[AREA033_MAP_POINT_COUNT];

#define WORLD_MAP_MESSAGE_ROWS 6
extern WorldMapMessageRow g_AreaYraalBeforeNueWorldMapMessages[WORLD_MAP_MESSAGE_ROWS];

/* The work-step handler table indexed by the record's step byte. */
/* Step tables the step bytes select. */
enum {
    WORLD_MAP_MODE_COUNT     = 2,
    WORLD_MAP_HUD_STEP_COUNT = 4
};

#define WORLD_MAP_CELL_STEP_COUNT 5
extern Callback g_AreaYraalBeforeNueCellStepHandlers[WORLD_MAP_CELL_STEP_COUNT];
extern Callback g_AreaModeHandlers[WORLD_MAP_MODE_COUNT];
extern Callback g_AreaSubStepHandlers[WORLD_MAP_HUD_STEP_COUNT];
/* The map arrow sprite's width, height, u and v per sprite id. */
extern u8       g_AreaYraalBeforeNueHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES];
#define AREA_HUD_SPRITE_CELLS g_AreaYraalBeforeNueHUDSpriteCells
/* The world map marker rows the step handler selects by a controller mask. */
extern WorldMapMarker g_AreaYraalBeforeNueHUDMarkers[AREA_HUD_MARKER_COUNT];
extern void (*g_AreaFlockModeHandlers[AREA033_FLOCK_MODE_COUNT])(void);
/* D_801F501C */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F502C */
extern void (*g_AreaMode2ModeHandlers[AREA033_MODE2_HANDLER_COUNT])(void);
#define AREA_HUD_MASK_TABLE g_AreaYraalBeforeNueHUDMarkers

/* func_801F34EC */
void Area_Update(void);
/* The value of area update step in the shared Area_Update body. */

/* func_801F3FF8 */
void Area_WorldMapDrawHUD(s16 x, s16 y);

void Area_SetScreenBottom(void);
void Area_SlideScreenLeft(void);
void Area_SlideScreenX(void);
void Area_HUDBoxHold(void);
void Area_HUDBoxSlideIn(void);
void Area_HUDBoxSlideOut(void);
void Area_RequestRestartOnEntryChange(void);
void Area_UpdateHUD(void);
void Area_SlideHUDBannerLeft(void);
void Area_WidenActor(void);
/* func_801F2F94 */
void Area_SceneInitActor(void);
/* func_801F3020 */
void Area_SelectWorldMapKeyScript(void);
void Area_ActorSpawnFlock(void);
void Area_ActorStartFlying(void);

/* func_801F2C38 */
void Area_ClearBridgeCellCodes(void);
void Area_ClearCellCodes(void);
void UI_MessageClearOnCancel(void);
/* func_801F2D18 */
void Area_WorldMapShowMessage(void);
/* func_801F2E20 */
void Area_StepWorldMapCell(void);
/* func_801F4544 */
void Area_StartCellActor(void);
void Area_StepStreamSetDrawMode(void);

extern Callback g_AreaStepHandlers[AREA033_STEP_HANDLER_COUNT];

#endif
