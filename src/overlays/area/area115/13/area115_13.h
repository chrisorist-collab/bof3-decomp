#ifndef OVERLAY_WORLD03_AREA115_13_H
#define OVERLAY_WORLD03_AREA115_13_H

/* The world03/area115/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "overlays/area/shared/world_cloud.h"

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey        g_AreaDaunaWorldMapKeys[5];
extern WorldMapPoint      D_801F4D90[];
extern u16                g_AreaDaunaWorldMapSpots[5][16];
extern FishingLocationRow g_AreaDaunaWorldMapFishingLocations[2];
extern u8                 g_AreaDaunaWorldMapManilloName[]; /* the "Manillo" text at +0x10 */
extern Callback           g_AreaCellTypeStepHandlers[5];
/* D_801F4F5C */
extern Callback           g_AreaModeHandlers[2];
/* D_801F4F74 */
extern Callback           g_AreaStepHandlers[4];
extern Callback           g_AreaSubStepHandlers[4];
extern u8
    g_AreaDaunaWorldMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES]; /* one four-byte sprite cell per id: w, h, u0, v0 */
#define AREA_HUD_SPRITE_CELLS g_AreaDaunaWorldMapHUDSpriteCells
extern WorldMapMarker g_AreaDaunaWorldMapHUDMarkers[AREA_HUD_MARKER_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaDaunaWorldMapHUDMarkers
extern Callback g_AreaFlockModeHandlers[3];
extern Callback g_AreaMode2ModeHandlers[2];

/* func_801F35BC */
void Area_Update(void);

/* The value of area update step in the shared Area_Update body. */

#endif
