/* scena12: scenario triggers. */
#include "scena12_00.h"
#include "menu/save_data.h"

/* Word 1 of the overlay's secondary-state handler run: the step sequence of primary state 7. */
/* func_801FA7DC */
MATCH void Scene_RunShipDeck(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x158000, 0xB0000, 0x8F);
            g_GamePrevSelection = GAME_NONE;
            return;
        case 1:
            if (g_ScriptVars[0] != 2) {
                return;
            }
            g_GameFlags |= 0x80;
            SYS_SetFlag(g_SceneFlags, 0x2A);
            g_ScriptVars[2] = 7;
            Game_ClearScriptActive();
            break;
        case 5:
            UI_MessageStartArea(MSG_SCENA12_011);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 6;
            return;
        case 6:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                return;
            }
            Game_ClearScriptActive();
            g_ScriptVars[2] = 7;
            break;
        case 10:
            Game_SetScriptActive();
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            Scene_SetupParty(0x10);
            g_ScenarioState.sub_step = 0xB;
            return;
        case 11: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                return;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 8;
            g_ScenarioState.sub_step = 0xC;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0xA0000, 0x570000, 0x91);
            return;
        }
        case 12: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 4) {
                return;
            }
            *progress                = 5;
            g_ScenarioState.sub_step = 0xD;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
            SND_BGMPlay(0x8F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            return;
        }
        case 13: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 0x14) {
                return;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 0xE;
            SYS_SetFlag(g_SceneFlags, 0x2B);
            g_GamePrevSelection = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x120000, 0x70000, 0x92);
            g_GamePrevSelection = 0x8F;
            return;
        }
        case 14:
            Area_ScrollStartRoute(4);
            g_ScenarioState.sub_step = 0xF;
            return;
        case 15: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                return;
            }
            *progress                = 0;
            g_ScenarioState.sub_step = 0x10;
            g_ScriptVars[2]          = 0;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0xC0000, 0x590000, 0x93);
            g_GamePrevSelection = 0x8F;
            return;
        }
        case 16:
            if (g_ScriptVars[0] != 5) {
                return;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 0x11;
            return;
        case 17:
            if (WINDOW_EFFECT_BUSY()) {
                return;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x12;
            return;
        case 18:
            UI_MessageStartArea(MSG_SCENA12_023);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x13;
            return;
        case 19: {
            u8* armed = &g_GameRequest;
            if (*armed == 2) {
                return;
            }
            *armed                   = 6;
            g_ScenarioState.sub_step = 0x14;
            return;
        }
        case 20:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                return;
            }
            g_ScenarioState.sub_step = 0x1D;
            g_GameFlags ^= 0x80;
            SND_SeqStop(0, 0);
            SND_SeqStop(0, 1);
            SYS_SetFlag(g_SceneFlags, 0x2C);
            Char_RebuildPartyStats();
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    SYS_SetFlag(g_SceneFlags, 0x32);
                    break;
                case 8:
                    SYS_SetFlag(g_SceneFlags, 0x33);
                    break;
                case 9:
                    SYS_SetFlag(g_SceneFlags, 0x34);
                    break;
                case 10:
                    SYS_SetFlag(g_SceneFlags, 0x35);
                    break;
                case 13:
                    SYS_SetFlag(g_SceneFlags, 0x36);
                    break;
                case 14:
                    SYS_SetFlag(g_SceneFlags, 0x37);
                    break;
                case 15:
                    SYS_SetFlag(g_SceneFlags, 0x38);
                    break;
                case 16:
                    SYS_SetFlag(g_SceneFlags, 0x39);
                    break;
                case 17:
                    SYS_SetFlag(g_SceneFlags, 0x3A);
                    break;
                case 18:
                    SYS_SetFlag(g_SceneFlags, 0x3B);
                    break;
            }
            g_ScriptVars[2] = 9;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x370000, 0x3F8000, 0x94);
            g_GamePrevSelection = 0x8B;
            return;
        case 29:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x1E;
            return;
        case 30: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                return;
            }
            Area_CellSetCode(0x38, 0x47, 0xC0);
            Area_CellSetCode(0x38, 0x48, 0xC0);
            Area_CellSetCode(0x39, 0x47, 0xA1);
            Area_CellSetCode(0x39, 0x48, 0xA1);
            Area_CellSetCode(0x37, 0x3F, 0xC0);
            Area_CellSetCode(0x37, 0x40, 0xC0);
            Area_CellSetCode(0x1F, 0x15, 0xA1);
            Area_CellSetCode(0x1F, 0x16, 0xA1);
            Area_CellSetCode(0x1C, 3, 0xC0);
            Area_CellSetCode(0x1D, 3, 0xC0);
            g_GameFlags ^= 0x28;
            Game_ClearScriptActive();
            *progress       = 0;
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            break;
        }
        default:
            return;
    }
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 0;
}

