#include "scena02_00.h"
#include "menu/save_data.h"
#include "shared/etc.h"

/* scena02: scene modes. */

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F719C */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneManorFrameHandlers, SCENARIO_MODE);
}

/* func_801F71D8 */
MATCH void Scene_InitManorChapter(void) {
    *g_Scenario2Flags = 0;
    g_ScriptVarsWord  = 0;
    g_ScenarioMode    = 1;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F71FC */
MATCH void Scene_ModeEnterArea(void) {
    u8* flags_byte;
    u16 area_id;

    if (g_GameArea.area_id == AREA_ID_MCNEIL) {
        if (!SYS_TestFlag(g_SceneFlags, 0x37)) {
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x19)) {
            SYS_SetFlag(g_SceneFlags, 3);
        }
    }
    if (g_GameArea.area_id == AREA_ID_CEDAR_WOODS_BUNYAN) {
        if (SYS_TestFlag(g_SceneFlags, 0x1D)) {
            if (!SYS_TestFlag(g_SceneFlags, 0x1F)) {
                Game_ScenarioDispatch(1);
                Scene_ReturnMemberSkills(3);
                Scene_ReturnMemberSkills(4);
                SCRIPT_VARS_CLEAR_ALL();
                g_ScenarioState.step     = 0x15;
                g_ScenarioState.sub_step = 0;
            }
            if (!SYS_TestFlag(g_SceneFlags, 0x20)) {
                SND_BGMRequest(0xF);
                while (!EMI_IsReady()) {
                    SYS_ThreadWait(1);
                }
                SCRIPT_VARS_CLEAR_ALL();
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_CEDAR_WOODS_HOUSE) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                g_GameFlags ^= 7;
                break;
            case 3:
                break;
            case 5:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 4:
                g_ScenarioState.sub_step = 3;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 6;
                break;
            case 6:
                if (!SYS_TestFlag(g_SceneFlags, 0x19)) {
                    g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
                    g_ScriptVars[0]      = 0;
                    g_ScriptVars[1]      = 0;
                    g_ScriptVars[3]      = 0;
                    g_ScenarioState.step = 0x11;
                    SYS_SetFlag(g_SceneFlags, 0x19);
                    SYS_SetFlag(g_SceneFlags, 0x37);
                }
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER) {
        if (!SYS_TestFlag(g_SceneFlags, 0x1D)) {
            g_ScenarioState.step     = 0x13;
            g_AreaDrawFlags          = 0;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 0xA;
        }
    }
    if (g_GameArea.area_id == AREA_ID_FARM) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 0:
                if (SYS_TestFlag(g_SceneFlags, 0x1A) && !SYS_TestFlag(g_SceneFlags, 0x1B) &&
                    g_GameArea.cell_type == 1) {
                    g_AreaDrawFlags = 0;
                    Game_SetScriptActive();
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    *script_phase            = 0;
                    g_ScenarioState.sub_step = 5;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.step     = 0x12;
                }
                break;
            case 1:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR_AREA) {
        if (!SYS_TestFlag(g_SceneFlags, 0)) {
            SYS_SetFlag(g_SceneFlags, 0);
            flags_byte = &g_ScenarioState.flags_01;
            *flags_byte |= 1;
            g_GameFlags |= 0x80;
            Game_SetScriptActive();
            g_GameFlags |= 0x30;
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 2;
        }
    }
    area_id = g_GameArea.area_id;
    if (area_id == AREA_ID_YRAAL_ROAD || (area_id >= AREA_ID_NUE_CAVE && area_id <= AREA_ID_MOUNT_GLAUS) ||
        area_id == AREA_ID_YRAAL_BATTLEFIELD_BEFORE_NUE || area_id == AREA_ID_WYNDIA_WORLD_MAP) {
        SCRIPT_VARS_CLEAR_ALL();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 0;
        g_ScenarioState.timer    = 0;
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR_COURTYARD) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 0:
                Game_ClearScriptActive();
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                *script_phase   = 0;
                g_ScriptVars[3] = 0;
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 7)) {
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.sub_step = 4;
                }
                break;
            case 3:
                if (!SYS_TestFlag(g_SceneFlags, 0xC)) {
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.sub_step = 0xF;
                }
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR) {
        switch (g_ScriptVars[2]) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 8)) {
                    SCRIPT_VARS_CLEAR_ALL();
                    SYS_SetFlag(g_SceneFlags, 8);
                }
                break;
            case 1:
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 3:
                break;
            case 4:
                g_ScriptVars[0] = 0;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR_ROOF) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 0x15)) {
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    *script_phase            = 0;
                    g_ScriptVars[3]          = 0;
                    g_AreaDrawFlags          = 0;
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 0x10;
                }
                break;
            case 1:
                break;
            case 2:
                SYS_SetFlag(g_SceneFlags, 0x16);
                Area_CellSetPalette(0x27, 0x15);
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_CAMP_ANGEL_TOWER) {
        if ((g_ScenarioState.flags_01 & 1) != 0 && !SYS_TestFlag(g_SceneFlags, 2)) {
            SYS_SetFlag(g_SceneFlags, 2);
            SND_SeqStop(0, 0);
            SND_BGMRequest(0x4D);
            while (!EMI_IsReady()) {
                SYS_ThreadWait(1);
            }
            SND_BGMPlay(0x4D, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        }
    }
    if (g_GameArea.area_id == AREA_ID_YRAAL_WORLD_MAP) {
        SCRIPT_VARS_CLEAR_ALL();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 0;
        g_ScenarioState.timer    = 0;
        if ((g_ScenarioState.flags_01 & 1) != 0 && g_GameArea.last_area_id == AREA_ID_CAMP_ANGEL_TOWER) {
            SYS_ClearFlag(g_SceneFlags, 2);
            SND_SeqStop(0, 0);
            SND_BGMRequest(0x11);
            while (!EMI_IsReady()) {
                SYS_ThreadWait(1);
            }
            SND_BGMPlay(0x11, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        }
    }
    g_ScenarioState.mode = 2;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F7A60 */
#include "overlays/scenario/shared/Scene_ModeRun.inc.c"

/* func_801F7A9C */
MATCH void Scene_CheckCourtyardGuards(void) {
    if ((SYS_TestFlag(g_SceneFlags, 0x3F) == 0) && (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR_COURTYARD)) {
        if (SYS_TestFlag(g_SceneFlags, 0x28) != 0) {
            Scene_TestPartyBehindX(0);
        }
        if (SYS_TestFlag(g_SceneFlags, 0x29) != 0) {
            Scene_TestPartyNearY(0);
        }
        if ((SYS_TestFlag(g_SceneFlags, 7) == 0) || (SYS_TestFlag(g_SceneFlags, 0x34) != 0)) {
            if (SYS_TestFlag(g_SceneFlags, 0x2B) != 0) {
                Scene_CheckGuardSouth(5);
            }
            if (SYS_TestFlag(g_SceneFlags, 0x2C) != 0) {
                Scene_CheckGuardNorth(5);
            }
        }
        Scene_CheckGuard1East(1);
        Scene_CheckGuardAhead(2);
        Scene_TestPartyBandY(3);
        Scene_CheckGuard4Band(4);
        if ((SYS_TestFlag(g_SceneFlags, 7) == 0) || (SYS_TestFlag(g_SceneFlags, 0x34) != 0)) {
            Scene_CheckGuard6West(6);
            Scene_CheckGuard7East(7);
            Scene_TestPartyNearX(8);
        }
        if (SYS_TestFlag(g_SceneFlags, 0x2E) == 0) {
            Scene_CheckGuard9South(9);
            Scene_CheckAlarmTrigger();
            return;
        }
        Scene_CheckAlarmRepeat();
    }
}

/* func_801F7C30 */
MATCH void Scene_ModeIdle(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C38[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: manor courtyard. */

/* func_801F7C38 */
MATCH void Scene_RunManorApproach(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, TO_COORD(0x36), TO_COORD(0x50), AREA_ENTRY_MAP_LOADING);
            break;
        case 1:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] == 8) {
                g_GameFlags |= 6;
                Game_ClearScriptActive();
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                SYS_SetFlag(g_SceneFlags, 4);
            }
            break;
        case 5:
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] == 0x22) {
                Game_ClearScriptActive();
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                SYS_SetFlag(g_SceneFlags, 5);
                SYS_SetFlag(g_SceneFlags, 6);
                g_GameFlags ^= 0xB0;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(0x31), TO_COORD(0x4B),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            }
            break;
        case 7:
            Scene_SetupParty(2);
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] == 0x22) {
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                SYS_SetFlag(g_SceneFlags, 5);
                SYS_SetFlag(g_SceneFlags, 6);
                g_GameFlags ^= 0xB0;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(0x31), TO_COORD(0x4B),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 0x1E) {
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                if (g_Game.party_size == 3) {
                    g_GameFlags ^= 0x80;
                    Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(0x31), TO_COORD(0x4B),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                } else {
                    g_GameFlags ^= 0x80;
                    Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(0x31), TO_COORD(0x4B), 0x8B);
                }
            }
            break;
        case 30: {
            u8* vars;

            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            vars = g_ScriptVars;
            if (vars[0] == 0x64) {
                vars[0]                  = 0;
                g_ScenarioState.sub_step = 0x1F;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                Char_RebuildPartyStats();
                SND_SeqFadeOut(0, 1, 4, 0x1E);
            } else if (vars[0] == 0x65) {
                Game_ClearScriptActive();
                vars[0] = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
        }
        case 31:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 0x20;
            break;
        case 32:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            if (SND_XAIsIdle() != 0) {
                g_ScenarioState.sub_step = 0x21;
            }
            break;
        case 33:
            UI_ModeSet(UI_MODE_LONG_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x22;
            break;
        case 34:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SND_BGMPlay(0x11, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_010, 0x23);
            break;
        case 35:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8068 */
MATCH void Scene_ModeIdleSlot3(void) {
}

/* func_801F8070 */
MATCH void Scene_RunWallInfiltration(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, TO_COORD(44), TO_COORD(67), AREA_ENTRY_MAP_LOADING);
            break;
        case 1:
            if (g_ScriptVars[0] == 8) {
                g_GameFlags |= 0x6;
                Game_ClearScriptActive();
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                SYS_SetFlag(g_SceneFlags, 4);
            }
            break;
        case 5:
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] == 0x22) {
                Game_ClearScriptActive();
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                SYS_SetFlag(g_SceneFlags, 5);
                SYS_SetFlag(g_SceneFlags, 6);
                g_GameFlags ^= 0x80;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(49), TO_COORD(75),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                g_GameArea.request_type = 1;
            }
            break;
        case 7:
            Scene_SetupParty(2);
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] == 0x22) {
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                SYS_SetFlag(g_SceneFlags, 5);
                SYS_SetFlag(g_SceneFlags, 6);
                g_GameFlags ^= 0x80;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(49), TO_COORD(75),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                g_GameArea.request_type = 1;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8264 */
MATCH void Scene_ShowManorBoundary(void) {
    SCENE_SHOW_WARNING_STEP(MSG_SCENA02_062, 0);
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6CF0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: manor area. */

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F82F4 */
MATCH void Scene_RunCourtyardRetreat(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_SetScriptActive();
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_048, 1);
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 0xBE) {
                    g_ScenarioState.sub_step = 2;
                }
                if (g_ScriptVars[0] == 0xBF) {
                    g_ScenarioState.sub_step = 5;
                }
            }
            break;
        case 2:
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 3;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, 0x110000, 0x3E0000, 0x88);
            g_GamePrevSelection = 0x11;
            g_GameFlags |= 0x80;
            break;
        case 3:
            SYS_ClearFlag(g_SceneFlags, 0x24);
            if (SYS_TestFlag(g_SceneFlags, 7)) {
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                SYS_ClearFlag(g_SceneFlags, 0x3E);
                SYS_SetFlag(g_SceneFlags, 0x34);
                SYS_ClearFlag(g_SceneFlags, 0x35);
                SYS_ClearFlag(g_SceneFlags, 9);
                SYS_ClearFlag(g_SceneFlags, 0xA);
                SYS_ClearFlag(g_SceneFlags, 0xB);
            }
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 5:
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            SCENARIO_RETURN_TO_START();
            if (SYS_TestFlag(g_SceneFlags, 0x3A) == 0) {
                g_ScriptVars[1] = 0;
            } else {
                g_ScriptVars[1] = 1;
            }
            break;
    }
}

