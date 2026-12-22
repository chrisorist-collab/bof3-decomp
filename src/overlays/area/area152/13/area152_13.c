#include "area152_13.h"

/* area152: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C38 */
MATCH void Area_Init(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, 117U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 118U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 139U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 140U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 141U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 142U);
}

/* func_801F2CA8 */
MATCH void Area_WorldMapShowMessage(void){
    WORLD_MAP_SHOW_MESSAGE(g_AreaDragnierWorldMapMessages, WORLD_MAP_MESSAGE_ROWS)}

/* func_801F2DB0 */
MATCH void Area_WorldMapUpdateCellType(void) {
    s32 x;
    s32 y;
    s32 scaled;
    u8* scratch;

    scaled = g_Game.members[0].vars[0] * g_Game.members[0].arg.count;
    x      = FIX_INT(g_Game.members[0].pos.x.fixed + scaled);
    y      = FIX_INT(g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count);

    scratch                 = SELF(u8);
    *(s32*)(scratch + 0x0C) = x;
    *(s32*)(scratch + 0x10) = y;

    /* The step stores re-read the work cell: the compiler must assume a call
     * may have changed it. */
    if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA1) {
        SELF(Actor)->param.value = 1;
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA0) {
        SELF(Actor)->param.value = 2;
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xAE) {
        SELF(Actor)->param.value = 3;
    } else if (g_Game.walk_flags & AREA_WALK_TRANSITION) {
        SELF(Actor)->param.value = 4;
    } else {
        SELF(Actor)->param.value = 0;
    }

    g_AreaDragnierWorldMapCellTypeStepHandlers[SELF(Actor)->header.mode]();
}

/* area152: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_WorldMapStartScene.inc.c"

/* The screen slide, zoom and HUD banner routines shared by the area overlays. */

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F2FB0 */
MATCH void Area_WorldMapSelectKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaDragnierWorldMapEntryKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F32E0 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_RunSubStep()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* func_801F338C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F3550 */
MATCH void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapSubStepHandlers, SELF(Actor)->vars[0]);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The flock of birds and the world map clouds shared by the area overlays. */

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* func_801F4038 */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F448C */
MATCH static void Area_RunMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapCellActorModeHandlers, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F44D0 */
MATCH void Area_WorldMapStartCellActor(void) {
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