/* Scene 12 area entry: picks the join message by cell and character, and sets the party flag. */
/* func_801FAE04 */
MATCH void Scene_RunShipCabins(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            switch (g_GameArea.cell_type) {
                case 2:
                    switch (g_Game.members[0].chr.character_id) {
                        case CHAR_ID_GARR:
                        case CHAR_ID_REI:
                        case CHAR_ID_PECO:
                        case CHAR_ID_RYU_ADULT:
                            UI_MessageStartArea(0x19);
                            g_GameRequest            = GAME_REQUEST_MESSAGE;
                            g_ScenarioState.sub_step = 1;
                            break;
                        case CHAR_ID_TEEPO:
                            break;
                        case CHAR_ID_MOMO:
                        case CHAR_ID_NINA_ADULT:
                            UI_MessageStartArea(0x1A);
                            g_GameRequest            = GAME_REQUEST_MESSAGE;
                            g_ScenarioState.sub_step = 0xA;
                            break;
                    }
                    break;
                case 3:
                    switch (g_Game.members[0].chr.character_id) {
                        case CHAR_ID_GARR:
                        case CHAR_ID_REI:
                        case CHAR_ID_PECO:
                        case CHAR_ID_RYU_ADULT:
                            UI_MessageStartArea(0x18);
                            g_GameRequest            = GAME_REQUEST_MESSAGE;
                            g_ScenarioState.sub_step = 0xA;
                            break;
                        case CHAR_ID_TEEPO:
                            break;
                        case CHAR_ID_MOMO:
                        case CHAR_ID_NINA_ADULT:
                            UI_MessageStartArea(0x19);
                            g_GameRequest            = GAME_REQUEST_MESSAGE;
                            g_ScenarioState.sub_step = 1;
                            break;
                    }
                    break;
            }
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScriptVars[0] == 0xA) {
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 2;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                Char_RebuildPartyStats();
                SND_SeqFadeOut(0, 1, 4, 0x1E);
                break;
            }
            if (g_ScriptVars[0] != 5) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 2:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                if (SND_XAIsIdle() & BYTE_MASK) {
                    g_ScenarioState.sub_step = 4;
                }
            }
            break;
        case 4:
            UI_ModeSet(UI_MODE_LONG_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SND_BGMPlay(0x8B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 20:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_AreaDrawFlags = 0;
            if ((s8)D_8014865F != 1) {
                break;
            }
            g_ScenarioState.sub_step = 0x15;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    SYS_SetFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 8:
                    SYS_SetFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 9:
                    SYS_SetFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 10:
                    SYS_SetFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 11:
                case 12:
                    break;
                case 13:
                    SYS_SetFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 14:
                    SYS_SetFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 15:
                    SYS_SetFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 16:
                    SYS_SetFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 17:
                    SYS_SetFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 18:
                    SYS_SetFlag(g_SceneFlags, 0x3B);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    break;
            }
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0xC8000, 0xA8000, 0x95);
            break;
        case 21:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 30: {
            u8* state = &g_GameRequest;

            if (*state != 0) {
                break;
            }
            g_ScriptVars[0] = 1;
            UI_MessageStartArea(0x20);
            *state                   = 2;
            g_ScenarioState.sub_step = 0x1F;
            break;
        }
        case 31:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScriptVars[0]          = 2;
            g_ScenarioState.sub_step = 0x20;
            break;
        case 32: {
            u8* vars = g_ScriptVars;

            if (vars[0] != 3) {
                break;
            }
            Game_ClearScriptActive();
            vars[0]                  = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        }
    }
}

