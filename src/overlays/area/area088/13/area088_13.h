#ifndef OVERLAY_WORLD02_AREA088_13_H
#define OVERLAY_WORLD02_AREA088_13_H

/* The world02/area088/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "overlays/area/shared/world_cloud.h"

/* D_801F58DC */
extern Callback    g_AreaModeHandlers[9];
/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey g_UrkanTapaMapKeys[7];
extern u8          D_801F591C[];
extern u8          D_801F591D[];
extern Callback    g_UrkanTapaMapCellStepHandlers[];
extern Callback    g_UrkanTapaMapScreenModeHandlers[];
/* D_801F61CC */
extern Callback    g_AreaSubStepHandlers[];
extern u8          g_UrkanTapaMapHUDSpriteCells[];
#define AREA_HUD_SPRITE_CELLS g_UrkanTapaMapHUDSpriteCells
extern Callback g_UrkanTapaMapFlockModeHandlers[];
/* The signed spawn focus offsets, one (x, y) pair per spawn row. */
/* D_801F6258 */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F6268 */
/* D_801F6270 */
extern Callback g_AreaDispatchModeHandlers[];

/* func_801F411C */
void Area_Update(void);
/* func_801F4664 */

/* The value of area update step in the shared Area_Update body. */

extern WorldMapMarker D_801F6234[6];
#define AREA_HUD_MASK_TABLE D_801F6234

/* D_800E4B3E declared in area/area.h. */
/* g_SceneEventState.step read unsigned: Fishing_ShowLocation steps it with a byte load. */
FAKE_ALIAS_DECL(u8 g_SceneEventStep_u8[]);
/* Key rows: column 0 is matched against g_GameEntryAreaId; column g_ScenarioState is the message Fishing_ShowLocation
 * starts. */
extern u16 g_UrkanTapaMapRegionMessages[7][16];
/* Three fishing spots of 12 bytes: the spot id, then the 11 fish ids its board lists (0xFF ends the list). */
extern u8  g_UrkanTapaMapFishingSpots[36];
extern u8  g_UrkanTapaMapManilloName[]; /* the "Manillo" text at +0x10 */

/* func_801F2F28 */
void Area_TrailUpdate(Trail* trail);

void Area_TrailDraw(Trail* trail);

extern u8 D_801F6171[];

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

extern void* g_UrkanTapaMapScripts[];

#endif
