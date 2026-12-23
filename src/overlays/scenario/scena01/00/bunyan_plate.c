/* scena01: bunyan plate. */
#include "scena01_00.h"

#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F9874 */
MATCH void Scene_BunyanPlateRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_Game.members[0].chr.character_id != CHAR_ID_REI) {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA01_007, 1);
            } else {
                Scene_SetupParty(0);
                SCENARIO_MESSAGE_WAIT(MSG_SCENA01_008, 2);
            }
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SCRIPT_VARS_CLEAR_ALL();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_ScenarioState.sub_step = 10;
                g_GameFlags |= 0x1E;
            }
            break;
        case 10:
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 11;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BUNYAN_BEFORE_NUE, 0x540000, 0x1D0000,
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            g_GamePrevSelection = 11;
            break;
        case 11:
            g_ScriptVars[0] = 2;
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] == 0x16) {
                SYS_SetFlag(g_SceneFlags, 4);
                g_ScriptVars[1] = 1;
                SCENARIO_RETURN_TO_START();
                g_ScriptVars[2] = 2;
                Game_ClearScriptActive();
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                g_GameFlags |= 0x80;
                Item_Add(ITEM_CATEGORY_ITEM, ITEM_PLATE, 1, 0);
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D40[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
