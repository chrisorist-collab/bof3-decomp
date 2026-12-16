#ifndef OVERLAY_WORLD04_AREA152_13_H
#define OVERLAY_WORLD04_AREA152_13_H

/* The world04/area152/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
#include "overlays/area/shared/WorldMapMessage.h"
#include "overlays/area/shared/world_cloud.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x2E
#define ACTOR_SCREEN_X_STEP      0x10
#define ACTOR_SCREEN_X_THRESHOLD 0x10

/* The scratchpad cell holding this mode's work pointer. */

/* The selection byte that arms the area request. */
/* The area state byte and the frame flags it is tested against. */
/* The staged cue rows' fields: the allocation flags, type, layer, step and
 * distance halfword, indexed by the row stride the spawn pass allocates. */
/* The payload's data after the last function; the per-state handler tables
 * start at 0x130. */
/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey g_AreaDragnierWorldMapEntryKeys[3];
extern u8          D_801F4C48[];
#define AREA_HUD_SPRITE_CELLS  (D_801F4C48 + 0x14C)

#define WORLD_MAP_MESSAGE_ROWS 3
/* The message rows inside the payload data. */
extern WorldMapMessageRow g_AreaDragnierWorldMapMessages[WORLD_MAP_MESSAGE_ROWS];
extern Callback           D_801F4D6C[];
extern Callback           D_801F4D74[];
extern Callback           D_801F4D84[];
/* D_801F4E10 */
/* D_801F4E20 */

/* The value of area update step in the shared Area_Update body. */

extern WorldMapMarker D_801F4DEC[6];
extern Callback       g_AreaDragnierWorldMapFlockModeHandlers[];
extern Callback       g_AreaDragnierWorldMapCellActorModeHandlers[];
#define AREA_HUD_MASK_TABLE D_801F4DEC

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

extern void* g_AreaDragnierWorldMapScripts[];

#endif
