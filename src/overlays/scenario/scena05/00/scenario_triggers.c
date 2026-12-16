/* scena05: scenario triggers. */
#include "scena05_00.h"
#include "menu/save_data.h"

#include "shared/Actor_SeedPartySlot.inc.c"

static void Scene_SeedContestActor(s32 script_id);

/* func_801FC380 */
MATCH void Scene_RunContestEnding(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SeedContestActor(0x91);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            g_ScenarioState.sub_step = 2;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(37), TO_COORD(174),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_UP_RIGHT);
                    break;
                case 2:
                    Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(37), TO_COORD(174),
                                           AREA_ENTRY_MAP_LOADING | 0x08 | FACING_UP);
                    break;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0x1) {
                g_ScenarioState.sub_step = 3;
                SYS_SetFlag(g_SceneFlags, 0x30);
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                    case 1:
                        Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(39), TO_COORD(173),
                                               AREA_ENTRY_MAP_LOADING | 0x08 | FACING_DOWN_RIGHT);
                        break;
                    case 2:
                        Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(39), TO_COORD(173),
                                               AREA_ENTRY_MAP_LOADING | 0x08 | FACING_RIGHT);
                        break;
                }
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0xA) {
                g_ScenarioState.sub_step = 4;
                SYS_SetFlag(g_SceneFlags, 0x31);
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                    case 1:
                        Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(34), TO_COORD(114),
                                               AREA_ENTRY_MAP_LOADING | 0x08 | FACING_DOWN_LEFT);
                        break;
                    case 2:
                        Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(34), TO_COORD(114),
                                               AREA_ENTRY_MAP_LOADING | 0x08 | FACING_DOWN);
                        break;
                }
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x4) {
                g_ScenarioState.sub_step = 5;
                g_SaveData.characters[CHAR_INDEX_NINA].party_flags |= PARTY_FLAG_JOINED;
                g_SaveData.characters[CHAR_INDEX_MOMO].party_flags |= PARTY_FLAG_JOINED;
                g_SaveData.characters[CHAR_INDEX_PECO].party_flags |= PARTY_FLAG_JOINED;
                switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                    case 1:
                        Scene_RunScenario(3);
                        break;
                    case 2:
                        Scene_RunScenario(2);
                        break;
                }
            }
            break;
        case 5:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVars[0]          = 0x5;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x5) {
                SYS_SetFlag(g_SceneFlags, 0x32);
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FC6A8 */
MATCH void Scene_RunArenaPan(void) {
    u8* state;
    u8  next;

    state = &g_ScenarioState.sub_step;
    switch (*state) {
        case 0:
            if (!(g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM)) {
                break;
            }
            next            = 1;
            g_ScriptVars[0] = next;
            SYS_SetFlag(g_SceneFlags, 0x3A);
            Scene_SetupParty(3);
            Area_ScrollStartRoute(0);
            *state = next;
            break;
        case 1:
            if (g_ScriptVars[0] != 0x1C) {
                break;
            }
            SYS_ClearFlag(g_SceneFlags, 0x3A);
            Game_ClearScriptActive();
            *state               = 0;
            g_ScenarioState.step = 0;
            break;
    }
}

/* func_801FC778 */
MATCH void Scene_ShowArenaClosed(void) {
    SCENE_SHOW_WARNING_STEP(MSG_SCENA05_076, 0);
}

/* func_801FC808 */
MATCH void Scene_DetectArenaPartner(void) {
    u8 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_MOMO) {
            g_ScriptVars[1] = 1;
        }
    }
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_PECO) {
            g_ScriptVars[1] = 2;
        }
    }
}

/* Give the lead party member a field actor of type 6: claim a free slot and seed its row from the member. */
/* func_801FC8A0 */
MATCH static void Scene_SeedContestActor(s32 script_id){
    ACTOR_SEED_PARTY_SLOT(0, g_SceneContestSeedIds, 6, script_id + 112)}
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FCA98 */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801FCAA0 */
MATCH void Scene_BeginArenaPan(void) {
    if (SYS_TestFlag(g_SceneFlags, 2) == 0) {
        SYS_SetFlag(g_SceneFlags, 2U);
        Game_SetScriptActive();
        *g_ScriptVars            = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 0x15;
    }
}

/* func_801FCB1C */
MATCH void Scene_BeginPlantRest(void) {
    SYS_SetFlag(g_SceneFlags, 11);
    Game_SetScriptActive();
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 8;
}

/* func_801FCB80 */
MATCH void Scene_BeginContestWait(void) {
    Game_SetScriptActive();
    SCRIPT_VARS_CLEAR_ALL();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 12;
}

/* func_801FCBD4 */
MATCH void Scene_BeginPartnerSwap(void) {
    SCENE_ENTER_STATE_13();
}

/* func_801FCC28 */
MATCH void Scene_ContestFirstFightBegin(void) {
    Game_SetScriptActive();
    SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 16;
}

/* func_801FCC74 */
MATCH void Scene_EmitaiFightBegin(void) {
    Game_SetScriptActive();
    SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 17;
}

/* func_801FCCC0 */
MATCH void Scene_BeginGarrMatch(void) {
    Game_SetScriptActive();
    SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 18;
}

/* func_801FCD0C */
MATCH void Scene_PromptPartnerSwap(void) {
    SCENE_ENTER_STATE_13();
}

/* func_801FCD60 */
MATCH s8 Scene_CheckNever(s32 x, s32 y) {
    return 0;
}

