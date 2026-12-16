/* area088: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area088_13.h"

#define AREA088_MODE_HANDLERS_COUNT       9
#define AREA088_URKAN_TAPA_MAP_KEYS_COUNT 7

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2C48 */
MATCH static void Area_TrailStart(void) {
    s32 i;

    i                        = 0;
    SELF(Actor)->pos.x.fixed = TO_COORD(1);
    SELF(Actor)->pos.y.fixed = TO_COORD(37);
    SELF(Actor)->pos.z.fixed = 0x03800000;
    FAKE_ORDER_FENCE(); /* FAKE: keeps the D_800E4B3E store below the work stores */
    D_800E4B3E = 0x60;
    do {
        Area_TrailUpdate(AREA_TRAIL);
        i += 1;
    } while ((i & BYTE_MASK) < 0x20U);
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* func_801F2CE4 */
MATCH static void Area_TrailRise(void) {
    u8  tick;
    s32 x;

    tick               = SELF(Actor)->timer;
    SELF(Actor)->timer = tick + 1;
    if (tick == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
    }
    Area_TrailUpdate(AREA_TRAIL);
    Area_TrailDraw(AREA_TRAIL);
    x                        = SELF(Actor)->pos.x.fixed + TO_COORD(1);
    SELF(Actor)->pos.x.fixed = x;
    if (x == TO_COORD(23)) {
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2D80 */
MATCH static void Area_TrailHold(void) {
    u8 remaining;

    Area_TrailUpdate(AREA_TRAIL);
    Area_TrailDraw(AREA_TRAIL);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E04 */
MATCH static void Area_TrailFade(void) {
    Area_TrailUpdate(AREA_TRAIL);
    Area_TrailDraw(AREA_TRAIL);
    D_800E4B3E -= 6;
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2E88 */
MATCH static void Area_AdvanceMode(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2EA8 */
MATCH static void Area_AdvanceMode5(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2EC8 */
MATCH static void Area_AdvanceMode6(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2EE8 */
MATCH static void Area_AdvanceMode7(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2F08 */
MATCH static void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F3600 */
/* Shared code, placed here for link order. */
#include "shared/Trail_Run.inc.c"

/* func_801F3600 */
#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

#include "overlays/area/shared/Area_ShowWorldMapSpot.inc.c"

/* func_801F3798 */
MATCH void Fishing_ShowLocation(void) {
    AREA_SHOW_WORLDMAP_SPOT_RECORDS(g_UrkanTapaMapRegionMessages, AREA088_REGION_ROW_COUNT, g_AreaMapPoints,
                                    g_UrkanTapaMapFishingSpots, AREA088_FISHING_SPOT_COUNT, 12,
                                    g_UrkanTapaMapManilloName);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunCellTypeStep.inc.c"

/* func_801F3A50 */
MATCH void Area_RunCellTypeStep(void) {
    AREA_RUN_CELL_TYPE_STEP(g_UrkanTapaMapCellStepHandlers);
}

/* func_801F3BC4 */
MATCH void Area_WorldMapMarkerInit(void) {
    SELF(Actor)->active_flags = 0x80;
    Area_SceneSelectRecord(0x157);
    SELF(Actor)->draw_layer = 5;
    SELF(Actor)->mirror     = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->header.mode = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F3C50 */
MATCH void Area_WorldMapSelectKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_UrkanTapaMapKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3F80 */
MATCH static void Area_RunScreenMode(void) {
    SYS_DISPATCH_BYTE(g_UrkanTapaMapScreenModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F402C */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F41F0 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* D_801F58DC */
Callback g_AreaModeHandlers[AREA088_MODE_HANDLERS_COUNT] = {
    Area_TrailStart,   Area_TrailRise,    Area_TrailHold,    Area_TrailFade,  Area_AdvanceMode,
    Area_AdvanceMode5, Area_AdvanceMode6, Area_AdvanceMode7, Area_ClearActor,
};

/* The world-map entry keys: g_GameEntryAreaId and the script mode it selects. */
/* D_801F5900 */
WorldMapKey g_UrkanTapaMapKeys[AREA088_URKAN_TAPA_MAP_KEYS_COUNT] = {
    {0x0067, 0x04, 0x00},
    {0x004A, 0x05, 0x00},
    {0x0052, 0x0A, 0x00},
    {0x003A, 0x08, 0x00},
    {0x0080, 0x07, 0x00},
    {0x004B, 0x09, 0x00},
    {0x0072, 0x02, 0x00}
};