/* The party's walk to the Wyndia balcony, the bridge scene and the world-map return. */
/* func_801FB864 */
MATCH void Scene_RunAmmonite(void) {
    u8 slot;
    u8 i;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_Game.members[2].u.field.mode.unsigned_value != 3) {
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                SYS_SetFlag(g_SceneFlags, 0x30);
                Game_ClearScriptActive();
                g_ScriptVars[0] = 0;
                goto step_zero;
            }
            break;
        case 2:
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            goto reset_state;
        case 10:
            SND_SeqStop(0, 0);
            SND_BGMPlay(0xA4, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Scene_SetupParty(1);
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] == 2) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x32E;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x8A;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x28;
                    g_ScenarioState.sub_step                                    = 0xC;
                }
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 6) {
                Scene_SetupParty(2);
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x28;
                    g_ScenarioState.sub_step                                    = 0xD;
                    g_ScriptVar3                                                = g_ScratchPad.cells.bytes[0];
                }
            }
            break;
        case 13:
            if (g_SpawnedActors[g_ScriptVar3].header.flags == 0 && g_AreaCameraMoving == 0) {
                g_ScriptVars[0]          = 7;
                g_ScenarioState.sub_step = 0xE;
            }
            break;
        case 14:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_GARR) {
                    UI_MessageStartArea(5);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_NINA_ADULT) {
                    UI_MessageStartArea(4);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_MOMO) {
                    UI_MessageStartArea(3);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_REI) {
                    UI_MessageStartArea(2);
                }
            }
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVars[0]          = 0xA;
                g_ScenarioState.sub_step = 0x10;
            }
            break;
        case 16:
            g_ScenarioState.sub_step = 0x11;
            g_GameFlags |= 8;
            break;
        case 17:
            if (g_ScriptVars[0] == 0xE && g_AreaCameraMoving == 0) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x82;
                }
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x83;
                }
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x84;
                }
                g_ScenarioState.sub_step = 0x12;
            }
            break;
        case 18:
            if (g_ScriptVar1 != 0xFF) {
                if (g_PadStates[0].held == (PADLup | PADLright) || g_PadStates[0].held == (PADLright | PADLdown) ||
                    g_PadStates[0].held == PADLright) {
                    if (g_AreaCameraMoving == 0) {
                        Scene_SetupParty(7);
                        Area_ScrollStartRoute(3);
                        g_ScenarioState.sub_step = 0x12;
                    }
                } else if (g_ScriptVar2 != 0x80) {
                    g_ScriptVar2             = 0;
                    g_ScenarioState.sub_step = 0x12;
                } else {
                    g_ScenarioState.sub_step = 0x13;
                }
            }
            break;
        case 20:
            if (g_AreaCameraMoving == 0) {
                Scene_SetupParty(4);
                Area_ScrollStartRoute(4);
                g_ScenarioState.sub_step = 0x15;
            }
            break;
        case 21:
            if (g_ScriptVars[0] == 0x18) {
                g_ScenarioState.sub_step = 0x16;
                SYS_SetFlag(g_SceneFlags, 2);
                Game_BattleStartEncounter(0x348000, 0x258000, 0x26);
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 0x19) {
                g_ScenarioState.sub_step = 0x17;
                Game_BattleStartScripted(BATTLE_ENC_AMMONITE);
            }
            break;
        case 30:
            if (g_AreaCameraMoving == 0) {
                Scene_SetupParty(3);
                g_ScenarioState.sub_step = 0x1F;
            }
            break;
        case 31:
            if (g_ScriptVars[0] == 1) {
                Game_BattleStartEncounter(g_Game.members[2].pos.x.fixed + 0x30000, 0x258000, 0x26);
                Game_BattleStartScripted(BATTLE_ENC_AMMONITE);
                g_ScenarioState.sub_step = 0x20;
            }
            break;
        case 32:
            if (g_ScriptVars[0] == 5) {
                SYS_SetFlag(g_SceneFlags, 0x2D);
                g_GameFlags ^= 8;
                Game_ClearScriptActive();
            } else {
                break;
            }
        reset_state:
            g_ScriptVar1 = 0;
            g_ScriptVar2 = 0;
            g_ScriptVar3 = 0;
        step_zero:
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 33:
            g_ScriptVars[0] = 0;
            Area_ScrollStartRoute(2);
            SYS_SetFlag(g_SceneFlags, 0x2D);
            g_ScenarioState.sub_step = 0x22;
            break;
        case 34:
            if (g_ScriptVars[0] == 1) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x35A;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                    g_ScenarioState.sub_step                                    = 0x2B;
                }
            }
            break;
        case 43:
            if (g_ScriptVars[0] == 2) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x2C;
            }
            break;
        case 44:
            if (g_ScriptVars[0] == 3) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x2B0;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                    g_ScenarioState.sub_step                                    = 0x2D;
                }
            }
            break;
        case 45:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x2E;
            }
            break;
        case 46:
            UI_MessageStartArea(0xB);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x2F;
            break;
        case 47:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVar2             = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
                SYS_SetFlag(g_SceneFlags, 0x3F);
                Scene_RequestChapterAdvance();
                Game_RequestAreaChange(AREA_ID_KOMBINAT_ARRIVAL, 0x500000, 0x1E0000, FACING_DOWN_RIGHT);
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FC5B4 */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801FC5BC */
MATCH void Scene_ActorIdleSlot1(void) {
}

