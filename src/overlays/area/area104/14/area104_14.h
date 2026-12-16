#ifndef OVERLAY_WORLD02_AREA104_14_H
#define OVERLAY_WORLD02_AREA104_14_H

/* The world02/area104/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "platform/platform.h"

#define AREA104_TIDAL_CAVES_TIMER_FORMAT_BYTES           12
#define AREA104_TIDAL_CAVES_WORLD_MAP_KEYS_COUNT         1
#define AREA104_TIDAL_CAVES_SCREEN_MODE_HANDLERS_COUNT   5
#define AREA104_MODE_HANDLERS_COUNT                      2
#define AREA104_SUB_STEP_HANDLERS_COUNT                  4
#define AREA104_TIDAL_CAVES_HUD_SPRITE_CELLS_BYTES       88
#define AREA104_TIDAL_CAVES_WALK_STEP_HANDLERS_COUNT     2
#define AREA104_TIDAL_CAVES_TORCH_MODE_HANDLERS_COUNT    5
#define AREA104_TIDAL_CAVES_MINIMAP_FRAME_TRIANGLES_ROWS 4
#define AREA104_TIDAL_CAVES_MINIMAP_FRAME_TRIANGLES_COLS 6
#define AREA104_TIDAL_CAVES_HUD_MARKERS_COUNT            6

/* The arrow cell of each torch gauge state. */
extern TorchGaugeCells g_AreaTorchGaugeCells;
extern u8              g_AreaTidalCavesTimerFormat[AREA104_TIDAL_CAVES_TIMER_FORMAT_BYTES];
/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey     g_AreaTidalCavesWorldMapKeys[AREA104_TIDAL_CAVES_WORLD_MAP_KEYS_COUNT];
extern PORT(const) Callback g_AreaTidalCavesScreenModeHandlers[AREA104_TIDAL_CAVES_SCREEN_MODE_HANDLERS_COUNT];
/* D_801F6A78 */
extern PORT(const) Callback g_AreaModeHandlers[AREA104_MODE_HANDLERS_COUNT];
/* D_801F6A80 */
extern PORT(const) Callback g_AreaStepHandlers[AREA_WORLD_STEP_HANDLER_COUNT];
/* D_801F6A90 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA104_SUB_STEP_HANDLERS_COUNT];

/* The map arrow sprite's width, height, u and v per sprite id. */
extern u8 g_AreaTidalCavesHUDSpriteCells[AREA104_TIDAL_CAVES_HUD_SPRITE_CELLS_BYTES];
#define AREA_HUD_SPRITE_CELLS g_AreaTidalCavesHUDSpriteCells
/* The word the torch flame's palette swap writes each eighth frame. */
/* D_800396C6 declared in area/area.h. */
extern PORT(const) Callback g_AreaTidalCavesWalkStepHandlers[AREA104_TIDAL_CAVES_WALK_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaTidalCavesTorchModeHandlers[AREA104_TIDAL_CAVES_TORCH_MODE_HANDLERS_COUNT];

/* The three x then three y corners of each of the four triangles the torch flame draws. */
extern u16 g_AreaTidalCavesMinimapFrameTriangles[AREA104_TIDAL_CAVES_MINIMAP_FRAME_TRIANGLES_ROWS]
                                                [AREA104_TIDAL_CAVES_MINIMAP_FRAME_TRIANGLES_COLS];

/* func_801F367C */
void Area_Update(void);
/* func_801F3BC4 */

#define AREA_TURN_SYNC       Area_FollowLeaderDraw
#define AREA_MESSAGE_REQUEST 4 /* the message UI_MessageRunArea starts */

/* The value of area update step in the shared Area_Update body. */

extern WorldMapMarker g_AreaTidalCavesHUDMarkers[AREA104_TIDAL_CAVES_HUD_MARKERS_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaTidalCavesHUDMarkers

/* sig-kept: the retail walk step tests the result unextended; the engine's s8 return adds an sll/sra. */
/* func_801A79A4 */
s32 Area_TestStepHooks(s32 handler_x, s32 handler_y);

/* The area CLUT: the first 32 entries of the palette mirror at GAME_PALETTE_MIRROR. */
/* D_800396C0 declared in area/area.h. */

/* The transfer queue's row and window tables (GFX_UpdateTransferQueue). */
/* The area overlay code base (AreaHandlerRecord.code_base). */
#define AREA_CODE_BASE PSX_ARENA_AREA_CODE

void Area_EndTurn(void);
void Area_SceneInitActor(void);
void Area_SpawnSpinEffect(void);
void Area_TidalCavesInit(void);
void Area_UpdateTurn(void);
void Area_WidenActor(void);
void Area_RequestRestartOnEntryChange(void);
void Area_UpdateHUD(void);
void Area_SlideScreenLeft(void);
void Area_SlideScreenX(void);
void Area_SlideHUDBannerLeft(void);
void Area_SetScreenBottom(void);
void Area_RaiseHUDBanner(void);
void Area_CountHUDBannerHold(void);
void Area_StepHUDBannerDown(void);
void Area_TidalCavesWalkLeaderByPad(s32 input);
/* func_801F31B0 */
void Area_SelectWorldMapKeyScript(void);
/* func_801F4DE0 */
void Area_TidalCavesStepLeaderMove(void);
/* func_801F5B24 */
void Area_WaitAndDrawRisingQuad(void);

/* func_801F5BB0 */
void Area_DrawRisingGroundQuad(void);

/* func_801F656C */
void Area_BuildMinimap(void);

#endif
