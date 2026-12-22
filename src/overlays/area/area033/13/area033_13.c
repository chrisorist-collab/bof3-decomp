#include "area033_13.h"

/* area033: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C38 */
MATCH void Area_ClearBridgeCellCodes(void) {
    Area_CellSetRect2x2Row(58, 28, 29, 0, 0);
    Area_CellSetRect2x2Row(58, 31, 32, 0, 0);
}

/* func_801F2CD0 */
MATCH void Area_ClearCellCodes(void) {
    Area_CellSetCode(17, 21, 0);
    Area_CellSetCode(17, 22, 0);
    Area_CellSetCode(18, 22, 0);
}

/* func_801F2D18 */
MATCH void Area_WorldMapShowMessage(void){
    WORLD_MAP_SHOW_MESSAGE(g_AreaYraalBeforeNueWorldMapMessages, WORLD_MAP_MESSAGE_ROWS)}
#include "overlays/area/shared/Area_StepWorldMapCell.inc.c"

/* func_801F2E20 */
MATCH void Area_StepWorldMapCell(void) {
    AREA_STEP_WORLDMAP_CELL(g_AreaYraalBeforeNueCellStepHandlers);
}

/* area033: code that recurs in other area overlays. */

/* Each access reloads the work cell through g_Self. */
/* func_801F2F94 */
MATCH void Area_SceneInitActor(void) {
    Area_SetupSceneSpriteActor(0xF);
}

/* The screen slide, zoom and HUD banner routines shared by the area overlays. */

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F3020 */
MATCH void Area_SelectWorldMapKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaYraalBeforeNueWorldMapKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F3350 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* func_801F33FC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F35C0 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_HUDBannerSteps.inc.c"

/* func_801F3684 */
MATCH void Area_HUDBoxSlideIn(void) {
    AREA_RAISE_HUD_BANNER_BODY(Area_WorldMapDrawHUD);
}

/* func_801F375C */
MATCH void Area_HUDBoxHold(void) {
    AREA_COUNT_HUD_BANNER_HOLD_BODY(Area_WorldMapDrawHUD);
}

/* func_801F385C */
MATCH void Area_HUDBoxSlideOut(void) {
    AREA_STEP_HUD_BANNER_DOWN_BODY(Area_WorldMapDrawHUD);
}

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The flock of birds and the world map clouds shared by the area overlays. */

/* func_801F3FF8 */
MATCH void Area_WorldMapDrawHUD(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | 0x2 | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                            AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    Area_DrawHUDSprite(x, y, 4);
    Area_DrawHUDSprite((s16)(x + 0x80), y, 5);
    UI_TextDraw(x + 4, y + 4, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, (u8*)AREA_MESSAGE_TABLE + g_TextArenaOffset4);
}

/* func_801F40AC */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F4500 */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4544 */
MATCH void Area_StartCellActor(void) {
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints)
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