/* func_801FC5C4 */
MATCH void Scene_ActorIdleSlot2(void) {
}

/* func_801FC5CC */
MATCH void Scene_ActorIdleSlot3(void) {
}

/* func_801FC5D4 */
MATCH void Scene_ActorIdleSlot4(void) {
}

/* func_801FC5DC */
MATCH void Scene_ActorIdleSlot5(void) {
}

/* func_801FC5E4 */
MATCH void Scene_BeginShipEvent(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 1;
}

/* func_801FC630 */
MATCH void Scene_ActorIdleSlot7(void) {
}

/* func_801FC638 */
MATCH void Scene_ActorIdleSlot8(void) {
}

/* func_801FC640 */
MATCH void Scene_BeginShipBoarding(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x14;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 4;
}

/* func_801FC690 */
MATCH void Scene_CheckBoostCount(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x14;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 5;
}

/* func_801FC6E0 */
MATCH void Scene_ShowBoostCounter(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 2;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 5;
}

/* func_801FC738 */
MATCH void Scene_BeginCabinRest(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 8;
}

/* func_801FC784 */
MATCH void Scene_BeginCabinTalk(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x1e;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 8;
}

/* func_801FC7D4 */
MATCH void Scene_BeginShipTalk(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0xA;
    g_ScenarioState.step     = 1;
}

