/* scena02: battle 11. */
#include "scena02_00.h"
#include "menu/save_data.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F9BD0 */
MATCH void Scene_RunUpperFight(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG ? 8 : 9);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0x3E) {
                Area_ScrollStartRoute(3);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0x41) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0x42) {
                SYS_SetFlag(g_SceneFlags, 0x17);
                Game_BattleStartEncounter(TO_COORD(59), TO_COORD_HALF(72), 0xB);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x43) {
                Game_BattleStartScripted(BATTLE_ENC_DOKSEN);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 0x44) {
                Scene_SetupParty(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG ? 23 : 24);
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x46) {
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 7;
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG) {
                    Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(59), TO_COORD(26),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_UP_RIGHT);
                } else {
                    Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(59), TO_COORD(26),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_RIGHT);
                }
                g_GamePrevSelection = 0x22;
            }
            break;
        case 7:
            Area_ScrollStartRoute(4);
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] == 0x4B) {
                SYS_SetFlag(g_SceneFlags, 0x14);
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 10;
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG) {
                    Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(60), TO_COORD(72),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_UP_RIGHT);
                } else {
                    Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(60), TO_COORD(72),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_RIGHT);
                }
            }
            break;
        case 10:
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6E70[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
