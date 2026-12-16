#ifndef OVERLAY_WORLD01_AREA065_13_H
#define OVERLAY_WORLD01_AREA065_13_H

/* The world01/area065/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "overlays/area/shared/world_cloud.h"

#define AREA065_MOMO_TOWER_WORLD_MAP_KEYS_COUNT              11
#define AREA065_CELL_TYPE_STEP_HANDLERS_COUNT                5
#define AREA065_MODE_HANDLERS_COUNT                          2
#define AREA065_SUB_STEP_HANDLERS_COUNT                      4
#define AREA065_MOMO_TOWER_WORLD_MAP_HUD_SPRITE_CELLS_BYTES  88
#define AREA065_MOMO_TOWER_WORLD_MAP_HUD_MARKERS_COUNT       6
#define AREA065_MODE_2_MODE_HANDLERS_COUNT                   2
#define AREA065_MAP_POINT_COUNT                              2
#define AREA065_MOMO_TOWER_WORLD_MAP_SPOTS_ROWS              11
#define AREA065_MOMO_TOWER_WORLD_MAP_SPOTS_COLS              16
#define AREA065_MOMO_TOWER_WORLD_MAP_FISHING_LOCATIONS_COUNT 2
#define AREA065_MOMO_TOWER_WORLD_MAP_MANILLO_NAME_BYTES      12

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey g_AreaMomoTowerWorldMapKeys[AREA065_MOMO_TOWER_WORLD_MAP_KEYS_COUNT];
#define AREA_HUD_SPRITE_CELLS g_AreaMomoTowerWorldMapHUDSpriteCells
/* The spawn step handler table indexed by the record's step byte. */
extern PORT(const) Callback g_AreaCellTypeStepHandlers[AREA065_CELL_TYPE_STEP_HANDLERS_COUNT];
/* D_801F5288 */
extern PORT(const) Callback g_AreaModeHandlers[AREA065_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaStepHandlers[AREA_WORLD_STEP_HANDLER_COUNT];
extern PORT(const) Callback g_AreaSubStepHandlers[AREA065_SUB_STEP_HANDLERS_COUNT];
/* D_801F52B0 */
extern u8             g_AreaMomoTowerWorldMapHUDSpriteCells[AREA065_MOMO_TOWER_WORLD_MAP_HUD_SPRITE_CELLS_BYTES];
/* D_801F5308 */
extern WorldMapMarker g_AreaMomoTowerWorldMapHUDMarkers[AREA065_MOMO_TOWER_WORLD_MAP_HUD_MARKERS_COUNT];

/* The value of area update step in the shared Area_Update body. */

/* The signed spawn focus offsets, one (x, y) pair per spawn row. */
/* D_801F532C */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F533C */
extern PORT(const) Callback g_AreaMode2ModeHandlers[AREA065_MODE_2_MODE_HANDLERS_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaMomoTowerWorldMapHUDMarkers

extern WorldMapPoint      g_AreaMapPoints[AREA065_MAP_POINT_COUNT];
extern u16                g_AreaMomoTowerWorldMapSpots[AREA065_MOMO_TOWER_WORLD_MAP_SPOTS_ROWS]
                                                      [AREA065_MOMO_TOWER_WORLD_MAP_SPOTS_COLS];
extern FishingLocationRow g_AreaMomoTowerWorldMapFishingLocations[AREA065_MOMO_TOWER_WORLD_MAP_FISHING_LOCATIONS_COUNT];
extern u8                 g_AreaMomoTowerWorldMapManilloName
    [AREA065_MOMO_TOWER_WORLD_MAP_MANILLO_NAME_BYTES]; /* the "Manillo" text at +0x10 */

/* func_801F40FC */
void Area_DrawHUDValue(s16 x, s16 y);
void Area_Update(void);

#endif