/* func_801FC80C */
MATCH s8 Scene_Scenario12TestArriveTrigger(s32 y, s32 unused) {
    if ((g_GameArea.area_id == AREA_ID_STEEL_BEACH_MAP) && (SYS_TestFlag(g_SceneFlags, 0) != 0)) {
        if (y <= TO_COORD(22)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x3C;
            g_ScenarioState.step     = 2;
            return 1;
        }
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}

/* Starts the scene script for the trigger cell at (x, y) in the current area; returns 1 when one starts. */
/* func_801FC890 */
MATCH s8 Scene_Scenario12TestStepTrigger(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP_AMMONITE) {
        if (!SYS_TestFlag(g_SceneFlags, 1)) {
            if ((u32)(x - TO_COORD_HALF(31)) <= TO_COORD(1) && (u32)(y - TO_COORD_HALF(36)) <= TO_COORD_HALF(2)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0xA;
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.step     = 9;
                Area_CellSetCode(0x2D, 0x29, 0x70);
                Area_CellSetCode(0x2D, 0x2A, 0x70);
                Area_CellSetCode(0x2E, 0x29, 0x70);
                Area_CellSetCode(0x2E, 0x2A, 0x70);
                SYS_SetFlag(g_SceneFlags, 1);
                return 1;
            }
        } else if (g_Game.members[0].pos.z.fixed <= TO_COORD(0x200) && (u32)(x - TO_COORD(46)) <= TO_COORD_HALF(1) &&
                   (u32)(y - TO_COORD(41)) <= TO_COORD(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x21;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.step     = 9;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
        if (!SYS_TestFlag(g_SceneFlags, 0x19) && (u32)(x - TO_COORD(51)) <= TO_COORD_HALF(1) &&
            (u32)(y - TO_COORD(41)) <= COORD_HALF) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0xA;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 4;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP_BOOST_COUNTER && SYS_TestFlag(g_SceneFlags, 0x25) &&
        !SYS_TestFlag(g_SceneFlags, 0x26) && x > TO_COORD(27) && (u32)(FIX_INT(y) - 7) < 5) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 5;
        g_ScenarioState.sub_step = 0x1B;
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP && !SYS_TestFlag(g_SceneFlags, 0x2B)) {
        if ((u32)(x - TO_COORD(28)) <= TO_COORD_HALF(1) && (u32)(y - TO_COORD_HALF(3)) <= TO_COORD(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 7;
            return 1;
        }
        if ((u32)(x - TO_COORD(57)) <= TO_COORD_HALF(1) && (u32)(y - TO_COORD(71)) <= TO_COORD_HALF(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 7;
            return 1;
        }
        if ((u32)(x - TO_COORD_HALF(54)) <= COORD_HALF && (u32)(y - TO_COORD(63)) <= COORD_HALF) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0xA;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 7;
            return 1;
        }
    }
    return 0;
}

/* func_801FCC54 */
MATCH s8 Scene_Scenario12TestCellTrigger(s32 x, s32 y) {
    SCENE_PROBE_POSITION(g_SceneTriggerCells, 4, g_SceneTriggerHandlers);
}

/* func_801FCCBC */
MATCH s32 Scene_CheckBoostConsole(void) {
    Game_SetScriptActive();
    g_ScriptVars[0] = 0;
    g_ScriptVars[1] = 0;
    g_ScriptVars[2] = 0;
    g_ScriptVars[3] = 0;
    if (g_Game.members[0].chr.character_id != CHAR_ID_MOMO) {
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 5;
        return 1;
    }
    g_ScenarioState.sub_step = 5;
    g_ScenarioState.step     = 5;
    return 1;
}

/* func_801FCD38 */
MATCH static s32 Scene_PlayBuzzSE(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
    return -1;
}

/* func_801FCD58 */
MATCH s32 Scene_ToggleShipSwitch(void) {
    if (SYS_TestFlag(g_SceneFlags, 42) == 0) {
        Game_SetScriptActive();
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 7;
        Area_CellSetPalette(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        return 1;
    }
    return -1;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinAdultNinaMomo.inc.c"

#include "overlays/scenario/shared/Scene_JoinAdultNina.inc.c"

#include "overlays/scenario/shared/Scene_JoinMomo.inc.c"

/* func_801FCEB4 */
MATCH void Scene_JoinAdultNinaMomoSlot3(void) {
    SCENE_JOIN_ADULT_NINA_AND_MOMO();
}

/* func_801FCF00 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinMomoWithGarr.inc.c"

/* func_801FCF44 */
MATCH void Scene_JoinMomoSlot5(void) {
    SCENE_JOIN_MOMO();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinMomoPeco.inc.c"

#include "overlays/scenario/shared/Scene_JoinReiGarr.inc.c"

/* func_801FD064 */
MATCH void Party_JoinGarrMomo(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_MOMO, CHAR_ID_GARR, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_GARR);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
}

#include "overlays/scenario/shared/Scene_RemoveRei.inc.c"

#include "overlays/scenario/shared/Scene_RemoveGarr.inc.c"

#include "overlays/scenario/shared/Scene_RemovePeco.inc.c"

#include "overlays/scenario/shared/Scene_RemoveMomo.inc.c"

#include "overlays/scenario/shared/Scene_RemoveAdultNina.inc.c"