/* func_801F8538 */
MATCH void Scene_RunGuardCapture(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[2] = 5;
            Scene_SetupParty(6);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0x21) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA02_022, 3);
            }
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2]          = 0;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 4;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, TO_COORD(38), TO_COORD(25),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                g_GamePrevSelection = 0x11;
                g_GameFlags |= 0x80;
            }
            break;
        case 4:
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            SYS_ClearFlag(g_SceneFlags, 0x24);
            if (SYS_TestFlag(g_SceneFlags, 7)) {
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                SYS_ClearFlag(g_SceneFlags, 0x3E);
                SYS_SetFlag(g_SceneFlags, 0x34);
                SYS_ClearFlag(g_SceneFlags, 0x35);
                SYS_ClearFlag(g_SceneFlags, 9);
                SYS_ClearFlag(g_SceneFlags, 0xA);
                SYS_ClearFlag(g_SceneFlags, 0xB);
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D20[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: battle 8. */

#include "shared/Actor_SeedPartySlot.inc.c"

/* Runs the scene script one step per frame, keyed on g_ScenarioState.step. */
/* func_801F8740 */
MATCH void Scene_RunCourtyardGate(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 3) {
                Area_ScrollStartRoute(4);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 8) {
                Game_BattleStartEncounter(TO_COORD(7), TO_COORD(0xE), 0xE);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0xB) {
                Game_BattleStartScripted(BATTLE_ENC_ROCKY);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0xC) {
                g_ScriptVars[2] = 1;
                Scene_SetupParty(0x12);
                g_ScenarioState.sub_step = 4;
                SYS_SetFlag(g_SceneFlags, 7);
                SYS_SetFlag(g_SceneFlags, 0x3E);
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(0x34), TO_COORD(8),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                g_GamePrevSelection = 0x1F;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x31) {
                SYS_SetFlag(g_SceneFlags, 0xC);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                Game_ClearScriptActive();
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 1) {
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 8;
                g_ScenarioState.step     = 8;
            }
            break;
        case 6:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_154, 7);
            break;
        case 7:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 8;
                g_ScenarioState.step     = 8;
            }
            break;
        case 8:
            if (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG) {
                if (!SYS_TestFlag(g_SceneFlags, 9) && (u32)((u16)COORD_INT(g_Game.members[0].pos.x) - 4) < 2 &&
                    COORD_INT(g_Game.members[0].pos.y) < 5 && g_Game.members[0].script_record == 0x42 &&
                    g_Game.members[0].facing == FACING_UP) {
                    Game_SetScriptActive();
                    g_ScriptVars[3] = 1;
                    SYS_SetFlag(g_SceneFlags, 9);
                    g_ScenarioState.sub_step = 9;
                }
                if (!SYS_TestFlag(g_SceneFlags, 0xA) && (u32)((u16)COORD_INT(g_Game.members[0].pos.x) - 8) < 2 &&
                    COORD_INT(g_Game.members[0].pos.y) < 9 && g_Game.members[0].script_record == 0x42 &&
                    g_Game.members[0].facing == FACING_UP) {
                    Game_SetScriptActive();
                    g_ScriptVars[3] = 5;
                    SYS_SetFlag(g_SceneFlags, 0xA);
                    g_ScenarioState.sub_step = 10;
                }
                if (!SYS_TestFlag(g_SceneFlags, 0xB) && (u32)((u16)COORD_INT(g_Game.members[0].pos.x) - 0xC) < 2 &&
                    COORD_INT(g_Game.members[0].pos.y) < 5 && g_Game.members[0].script_record == 0x42 &&
                    g_Game.members[0].facing == FACING_UP) {
                    Game_SetScriptActive();
                    g_ScriptVars[3] = 10;
                    SYS_SetFlag(g_SceneFlags, 0xB);
                    g_ScenarioState.sub_step = 11;
                }
            }
            if (g_ScriptVars[2] == 3) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0x35);
                SYS_SetFlag(g_SceneFlags, 0x3E);
                SYS_ClearFlag(g_SceneFlags, 0x34);
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 9:
            if (g_ScriptVars[3] == 2) {
                Scene_StepCourtyardSwitch();
            }
            break;
        case 10:
            if (g_ScriptVars[3] == 6) {
                Scene_StepCourtyardSwitch();
            }
            break;
        case 11:
            if (g_ScriptVars[3] == 0xB) {
                Scene_StepCourtyardSwitch();
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8C78 */
MATCH void Scene_RunManorEntry(void) {
    u8  slot;
    u8* actor_slot_address;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (!SYS_TestFlag(g_SceneFlags, 0x35)) {
                SND_SeqStop(0, 1);
            }
            SND_SeqStop(0, 0);
            Scene_SetupParty(0x18);
            Area_ScrollStartRoute(5);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x2C6;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x10;
                g_ScenarioState.sub_step                                    = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] != 0xA2) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x1FE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x10;
                g_ScenarioState.sub_step                                    = 3;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        case 3:
            actor_slot_address = &g_ScriptVars[3];
            if (g_SpawnedActors[*actor_slot_address].header.flags != 0) {
                break;
            }
            *actor_slot_address = 0;
            Scene_SetupParty(10);
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 0x63) {
                break;
            }
            g_GameFlags |= 8;
            SND_BGMPlay(0x20, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 5;
            g_GameFlags |= 0x80;
            break;
        case 5:
            if (g_ScriptVars[0] != 0x71) {
                break;
            }
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 0x7E) {
                break;
            }
            g_ScriptVars[2] = 0;
            g_GameFlags ^= 8;
            Game_ScenarioDispatch(0);
            g_ScenarioState.sub_step = 7;
            g_GameFlags ^= 0x80;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x22), TO_COORD(0x26), AREA_ENTRY_MAP_LOADING);
            break;
        case 7:
            SYS_SetFlag(g_SceneFlags, 0x3F);
            Game_ClearScriptActive();
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F9134 */
MATCH void Scene_RunHallAmbush(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_SetScriptActive();
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[2]          = 4;
                g_ScenarioState.sub_step = 3;
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(64), TO_COORD(27), 0x94);
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 9) {
                SYS_SetFlag(g_SceneFlags, 0xF);
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 5:
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] == 1) {
                Area_ScrollStartRoute(0);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 2) {
                Game_BattleStartEncounter(0x200000, 0x260000, 8);
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0x10) {
                Game_BattleStartScripted(BATTLE_ENC_TORAST);
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 0x11) {
                Scene_SetupParty(0x12);
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 0x14) {
                SYS_SetFlag(g_SceneFlags, 0x10);
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6DA0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: cedar woods house. */

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F936C */
MATCH void Scene_CedarWoodsHouseRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0: {
            u8* vars;

            vars = g_ScriptVars;
            if (vars[0] == 0x64) {
                vars[0] = 0;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x14;
            }
            if (vars[0] == 0x65) {
                vars[0]         = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        }
        case 0x14:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            g_ScenarioState.sub_step = 0x15;
            SND_SeqFadeOut(0, 0, 4, 0x1E);
            break;
        case 0x15:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 0x16;
            break;
        case 0x16:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            g_ScenarioState.sub_step = 0x17;
            break;
        case 0x17:
            if (g_Game.party_size == 3) {
                g_ScriptVars[2]          = 5;
                g_ScenarioState.sub_step = 0x18;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x51), TO_COORD(8),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            } else {
                g_ScriptVars[2]          = 5;
                g_ScenarioState.sub_step = 0x18;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x50), TO_COORD(5),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            }
            SND_BGMPlay(7, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        case 0x18:
            if (g_ScriptVars[0] == 1) {
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 2:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScriptVars[0] == 0xC8) {
                g_MenuFontParam          = -2;
                g_ShopScreenType         = 1;
                g_GameMode               = GAME_MODE_SHOP;
                g_MenuStep.step          = 0;
                g_ShopStockParam         = 0;
                g_ScenarioState.sub_step = 3;
            } else if (g_ScriptVars[0] == 0xC9) {
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 7:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScriptVars[0] == 0xC8) {
                g_MenuFontParam          = -2;
                g_ShopScreenType         = 1;
                g_GameMode               = GAME_MODE_SHOP;
                g_MenuStep.step          = 0;
                g_ShopStockParam         = 0;
                g_ScenarioState.sub_step = 3;
            } else if (g_ScriptVars[0] == 0xC9) {
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SCRIPT_VARS_CLEAR_ALL();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 8:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SCRIPT_VARS_CLEAR_ALL();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6E08[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: battle 9. */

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

/* scena02: battle 10. */

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F9800 */
MATCH void Scene_RunGalleryFight(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(6);
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0x2B) {
                Game_BattleStartEncounter(TO_COORD(0x10), TO_COORD(7), 0xA);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2BA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x260;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                g_ScenarioState.sub_step                                    = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0x2F) {
                Game_BattleStartScripted(BATTLE_ENC_GALTEL);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x30) {
                Scene_SetupParty(0x16);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                g_ScenarioState.sub_step                                    = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x31) {
                SYS_SetFlag(g_SceneFlags, 0x12);
                SYS_SetFlag(g_SceneFlags, 0x13);
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6E40[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: battle 11. */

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

/* scena02: manor cutscene. */

/* func_801F9EA4 */
MATCH void Scene_ManorCutsceneRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0: {
            u8* vars;

            vars = g_ScriptVars;
            if (vars[0] == 5) {
                vars[0]         = 0;
                g_ScriptVars[2] = 2;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 1;
            }
            if (vars[0] == 6) {
                vars[0]         = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        }
        case 1:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            g_ScenarioState.sub_step = 2;
            SND_SeqFadeOut(0, 0, 4, 0x1E);
            break;
        case 2:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_Game.party_size == 3) {
                g_ScenarioState.sub_step = 5;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x5E), TO_COORD(0x49), 0x8E);
            } else if (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG) {
                g_ScenarioState.sub_step = 5;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x5E), TO_COORD(0x49), 0x8C);
            } else {
                g_ScenarioState.sub_step = 5;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x5E), TO_COORD(0x49), 0x8D);
            }
            SND_BGMPlay(0x21, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        case 5:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 10:
            Game_SetScriptActive();
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 0x18);
            Scene_SetupParty(0x11);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[2]          = 4;
                g_ScenarioState.sub_step = 0xC;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x5C), TO_COORD(0x48), 0x93);
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 5) {
                if ((g_UIMessageState.flags & 2) != 0) {
                    SND_SeqFadeOut(0, 0, 4, 0x1E);
                    Char_RebuildPartyStats();
                    g_ScenarioState.sub_step = 0;
                    g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                }
            }
            if (g_ScriptVars[0] == 6) {
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6EA8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: manor roof. */

/* func_801FA1F0 */
MATCH void Scene_ManorRoofRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_ROOF, TO_COORD(0x38), TO_COORD(7), AREA_ENTRY_MAP_LOADING);
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 6) {
                Area_ScrollStartRoute(0);
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 7) {
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 7;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_ROOF, TO_COORD(0x37), TO_COORD(9),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 9) {
                SYS_SetFlag(g_SceneFlags, 0x15);
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 15:
            if (g_Game.members[1].u.field.mode.unsigned_value != 7) {
                Scene_SetupParty(2);
                g_ScenarioState.sub_step = 0x10;
            }
            break;
        case 16:
            if (g_ScriptVars[0] == 2) {
                g_ScriptVars[2] = 1;
                Scene_RunScenario(0);
                g_ScenarioState.sub_step = 0x11;
                SYS_SetFlag(g_SceneFlags, 1);
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_ROOF, TO_COORD(0x28), TO_COORD(7),
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            }
            break;
        case 17:
            if (g_ScriptVars[0] == 0x12) {
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                Area_ScrollStartRoute(1);
                g_ScenarioState.sub_step = 0x12;
            }
            break;
        case 18:
            if (g_ScriptVars[0] == 0x17) {
                if (Camera_TurnZ(0x5A, 2) == 0) {
                    g_ScenarioState.sub_step = 0x13;
                    g_ScriptVars[3]          = 0;
                }
            }
            break;
        case 19:
            if (++g_ScriptVars[3] == 6) {
                g_ScriptVars[3]          = 0;
                g_ScriptVars[0]          = 0x18;
                g_ScenarioState.sub_step = 0x14;
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 0x18) {
                if (Camera_TurnZ(0x28, -2) == 0) {
                    g_ScenarioState.sub_step = 0x15;
                }
            }
            break;
        case 21:
            if (g_ScriptVars[0] == 0x1A) {
                g_ScriptVars[2]          = 2;
                g_ScenarioState.sub_step = 0x16;
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_ROOF, TO_COORD(0x27), TO_COORD(9),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 7) {
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 3:
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6F08[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: balio sunder. */

/* func_801FA548 */
MATCH void Scene_RunMcneilHeist(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SND_SeqStop(0, 0);
            SND_BGMPlay(0x25, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_020, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] == 1) {
                Scene_SetupParty(5);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 6) {
                SND_SeqStop(0, 1);
                g_ScenarioState.sub_step = 4;
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0xE) {
                SND_XAStartStream(1, 1);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                g_ScriptVars[1]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            Scene_ShakeManorCamera(0xA);
            if (g_ScriptVars[0] == 0x14) {
                g_AreaCameraRefreshCount = 2;
                g_AreaCameraOffsetY      = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScriptVars[0]          = 0x15;
                g_ScenarioState.sub_step = 0xF;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            }
            break;
        case 15:
            if (g_ScriptVars[0] == 0x19) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                UI_ModeSet(UI_MODE_LONG_WHITE_OUT);
                g_ScenarioState.sub_step = 0x10;
            }
            break;
        case 16:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]          = 0x1A;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x11;
            }
            break;
        case 17:
            if (g_ScriptVars[0] == 0x1B) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_LONG_WHITE_IN);
                g_ScenarioState.sub_step = 0x12;
                Game_BattleStartEncounter(0x1C0000, 0x5B0000, 0xC);
                g_ScriptVars[0] = 0x1C;
            }
            break;
        case 18:
            if (g_ScriptVars[0] == 0x1D) {
                Game_BattleStartScripted(BATTLE_ENC_AMALGAM);
                g_ScenarioState.sub_step = 0x13;
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0x23) {
                SND_SeqStop(0, 0);
                SND_SeqStop(0, 1);
                Scene_SetupParty(6);
                g_ScenarioState.sub_step = 0x14;
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 0x2B) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x15;
            }
            break;
        case 21:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x16;
            }
            break;
        case 22:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_041, 0x17);
            break;
        case 23:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x18;
            SYS_SetFlag(g_SceneFlags, 0x36);
            Game_RequestAreaChange(AREA_ID_MCNEIL, 0x200000, 0x160000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_GamePrevSelection = 1;
            break;
        case 24:
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 0x19;
            break;
        case 25:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x1A;
            }
            break;
        case 26:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x1B;
            }
            break;
        case 27:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_056, 0x1C);
            break;
        case 28:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[2] = 6;
            g_ScenarioFlags ^= 1;
            g_ScenarioState.sub_step = 0x1D;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, 0x530000, 0x230000, AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            break;
        case 29:
            if (g_ScriptVars[0] == 6) {
                Char_RebuildPartyStats();
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* func_801FAA68 */
MATCH void Scene_RunFarmReturn(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 2) {
                SYS_SetFlag(g_SceneFlags, 0x1A);
                Scene_SetupParty(2);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 4) {
                g_ScriptVars[1] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 5:
            g_ScenarioState.sub_step = 6;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            SND_SeqStop(0, 0);
            g_ScriptVars[2] = 1;
            Game_RequestAreaChange(AREA_ID_FARM, TO_COORD(6), TO_COORD(84), AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            break;
        case 6:
            if (g_ScriptVars[0] == 0x11) {
                SYS_SetFlag(g_SceneFlags, 0x1C);
                SYS_SetFlag(g_SceneFlags, 0x38);
                SYS_SetFlag(g_SceneFlags, 0x1B);
                g_ScenarioState.sub_step = 7;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
            }
            break;
        case 7:
            if (g_GameArea.cell_type == 0) {
                SND_BGMPlay(16, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScriptVars[0] = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* func_801FAC54 */
MATCH void Scene_RunCabinAttack(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 10:
            g_ScenarioState.sub_step = 0xB;
            SYS_SetFlag(g_SceneFlags, 0x1D);
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER, TO_COORD(0x20), TO_COORD(0x11),
                                   AREA_ENTRY_MAP_LOADING);
            break;
        case 11:
            UI_ModeSet(UI_MODE_SLOW_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0] = 1;
            Area_ScrollStartRoute(0);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x4D0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x2B0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xB4;
                g_ScenarioState.sub_step                                    = 0xD;
            }
            break;
        case 13:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x40;
                g_ScenarioState.sub_step                                    = 0xE;
            }
            break;
        case 14:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            g_GameFlags |= 8;
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SND_SeqStop(0, 0);
            SND_BGMPlay(0xD, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 0x10;
            g_ScriptVars[0]          = 0x1E;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER, TO_COORD(0x22), TO_COORD(0x11),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GamePrevSelection = 0xD;
            break;
        case 16:
            if (g_ScriptVars[0] != 0x27) {
                break;
            }
            Game_BattleStartEncounter(TO_COORD(0x1E), TO_COORD(0x11), 0xD);
            Game_BattleStartScripted(BATTLE_ENC_BALIO_SUNDER_CAPTURE);
            g_ScenarioState.sub_step = 0x11;
            break;
        case 17:
            if (g_ScriptVars[0] != 0x3C) {
                break;
            }
            SCENARIO_RETURN_TO_START();
            g_ScriptVars[2] = 0;
            SYS_SetFlag(g_SceneFlags, 0x1E);
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BUNYAN, TO_COORD(0x4F), TO_COORD(0x1A), AREA_ENTRY_MAP_LOADING);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 18:
        case 19:
        case 20:
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB0E8 */
MATCH void Scene_ModeIdleSlot20(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6FD0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: one object of the overlay link; its role is not known yet. */

/* func_801FB0F0 */
MATCH void Scene_RunBunyanRecovery(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            SND_BGMPlay(15, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_AreaCameraMoving != 0 || g_ScriptVars[0] != 3) {
                break;
            }
            Char_RebuildPartyStats();
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 0x1F);
            g_ScriptVars[0] = 0;
            g_ScriptVars[1] = 0;
            g_ScriptVars[3] = 0;
            g_GameFlags |= 0x80;
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 5:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_SLOW_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (!WINDOW_EFFECT_BUSY()) {
                g_ScriptVars[0]          = 2;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 0x0F) {
                SYS_SetFlag(g_SceneFlags, 0x20);
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                g_GameFlags ^= 0x80;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
                Scene_RequestChapterAdvance();
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB2F8 */
MATCH void Scene_ModeIdleSlot22(void) {
}

/* func_801FB300 */
MATCH void Scene_GrantManorZenny(void) {
    u8* step = &g_ScenarioState.sub_step;

    if (*step == 0) {
        Party_AddZenny(0x32, 0);
        SYS_SetFlag(g_SceneFlags, 0x23);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        Game_ClearScriptActive();
        *step                = 0;
        g_ScenarioState.step = 0;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB36C */
MATCH void Scene_RunGuardBribe(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_101, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0] = 1;
            switch (g_SaveData.party.order[PARTY_ORDER_FIELD][0]) {
                case CHAR_ID_RYU_YOUNG:
                    Scene_SetupParty(0xC);
                    break;
                case CHAR_ID_TEEPO:
                    Scene_SetupParty(0x1C);
                    break;
                case CHAR_ID_REI:
                    Scene_SetupParty(0x1B);
                    break;
            }
            g_ScenarioState.sub_step = 2;
            break;
        case 2: {
            u8* vars;

            vars = g_ScriptVars;
            switch (vars[0]) {
                case 8:
                    if ((u8)Party_SpendZenny(0x32, 0) != 0) {
                        vars[0] = 9;
                        SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                        Game_ClearScriptActive();
                        SCENARIO_RETURN_TO_START();
                        SYS_SetFlag(g_SceneFlags, 0x24);
                        SYS_SetFlag(g_SceneFlags, 0x25);
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                    } else {
                        SCENARIO_MESSAGE_WAIT(MSG_SCENA02_109, 3);
                    }
                    break;
                case 0xF:
                    SCENARIO_MESSAGE_WAIT(MSG_SCENA02_108, 4);
                    break;
            }
            break;
        }
        case 10:
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12: {
            u8* vars;

            vars = g_ScriptVars;
            switch (vars[0]) {
                case 8:
                    if ((u8)Party_SpendZenny(0x32, 0) != 0) {
                        vars[0] = 9;
                        SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                        Game_ClearScriptActive();
                        SCENARIO_RETURN_TO_START();
                        SYS_SetFlag(g_SceneFlags, 0x24);
                        SYS_SetFlag(g_SceneFlags, 0x25);
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                    } else {
                        SCENARIO_MESSAGE_WAIT(MSG_SCENA02_109, 0xD);
                    }
                    break;
                case 0xF:
                    SCENARIO_MESSAGE_WAIT(MSG_SCENA02_108, 4);
                    break;
            }
            break;
        }
        case 3:
        case 4:
        case 13:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0] = 0x10;
            g_ScriptVars[1] = 1;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            SYS_SetFlag(g_SceneFlags, 0x3A);
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 20: {
            u8* state;
            u8* vars;

            state = &g_GameRequest;
            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            vars = g_ScriptVars;
            switch (vars[0]) {
                case 8:
                    if ((u8)Party_SpendZenny(0x32, 0) != 0) {
                        vars[0]         = 9;
                        g_ScriptVars[1] = 0;
                        g_ScriptVars[2] = 0;
                        g_ScriptVars[3] = 0;
                        Game_ClearScriptActive();
                        SCENARIO_RETURN_TO_START();
                        SYS_SetFlag(g_SceneFlags, 0x24);
                        SYS_SetFlag(g_SceneFlags, 0x25);
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                    } else {
                        UI_MessageStartArea(MSG_SCENA02_109);
                        *state                   = GAME_REQUEST_MESSAGE;
                        g_ScenarioState.sub_step = 0xD;
                    }
                    break;
                case 0xF:
                    UI_MessageStartArea(MSG_SCENA02_108);
                    *state                   = GAME_REQUEST_MESSAGE;
                    g_ScenarioState.sub_step = 4;
                    break;
            }
            break;
        }
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F7048[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena02: scenario triggers. */

static void Scene_SeedManorActor(s32 script_id);
static void Scene_SeedAlarmActor(s32 script_id);

/* func_801FB6C4 */
MATCH void Scene_RunWalletEvent(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[0] = 0x15;
            SYS_SetFlag(g_SceneFlags, 0x27);
            Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0x16) {
                SCRIPT_VARS_CLEAR_ALL();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 10:
            g_ScriptVars[0] = 0x14;
            SYS_SetFlag(g_SceneFlags, 0x26);
            Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0);
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            SCENARIO_RETURN_TO_START();
            break;
        case 15:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_115, 16);
            break;
        case 16:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SeedManorActor(145);
                g_ScenarioState.sub_step = 17;
                g_ScriptVars[0]          = 0x19;
            }
            break;
        case 17:
            if (g_ScriptVars[0] == 0x1A) {
                SCRIPT_VARS_CLEAR_ALL();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* func_801FB868 */
MATCH void Scene_RunManorAlarm(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0B));
            g_ScenarioState.sub_step = 1;
            break;
        case 1: {
            u8* counter;

            counter = &g_ScriptVars[3];
            if (*counter == 0x4B) {
                Area_ScrollStartRoute(2);
                Scene_SetupParty(0xF);
                g_ScenarioState.sub_step = 2;
            }
            (*counter)++;
            break;
        }
        case 2:
            if (g_ScriptVars[0] == 0x27 && g_AreaCameraMoving == 0) {
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 5:
            g_ScriptVars[0] = 0x37;
            switch (g_SaveData.party.order[PARTY_ORDER_FIELD][0]) {
                case CHAR_ID_RYU_YOUNG:
                    Scene_SetupParty(0x10);
                    break;
                case CHAR_ID_TEEPO:
                    Scene_SetupParty(0x1A);
                    break;
                case CHAR_ID_REI:
                    Scene_SetupParty(0x19);
                    break;
            }
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] == 0x39) {
                Scene_SeedManorActor(0x92);
                g_ScenarioState.sub_step = 7;
                g_ScriptVars[0]          = 0x3A;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 0x3C) {
                SYS_SetFlag(g_SceneFlags, 0x2F);
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 15:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_127, 0xB);
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 20:
            Scene_SeedAlarmActor(0x99);
            SND_SeqStop(0, 0);
            g_ScriptVars[0] = 0x41;
            Scene_SetupParty(0x11);
            Area_ScrollStartRoute(3);
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            if (g_ScriptVars[0] == 0x47) {
                Game_BattleStartEncounter(TO_COORD(64), TO_COORD_HALF(39), 0xF);
                Game_BattleStartScripted(BATTLE_ENC_POOCH);
                g_ScenarioState.sub_step = 0x18;
            }
            break;
        case 24:
            if (g_ScriptVars[0] == 0x4B) {
                SYS_SetFlag(g_SceneFlags, 0x30);
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 25:
            switch (g_Game.members[0].facing) {
                case FACING_UP_LEFT:
                    Scene_SetupParty(0x16);
                    g_ScenarioState.sub_step = 0x1A;
                    break;
                case FACING_UP:
                    Scene_SetupParty(0x14);
                    g_ScenarioState.sub_step = 0x1A;
                    break;
                case FACING_UP_RIGHT:
                    Scene_SetupParty(0x17);
                    g_ScenarioState.sub_step = 0x1A;
                    break;
                case FACING_RIGHT:
                    Scene_SetupParty(0x13);
                    g_ScenarioState.sub_step = 0x1A;
                    break;
                case FACING_LEFT:
                    Scene_SetupParty(0x15);
                    g_ScenarioState.sub_step = 0x1A;
                    break;
            }
            break;
        case 26:
            if (g_ScriptVars[0] == 0x51) {
                SYS_SetFlag(g_SceneFlags, 0x32);
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 30: {
            u8* counter;

            counter = &g_ScriptVars[3];
            if (++*counter >= 0x10) {
                *counter = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
        }
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FBC6C */
MATCH void Scene_RunManorRest(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            UI_MessageStartArea(MSG_SCENA02_111);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;

        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0;
                goto reset;
            }
            break;

        case 2:
        case 3:
        case 4:
            break;

        case 5:
            if ((g_UIMessageState.flags & 2) != 0) {
                if (g_ScriptVars[0] == 0x5A) {
                    g_ScriptVars[0] = 0;
                    goto reset;
                }
                if (g_ScriptVars[0] != 0x5B) {
                    break;
                }
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 20;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            }
            break;

        case 6:
        case 7:
        case 8:
        case 9:
            break;

        case 20:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                Char_RebuildPartyStats();
                g_ScenarioState.sub_step = 21;
                SND_BGMPause(0x21);
            }
            break;

        case 21:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 22;
            break;

        case 22:
            if (SND_XAIsIdle()) {
                SND_BGMResume(0x21);
                g_ScenarioState.sub_step = 23;
            }
            break;

        case 23:
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 24;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(73), TO_COORD(10), 0x99);
            break;

        case 24:
            if ((g_UIMessageState.flags & 2) != 0) {
                if (g_ScriptVars[0] == 0x5C) {
                    g_MenuFontParam          = -2;
                    g_ShopScreenType         = 1;
                    g_GameMode               = GAME_MODE_SHOP;
                    g_MenuStep.step          = 0;
                    g_ShopStockParam         = 0;
                    g_ScenarioState.sub_step = 25;
                    break;
                }
                if (g_ScriptVars[0] == 0x5D) {
                    goto reset;
                }
            }
            break;

        case 25:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                goto reset;
            }
            break;

        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 0x5C) {
                    g_MenuFontParam          = -2;
                    g_ShopScreenType         = 1;
                    g_GameMode               = GAME_MODE_SHOP;
                    g_MenuStep.step          = 0;
                    g_ShopStockParam         = 0;
                    g_ScenarioState.sub_step = 25;
                    break;
                }
                if (g_ScriptVars[0] != 0x5D) {
                    break;
                }
                g_ScriptVars[0] = 0;
                goto reset;
            }
            break;

        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            break;
    }
    return;

reset:
    g_ScriptVars[1] = 0;
    g_ScriptVars[2] = 0;
    g_ScriptVars[3] = 0;
    Game_ClearScriptActive();
    SCENARIO_RETURN_TO_START();
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

static void Scene_TriggerGuardCapture(void);

/* func_801FBF24 */
MATCH void Scene_StepCourtyardSwitch(void) {
    u8* state;

    state = &g_ScriptVars[2];
    if (*state == 3) {
        Game_SetScriptActive();
        return;
    }
    Game_ClearScriptActive();
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 8;
    *state += 1;
}

/* func_801FBF94 */
MATCH void Scene_TestPartyNearY(u8 actor_id) {
    SCENA02_TRIGGER_NEAR_Y(actor_id, TO_COORD(1) + COORD_HALF, TO_COORD(5));
}

/* func_801FC044 */
MATCH void Scene_TestPartyBehindX(u8 actor_id) {
    SCENA02_TRIGGER_BEHIND_X(actor_id, TO_COORD(4), TO_COORD(1) + COORD_HALF);
}

/* func_801FC0F4 */
MATCH void Scene_CheckGuardSouth(u8 actor_id) {
    if (g_GameArea.cell_type == 0) {
        if (g_Actors[actor_id].pos.x.fixed + TO_COORD(1) + COORD_HALF >= g_Game.members[0].pos.x.fixed &&
            g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed - TO_COORD(1) - COORD_HALF &&
            g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed + TO_COORD(1) &&
            g_Actors[actor_id].pos.y.fixed + TO_COORD(4) >= g_Game.members[0].pos.y.fixed) {
            Scene_TriggerGuardCapture();
        }
    }
}

/* func_801FC1A4 */
MATCH void Scene_CheckGuardNorth(u8 actor_id) {
    if (g_GameArea.cell_type == 0) {
        if (g_Actors[actor_id].pos.y.fixed + TO_COORD(1) >= g_Game.members[0].pos.y.fixed &&
            g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed - TO_COORD(4) &&
            g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed - TO_COORD(1) - COORD_HALF &&
            g_Actors[actor_id].pos.x.fixed + TO_COORD(1) + COORD_HALF >= g_Game.members[0].pos.x.fixed) {
            Scene_TriggerGuardCapture();
        }
    }
}

/* func_801FC25C */
MATCH void Scene_CheckGuard1East(u8 actor_id) {
    SCENA02_TRIGGER_NEAR_Y(actor_id, TO_COORD(2), TO_COORD(6));
}

/* func_801FC308 */
MATCH void Scene_CheckGuardAhead(u8 actor_id) {
    if (g_GameArea.cell_type == 0) {
        if (g_Game.members[0].pos.y.fixed <= g_Actors[actor_id].pos.y.fixed &&
            g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed - TO_COORD(5) &&
            g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed - TO_COORD(1) &&
            g_Actors[actor_id].pos.x.fixed + TO_COORD(1) >= g_Game.members[0].pos.x.fixed) {
            Scene_TriggerGuardCapture();
        }
    }
}

/* func_801FC3B4 */
MATCH void Scene_CheckGuard6West(s32 actor_id) {
    SCENA02_TRIGGER_BEHIND_X(actor_id & BYTE_MASK, TO_COORD(4) + COORD_HALF, TO_COORD(1) + COORD_HALF);
}

/* func_801FC46C */
MATCH void Scene_CheckGuard7East(u8 actor_id) {
    SCENA02_TRIGGER_NEAR_Y(actor_id, TO_COORD(1), TO_COORD(4));
}

/* func_801FC518 */
MATCH void Scene_TestPartyBandY(s32 actor_id) {
    SCENA02_TRIGGER_BAND_Y(actor_id & BYTE_MASK, TO_COORD(2) + COORD_HALF, TO_COORD(2), TO_COORD(4));
}

/* func_801FC5D0 */
MATCH void Scene_CheckGuard4Band(s32 actor_id) {
    SCENA02_TRIGGER_BAND_Y(actor_id & BYTE_MASK, TO_COORD(1) + COORD_HALF, TO_COORD(1), TO_COORD(3));
}

/* func_801FC688 */
MATCH void Scene_TestPartyNearX(u8 actor_id) {
    SCENA02_TRIGGER_NEAR_X(actor_id, TO_COORD(1), TO_COORD(5));
}

/* func_801FC734 */
MATCH void Scene_CheckGuard9South(u8 actor_id) {
    SCENA02_TRIGGER_NEAR_X(actor_id, TO_COORD(1) + COORD_HALF, TO_COORD(4));
}

/* func_801FC7E4 */
MATCH void Scene_CheckAlarmTrigger(void) {
    if ((g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG) ||
        (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_TEEPO)) {
        if (((u16)(COORD_INT(g_Game.members[0].pos.x) - 0x44) < 2) && (COORD_INT(g_Game.members[0].pos.y) == 0x3F) &&
            (g_Game.members[0].script_record == 0x42) && (g_Game.members[0].facing == FACING_UP)) {
            SCENA02_START_SCRIPT_1A();
        }
        if (COORD_INT(g_Game.members[0].pos.x) == 0x46) {
            if ((COORD_INT(g_Game.members[0].pos.y) == 0x3E) && (g_Game.members[0].script_record == 0x45) &&
                (g_Game.members[0].facing == FACING_LEFT)) {
                SCENA02_START_SCRIPT_1A();
            }
        }
        if ((COORD_INT(g_Game.members[0].pos.x) == 0x44) && (COORD_INT(g_Game.members[0].pos.y) == 0x3E) &&
            (g_Game.members[0].script_record == 0x43) && (g_Game.members[0].facing == FACING_RIGHT)) {
            SCENA02_START_SCRIPT_1A();
        }
    }
}

/* func_801FC9CC */
MATCH void Scene_CheckAlarmRepeat(void) {
    if (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG ||
        g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_TEEPO) {
        if ((u32)((u16)COORD_INT(g_Game.members[0].pos.x) - 0x44) < 2 && COORD_INT(g_Game.members[0].pos.y) == 0x3F &&
            g_Game.members[0].script_record == 0x42 && g_Game.members[0].facing == FACING_UP) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0B));
            g_ScenarioState.sub_step = 0x1E;
            g_ScenarioState.step     = 0x1A;
        }
        if (COORD_INT(g_Game.members[0].pos.x) == 0x46) {
            if (COORD_INT(g_Game.members[0].pos.y) == 0x3E && g_Game.members[0].script_record == 0x45 &&
                g_Game.members[0].facing == FACING_LEFT) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0B));
                g_ScenarioState.sub_step = 0x1E;
                g_ScenarioState.step     = 0x1A;
            }
        }
        if (COORD_INT(g_Game.members[0].pos.x) == 0x44 && COORD_INT(g_Game.members[0].pos.y) == 0x3E &&
            g_Game.members[0].script_record == 0x43 && g_Game.members[0].facing == FACING_RIGHT) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0B));
            g_ScenarioState.sub_step = 0x1E;
            g_ScenarioState.step     = 0x1A;
        }
    }
}

