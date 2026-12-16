#ifndef OVERLAY_WORLD01_AREA065_13_H
#define OVERLAY_WORLD01_AREA065_13_H

/* The world01/area065/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "overlays/area/shared/world_cloud.h"

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey g_AreaMomoTowerWorldMapKeys[11];
#define AREA_HUD_SPRITE_CELLS g_AreaMomoTowerWorldMapHUDSpriteCells
/* The spawn step handler table indexed by the record's step byte. */
extern Callback       g_AreaCellTypeStepHandlers[5];
/* D_801F5288 */
extern Callback       g_AreaModeHandlers[2];
extern Callback       g_AreaStepHandlers[4];
extern Callback       g_AreaSubStepHandlers[4];
/* D_801F52B0 */
extern u8             g_AreaMomoTowerWorldMapHUDSpriteCells[88];
/* D_801F5308 */
extern WorldMapMarker g_AreaMomoTowerWorldMapHUDMarkers[6];
extern Callback       g_AreaFlockModeHandlers[3];

/* The value of area update step in the shared Area_Update body. */

/* The signed spawn focus offsets, one (x, y) pair per spawn row. */
/* D_801F532C */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F533C */
extern Callback g_AreaMode2ModeHandlers[2];
#define AREA_HUD_MASK_TABLE g_AreaMomoTowerWorldMapHUDMarkers

extern WorldMapPoint      D_801F4DE0[];
extern u16                g_AreaMomoTowerWorldMapSpots[11][16];
extern FishingLocationRow g_AreaMomoTowerWorldMapFishingLocations[2];
extern u8                 g_AreaMomoTowerWorldMapManilloName[]; /* the "Manillo" text at +0x10 */

/* func_801F40FC */
void Area_DrawHUDValue(s16 x, s16 y);
void Area_Update(void);

#endif
