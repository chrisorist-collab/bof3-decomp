#ifndef OVERLAY_WORLD03_AREA121_14_H
#define OVERLAY_WORLD03_AREA121_14_H

/* The world03/area121/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey g_AreaSteelBeachMapEntryKeys[4];
extern u8          g_AreaSteelBeachMapCellActors[];
extern u8          D_801F64E9[]; /* the y byte of each g_AreaSteelBeachMapCellActors row */
extern Callback    g_AreaSteelBeachMapCameraStepHandlers[];
/* The area ids the message step looks the current area up in. */
extern u16         g_AreaSteelBeachMapRequestAreas[4];
extern Callback    g_AreaSteelBeachMapCellTypeStepHandlers[];
/* D_801F67D8 */
extern Callback    g_AreaModeHandlers[];
/* D_801F67E0 */
extern Callback    g_AreaStepHandlers[];
/* D_801F67F0 */
extern Callback    g_AreaSubStepHandlers[];
extern u8          g_AreaSteelBeachMapHUDSpriteCells[]; /* one four-byte sprite cell per id: w, h, u0, v0 */
#define AREA_HUD_SPRITE_CELLS g_AreaSteelBeachMapHUDSpriteCells
extern WorldMapMarker g_AreaSteelBeachMapHUDMarkers[6];
#define AREA_HUD_MASK_TABLE g_AreaSteelBeachMapHUDMarkers

/* The two 2-byte cells of the torch gauge bar texture. */
extern TorchGaugeCells g_AreaTorchGaugeCells;
extern Callback        g_AreaSteelBeachMapFlockModeHandlers[];
extern Callback        g_AreaSteelBeachMapCellActorModeHandlers[];
/* D_801F689C */
extern Callback        g_AreaStepGaugeStepHandlers[];

/* sig-kept: the retail walk step tests the result unextended; the engine's s8 return adds an sll/sra. */
/* func_801A79A4 */
s32 Area_TestStepHooks(s32 handler_x, s32 handler_y);

/* func_801F35D0 */
void Area_Update(void);

#define AREA_TURN_SYNC Area_FollowLeaderDraw

/* func_801F60F4 */
void Area_DrawRisingGroundQuad(void);

extern Callback g_AreaSteelBeachMapTorchModeHandlers[];
extern u8       g_AreaSteelBeachMapSkyHeights[];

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