/* func_801FCB54 */
MATCH static void Scene_TriggerGuardCapture(void) {
    g_ScriptVars[0]          = 31;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 7;
}

/* func_801FCB94 */
MATCH static void Scene_ResetAlarmState(void) {
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}

/* func_801FCBDC */
MATCH void Scene_ShakeManorCamera(s32 delta) {
    u8* state;
    s32 amount;
    s32 amount_2;
    u8  frame;
    u8  frame_2;

    state = &g_ScriptVars[1];
    switch (*state) {
        case 0:
            amount                   = delta & BYTE_MASK;
            g_AreaCameraRefreshCount = 2;
            frame                    = g_ScriptVars[3] + 1;
            g_ScriptVars[3]          = frame;
            g_AreaCameraOffsetY      = g_AreaCameraOffsetY + amount;
            g_AreaCameraOffsetY      = g_AreaCameraOffsetX + amount;
            if (frame == 2) {
                g_AreaCameraOffsetY      = 0;
                g_AreaCameraOffsetX      = 0;
                g_AreaCameraRefreshCount = 2;
                *state                   = 1;
                g_ScriptVars[3]          = 0;
                return;
            }
            return;
        case 1:
            amount_2                 = delta & BYTE_MASK;
            g_AreaCameraRefreshCount = 2;
            frame_2                  = g_ScriptVars[3] + 1;
            g_ScriptVars[3]          = frame_2;
            g_AreaCameraOffsetY      = g_AreaCameraOffsetY - amount_2;
            g_AreaCameraOffsetY      = g_AreaCameraOffsetX + amount_2;
            if (frame_2 == 2) {
                g_AreaCameraOffsetY      = 0;
                g_AreaCameraOffsetX      = 0;
                g_AreaCameraRefreshCount = 2;
                g_ScriptVars[3]          = 0;
                *state                   = 0;
            }
            break;
    }
}

