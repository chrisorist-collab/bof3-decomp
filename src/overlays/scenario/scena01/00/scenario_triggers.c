/* scena01: scenario triggers. */
#include "scena01_00.h"
#include "shared/etc.h"

#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FCEC0 */
MATCH void Scene_RunCabinRest(void) {
    s32 party_size;

    switch (g_ScenarioState.sub_step) {
        case 0: {
            u8* vars = g_ScriptVars;

            if (vars[0] == 0x64) {
                vars[0] = 0;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x14;
            }
            if (vars[0] == 0x65) {
                vars[0] = 0;
                goto reset_vars;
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
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                g_ScenarioState.sub_step = 0x17;
            }
            break;
        case 0x17:
            party_size = g_PartySize;
            if (party_size == 2) {
                g_ScriptVars[2]          = 8;
                g_ScenarioState.sub_step = 0x18;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, 0x500000, 0x50000, 0x88);
                SND_BGMPlay(7, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            } else {
                goto party_size_not_two;
            }
            break;
        case 0x18:
            if (g_ScriptVars[0] == 1) {
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 0xC8) {
                    g_MenuFontParam          = -2;
                    g_ShopScreenType         = 1;
                    g_GameMode               = GAME_MODE_SHOP;
                    g_MenuStep.step          = 0;
                    g_ShopStockParam         = 0;
                    g_ScenarioState.sub_step = 3;
                } else if (g_ScriptVars[0] == 0xC9) {
                    g_ScriptVars[0] = 0;
                    goto reset_vars;
                }
            }
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVars[0] = 0;
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 0x64) {
                g_ScenarioState.sub_step = 1;
                g_ScriptVars[0]          = 0;
                g_ScriptVars[2]          = 2;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0xA;
            }
            if (g_ScriptVars[0] == 0x65) {
                g_ScriptVars[0] = 0;
            } else {
                break;
            }
        reset_vars:
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 0;
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            g_ScenarioState.sub_step = 0xB;
            SND_SeqFadeOut(0, 0, 4, 0x1E);
            break;
        case 11:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12:
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                g_ScenarioState.sub_step = 0xD;
            }
            break;
        case 13:
            party_size = g_PartySize;
            if (party_size == 2) {
                goto party_size_two;
            }
        party_size_not_two:
            if (party_size == 3) {
                goto party_size_three;
            }
            break;
        party_size_two:
            g_ScriptVars[2]          = 8;
            g_ScenarioState.sub_step = 0x18;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, 0x500000, 0x50000, 0x88);
            SND_BGMPlay(7, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        party_size_three:
            g_ScriptVars[2]          = 8;
            g_ScenarioState.sub_step = 0x18;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, 0x510000, 0x80000, 0x89);
            SND_BGMPlay(7, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the lead party member a field actor of type 6: claim a free slot and seed its row from the member. */
/* func_801FD28C */
MATCH void Scene_SeedLeadActor(s32 script_id){ACTOR_SEED_PARTY_SLOT(0, g_ScenePartySeedIds, 6, script_id + 112)}

/* func_801FD444 */
MATCH void Scene_DispatchWoodsActor(Actor* record) {
    g_SceneWoodsActorHandlers[record->callback_index](record, &g_Scenario1Flags);
}

/* func_801FD484 */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801FD48C */
MATCH void Scene_BeginCubsScene(void) {
    if (SYS_TestFlag(g_SceneFlags, 20) == 0) {
        *g_ScriptVars = 0;
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 0x12;
        SYS_SetFlag(g_SceneFlags, 20U);
    }
}

/* func_801FD4F0 */
MATCH void Scene_BeginCabinRest(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 23;
}

/* func_801FD534 */
MATCH void Scene_BeginNightRest(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 5;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.step     = 23;
}

/* func_801FD57C */
MATCH void Scene_BeginCabinShop(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 2;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.step     = 23;
}

/* func_801FD5C4 */
MATCH void Scene_BeginHouseShop(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 2;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.step     = 17;
}

/* func_801FD60C */
MATCH void Scene_StartMcneilTalk(Actor* actor) {
    Game_SetScriptActive();
    g_ScriptVars[0]        = 10;
    g_ScriptVars[1]        = 0;
    g_ScriptVars[2]        = 0;
    actor->header.mode     = 4;
    actor->script_cursor   = 0;
    actor->move_timer      = 0;
    actor->script_index    = 10;
    SELF(Actor)->direction = g_Game.members[0].facing ^ 4;
    Script_DispatchSelector(SELF(Actor)->direction);
    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
    g_ScenarioState.sub_step = 10;
    g_ScenarioState.step     = 13;
}

/* func_801FD6CC */
MATCH void Scene_PromptMcneilTalk(Actor* actor) {
    Game_SetScriptActive();
    actor->header.mode     = 4;
    actor->move_timer      = 0;
    actor->script_index    = 0xA;
    SELF(Actor)->direction = g_Game.members[0].facing ^ 0x4;
    Script_DispatchSelector(SELF(Actor)->direction);
    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
    SCRIPT_VARS_CLEAR_ALL();
    g_ScenarioState.sub_step = 13;
    g_ScenarioState.step     = 13;
}

/* func_801FD788 */
MATCH void Scene_StartGuardTalk(Actor* actor) {
    Game_SetScriptActive();
    actor->header.mode     = 4;
    actor->script_cursor   = 0;
    actor->move_timer      = 0;
    actor->script_index    = 11;
    SELF(Actor)->direction = g_Game.members[0].facing ^ 4;
    Script_DispatchSelector(SELF(Actor)->direction);
    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
    g_ScenarioState.sub_step = 16;
    SCRIPT_VARS_CLEAR_ALL();
    g_ScenarioState.step = 13;
}

/* func_801FD84C */
MATCH void Scene_ResumeGuardTalk(Actor* actor) {
    Game_SetScriptActive();
    actor->header.mode     = 4;
    actor->script_cursor   = 0;
    actor->move_timer      = 0;
    actor->script_index    = 0xB;
    SELF(Actor)->direction = g_Game.members[0].facing ^ 0x4;
    Script_DispatchSelector(SELF(Actor)->direction);
    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
    g_ScenarioState.sub_step = 16;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 13;
}

/* func_801FD8F8 */
MATCH void Scene_SelectConfirmChoice(void) {
    g_ScriptVars[0] = 0x64;
}

/* func_801FD90C */
MATCH void Scene_SelectSecondChoice(void) {
    g_ScriptVars[0] = 0x66;
}

/* func_801FD920 */
MATCH void Scene_SelectThirdChoice(void) {
    g_ScriptVars[0] = 0x67;
}

/* func_801FD934 */
MATCH void Scene_SelectFourthChoice(void) {
    g_ScriptVars[0] = 0x68;
}

/* func_801FD948 */
MATCH void Scene_EnterInnerCave(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 40;
    SCRIPT_VARS_CLEAR_ALL();
    g_ScenarioState.step = 9;
}

/* func_801FD9A0 */
MATCH void Scene_BeginHouseRest(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 17;
}

/* func_801FD9E4 */
MATCH void Scene_BeginShopRest(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 5;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScenarioState.step     = 17;
}

/* func_801FDA2C */
MATCH void Scene_DepartToFarm(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0xF;
    g_ScenarioState.step     = 0xB;
}

/* func_801FDA64 */
MATCH s8 Scene_CheckNever(s32 x, s32 y) {
    return 0;
}

/* func_801FDA6C */
MATCH s8 Scene_StartPositionEvent(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE) {
        if (SYS_TestFlag(g_SceneFlags, 28) == 0 && x == TO_COORD_HALF(105) && (u32)(FIX_INT(y) - 6) < 2U) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 20;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MCNEIL_BEFORE_NUE) {
        if (SYS_TestFlag(g_SceneFlags, 27) == 0) {
            if ((x == TO_COORD(1) || x == COORD_HALF) && (u32)(y - TO_COORD(19)) <= TO_COORD_HALF(2)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 10;
                g_ScenarioState.step     = 11;
                return 1;
            } else if ((u32)(x - TO_COORD(21)) <= TO_COORD_HALF(1)) {
                if (y == TO_COORD(1) || y == COORD_HALF) {
                    Game_SetScriptActive();
                    g_ScenarioState.sub_step = 10;
                    g_ScenarioState.step     = 11;
                    return 1;
                }
            }
            if ((u32)(y - TO_COORD(24)) <= TO_COORD_HALF(1)) {
                if (x == TO_COORD(39) || x == TO_COORD_HALF(39)) {
                    Game_SetScriptActive();
                    g_ScenarioState.sub_step = 10;
                    g_ScenarioState.step     = 11;
                    return 1;
                }
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_CEDAR_WOODS_BUNYAN_BEFORE_NUE) {
        if (SYS_TestFlag(g_SceneFlags, 6) == 0) {
            if (x == TO_COORD_HALF(84) && (u32)(FIX_INT(y) - 28) < 2U) {
                Game_SetScriptActive();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                g_ScenarioState.step = 21;
                return 1;
            }
        } else if (SYS_TestFlag(g_SceneFlags, 5) == 0 && (u32)(x - TO_COORD_HALF(85)) <= TO_COORD(1) &&
                   (u32)(y - TO_COORD(28)) <= TO_COORD_HALF(1)) {
            Game_SetScriptActive();
            g_GameFlags = (g_GameFlags ^ 6) & 0xFF7F;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BUNYAN_BEFORE_NUE, TO_COORD(52), TO_COORD_HALF(23),
                                   AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_YRAAL_ROAD_BEFORE_NUE) {
        if (SYS_TestFlag(g_SceneFlags, 27) != 0 && SYS_TestFlag(g_SceneFlags, 2) == 0 &&
            (u32)(x - TO_COORD(26)) <= TO_COORD_HALF(2) && (u32)(y - TO_COORD(26)) <= TO_COORD_HALF(3)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 30;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 3;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 2) != 0 && SYS_TestFlag(g_SceneFlags, 3) == 0 && x == TO_COORD(22) &&
            (u32)(y - TO_COORD(12)) <= TO_COORD_HALF(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 10;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 3;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MOUNT_GLAUS) {
        if (SYS_TestFlag(g_SceneFlags, 10) == 0 && (u32)(y - TO_COORD_HALF(12)) <= TO_COORD(1) &&
            (u32)(x - TO_COORD(72)) <= TO_COORD_HALF(1)) {
            Game_SetScriptActive();
            g_ScriptVars[0] = 0;
            g_ScriptVars[2] = 7;
            Game_RequestAreaChange(AREA_ID_MOUNT_GLAUS, TO_COORD(24), TO_COORD(24),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_NUE_CAVE) {
        if (SYS_TestFlag(g_SceneFlags, 12) != 0) {
            if (SYS_TestFlag(g_SceneFlags, 13) == 0) {
                if ((u32)(y - TO_COORD_HALF(31)) <= COORD_HALF && (u32)(x - TO_COORD(81)) <= TO_COORD(1)) {
                    g_ScriptVars[0]          = 0;
                    g_ScenarioState.sub_step = 8;
                    Game_RequestAreaChange(AREA_ID_NUE_CAVE, TO_COORD_HALF(5), TO_COORD(20), AREA_ENTRY_MAP_LOADING);
                    return 1;
                }
            } else if (SYS_TestFlag(g_SceneFlags, 15) == 0) {
                if ((x == TO_COORD_HALF(2) || x == TO_COORD(48)) && (u32)(y - TO_COORD(7)) <= TO_COORD_HALF(1)) {
                    Game_SetScriptActive();
                    g_ScriptVars[0]          = 0;
                    g_ScenarioState.sub_step = 11;
                    Game_RequestAreaChange(AREA_ID_NUE_CAVE, TO_COORD(69), TO_COORD_HALF(11),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP);
                    return 1;
                }
            } else {
                if (SYS_TestFlag(g_SceneFlags, 18) == 0 && SYS_TestFlag(g_SceneFlags, 16) == 0 && x == TO_COORD(61) &&
                    (u32)(y - TO_COORD(10)) <= TO_COORD_HALF(1)) {
                    Game_SetScriptActive();
                    g_ScenarioState.sub_step = 18;
                    return 1;
                }
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_BEFORE_MOUNT_GLAUS_BEFORE_NUE) {
        if ((x == TO_COORD(1) || x == TO_COORD_HALF(1)) && (u32)(y - TO_COORD(17)) <= TO_COORD_HALF(1)) {
            SYS_SetFlag(g_SceneFlags, 24);
        }
    }
    return 0;
}

/* func_801FE03C */
MATCH s8 Scene_CheckWoodsCell(s32 x, s32 y) {
    SCENE_PROBE_POSITION(g_SceneWoodsCellTriggers, 2, g_SceneWoodsCellHandlers);
}

/* func_801FE0A4 */
MATCH s32 Scene_BunyanPlateBegin(void) {
    if (SYS_TestFlag(g_SceneFlags, 3) == 0 || SYS_TestFlag(g_SceneFlags, 4)) {
        return -1;
    }

    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 5;
    return 1;
}

/* func_801FE10C */
MATCH void Scene_InitOpeningParty(void) {
    g_SaveData.characters[g_CharSlot[10]].party_flags &= ~PARTY_FLAG_JOINED;
    EMI_PartyLoadArchives(CHAR_ID_RYU_PAJAMAS, CHAR_ID_TEEPO, CHAR_ID_REI, EMI_FAMILY_PL);
    g_Game.party_size                                 = 0;
    g_SaveData.characters[g_CharSlot[9]].character_id = CHAR_ID_RYU_PAJAMAS;
    Party_MemberJoin(CHAR_ID_RYU_PAJAMAS);
}

/* func_801FE1B0 */
MATCH void Scene_SetPartyRyuTeepoRei(void) {
    g_SaveData.characters[g_CharSlot[0]].character_id = CHAR_ID_RYU_YOUNG;
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_TEEPO, CHAR_ID_REI, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_YOUNG);
    Party_MemberJoin(CHAR_ID_TEEPO);
    Party_MemberJoin(CHAR_ID_REI);
}

/* func_801FE224 */
MATCH void Party_JoinRei(void) {
    Party_MemberJoin(CHAR_ID_REI);
}

#include "overlays/scenario/shared/Scene_RemoveRei.inc.c"
