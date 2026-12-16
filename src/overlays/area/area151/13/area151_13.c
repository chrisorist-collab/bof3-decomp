/* area151: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area151_13.h"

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
