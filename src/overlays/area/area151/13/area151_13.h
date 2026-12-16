#ifndef OVERLAY_WORLD03_AREA151_13_H
#define OVERLAY_WORLD03_AREA151_13_H

/* The world03/area151/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "overlays/area/shared/world_cloud.h"

#define D_801F4D05            (D_801F4D04 + 1u)
#define D_801F5468            (D_801F4D04 + 0x764u)
#define AREA_HUD_SPRITE_CELLS D_801F5468

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The world-area state byte tested by the work handlers. */
/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey g_AreaKombinatWorldMapEntryKeys[7];
extern u8          D_801F4D04[];

/* Seed rows matched against g_GameEntryAreaId; column 0 is the seed, the
 * g_ScenarioState.scenario_id column is the message id. */
extern u16      g_AreaKombinatWorldMapSpots[7][16];
/* The fish ids the pond keeper shows, ended by GAME_NONE, and the "Manillo"
 * item text at +0x7. */
extern u8       D_801F5419[];
extern u8       g_AreaKombinatWorldMapManilloName[];
/* The request selector and the area request slot. */
extern Callback g_AreaKombinatWorldMapCellTypeStepHandlers[];
/* The state handler tables the dispatchers index. */
/* D_801F5440 */
extern Callback g_AreaModeHandlers[];
/* D_801F5458 */
extern Callback g_AreaSubStepHandlers[];
extern Callback g_AreaKombinatWorldMapFlockModeHandlers[];
/* D_801F54E4 */
/* D_801F54F4 */
extern Callback g_AreaKombinatWorldMapCellActorModeHandlers[];

/* The work-mode steps the request wrapper runs. */

/* The origin pan step the handler enters. */
/* func_801F3528 */
void Area_Update(void);
/* The origin pan step the handler enters. */
/* func_801F3A70 */
/* The value of area update step in the shared Area_Update body. */

extern WorldMapMarker D_801F54C0[6];
#define AREA_HUD_MASK_TABLE D_801F54C0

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
void Area_WorldMapStartScene(void);
/* func_801F305C */
void Area_WorldMapSelectKeyScript(void);
void Area_ActorSpawnFlock(void);
void Area_ActorStartFlying(void);

void UI_MessageClearOnCancel(void);
/* func_801F457C */
void Area_WorldMapStartCellActor(void);
void Area_StepStreamSetDrawMode(void);

#endif
