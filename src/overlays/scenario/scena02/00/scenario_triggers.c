/* scena02: scenario triggers. */
#include "scena02_00.h"
#include "hooks/mods.h"
#include "shared/etc.h"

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
            Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET,
                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET), 0);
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
                    D_80148698               = 1;
                    g_GameMode               = GAME_MODE_SHOP;
                    g_MenuStep.step          = 0;
                    D_80148699               = 0;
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
                    D_80148698               = 1;
                    g_GameMode               = GAME_MODE_SHOP;
                    g_MenuStep.step          = 0;
                    D_80148699               = 0;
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
MATCH void Scene_TestPartyNearY_801FC25C(u8 actor_id) {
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
MATCH void Scene_TestPartyBehindX_801FC3B4(s32 actor_id) {
    SCENA02_TRIGGER_BEHIND_X(actor_id & BYTE_MASK, TO_COORD(4) + COORD_HALF, TO_COORD(1) + COORD_HALF);
}

/* func_801FC46C */
MATCH void Scene_TestPartyNearY_801FC46C(u8 actor_id) {
    SCENA02_TRIGGER_NEAR_Y(actor_id, TO_COORD(1), TO_COORD(4));
}

/* func_801FC518 */
MATCH void Scene_TestPartyBandY(s32 actor_id) {
    SCENA02_TRIGGER_BAND_Y(actor_id & BYTE_MASK, TO_COORD(2) + COORD_HALF, TO_COORD(2), TO_COORD(4));
}

/* func_801FC5D0 */
MATCH void Scene_TestPartyBandY_801FC5D0(s32 actor_id) {
    SCENA02_TRIGGER_BAND_Y(actor_id & BYTE_MASK, TO_COORD(1) + COORD_HALF, TO_COORD(1), TO_COORD(3));
}

/* func_801FC688 */
MATCH void Scene_TestPartyNearX(u8 actor_id) {
    SCENA02_TRIGGER_NEAR_X(actor_id, TO_COORD(1), TO_COORD(5));
}

/* func_801FC734 */
MATCH void Scene_TestPartyNearX_801FC734(u8 actor_id) {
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
MATCH void Scene_ModeIdle_801FD0C4(void) {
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
MATCH void Scene_ModeIdle_801FD15C(void) {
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
MATCH void Scene_ModeIdle_801FD4E4(void) {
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