/* Start the scene script at the given state with its variables and first step cleared. */
#define SCENE_ENTER_STATE(state)     \
    Game_SetScriptActive();          \
    g_ScriptVars[0]          = 0;    \
    g_ScriptVars[1]          = 0;    \
    g_ScriptVars[2]          = 0;    \
    g_ScriptVars[3]          = 0;    \
    g_ScenarioState.sub_step = 0;    \
    g_ScenarioState.step     = state

/* func_801FCD68 */
MATCH s8 Scene_CheckContestStep(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_PLANT) {
        if (SYS_TestFlag(g_SceneFlags, 9) && SYS_TestFlag(g_SceneFlags, 11) == 0 &&
            (x == TO_COORD(77) || x == TO_COORD_HALF(77)) && (u32)(y - TO_COORD(33)) <= TO_COORD_HALF(4)) {
            SCENE_ENTER_STATE(7);
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_DUMP) {
        if (SYS_TestFlag(g_SceneFlags, 5) == 0) {
            if ((u32)(x - TO_COORD(147)) <= TO_COORD_HALF(1) && (y == TO_COORD(6) || y == TO_COORD_HALF(6))) {
                SCENE_ENTER_STATE(4);
                return 1;
            }
        } else if (SYS_TestFlag(g_SceneFlags, 9) == 0 && (u32)(x - TO_COORD(132)) <= TO_COORD_HALF(2) &&
                   (y == TO_COORD(12) || y == TO_COORD_HALF(12) || y == TO_COORD(24) || y == TO_COORD_HALF(24))) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 20;
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.step = 4;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MAEKYSS_GORGE && (y == TO_COORD(52) || y == TO_COORD_HALF(52)) &&
        (u32)(x - TO_COORD(29)) <= TO_COORD_HALF(1)) {
        SCENE_ENTER_STATE(11);
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_CAFE) {
        if (SYS_TestFlag(g_SceneFlags, 0) == 0 && (y == TO_COORD(36) || y == TO_COORD_HALF(36)) &&
            (u32)(x - TO_COORD(25)) <= TO_COORD_HALF(6)) {
            SCENE_ENTER_STATE(1);
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_CONTEST_OUTER && SYS_TestFlag(g_SceneFlags, 61)) {
        if (SYS_TestFlag(g_SceneFlags, 50) == 0) {
            if (x == TO_COORD_HALF(40) || x == TO_COORD(41)) {
                if ((u32)(y - TO_COORD(126)) <= TO_COORD_HALF(3)) {
                    SCENE_ENTER_STATE(19);
                    return 1;
                }
            } else if (x == TO_COORD(31) || x == TO_COORD_HALF(31)) {
                if ((u32)(y - TO_COORD(113)) <= TO_COORD_HALF(1)) {
                    SCENE_ENTER_STATE(20);
                    return 1;
                }
            }
        } else if ((x == TO_COORD(31) || x == TO_COORD_HALF(31)) && (u32)(y - TO_COORD(113)) <= TO_COORD_HALF(1)) {
            SCENE_ENTER_STATE(22);
            return 1;
        }
    }
    return 0;
}

/* func_801FD110 */
MATCH s8 Scene_CheckContestCell(s32 x, s32 y) {
    SCENE_PROBE_POSITION(g_SceneDumpCellTriggers, 2, g_SceneDumpCellHandlers);
}

/* func_801FD178 */
MATCH s32 Scene_PullDumpLever(void) {
    SCENA05_START_SCENE(0x26, 1);
}

/* func_801FD208 */
MATCH s32 Scene_OpenDumpGate(void) {
    SCENA05_START_SCENE(0x25, 0x19);
}

/* func_801FD298 */
MATCH void Scene_JoinMomoNinaPeco(void) {
    g_SaveData.characters[g_CharSlot[6]].party_flags |= PARTY_FLAG_JOINED;
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
    Party_MemberJoin(CHAR_ID_PECO);
}

/* func_801FD30C */
MATCH void Party_JoinNinaYoung(void) {
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
}

/* func_801FD32C */
MATCH void Party_JoinMomo(void) {
    Party_MemberJoin(CHAR_ID_MOMO);
}

/* func_801FD34C */
MATCH void Party_JoinPeco(void) {
    Party_MemberJoin(CHAR_ID_PECO);
}

/* func_801FD36C */
MATCH void Party_JoinRyuYoung(void) {
    Party_MemberJoin(CHAR_ID_RYU_YOUNG);
}

/* func_801FD38C */
MATCH void Party_LoadMomo(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_MOMO);
}

/* func_801FD3C8 */
MATCH void Scene_JoinNinaYoung(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
}

/* func_801FD404 */
MATCH void Party_LoadPeco(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_PECO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_PECO);
}

/* func_801FD440 */
MATCH void Party_JoinGarr(void) {
    Party_MemberJoin(CHAR_ID_GARR);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinNina.inc.c"

/* func_801FD49C */
MATCH void Scene_JoinNinaSlot10(void) {
    SCENE_JOIN_NINA();
}

/* func_801FD4D8 */
MATCH void Scene_RemoveMomoNina(void) {
    Party_MemberRemove(CHAR_ID_MOMO);
    Party_MemberRemove(CHAR_ID_NINA_YOUNG);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RemoveNina.inc.c"

#include "overlays/scenario/shared/Scene_RemoveMomo.inc.c"

#include "overlays/scenario/shared/Scene_RemovePeco.inc.c"

/* func_801FD580 */
MATCH void Scene_RemoveRyuYoung(void) {
    Party_MemberRemove(CHAR_ID_RYU_YOUNG);
    Party_LoadPalettes();
}