/* Give the lead party member a field actor of type 6: claim a free slot and seed its row from the member. */
/* func_801FCD14 */
MATCH static void Scene_SeedManorActor(s32 script_id){
    ACTOR_SEED_PARTY_SLOT(0, g_PartySlotSelection, 6, script_id + 112)}

/* Give the lead party member a field actor of type 25: claim a free slot and seed its row from the member. */
/* func_801FCECC */
MATCH
    static void Scene_SeedAlarmActor(s32 script_id){ACTOR_SEED_PARTY_SLOT(0, g_PartySlotSelection, 25, script_id + 104)}

/* func_801FD084 */
MATCH void Scene_DispatchManorActor(Actor* record) {
    g_SceneManorActorHandlers[record->callback_index](record, &g_Scenario2Flags);
}

/* func_801FD0C4 */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801FD0CC */
MATCH void Scene_BeginManorShop(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 7;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.step     = 11;
}

/* func_801FD114 */
MATCH void Scene_BeginWoodsShop(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 2;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.step     = 11;
}

/* func_801FD15C */
MATCH void Scene_ActorIdleSlot3(void) {
}

/* func_801FD164 */
MATCH void Scene_BeginWallClimb(void) {
    if (SYS_TestFlag(g_SceneFlags, 5) == 0) {
        g_GameFlags ^= 0x36;
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 5;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScenarioState.step     = 4;
    }
}

