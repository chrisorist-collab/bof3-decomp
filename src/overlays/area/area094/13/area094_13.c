/* area094: one source file; the bytes show no boundary inside this image. */
#include "area094_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(94);

/* area094's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_AnswerPickMessage(void) {
    g_UIMessageState.request = g_AreaAnswerMessages[g_UIMessageChoice];
}

/* func_801F2C30 */
MATCH void Area_AnswerRhapalaPickMessage(void) {
    g_UIMessageState.request = g_AreaRhapalaDockPickMessages[g_UIMessageChoice];
}

/* func_801F2C5C */
MATCH void Area_AnswerSetFlag21(void) {
    g_UIMessageState.request = g_AreaRhapalaDockPromptMessages[g_UIMessageChoice];
    if (g_UIMessageChoice != 0) {
        if (g_UIMessageChoice == 1) {
            SYS_SetFlag(g_SceneFlags, 21);
        }
    }
}

/* func_801F2CB4 */
MATCH void Area_AnswerRunByFlags22And26(void) {
    u8 value;

    g_UIMessageState.request = g_AreaRhapalaDockFlag22Messages[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            break;

        case 1:
            if (!SYS_TestFlag(g_SceneFlags, 22)) {
                SYS_SetFlag(g_SceneFlags, 22);
                Game_SetScriptActive();
                SCRIPT_VARS_CLEAR_ALL();
                g_ScenarioState.sub_step = 0;
                value                    = 7;
                goto value_store;
            }
            if (!SYS_TestFlag(g_SceneFlags, 26)) {
                Game_SetScriptActive();
                value = 0x19;
            } else {
                Game_SetScriptActive();
                value = 0x32;
            }
            g_ScenarioState.sub_step = value;
            value                    = 7;
            SCRIPT_VARS_CLEAR_ALL();
        value_store:
            g_ScenarioState.step = value;
            break;
    }
}

/* func_801F2DC4 */
MATCH void Area_AnswerRunByFlag32(void) {
    u8 state;

    g_UIMessageState.request = g_AreaRhapalaDockFlag32Messages[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
        default:
            return;

        case 1:
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x32;
            state                    = 7;
            break;

        case 2:
            if (SYS_TestFlag(g_SceneFlags, 32)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 2;
                state                    = 9;
                break;
            }
            Game_SetScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            state                    = 9;
            goto state_store;
    }
    SCRIPT_VARS_CLEAR_ALL();
state_store:
    g_ScenarioState.step = state;
}

/* Area_ClaimPartySlot0Type2 */
/* Area_ClaimPartySlot0Type2 */
/* func_801F2ED0 */
MATCH void Area_ClaimPartySlot0Type2(void) {
    Area_ClaimPartyActor(0, g_AreaRhapalaDockActorSelections, 2);
}

/* Area_ClaimPartySlot1Type3 */
/* Area_ClaimPartySlot1Type3 */
/* func_801F2F50 */
MATCH void Area_ClaimPartySlot1Type3(void) {
    Area_ClaimPartyActor(1, g_AreaRhapalaDockActorSelections, 3);
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F2FD0 */
MATCH void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, g_AreaRhapalaDockActorSelections, 3);
}

/* func_801F3050 */
MATCH void Area_DockSpawnLeaderEffect(void) {
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;
    u8* work;

    SELF_SET((u8*)g_Game.members);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][0];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = (g_AreaRhapalaDockActorSelections + 8)[index];
    result    = Actor_ClaimSlot(4, 0, selection, x, y);
    if ((u8)result != GAME_NONE) {
        work      = SELF(u8);
        work[0xB] = result;
    }
}

/* func_801F30D0 */
MATCH void Area_RhapalaClearCells(void) {
    Area_CellSetCode(82, 50, 0);
    Area_CellSetCode(82, 51, 0);
    Area_CellSetCode(82, 52, 0);
}

/* func_801F3118 */
MATCH void Area_ClaimSlotType1AtMember1(void) {
    Area_ClaimPartyActor(1, g_AreaRhapalaDockActorSelections + 16, 1);
}

/* func_801F3198 */
MATCH void Area_ClaimSlotType1AtMember2(void) {
    Area_ClaimPartyActor(2, g_AreaRhapalaDockActorSelections + 16, 1);
}

/* func_801F3218 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SaveLeaderFacing.inc.c"

/* Area_ClaimPartySlot0Type3 */
/* Area_ClaimPartySlot0Type3 */
/* func_801F3230 */
MATCH void Area_ClaimPartySlot0Type3(void) {
    Area_ClaimPartyActor(0, g_AreaRhapalaDockSlot0Type3Selections, 3);
}

/* func_801F32B0 */
MATCH void Area_ClaimSlotType4AtMember1(void) {
    Area_ClaimPartyActor(1, g_AreaRhapalaDockActorSelections + 8, 4);
}

/* func_801F3330 */
MATCH void Area_ClaimSlotType4AtMember2(void) {
    Area_ClaimPartyActor(2, g_AreaRhapalaDockActorSelections + 8, 4);
}

/* func_801F33B0 */
MATCH void Area_RhapalaGiveGuildBadge(void) {
    Item_VitalAdd(VITAL_ITEM_GUILD_BADGE);
    SYS_SetFlag(g_SceneFlags, 30);
}

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
/* func_801F33E0 */
MATCH void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, g_AreaRhapalaDockSlot0Type4Selections, 4);
}

/* func_801F3460 */
MATCH void Area_InitFromLastArea(void) {
    if (g_GameArea.last_area_id == AREA_ID_STEEL_BEACH_MAP) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 66);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 67);
        Area_RunBundleObjects();
    }
}
