#include "engine/game/00/game_00.h"

typedef enum SceneMineEntryStep {
    SCENE_MINE_ENTRY_WAIT_MESSAGE = 0,
    SCENE_MINE_ENTRY_SETUP_PARTY  = 1,
    SCENE_MINE_ENTRY_WAIT_SCRIPT  = 2,
    SCENE_MINE_ENTRY_DELAY_WARP   = 3,
    SCENE_MINE_ENTRY_WAIT_DONE    = 4,
} SceneMineEntryStep;

/* func_801A7E54 */
/* Sets up the party, then requests the Dauna Mine area the event selection picks. */
/* func_801A7E54 */
MATCH void Scene_RunMineEntry(void) {
    u8* flag;

    switch (g_SaveData.scene_event.step) {
        case SCENE_MINE_ENTRY_WAIT_MESSAGE:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_SetScriptActive();
                g_SaveData.scene_event.step = SCENE_MINE_ENTRY_SETUP_PARTY;
            }
            break;
        case SCENE_MINE_ENTRY_SETUP_PARTY:
            Scene_SetupParty(s_ScenarioStateStepArgs[g_SaveData.scene_event.selection]);
            g_SaveData.scene_event.step = SCENE_MINE_ENTRY_WAIT_SCRIPT;
            break;
        case SCENE_MINE_ENTRY_WAIT_SCRIPT:
            if (g_ScriptVars[3] == 0x20) {
                g_SaveData.scene_event_timer = 16;
                g_SaveData.scene_event.step  = SCENE_MINE_ENTRY_DELAY_WARP;
            }
            break;
        case SCENE_MINE_ENTRY_DELAY_WARP:
            if (--(LOHU(g_SaveData.scene_event_timer)) == 0) {
                switch (g_SaveData.scene_event.selection) {
                    case 0:
                    case 4:
                        Game_RequestAreaChange(AREA_ID_DAUNA_MINE_ZOMBIE_DRAGON, TO_COORD(17), TO_COORD(89),
                                               AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                        break;
                    case 1:
                    case 2:
                        Game_RequestAreaChange(AREA_ID_DAUNA_MINE_BAIS, TO_COORD(52), TO_COORD(67),
                                               AREA_ENTRY_MAP_LOADING | FACING_UP);
                        break;
                    case 3:
                    case 5:
                        Game_RequestAreaChange(AREA_ID_DAUNA_MINE_INTRO, TO_COORD(62), TO_COORD(5),
                                               AREA_ENTRY_MAP_LOADING | FACING_UP);
                        break;
                }
                g_SaveData.scene_event.step = SCENE_MINE_ENTRY_WAIT_DONE;
            }
            break;
        case SCENE_MINE_ENTRY_WAIT_DONE:
            flag = &g_ScriptVars[3];
            if (*flag == 0x31) {
                *flag = 0;
                Game_ClearScriptActive();
                SYS_ClearFlag(g_SaveData.scene_event_flags, 30);
                SYS_ClearFlag(g_SaveData.scene_event_flags, 31);
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step      = SCENE_MINE_ENTRY_WAIT_MESSAGE;
                g_SaveData.scene_event.selection = 0;
            }
            break;
    }
}
