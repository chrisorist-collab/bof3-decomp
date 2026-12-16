/* area150: one source file; the bytes show no boundary inside this image. */
#include "area150_13.h"

/* func_801F2C38 */
MATCH void Area_RefillWaterJugs(void) {
    g_UIMessageState.request = g_WaterJugMessages[g_UIMessageChoice];
    if (g_UIMessageChoice == 0) {
        if (Item_Add(ITEM_CATEGORY_ITEM, ITEM_WATER_JUG,
                     WATER_JUG_CAPACITY - (u16)Item_Count(ITEM_CATEGORY_ITEM, ITEM_WATER_JUG, 0), 0) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        }
    }
}

/* func_801F2CB0 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* func_801F2CDC */
MATCH void Area_AnswerPickStep(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_SaveData.scene_event.step = 0xE;
    } else {
        g_SaveData.scene_event.step = 0xC;
    }
}

/* func_801F2D0C */
MATCH void Area_RunOasisDesertEvent(void) {
    switch (g_SaveData.scene_event.step) {
        case 10:
            MESSAGE_START_WAIT(MSG_AREA150_ASK_WAIT_FOR_NIGHT);
            g_SaveData.scene_event.step = 11;
            break;
        case 12:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_DESERT_OF_DEATH_MAP, TO_COORD(0x1780), TO_COORD(0xF00), 0xA);
                g_SaveData.return_point.facing = 0xA;
                g_SaveData.desert.reserve      = 0xF0;
                g_SaveData.desert.clock        = 0;
                g_SaveData.desert.days         = 0;
                g_AreaDesertThirstSteps        = 0;
                g_AreaDesertDrainCounter       = 0;
                g_SaveData.scene_event.mode    = 0;
                g_SaveData.scene_event.step    = 0;
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_ScenarioState.flags_01 |= 1;
            }
            break;
        case 14:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 20:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 3)) {
                    UI_MessageStartArea(MSG_AREA150_037);
                } else {
                    UI_MessageStartArea(MSG_AREA150_032);
                }
                g_GameRequest               = GAME_REQUEST_MESSAGE;
                g_SaveData.scene_event.step = 21;
            }
            break;
        case 21:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Char_RebuildPartyStats();
                SND_XAStartStream(0, 1);
                g_SaveData.scene_event.step = 22;
            }
            break;
        case 22:
            if (SND_XAIsIdle() & BYTE_MASK) {
                g_ScriptVars[0] = 1;
                SND_BGMStart(0x95, BGM_CUE_LEVEL_DEFAULT, 0x10);
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                SYS_ClearFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 3);
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x8A);
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}

/* func_801F2F58 */
MATCH static u8 Area_TestEventTrigger(s32 x, s32 y) {
    if ((u32)(FIX_INT(x) - 23) < 6 && (u32)(FIX_INT(y) - 51) < 6) {
        Scene_StartEvent(0x3A, 0xA);
        return 1;
    }
    return 0;
}
