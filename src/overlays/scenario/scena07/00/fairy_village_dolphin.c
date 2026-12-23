/* scena07: fairy village dolphin. */
#include "scena07_00.h"
#include "menu/save_data.h"

/* func_801FB6DC */
MATCH void Scene_FairyVillageDolphinRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 3) {
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 0xD) {
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0x10) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]++;
                Char_RebuildPartyStats();
                SND_BGMPause(g_SaveData.snd_bgm_id);
                SND_XAStartStream(0, 1);
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (SND_XAIsIdle()) {
                SND_BGMResume(g_SaveData.snd_bgm_id);
                g_ScenarioState.flags_01 &= 0xFE;
                SYS_SetFlag(g_SceneFlags, 2);
                Game_RequestAreaChange(AREA_ID_FAIRY_VILLAGE_DOLPHIN, TO_COORD(0x2D) + COORD_HALF, TO_COORD(0x5E),
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_GameArea.request_type  = GAME_NONE;
                g_GameArea.entry_mode    = GAME_NONE;
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]++;
                Game_ClearScriptActive();
                g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C98[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
