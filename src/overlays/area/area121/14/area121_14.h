#ifndef OVERLAY_WORLD03_AREA121_14_H
#define OVERLAY_WORLD03_AREA121_14_H

/* The world03/area121/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA121_ENTRY_KEY_COUNT       4
#define AREA121_CELL_ACTOR_COUNT      1
#define AREA121_EXIT_BYTES            108
#define AREA121_SETUP_STREAM_BYTES    180
#define AREA121_SCRIPT0_BYTES         4
#define AREA121_SCRIPT1_BYTES         16
#define AREA121_SCRIPT2_BYTES         24
#define AREA121_SCRIPT3_BYTES         20
#define AREA121_SCRIPT4_BYTES         20
#define AREA121_SCRIPT5_BYTES         4
#define AREA121_SCRIPT6_BYTES         72
#define AREA121_SCRIPT_COUNT          7
#define AREA121_SCRIPT14_SHORT_BYTES  4
#define AREA121_SCRIPT14_MEDIUM_BYTES 8
#define AREA121_SCRIPT14_LONG_BYTES   12
#define AREA121_SCRIPT14_COUNT        10
#define AREA121_CAMERA_SCRIPT_BYTES   12
#define AREA121_CAMERA_SCRIPT_COUNT   2
#define AREA121_DEF_ROW_COUNT         2
#define AREA121_AREA_SCRIPT_COUNT     3
#define AREA121_STEP_CALLBACK_COUNT   1
#define AREA121_CAMERA_STEP_COUNT     2
#define AREA121_REQUEST_AREA_COUNT    4
#define AREA121_CELL_TYPE_STEP_COUNT  5
#define AREA121_MODE_COUNT            2
#define AREA121_STEP_COUNT            4
#define AREA121_SUB_STEP_COUNT        4
#define AREA121_FLOCK_MODE_COUNT      3
#define AREA121_CELL_ACTOR_MODE_COUNT 2
#define AREA121_STEP_GAUGE_STEP_COUNT 2
#define AREA121_TORCH_MODE_COUNT      5
#define AREA121_SKY_HEIGHT_COUNT      3

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey   g_AreaSteelBeachMapEntryKeys[AREA121_ENTRY_KEY_COUNT];
extern WorldMapPoint g_AreaSteelBeachMapCellActors[AREA121_CELL_ACTOR_COUNT];
extern PORT(const) Callback g_AreaSteelBeachMapCameraStepHandlers[AREA121_CAMERA_STEP_COUNT];
/* The area ids the message step looks the current area up in. */
extern u16 g_AreaSteelBeachMapRequestAreas[AREA121_REQUEST_AREA_COUNT];
extern PORT(const) Callback g_AreaSteelBeachMapCellTypeStepHandlers[AREA121_CELL_TYPE_STEP_COUNT];
/* D_801F67D8 */
extern PORT(const) Callback g_AreaModeHandlers[AREA121_MODE_COUNT];
/* D_801F67E0 */
extern PORT(const) Callback g_AreaStepHandlers[AREA121_STEP_COUNT];
/* D_801F67F0 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA121_SUB_STEP_COUNT];
extern u8
    g_AreaSteelBeachMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES]; /* one four-byte sprite cell per id: w, h, u0, v0 */
#define AREA_HUD_SPRITE_CELLS g_AreaSteelBeachMapHUDSpriteCells
extern WorldMapMarker g_AreaSteelBeachMapHUDMarkers[AREA_HUD_MARKER_COUNT];
#define AREA_HUD_MASK_TABLE g_AreaSteelBeachMapHUDMarkers

/* The two 2-byte cells of the torch gauge bar texture. */
extern TorchGaugeCells g_AreaTorchGaugeCells;
extern PORT(const) Callback g_AreaSteelBeachMapFlockModeHandlers[AREA121_FLOCK_MODE_COUNT];
extern PORT(const) Callback g_AreaSteelBeachMapCellActorModeHandlers[AREA121_CELL_ACTOR_MODE_COUNT];
/* D_801F689C */
extern PORT(const) Callback g_AreaStepGaugeStepHandlers[AREA121_STEP_GAUGE_STEP_COUNT];

/* sig-kept: the retail walk step tests the result unextended; the engine's s8 return adds an sll/sra. */
/* func_801A79A4 */
s32 Area_TestStepHooks(s32 handler_x, s32 handler_y);

/* func_801F35D0 */
void Area_Update(void);

#define AREA_TURN_SYNC Area_FollowLeaderDraw

/* func_801F60F4 */
void Area_DrawRisingGroundQuad(void);

extern PORT(const) Callback g_AreaSteelBeachMapTorchModeHandlers[AREA121_TORCH_MODE_COUNT];
extern u8 g_AreaSteelBeachMapSkyHeights[AREA121_SKY_HEIGHT_COUNT];

void Area_EndTurn(void);
void Area_SceneInitActor(void);
void Area_SpawnSpinEffect(void);
void Area_SteelBeachCameraApproach(void);
void Area_SteelBeachSpawnEffectBA(void);
void Area_SteelBeachUpdateCamera(void);
void Area_UpdateTurn(void);
void Area_WidenActor(void);
void Area_RequestRestartOnEntryChange(void);
void Area_NarrowActorOrClear(void);
void Area_UpdateHUD(void);
void Area_SlideScreenLeft(void);
void Area_SlideScreenX(void);
void Area_SlideHUDBannerLeft(void);
void Area_SetScreenBottom(void);
void Area_RaiseHUDBanner(void);
void Area_CountHUDBannerHold(void);
void Area_StepHUDBannerDown(void);
void Area_ActorSpawnFlock(void);
void Area_ActorStartFlying(void);
void Area_StepStreamSetDrawMode(void);
void Area_SteelBeachWalkLeaderByPad(s32 input);
void UI_MessageClearOnCancel(void);
/* func_801F2C80 */
void Area_SteelBeachCameraStart(void);
/* func_801F2D30 */
void Area_SteelBeachTriggerScenarioStep4(void);
/* func_801F2E1C */
void Area_SteelBeachShowRequestMessage(void);
/* func_801F2F04 */
void Area_RunCellTypeStep(void);
/* func_801F3104 */
void Area_SelectWorldMapKeyScript(void);
/* func_801F4624 */
void Area_StartCellActor(void);
/* func_801F477C */
void Area_UpdateCloudPair(void);
/* func_801F5324 */
void Area_SteelBeachStepLeaderMove(void);
/* func_801F6068 */
void Area_WaitAndDrawRisingQuad(void);
/* func_801F6390 */
void Area_SteelBeachDrawSkyGradient(void);

#endif
