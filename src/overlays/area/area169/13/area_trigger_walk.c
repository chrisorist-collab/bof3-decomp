/* area169: code that recurs in other area overlays. */
#include "area169_13.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"

#include "overlays/area/shared/Area_PlantPulseDraw.inc.c"

/* func_801F3524 */
MATCH void Area_ClearCellEventFlag(void) {
    if (g_GameArea.cell_type != 1) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 116);
    }
}

/* func_801F355C */
MATCH static u8 Area_FindTriggerBox(u8 member) {
    AREA_FIND_TRIGGER_BOX_FOR(member, g_AreaHealRoomTriggerBoxes, 2);
}

#include "overlays/area/shared/Area_TriggerWalkSync.inc.c"

/* func_801F3628 */
MATCH void Area_SyncTriggerWalk(void) {
    AREA_TRIGGER_WALK_SYNC_DIRECT(Area_FindTriggerBox, g_AreaHealRoomTriggerBoxes);
}

/* func_801F390C */
MATCH void Area_RunHealRoomEvent(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            UI_ModeSet(UI_MODE_WHITE_OUT);
            *state = 1;
            return;
        case 1:
            if (WINDOW_EFFECT_IDLE()) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
                Char_RebuildPartyStats();
                UI_ModeSet(UI_MODE_WHITE_IN);
                *state = 2;
            }
            return;
        case 2:
            if (WINDOW_EFFECT_IDLE()) {
                MESSAGE_START_WAIT(MSG_AREA169_PARTY_HEALED);
                *state = 3;
            }
            return;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SYS_SetFlag(state + 0x63C, 116);
                g_SaveData.scene_event.mode = 0;
                *state                      = 0;
            }
            break;
    }
}

/* func_801F3A28 */
MATCH static s32 Area_TestCellEventTrigger(void) {
    if (g_GameArea.cell_type == 1) {
        if (!SYS_TestFlag(g_SaveData.scene_event_flags, 116)) {
            Scene_StartEvent(0x2F, 0);
            return 1;
        }
    }
    return 0;
}
