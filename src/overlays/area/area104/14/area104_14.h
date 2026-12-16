#ifndef OVERLAY_WORLD02_AREA104_14_H
#define OVERLAY_WORLD02_AREA104_14_H

/* The world02/area104/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "platform/platform.h"

/* The arrow cell of each torch gauge state. */
extern TorchGaugeCells g_AreaTorchGaugeCells;
extern u8              g_AreaTidalCavesTimerFormat[];
/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey     g_AreaTidalCavesWorldMapKeys[1];
extern u8              D_801F6984[];
extern Callback        g_AreaTidalCavesScreenModeHandlers[];
/* D_801F6A78 */
extern Callback        g_AreaModeHandlers[];
/* D_801F6A80 */
extern Callback        g_AreaStepHandlers[];
/* D_801F6A90 */
extern Callback        g_AreaSubStepHandlers[];

/* The map arrow sprite's width, height, u and v per sprite id. */
extern u8 g_AreaTidalCavesHUDSpriteCells[];
#define AREA_HUD_SPRITE_CELLS g_AreaTidalCavesHUDSpriteCells
/* The word the torch flame's palette swap writes each eighth frame. */
/* D_800396C6 declared in area/area.h. */
extern Callback g_AreaTidalCavesWalkStepHandlers[];
extern Callback g_AreaTidalCavesTorchModeHandlers[];

/* The three x then three y corners of each of the four triangles the torch flame draws. */
extern u16 g_AreaTidalCavesMinimapFrameTriangles[][6];

/* func_801F367C */
void Area_Update(void);
/* func_801F3BC4 */

#define AREA_TURN_SYNC       Area_FollowLeaderDraw
#define AREA_MESSAGE_REQUEST 4 /* the message UI_MessageRunArea starts */

/* The value of area update step in the shared Area_Update body. */

extern WorldMapMarker g_AreaTidalCavesHUDMarkers[6];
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
