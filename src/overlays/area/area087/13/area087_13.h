#ifndef OVERLAY_WORLD02_AREA087_13_H
#define OVERLAY_WORLD02_AREA087_13_H

/* The world02/area087/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "overlays/area/shared/world_cloud.h"

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey g_AreaRhapalaWorldMapKeys[10];
extern u8          D_801F4DD4[2626];
extern u8          D_801F4DD5[];
extern Callback    g_AreaRhapalaCellTypeStepHandlers[];
/* D_801F5748 */
extern Callback    g_AreaModeHandlers[];
/* D_801F5760 */
extern Callback    g_AreaSubStepHandlers[];
extern u8          D_801F5770[];
#define AREA_HUD_SPRITE_CELLS D_801F5770
extern Callback g_AreaRhapalaFlockModeHandlers[];
/* The signed spawn focus offsets, one (x, y) pair per spawn row. */
/* D_801F57EC */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F57FC */

/* func_801F35EC */
void Area_Update(void);
/* func_801F3B34 */

/* The value of area update step in the shared Area_Update body. */

extern WorldMapMarker D_801F57C8[6];
#define AREA_HUD_MASK_TABLE D_801F57C8

extern u16 D_801F55D8[9][16];
extern u8  D_801F5718[28];
extern u8  D_801F5719[]; /* the record-selector byte at +1 */
extern u8  D_801F5728[]; /* the "Manillo" text at +0x10 */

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

extern void* g_AreaRhapalaScripts[];

/* D_801F5804 */
extern Callback g_AreaRhapalaCellActorModeHandlers[2];

#endif
