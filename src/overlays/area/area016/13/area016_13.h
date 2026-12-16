#ifndef OVERLAY_WORLD00_AREA016_13_H
#define OVERLAY_WORLD00_AREA016_13_H

/* The area016 world overlay's local declarations: its work record, spawn and
 * marker tables, and the handlers its units share. Only this image includes
 * the file. */

#include "overlays/area/worlds/world00.h"

#define AREA016_YRAAL_WORLD_MAP_KEYS_COUNT    9
#define AREA016_MAP_POINTS_COUNT              3
#define AREA016_REGION_MESSAGES_ROWS          9
#define AREA016_REGION_MESSAGES_COLS          16
#define AREA016_FISHING_SPOTS_BYTES           16
#define AREA016_MANILLO_NAME_BYTES            12
#define AREA016_CELL_CODE_STEP_HANDLERS_COUNT 5
#define AREA016_SCREEN_MODE_HANDLERS_COUNT    2
#define AREA016_SUB_STEP_HANDLERS_COUNT       4
#define AREA016_HUD_SPRITE_CELLS_BYTES        88
#define AREA016_HUD_MARKERS_COUNT             6
#define AREA016_MODE_2_MODE_HANDLERS_COUNT    2

#define AREA_SCENE_RECORD                     0xF

/* Signed spawn offsets (Area_ActorStartFlying) as u16 words: 0x2000 and -0x2000. */
#define SPAWN_OFFSET_FORWARD                  0x2000u
#define SPAWN_OFFSET_BACK                     0xE000u

/* The overlay's data block at 0x801F4DA0..0x801F51E0 is one variable per
 * table, in retail address order, in D_801F4DA0_Data.c. */

/* Data, in address order. */
/* The steppers that must reload the cell after every store select the
 * volatile declaration. */
extern WorldMapKey   g_AreaYraalWorldMapKeys[AREA016_YRAAL_WORLD_MAP_KEYS_COUNT];
/* D_801F4DA0 */
extern WorldMapPoint g_AreaMapPoints[AREA016_MAP_POINTS_COUNT];
/* Key rows: column 0 is matched against g_GameEntryAreaId; column g_ScenarioState is
 * the value Fishing_ShowLocation passes on. */
/* D_801F4FC4 */
extern u16           g_AreaRegionMessages[AREA016_REGION_MESSAGES_ROWS][AREA016_REGION_MESSAGES_COLS];
/* D_801F50E4 */
extern u8            g_AreaFishingSpots[AREA016_FISHING_SPOTS_BYTES];
/* D_801F50E5 */
#define AREA016_FISHING_SPOT_FISH_BYTES (AREA016_FISHING_SPOTS_BYTES - 1)
extern u8 g_AreaFishingSpotFish[AREA016_FISHING_SPOT_FISH_BYTES]; /* the record-selector byte at +1 */
/* D_801F50F4 */
extern u8 g_AreaManilloName[AREA016_MANILLO_NAME_BYTES]; /* the "Manillo" text at +0x10 */
/* D_801F5100 */
extern PORT(const) Callback g_AreaCellCodeStepHandlers[AREA016_CELL_CODE_STEP_HANDLERS_COUNT];
/* D_801F5114 */
extern PORT(const) Callback g_AreaScreenModeHandlers[AREA016_SCREEN_MODE_HANDLERS_COUNT];
/* D_801F512C */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA016_SUB_STEP_HANDLERS_COUNT];
/* D_801F513C */
extern u8 g_AreaHUDSpriteCells[AREA016_HUD_SPRITE_CELLS_BYTES];
#define AREA_HUD_SPRITE_CELLS g_AreaHUDSpriteCells
/* D_801F5194 */
extern WorldMapMarker g_AreaHUDMarkers[AREA016_HUD_MARKERS_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaHUDMarkers
/* D_801F51AC */
extern PORT(const) Callback g_AreaStepHandlers[AREA_WORLD_STEP_HANDLER_COUNT];
/* D_801F51B8 */
/* D_801F51C8 */
/* D_801F51D0 */
extern PORT(const) Callback g_AreaMode2ModeHandlers[AREA016_MODE_2_MODE_HANDLERS_COUNT];

void UI_MessageClearOnCancel(void);
/* func_801F30EC */
void Area_SelectWorldMapKeyScript(void);
/* func_801F32A0 */
void Area_RequestRestartOnEntryChange(void);
/* func_801F3460 */
/* func_801F350C */
void Area_SlideScreenLeft(void);
/* func_801F355C */
void Area_SlideScreenX(void);
/* func_801F35B8 */
void Area_Update(void);
/* func_801F3608 */
void Area_SlideHUDBannerLeft(void);
/* func_801F36D0 */
void Area_SetScreenBottom(void);
/* func_801F34A0 */
void Area_RunStepAndSubStep(void);
/* func_801F3750 */
void Area_RaiseHUDBanner(void);
/* func_801F3828 */
void Area_HoldHUDBanner(void);
/* func_801F3928 */
void Area_LowerHUDBanner(void);
/* func_801F3B00 */
/* func_801F40C4 */
void Area_DrawHUDValue(s16 x, s16 y);
/* func_801F41BC */
void Area_ActorSpawnFlock(void);
/* func_801F42F8 */
void Area_ActorStartFlying(void);
/* func_801F4528 */
/* func_801F4610 */
void Area_InitMapMarker(void);
void Area_StepStreamSetDrawMode(void);
/* func_801F3224 */
void Area_WidenActor(void);

/* The value of func 801f2eec table in the shared Area_StepByCellCode body. */

/* The value of area update step in the shared Area_Update body. */

#endif
