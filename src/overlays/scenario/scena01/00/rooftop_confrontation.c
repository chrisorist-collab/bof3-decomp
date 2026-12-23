/* scena01: rooftop confrontation. */
#include "scena01_00.h"

#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* The Wyndia rooftop confrontation: the shop hand-off, the party-size choice and the escape route. */
/* func_801FA24C */
MATCH void Scene_RooftopConfrontationRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (COORD_INT(g_Game.members[0].pos.x) == 0x1B && COORD_INT(g_Game.members[0].pos.y) < 0x24) {
                Game_SetScriptActive();
                g_ScenarioState.timer      = 0;
                g_ScenarioState.sub_step   = 1;
                g_ScriptVars[0]            = 1;
                g_ScriptVars[3]            = 0;
                g_SndVoiceTargetVolume[23] = 0x7F;
                g_SndVoiceVolume[23]       = 0;
                Scene_SetupParty(6);
                Area_ScrollStartRoute(0);
                g_AreaSceneMode = 1;
            }
            if (COORD_INT(g_Game.members[0].pos.x) == 0x1C && COORD_INT(g_Game.members[0].pos.y) < 0x24) {
                Game_SetScriptActive();
                g_ScenarioState.timer      = 0;
                g_ScenarioState.sub_step   = 1;
                g_ScriptVars[0]            = 1;
                g_ScriptVars[3]            = 0;
                g_SndVoiceTargetVolume[23] = 0x7F;
                g_SndVoiceVolume[23]       = 0;
                Scene_SetupParty(6);
                Area_ScrollStartRoute(0);
                g_AreaSceneMode = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 3 && Camera_TurnX(-0x5A, -2) == 0) {
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            g_ScenarioState.timer++;
            if (g_ScenarioState.timer >= 110) {
                g_ScriptVars[0]          = 5;
                g_ScenarioState.timer    = 0;
                g_ScenarioState.sub_step = 3;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                g_AreaSceneMode = 2;
            }
            break;
        case 3:
            g_ScenarioState.timer++;
            if (g_ScenarioState.timer >= 180) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
                g_ScenarioState.timer    = 0;
                g_ScriptVars[0]          = 8;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (Camera_TurnX(-0x3C, 2) == 0) {
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            g_ScenarioState.timer++;
            if (g_ScenarioState.timer >= 110) {
                g_ScenarioState.timer    = 0;
                g_ScenarioState.sub_step = 6;
                g_ScriptVars[0]          = 15;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x12) {
                u8* flags = &g_ScenarioState.flags_01;

                g_ScriptVars[2]          = 3;
                g_ScenarioState.sub_step = 0xE;
                *flags |= 1;
                SYS_SetFlag(g_SceneFlags, 9);
                Game_RequestAreaChange(AREA_ID_MOUNT_GLAUS, TO_COORD(0x48), TO_COORD(6),
                                       AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            }
            break;
        case 14:
            if (g_ScriptVars[0] == 0x14) {
                g_ScriptVars[2]          = 4;
                g_ScenarioState.sub_step = 15;
                Game_RequestAreaChange(AREA_ID_MOUNT_GLAUS, TO_COORD(0x4B), TO_COORD(5), 0x88);
            }
            break;
        case 15:
            g_ScenarioState.timer = 120;
            SND_SeqStop(0, 0);
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 16;
        case 16: {
            u16 timer;

            timer                 = g_ScenarioState.timer;
            g_ScenarioState.timer = timer - 1;
            if (timer == 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
                UI_MessageStartArea(MSG_SCENA01_019);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 17;
            }
            break;
        }
        case 17:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_LONG_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 18;
            }
            break;
        case 18:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]          = 6;
                g_ScenarioState.sub_step = 19;
                Char_RebuildPartyStats();
                SND_BGMPlay(0x1D, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_GameFlags |= 0x80;
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0xB) {
                Game_ClearScriptActive();
                g_ScriptVars[2]          = 7;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 8;
            }
            break;
        case 55:
            if (g_ScriptVars[0] == 0x1F) {
                Area_ScrollStartRoute(1);
                g_ScenarioState.sub_step = 56;
            }
            break;
        case 56:
            if (g_ScriptVars[0] == 0x20) {
                Game_BattleStartEncounter(TO_COORD(30), TO_COORD(26), 2);
                Area_ScrollStartRoute(2);
                g_ScenarioState.sub_step = 57;
            }
            break;
        case 57:
            if (g_ScriptVars[0] == 0x23) {
                g_ScenarioState.sub_step = 58;
                Game_BattleStartScripted(BATTLE_ENC_NUE_MOUNT_GLAUS);
            }
            break;
        case 58:
            if (g_ScriptVars[0] == 0x24) {
                g_ScenarioState.sub_step = 59;
                g_GameFlags ^= 0x80;
            }
            break;
        case 59:
            g_ScenarioState.sub_step = 60;
            g_ScriptVars[0]          = 40;
            break;
        case 60:
            if (g_ScriptVars[0] == 40) {
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                g_ScenarioState.timer = 0;
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 10);
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6EA8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