/* func_801FD1DC */
MATCH void Scene_BeginSideClimb(void) {
    if (SYS_TestFlag(g_SceneFlags, 5) == 0) {
        g_GameFlags ^= 0x36;
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 7;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScenarioState.step     = 4;
    }
}

/* func_801FD254 */
MATCH void Scene_FlagFirstSwitch(void) {
    g_ScriptVars[1] = 1;
}

/* func_801FD268 */
MATCH void Scene_FlagSecondSwitch(void) {
    g_ScriptVars[2] = 1;
}

/* func_801FD27C */
MATCH void Scene_MarkGuardSignal(void) {
    g_ScriptVars[1] = 1;
}

/* func_801FD290 */
MATCH void Scene_MarkManorHall(void) {
    SYS_SetFlag(g_SceneFlags, 0xDU);
}

/* func_801FD2B8 */
MATCH void Scene_MarkManorVault(void) {
    SYS_SetFlag(g_SceneFlags, 0xEU);
}

/* func_801FD2E0 */
MATCH void Scene_BeginGuardCapture(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 1;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 7;
}

/* func_801FD330 */
MATCH void Scene_BeginWoodsRest(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 11;
}

/* func_801FD374 */
MATCH void Scene_BeginWoodsSleep(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 5;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.step     = 11;
}

