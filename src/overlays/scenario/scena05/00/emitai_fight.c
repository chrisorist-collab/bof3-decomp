/* scena05: emitai fight. */
#include "scena05_00.h"
#include "menu/save_data.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB66C */
MATCH void Scene_EmitaiFightRun(void) {
    u8*  mode;
    u16* timer;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if ((g_UIMessageState.flags & 2) == 0) {
                break;
            }
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[0] = 0;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA05_034, 1);
            } else {
                g_ScriptVars[0] = 0;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA05_032, 2);
            }
            break;
        case 1:
            mode = &g_GameRequest;
            if (*mode == 2) {
                break;
            }
            UI_MessageStartArea(MSG_SCENA05_032);
            *mode                    = 2;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScriptVars[0] == 3) {
                g_ScenarioState.sub_step = 6;
            } else {
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
        case 6:
            g_ScriptVars[0]          = 5;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 8;
            SYS_SetFlag(g_SceneFlags, 0x28);
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(53), TO_COORD(7),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP);
                    break;
                case 2:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(53), TO_COORD(7),
                                           AREA_ENTRY_MAP_LOADING);
                    break;
            }
            break;
        case 8:
            SND_SeqStop(0, 0);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
            g_SndVoiceTargetVolume[16] = 0x7F;
            g_SndVoiceVolume[16]       = 0;
            g_ScenarioState.sub_step   = 9;
            break;
        case 9:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            g_ScenarioState.sub_step = 11;
            g_ScenarioState.timer    = 0;
            break;
        case 11:
            timer = &g_ScenarioState.timer;
            (*timer)++;
            if (*timer >= 200) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
                *timer                   = 0;
                g_ScenarioState.sub_step = 12;
            }
            SND_VoiceDecreaseTargetVolume(0x10, 4);
            SND_StartVolumeSweep(0x10);
            if ((s8)g_SndVoiceTargetVolume[16] < 9) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
                *timer                   = 0;
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            SND_BGMPlay(0x4E, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 15;
            break;
        case 15:
            if (g_ScriptVars[0] != 0xF) {
                break;
            }
            g_ScenarioState.sub_step = 16;
            SYS_SetFlag(g_SceneFlags, 0x29);
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(53), TO_COORD(7),
                                           AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                    g_GamePrevSelection = GAME_NONE;
                    break;
                case 2:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(53), TO_COORD(7),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                    g_GamePrevSelection = GAME_NONE;
                    break;
            }
            break;
        case 16:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScriptVars[0] != 0x11) {
                break;
            }
            g_ScenarioState.sub_step = 22;
            SYS_SetFlag(g_SceneFlags, 0x2A);
            Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(90), TO_COORD(6),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 22:
            if (g_ScriptVars[0] != 0x10) {
                break;
            }
            g_ScenarioState.sub_step = 24;
            g_ScriptVars[2]          = 2;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(197), TO_COORD(14),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                    g_GamePrevSelection = GAME_NONE;
                    break;
                case 2:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(197), TO_COORD(14),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                    g_GamePrevSelection = GAME_NONE;
                    break;
            }
            break;
        case 24:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
            Game_BattleStartScripted(BATTLE_ENC_CONTEST_EMITAI);
            g_ScenarioState.sub_step = 25;
            break;
        case 25:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x3C);
            g_ScenarioState.sub_step = 26;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Scene_SetupParty(8);
                    break;
                case 2:
                    Scene_SetupParty(7);
                    break;
            }
            break;
        case 26:
            if (g_ScriptVars[0] != 0xE) {
                break;
            }
            g_ScenarioState.sub_step = 27;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(52), TO_COORD(9),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_UP_RIGHT);
                    g_GamePrevSelection = 0x4E;
                    break;
                case 2:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(52), TO_COORD(9),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_UP);
                    g_GamePrevSelection = 0x4E;
                    break;
            }
            break;
        case 27:
            if (g_ScriptVars[0] != 0x15) {
                break;
            }
            g_ScenarioState.sub_step = 28;
            Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(40), TO_COORD(173), 0x88);
            g_GamePrevSelection = 0x4F;
            break;
        case 28:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 29;
            SYS_SetFlag(g_SceneFlags, 0x2C);
            break;
        case 29:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            g_ScenarioState.sub_step = 30;
            SYS_SetFlag(g_SceneFlags, 0x2B);
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(52), TO_COORD(7),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_DOWN_RIGHT);
                    break;
                case 2:
                    Game_RequestAreaChange(AREA_ID_CONTEST_EMITAI_FIGHT, TO_COORD(52), TO_COORD(7),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_RIGHT);
                    break;
            }
            break;
        case 30:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F7390[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
