#ifndef OVERLAY_WORLD03_AREA151_13_H
#define OVERLAY_WORLD03_AREA151_13_H

/* The world03/area151/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "overlays/area/shared/world_cloud.h"

enum {
    AREA151_ENTRY_KEY_COUNT        = 7,
    AREA151_MAP_POINT_COUNT        = 1,
    AREA151_EXIT_BYTES             = 108,
    AREA151_SETUP_STREAM_BYTES     = 108,
    AREA151_SCRIPT_STREAM_BYTES    = 4,
    AREA151_SCRIPT_COUNT           = 1,
    AREA151_DEF_QUAD_BYTES         = 1280,
    AREA151_DEF_ROW_COUNT          = 1,
    AREA151_AREA_STEP_COUNT        = 1,
    AREA151_SPOT_ROW_COUNT         = 7,
    AREA151_SPOT_COL_COUNT         = 16,
    AREA151_MANILLO_NAME_BYTES     = 12,
    AREA151_CELL_TYPE_STEP_COUNT   = 5,
    AREA151_MODE_HANDLER_COUNT     = 2,
    AREA151_STEP_HANDLER_COUNT     = 4,
    AREA151_SUB_STEP_HANDLER_COUNT = 4,
    AREA151_FLOCK_MODE_COUNT       = 3,
    AREA151_CELL_ACTOR_MODE_COUNT  = 2,
};

#define AREA_HUD_SPRITE_CELLS g_AreaKombinatWorldMapHUDSpriteCells
#define AREA_HUD_MASK_TABLE   g_AreaKombinatWorldMapHUDMarkers

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey   g_AreaKombinatWorldMapEntryKeys[AREA151_ENTRY_KEY_COUNT];
/* D_801F4D04 (kept as D_801F4D04 for HOOK_WORLD_MAP_REF in game/00/data.c) */
extern WorldMapPoint D_801F4D04[AREA151_MAP_POINT_COUNT];

/* Seed rows matched against g_GameEntryAreaId; column 0 is the seed, the
 * g_ScenarioState.scenario_id column is the message id. */
extern u16                g_AreaKombinatWorldMapSpots[AREA151_SPOT_ROW_COUNT][AREA151_SPOT_COL_COUNT];
/* D_801F5418 */
extern FishingLocationRow g_AreaKombinatWorldMapTargetFishIds;
extern u8                 g_AreaKombinatWorldMapManilloName[AREA151_MANILLO_NAME_BYTES];
/* The request selector and the area request slot. */
extern Callback           g_AreaKombinatWorldMapCellTypeStepHandlers[AREA151_CELL_TYPE_STEP_COUNT];
/* The state handler tables the dispatchers index. */
/* D_801F5440 */
extern Callback           g_AreaModeHandlers[AREA151_MODE_HANDLER_COUNT];
/* D_801F5458 */
extern Callback           g_AreaSubStepHandlers[AREA151_SUB_STEP_HANDLER_COUNT];
/* D_801F5468 */
extern u8                 g_AreaKombinatWorldMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES];
/* D_801F54C0 */
extern WorldMapMarker     g_AreaKombinatWorldMapHUDMarkers[AREA_HUD_MARKER_COUNT];
extern Callback           g_AreaKombinatWorldMapFlockModeHandlers[AREA151_FLOCK_MODE_COUNT];
/* D_801F54E4 */
/* D_801F54F4 */
extern Callback           g_AreaKombinatWorldMapCellActorModeHandlers[AREA151_CELL_ACTOR_MODE_COUNT];

/* The work-mode steps the request wrapper runs. */

/* The origin pan step the handler enters. */
/* func_801F3528 */
void Area_Update(void);
/* The origin pan step the handler enters. */
/* func_801F3A70 */
/* The value of area update step in the shared Area_Update body. */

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

extern Callback g_AreaStepHandlers[AREA151_STEP_HANDLER_COUNT];

#endif
