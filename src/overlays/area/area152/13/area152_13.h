#ifndef OVERLAY_WORLD04_AREA152_13_H
#define OVERLAY_WORLD04_AREA152_13_H

/* The world04/area152/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
#include "overlays/area/shared/WorldMapMessage.h"
#include "overlays/area/shared/world_cloud.h"

#define AREA152_DRAGNIER_WORLD_MAP_SCRIPTS_COUNT 1

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET                       0x2E
#define ACTOR_SCREEN_X_STEP                      0x10
#define ACTOR_SCREEN_X_THRESHOLD                 0x10

/* The scratchpad cell holding this mode's work pointer. */

/* The selection byte that arms the area request. */
/* The area state byte and the frame flags it is tested against. */
/* The staged cue rows' fields: the allocation flags, type, layer, step and
 * distance halfword, indexed by the row stride the spawn pass allocates. */
/* The payload's data after the last function; the per-state handler tables
 * start at 0x130. */
#define AREA152_ENTRY_KEY_COUNT                  3
#define AREA152_MAP_POINT_COUNT                  1
#define WORLD_MAP_MESSAGE_ROWS                   3
#define AREA152_CELL_TYPE_STEP_COUNT             5
#define AREA152_MODE_HANDLER_COUNT               2
#define AREA152_STEP_HANDLER_COUNT               4
#define AREA152_SUB_STEP_COUNT                   4
#define AREA152_FLOCK_MODE_COUNT                 3
#define AREA152_CELL_ACTOR_MODE_COUNT            2

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey        g_AreaDragnierWorldMapEntryKeys[AREA152_ENTRY_KEY_COUNT];
extern WorldMapPoint      g_AreaMapPoints[AREA152_MAP_POINT_COUNT];
/* The message rows inside the payload data. */
extern WorldMapMessageRow g_AreaDragnierWorldMapMessages[WORLD_MAP_MESSAGE_ROWS];
extern PORT(const) Callback g_AreaDragnierWorldMapCellTypeStepHandlers[AREA152_CELL_TYPE_STEP_COUNT];
extern PORT(const) Callback g_AreaDragnierWorldMapModeHandlers[AREA152_MODE_HANDLER_COUNT];
extern PORT(const) Callback g_AreaDragnierWorldMapStepHandlers[AREA152_STEP_HANDLER_COUNT];
extern PORT(const) Callback g_AreaDragnierWorldMapSubStepHandlers[AREA152_SUB_STEP_COUNT];
extern u8 g_AreaDragnierWorldMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES];
#define AREA_HUD_SPRITE_CELLS g_AreaDragnierWorldMapHUDSpriteCells
extern WorldMapMarker g_AreaDragnierWorldMapHUDMarkers[AREA_HUD_MARKER_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaDragnierWorldMapHUDMarkers
extern PORT(const) Callback g_AreaDragnierWorldMapFlockModeHandlers[AREA152_FLOCK_MODE_COUNT];
extern PORT(const) Callback g_AreaDragnierWorldMapCellActorModeHandlers[AREA152_CELL_ACTOR_MODE_COUNT];

void UI_MessageClearOnCancel(void);
void Area_Init(void);
void Area_WorldMapStartScene(void);
/* func_801F2FB0 */
void Area_WorldMapSelectKeyScript(void);
void Area_WidenActor(void);
void Area_RequestRestartOnEntryChange(void);
void Area_UpdateHUD(void);
void Area_SlideScreenLeft(void);
void Area_SlideScreenX(void);
void Area_Update(void);
void Area_SlideHUDBannerLeft(void);
void Area_SetScreenBottom(void);
void Area_RaiseHUDBanner(void);
void Area_CountHUDBannerHold(void);
void Area_StepHUDBannerDown(void);
void Area_ActorSpawnFlock(void);
void Area_ActorStartFlying(void);
/* func_801F44D0 */
void Area_WorldMapStartCellActor(void);
void Area_StepStreamSetDrawMode(void);

extern void* g_AreaDragnierWorldMapScripts[AREA152_DRAGNIER_WORLD_MAP_SCRIPTS_COUNT];

void Area_RunSubStep(void);

#endif