/* func_801FD3BC */
MATCH void Scene_EnterCourtyardGate(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 20;
    g_ScenarioState.sub_step = 20;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.step     = 2;
}

/* func_801FD40C */
MATCH void Scene_ManorCutsceneBegin(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 15;
}

/* func_801FD450 */
MATCH void Scene_OpenRoofHatch(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0xF;
    g_ScenarioState.step     = 0x10;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
}

/* func_801FD490 */
MATCH void Scene_BeginFarmReturn(void) {
    Game_SetScriptActive();
    SCRIPT_VARS_CLEAR_ALL();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 18;
}

/* func_801FD4E4 */
MATCH void Scene_ActorIdleSlot18(void) {
}

/* func_801FD4EC */
MATCH void Scene_BeginManorCamp(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x1e;
    SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
    g_ScenarioState.step = 2;
}

/* func_801FD53C */
MATCH void Scene_OpenManorShop(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0xA;
    g_ScenarioState.step     = 0x1B;
}

/* func_801FD574 */
MATCH void Scene_BeginManorZenny(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 0x17;
}

/* func_801FD5A8 */
MATCH void Scene_ReturnManorWallet(void) {
    Game_SetScriptActive();
    SCRIPT_VARS_CLEAR_ALL();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 25;
}

/* func_801FD5FC */
MATCH void Scene_TakeManorWallet(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 10;
    SCRIPT_VARS_CLEAR_ALL();
    g_ScenarioState.step = 25;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
}

