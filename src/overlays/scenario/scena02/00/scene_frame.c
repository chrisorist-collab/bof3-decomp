/* scena02: scene modes. */
#include "scena02_00.h"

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
