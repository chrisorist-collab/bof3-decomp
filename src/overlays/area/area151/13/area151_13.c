#include "area151_13.h"

/* area151: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C38 */
MATCH void Area_WorldMapShowSpot(void) {
    s8* state;
    u8* src;
    u8* dest;
    s32 slot;
    s32 from;
    s32 index;
    s32 i;
    u32 id;
    u8  blank;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            if ((Area_CellGetCode(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y)) &
                 BYTE_MASK) == 0xA1) {
                for (index = 0; index < 7; index++) {
                    if (g_GameArea.request_area_id == g_AreaKombinatWorldMapSpots[index][0]) {
                        break;
                    }
                }
                UI_MessageStartArea((s16)g_AreaKombinatWorldMapSpots[index][g_ScenarioState.scenario_id]);
            } else {
                blank = 0x5C;
                slot  = 0;
                from  = 0;
                dest  = (u8*)g_TextVariables;
                while (slot < 0xA0) {
                    id = g_AreaKombinatWorldMapTargetFishIds.fish_id[from];
                    if ((id & BYTE_MASK) == GAME_NONE) {
                        break;
                    }
                    if (g_SaveData.fish_best_catch[id & BYTE_MASK] != 0) {
                        if ((id & BYTE_MASK) == 0x16) {
                            src = g_AreaKombinatWorldMapManilloName;
                        } else {
                            src = Item_GetRecord(ITEM_CATEGORY_ITEM, (id + 0x38) & BYTE_MASK);
                        }
                        for (i = 0; i < 12; i++) {
                            dest[i] = src[i];
                        }
                    } else {
                        for (i = 11; i >= 0; i--) {
                            dest[i] = blank;
                        }
                    }
                    g_TextVariableNameEnd[slot] = 0;
                    slot += 32;
                    from++;
                    dest += 0x20;
                }
                UI_MessageStartArea(MSG_AREA151_TARGET_FISH_NOTICE);
            }
            g_GameRequest = GAME_REQUEST_MESSAGE;
            LOBU(g_SaveData.scene_event.step)++;
            break;

        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                *state                           = 0;
                g_SaveData.scene_event.selection = 0;
            }
            break;
    }
}

#include "overlays/area/shared/Area_StepWorldMapCell.inc.c"

/* func_801F2E5C */
MATCH void Area_WorldMapUpdateCellType(void) {
    AREA_STEP_WORLDMAP_CELL(g_AreaKombinatWorldMapCellTypeStepHandlers);
}

/* area151: code that recurs in other area overlays. */

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_WorldMapStartScene.inc.c"

/* The screen slide, zoom and HUD banner routines shared by the area overlays. */

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);
static void Area_UpdateSubStepByWork0(void);

/* func_801F305C */
MATCH void Area_WorldMapSelectKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaKombinatWorldMapEntryKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F338C */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3438 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F35FC */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The flock of birds and the world map clouds shared by the area overlays. */

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F40E4 */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaKombinatWorldMapFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4538 */
MATCH static void Area_RunMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaKombinatWorldMapCellActorModeHandlers, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F457C */
MATCH void Area_WorldMapStartCellActor(void) {
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