/* func_801FD65C */
MATCH void Scene_MarkAlarmCleared(void) {
    SYS_SetFlag(g_SceneFlags, 0x31U);
}

/* func_801FD684 */
MATCH void Scene_DistractManorGuard(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x19;
    g_ScenarioState.step     = 0x1A;
}

/* func_801FD6BC */
MATCH void Scene_BeginManorRest(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 5;
    g_ScenarioState.step     = 0x1B;
}

/* func_801FD6F4 */
MATCH s8 Scene_CheckNever(s32 x, s32 y) {
    return 0;
}

/* func_801FD6FC */
MATCH void Scene_ReturnMemberSkills(u8 character) {
    u8* ability;
    u8  i;

    ability = g_SaveData.characters[character].abilities.skill;
    for (i = 0; i < 10; i++) {
        if (*ability != 0) {
            Char_AbilityAdd(*ability, 0, 1, 0);
            *ability = 0;
        }
        ability++;
    }
}

/* Starts the scene script for the trigger cell at (x, y) in the current area; returns 1 when one starts. */
/* func_801FD780 */
MATCH s8 Scene_CheckManorStep(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_CEDAR_WOODS_BUNYAN && SYS_TestFlag(g_SceneFlags, 0x1F) &&
        !SYS_TestFlag(g_SceneFlags, 0x20) && (u32)(x - TO_COORD_HALF(85)) <= TO_COORD(1) &&
        (u32)(y - TO_COORD(28)) <= TO_COORD_HALF(1)) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 5;
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.step     = 0x15;
        g_AreaDrawFlags          = 0;
        Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BUNYAN, TO_COORD(51), TO_COORD(20),
                               AREA_ENTRY_MAP_LOADING | FACING_UP);
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR_AREA) {
        if (!SYS_TestFlag(g_SceneFlags, 0x19) && y > TO_COORD(81) && (u32)(x - TO_COORD(54)) <= TO_COORD_HALF(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 5;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR_COURTYARD) {
        if (SYS_TestFlag(g_SceneFlags, 0x32)) {
            if (!SYS_TestFlag(g_SceneFlags, 7)) {
                if (y == TO_COORD(8) && (u32)(x - TO_COORD(52)) <= TO_COORD_HALF(1)) {
                    g_ScriptVars[2]          = 0;
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 8;
                    Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(7), TO_COORD(13),
                                           AREA_ENTRY_MAP_LOADING);
                }
            } else if (SYS_TestFlag(g_SceneFlags, 0x34) && !SYS_TestFlag(g_SceneFlags, 0x35) && y == TO_COORD(8) &&
                       (u32)(x - TO_COORD(52)) <= TO_COORD_HALF(1)) {
                g_ScenarioState.sub_step = 5;
                g_ScriptVars[2]          = 0;
                g_ScenarioState.step     = 8;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(7), TO_COORD(13),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GamePrevSelection = 0x1F;
            }
        }
        if (g_GameArea.cell_type == 1 && SYS_TestFlag(g_SceneFlags, 0x34) && !SYS_TestFlag(g_SceneFlags, 0x35) &&
            x >= TO_COORD(5)) {
            if (x <= TO_COORD(9) && y > TO_COORD(15)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 6;
                g_ScenarioState.step     = 8;
                return 1;
            }
        }
        if (SYS_TestFlag(g_SceneFlags, 7) && !SYS_TestFlag(g_SceneFlags, 0x34) &&
            (y == TO_COORD(50) || y == TO_COORD_HALF(50)) && (u32)(x - TO_COORD(29)) <= TO_COORD(3)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0xA0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 9;
            return 1;
        }
        if ((x == TO_COORD(53) || x == TO_COORD_HALF(53)) && (u32)(y - TO_COORD(76)) <= TO_COORD_HALF(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 6;
            return 1;
        }
        if ((y == TO_COORD(76) || y == TO_COORD_HALF(76)) && (u32)(x - TO_COORD(37)) <= TO_COORD_HALF(2)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0xF;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.step     = 0x19;
            return 1;
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x2F) && (u32)(x - TO_COORD(48)) <= TO_COORD(2) &&
            (y == TO_COORD(42) || y == TO_COORD_HALF(41))) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScenarioState.step     = 0x1A;
            return 1;
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x30)) {
            if ((u32)(x - TO_COORD(49)) <= TO_COORD(1) && (y == TO_COORD(37) || y == TO_COORD_HALF(36))) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0xF;
                g_ScenarioState.step     = 0x1A;
                return 1;
            }
            if ((x == TO_COORD(59) || x == TO_COORD_HALF(59)) && (u32)(y - TO_COORD(38)) <= TO_COORD_HALF(3)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0x14;
                g_ScenarioState.step     = 0x1A;
                return 1;
            }
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x24)) {
            if (!SYS_TestFlag(g_SceneFlags, 0x25)) {
                if ((x == TO_COORD_HALF(41) || x == TO_COORD_HALF(42)) && (u32)(y - TO_COORD(80)) <= TO_COORD(4)) {
                    u8* phase = &g_ScriptVars[1];

                    switch (*phase) {
                        case 0:
                            Game_SetScriptActive();
                            g_ScriptVars[0]          = 0;
                            *phase                   = 0;
                            g_ScriptVars[2]          = 0;
                            g_ScriptVars[3]          = 0;
                            g_ScenarioState.sub_step = 0;
                            g_ScenarioState.step     = 0x18;
                            return 1;
                        case 1:
                            Game_SetScriptActive();
                            g_ScriptVars[0]          = 1;
                            *phase                   = 0;
                            g_ScenarioState.sub_step = 0x14;
                            g_ScriptVars[2]          = 0;
                            g_ScriptVars[3]          = 0;
                            g_ScenarioState.step     = 0x18;
                            Scene_SetupParty(0xD);
                            return 1;
                    }
                }
            } else if ((x == TO_COORD_HALF(41) || x == TO_COORD_HALF(42)) && (u32)(y - TO_COORD(80)) <= TO_COORD(4)) {
                u8* phase = &g_ScriptVars[1];

                switch (*phase) {
                    case 0:
                        Game_SetScriptActive();
                        g_ScriptVars[0]          = 0;
                        *phase                   = 0;
                        g_ScenarioState.sub_step = 0xA;
                        g_ScriptVars[2]          = 0;
                        g_ScriptVars[3]          = 0;
                        g_ScenarioState.step     = 0x18;
                        Scene_SetupParty(0xD);
                        return 1;
                    case 1:
                        Game_SetScriptActive();
                        g_ScriptVars[0]          = 1;
                        *phase                   = 0;
                        g_ScenarioState.sub_step = 0x14;
                        g_ScriptVars[2]          = 0;
                        g_ScriptVars[3]          = 0;
                        g_ScenarioState.step     = 0x18;
                        Scene_SetupParty(0xD);
                        return 1;
                }
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR) {
        if ((x == TO_COORD_HALF(39) || x == TO_COORD_HALF(40)) && (u32)(y - TO_COORD(37)) <= TO_COORD_HALF(2)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0x1B;
            return 1;
        }
        if (g_Game.party_size == 2 && !SYS_TestFlag(g_SceneFlags, 0xF) && (u32)(x - TO_COORD(27)) <= TO_COORD_HALF(1) &&
            y == TO_COORD_HALF(28)) {
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0xA;
            return 1;
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x10) && (u32)(x - TO_COORD_HALF(23)) <= TO_COORD(1) &&
            (u32)(y - TO_COORD(37)) <= TO_COORD_HALF(2)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0xA;
            return 1;
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x11) && (u32)(x - TO_COORD(9)) <= TO_COORD_HALF(2) &&
            (u32)(y - TO_COORD(64)) <= TO_COORD_HALF(1)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0x14;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0xC;
            return 1;
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x13) && x == TO_COORD_HALF(13) && (u32)(FIX_INT(y) - 3) < 2) {
            g_ScriptVars[0]          = 0x25;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0xD;
            Game_SetScriptActive();
            return 1;
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x14) && (u32)(x - TO_COORD(57)) <= TO_COORD_HALF(2) &&
            (u32)(y - TO_COORD(72)) <= TO_COORD(1)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0x31;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0xE;
            return 1;
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x18) && (u32)(y - TO_COORD(52)) <= TO_COORD_HALF(1) &&
            x == TO_COORD_HALF(32)) {
            g_ScenarioState.sub_step = 0xA;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0xF;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_MANOR_ROOF) {
        if (!SYS_TestFlag(g_SceneFlags, 0x19) && (x == TO_COORD(35) || x == TO_COORD_HALF(35)) &&
            (u32)(y - TO_COORD(95)) <= TO_COORD(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0x11;
            return 1;
        }
    }
    return 0;
}

