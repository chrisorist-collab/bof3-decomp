#ifndef OVERLAY_WORLD01_AREA045_13_H
#define OVERLAY_WORLD01_AREA045_13_H

/* The world01/area045/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "overlays/area/shared/world_cloud.h"

#define AREA_SCENE_RECORD     0x3B

#define AREA_HUD_SPRITE_CELLS g_AreaWyndiaWorldMapHUDSpriteCells

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey    g_AreaWyndiaWorldMapKeys[10];
extern u8             D_801F4DA4[548];
extern u16            g_AreaWyndiaWorldMapSpots[11][16];
extern u8             g_AreaWyndiaWorldMapSpotSelectors[16];
extern u8             D_801F531D[];                      /* the record-selector byte at +1 */
extern u8             g_AreaWyndiaWorldMapManilloName[]; /* the "Manillo" text at +0x10 */
/* The spawn step handler table indexed by the record's step byte. */
/* D_801F5338 */
extern Callback       g_AreaCellCodeStepHandlers[];
extern Callback       g_AreaWyndiaWorldMapScreenModeHandlers[];
extern Callback       g_AreaWyndiaWorldMapStepHandlers[];
extern Callback       g_AreaWyndiaWorldMapSubStepHandlers[];
extern u8             g_AreaWyndiaWorldMapHUDSpriteCells[88];
extern WorldMapMarker g_AreaWyndiaWorldMapHUDMarkers[6];
/* D_801F53E4 */
extern Callback       g_AreaModeHandlers[];

/* The steppers that reload the cell after every store select the volatile
 * declaration. */

/* The value of func 801f2eec table in the shared Area_StepByCellCode body. */

/* The value of area update step in the shared Area_Update body. */

/* The signed spawn focus offsets, one (x, y) pair per spawn row. */
/* D_801F53F0 */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F5400 */
extern Callback g_AreaWyndiaWorldMapCloudModeHandlers[];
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
