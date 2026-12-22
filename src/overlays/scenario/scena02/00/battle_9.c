/* scena02: battle 9. */
#include "scena02_00.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F9678 */
MATCH void Scene_RunManorFight(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            Scene_SetupParty(26);
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0x15) {
                Scene_SetupParty(5);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0x1F) {
                Game_BattleStartEncounter(TO_COORD(5), TO_COORD(55), 9);
                Game_BattleStartScripted(BATTLE_ENC_KASSEN);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0x20) {
                Scene_SetupParty(21);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x25) {
                SYS_SetFlag(g_SceneFlags, 0x11);
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6E20[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