/* func_801FE178 */
MATCH void Party_JoinRei(void) {
    Party_MemberJoin(CHAR_ID_REI);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RemoveRei.inc.c"

/* Scene_RemoveReiTeepo */
/* func_801FE1C0 */
MATCH void Scene_RemoveReiTeepo(void) {
    g_SaveData.characters[g_CharSlot[CHAR_ID_REI]].party_flags &= ~PARTY_FLAG_JOINED;
    g_SaveData.characters[g_CharSlot[CHAR_ID_TEEPO]].party_flags &= ~PARTY_FLAG_JOINED;
    Party_MemberRemove(CHAR_ID_REI);
    Party_MemberRemove(CHAR_ID_TEEPO);
    Party_LoadPalettes();
}

/* D_801FE26C */
u8 g_PartySlotSelection[SCENA02_PARTY_SLOT_SELECTION_COUNT] ALIGNED(4) = {0x1C, 0x00, 0x00, 0x1C,
                                                                          0x30, 0x00, 0x00, 0x00};
/* D_801FE274 */
ScenarioHandlers g_Scenario02Handlers ALIGNED(4)                       = {
    Scene_RunFrame, Scene_DispatchManorActor, Scene_CheckManorStep, Scene_CheckNever, NULL,
};
/* D_801FE288 */
Callback g_SceneManorFrameHandlers[SCENA02_MANOR_FRAME_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitManorChapter, (Callback)Scene_ModeEnterArea, (Callback)Scene_ModeRun};
/* D_801FE294 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_CheckCourtyardGuards, (Callback)Scene_ModeIdle,
    (Callback)Scene_RunManorApproach,     (Callback)Scene_ModeIdleSlot3,
    (Callback)Scene_RunWallInfiltration,  (Callback)Scene_ShowManorBoundary,
    (Callback)Scene_RunCourtyardRetreat,  (Callback)Scene_RunGuardCapture,
    (Callback)Scene_RunCourtyardGate,     (Callback)Scene_RunManorEntry,
    (Callback)Scene_RunHallAmbush,        (Callback)Scene_CedarWoodsHouseRun,
    (Callback)Scene_RunManorFight,        (Callback)Scene_RunGalleryFight,
    (Callback)Scene_RunUpperFight,        (Callback)Scene_ManorCutsceneRun,
    (Callback)Scene_ManorRoofRun,         (Callback)Scene_RunMcneilHeist,
    (Callback)Scene_RunFarmReturn,        (Callback)Scene_RunCabinAttack,
    (Callback)Scene_ModeIdleSlot20,       (Callback)Scene_RunBunyanRecovery,
    (Callback)Scene_ModeIdleSlot22,       (Callback)Scene_GrantManorZenny,
    (Callback)Scene_RunGuardBribe,        (Callback)Scene_RunWalletEvent,
    (Callback)Scene_RunManorAlarm,        (Callback)Scene_RunManorRest};
/* D_801FE304 */
SceneActorCallback g_SceneManorActorHandlers[SCENA02_MANOR_ACTOR_HANDLERS_COUNT] ALIGNED(4) = {
    (SceneActorCallback)Scene_ActorIdleSlot0,     (SceneActorCallback)Scene_BeginManorShop,
    (SceneActorCallback)Scene_BeginWoodsShop,     (SceneActorCallback)Scene_ActorIdleSlot3,
    (SceneActorCallback)Scene_BeginWallClimb,     (SceneActorCallback)Scene_BeginSideClimb,
    (SceneActorCallback)Scene_FlagFirstSwitch,    (SceneActorCallback)Scene_FlagSecondSwitch,
    (SceneActorCallback)Scene_MarkGuardSignal,    (SceneActorCallback)Scene_MarkManorHall,
    (SceneActorCallback)Scene_MarkManorVault,     (SceneActorCallback)Scene_BeginGuardCapture,
    (SceneActorCallback)Scene_BeginWoodsRest,     (SceneActorCallback)Scene_BeginWoodsSleep,
    (SceneActorCallback)Scene_EnterCourtyardGate, (SceneActorCallback)Scene_ManorCutsceneBegin,
    (SceneActorCallback)Scene_OpenRoofHatch,      (SceneActorCallback)Scene_BeginFarmReturn,
    (SceneActorCallback)Scene_ActorIdleSlot18,    (SceneActorCallback)Scene_BeginManorCamp,
    (SceneActorCallback)Scene_OpenManorShop,      (SceneActorCallback)Scene_BeginManorZenny,
    (SceneActorCallback)Scene_ReturnManorWallet,  (SceneActorCallback)Scene_TakeManorWallet,
    (SceneActorCallback)Scene_MarkAlarmCleared,   (SceneActorCallback)Scene_DistractManorGuard,
    (SceneActorCallback)Scene_BeginManorRest,
};

/* D_801FE370 */
PORT(const)
Callback g_Scenario02RunHandlers[SCENARIO_02_RUN_HANDLER_COUNT] = {
    Party_JoinRei,
};

/* D_801FE374 */
PORT(const)
Callback g_Scenario02DispatchHandlers[SCENARIO_02_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei,
    Scene_RemoveReiTeepo,
};
