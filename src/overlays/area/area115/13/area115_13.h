#ifndef OVERLAY_WORLD03_AREA115_13_H
#define OVERLAY_WORLD03_AREA115_13_H

/* The world03/area115/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "overlays/area/shared/world_cloud.h"

#define AREA115_DAUNA_WORLD_MAP_KEYS_COUNT              5
#define AREA115_MAP_POINT_COUNT                         2
#define AREA115_DAUNA_WORLD_MAP_SPOTS_ROWS              5
#define AREA115_DAUNA_WORLD_MAP_SPOTS_COLS              16
#define AREA115_DAUNA_WORLD_MAP_FISHING_LOCATIONS_COUNT 2
#define AREA115_DAUNA_WORLD_MAP_MANILLO_NAME_BYTES      12
#define AREA115_CELL_TYPE_STEP_HANDLERS_COUNT           5
#define AREA115_MODE_HANDLERS_COUNT                     2
#define AREA115_SUB_STEP_HANDLERS_COUNT                 4
#define AREA115_MODE_2_MODE_HANDLERS_COUNT              2

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey   g_AreaDaunaWorldMapKeys[AREA115_DAUNA_WORLD_MAP_KEYS_COUNT];
extern WorldMapPoint g_AreaMapPoints[AREA115_MAP_POINT_COUNT];
extern u16           g_AreaDaunaWorldMapSpots[AREA115_DAUNA_WORLD_MAP_SPOTS_ROWS][AREA115_DAUNA_WORLD_MAP_SPOTS_COLS];
extern FishingLocationRow g_AreaDaunaWorldMapFishingLocations[AREA115_DAUNA_WORLD_MAP_FISHING_LOCATIONS_COUNT];
extern u8 g_AreaDaunaWorldMapManilloName[AREA115_DAUNA_WORLD_MAP_MANILLO_NAME_BYTES]; /* the "Manillo" text at +0x10 */
extern PORT(const) Callback g_AreaCellTypeStepHandlers[AREA115_CELL_TYPE_STEP_HANDLERS_COUNT];
/* D_801F4F5C */
extern PORT(const) Callback g_AreaModeHandlers[AREA115_MODE_HANDLERS_COUNT];
/* D_801F4F74 */
extern PORT(const) Callback g_AreaStepHandlers[AREA_WORLD_STEP_HANDLER_COUNT];
extern PORT(const) Callback g_AreaSubStepHandlers[AREA115_SUB_STEP_HANDLERS_COUNT];
extern u8
    g_AreaDaunaWorldMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES]; /* one four-byte sprite cell per id: w, h, u0, v0 */
#define AREA_HUD_SPRITE_CELLS g_AreaDaunaWorldMapHUDSpriteCells
extern WorldMapMarker g_AreaDaunaWorldMapHUDMarkers[AREA_HUD_MARKER_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaDaunaWorldMapHUDMarkers
extern PORT(const) Callback g_AreaMode2ModeHandlers[AREA115_MODE_2_MODE_HANDLERS_COUNT];

/* func_801F35BC */
void Area_Update(void);

/* The value of area update step in the shared Area_Update body. */

#endif
