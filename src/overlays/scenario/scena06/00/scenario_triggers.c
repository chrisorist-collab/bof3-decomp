/* scena06: scenario triggers. */
#include "scena06_00.h"

/* func_801FCD38 */
MATCH void Scene_SyncRhapalaParty(void) {
    switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
        case 0:
            Game_ScenarioDispatch(3);
            Scene_RunScenario(1);
            break;
        case 2:
            Game_ScenarioDispatch(4);
            Scene_RunScenario(1);
            break;
        case 3:
            Game_ScenarioDispatch(3);
            Scene_RunScenario(2);
            break;
        case 4:
            Game_ScenarioDispatch(5);
            Scene_RunScenario(3);
            break;
        case 6:
            Game_ScenarioDispatch(4);
            Scene_RunScenario(2);
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FCE10 */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801FCE18 */
MATCH void Scene_WyndiaCastleBegin(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 1;
}

/* func_801FCE6C */
MATCH void Scene_BeginWyndiaCourt(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 2;
}

/* func_801FCEC0 */
MATCH void Scene_BeginCourtWalk(void) {
    if (SYS_TestFlag(g_SceneFlags, 5) == 0) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0xA;
        *g_ScriptVars            = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.step     = 2;
    }
}

/* func_801FCF30 */
MATCH void Scene_BeginCourtLook(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 15;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 2;
    SYS_SetFlag(g_SceneFlags, 4);
}

/* func_801FCF98 */
MATCH void Scene_MarkDockVisited(void) {
    SYS_SetFlag(g_SceneFlags, 12U);
}

/* func_801FCFC0 */
MATCH void Scene_BeginDockArrival(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 4;
}

/* func_801FD014 */
MATCH void Scene_BeginDockWarn(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 20;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 4;
}

/* func_801FD06C */
MATCH void Scene_BeginShisuDock(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 1;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 6;
}

/* func_801FD0C4 */
MATCH void Scene_BeginDockPay(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 20;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 6;
}

/* func_801FD11C */
MATCH void Scene_BeginBeydReward(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 10;
}

/* func_801FD170 */
MATCH void Scene_BeginLighthouseTalk(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 10;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 14;
}

/* func_801FD1C8 */
MATCH void Scene_BeginWeaponLoot(void) {
    Game_SetScriptActive();
    *g_ScriptVars   = 0;
    g_ScriptVars[1] = 0;
    if (SYS_TestFlag(g_SceneFlags, 34) == 0) {
        g_ScenarioState.sub_step = 0;
    } else {
        g_ScenarioState.sub_step = 0x14;
    }
    g_ScenarioState.step = 0x10;
}

/* func_801FD234 */
MATCH void Scene_BeginArmorLoot(void) {
    Game_SetScriptActive();
    *g_ScriptVars   = 0;
    g_ScriptVars[1] = 0;
    if (SYS_TestFlag(g_SceneFlags, 35) != 0) {
        g_ScenarioState.sub_step = 0x14;
    } else {
        g_ScenarioState.sub_step = 0xA;
    }
    g_ScenarioState.step = 0x10;
}

/* func_801FD294 */
MATCH s8 Scene_CheckNever(s32 x, s32 y) {
    return 0;
}

/* func_801FD29C */
MATCH void Scene_InitBeydStats(void) {
    g_SaveData.characters[7].hp                 = g_SceneBeydStats[0];
    g_SaveData.characters[7].equip.weapon       = g_SceneBeydStats[6];
    g_SaveData.characters[7].equip.armor        = g_SceneBeydStats[7];
    g_SaveData.characters[7].stats.max_hp       = g_SceneBeydStats[1];
    g_SaveData.characters[7].base.max_hp        = g_SceneBeydStats[1];
    g_SaveData.characters[7].stats.power        = g_SceneBeydStats[2];
    g_SaveData.characters[7].base.power         = g_SceneBeydStats[2];
    g_SaveData.characters[7].stats.defense      = g_SceneBeydStats[3];
    g_SaveData.characters[7].base.defense       = g_SceneBeydStats[3];
    g_SaveData.characters[7].stats.agility      = g_SceneBeydStats[4];
    g_SaveData.characters[7].base.agility       = g_SceneBeydStats[4];
    g_SaveData.characters[7].stats.intelligence = g_SceneBeydStats[5];
    g_SaveData.characters[7].base.intelligence  = g_SceneBeydStats[5];
}

/* func_801FD34C */
MATCH s8 Scene_StepJumpMove(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags) {
    return g_SceneJumpCallbacks[SELF(Actor)->vars[1]](entry, dir_x, dir_y, vz_start, vz_delta, landing_script, flags);
}

/* func_801FD3BC */
MATCH s8 Scene_InitJumpMove(Actor* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags) {
    u8  size;
    s32 abs_x;
    s32 abs_y;
    u8  span;

    size = g_RouteSpeedScale[entry->vars[1]];
    if (size == 0) {
        return 0;
    }
    abs_y              = abs(dir_y);
    SELF(Actor)->timer = 0;
    span               = abs_y;
    abs_x              = abs(dir_x);
    if (abs_x >= abs_y) {
        span = abs_x;
    }
    if (span != 0) {
        SELF(Actor)->param.value = span - 1;
    } else {
        SELF(Actor)->param.value = 0;
    }
    SELF(Actor)->counter = 16 / size;
    SELF(Actor)->vel.z   = vz_start << 8;
    if (span != 0) {
        SELF(Actor)->vel.x = (dir_x << 15) / (SELF(Actor)->counter * span);
        SELF(Actor)->vel.y = (dir_y << 15) / (SELF(Actor)->counter * span);
    } else {
        SELF(Actor)->vel.y = 0;
        SELF(Actor)->vel.x = 0;
    }
    SELF(Actor)->vars[1] = 1;
    return 1;
}

/* func_801FD568 */
MATCH s8 Scene_FlyJumpMove(Actor* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags) {
    Actor* work;
    s32    speed;
    s16    height;
    u8     count;
    s32    sum;

    work              = SELF(Actor);
    speed             = work->vel.z;
    sum               = work->pos.x.fixed;
    count             = work->counter - 1;
    work->pos.x.fixed = sum + work->vel.x;
    work->pos.y.fixed += work->vel.y;
    COORD_INT(work->pos.z) += work->vel.z >> 8;
    work->counter = count;
    work->vel.z   = speed + vz_delta;
    height        = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (SELF(Actor)->vel.z < 0 && height > COORD_INT(SELF(Actor)->pos.z) + 576) {
        COORD_INT(SELF(Actor)->pos.z) = height + 576;
    }
    if (SELF(Actor)->vel.z <= 0 && speed >= 0 && landing_script != GAME_NONE) {
        SELF(Actor)->mirror = flags != 0;
        Script_Request(landing_script);
    }
    if (SELF(Actor)->counter == 0) {
        if (SELF(Actor)->param.value != 0) {
            SELF(Actor)->counter = 0x10 / g_RouteSpeedScale[entry->vars[1]];
            SELF(Actor)->param.value -= 1;
        } else {
            Actor_ApplyVelocity();
            SELF(Actor)->vars[1] = 2;
        }
    }
    return 1;
}

/* func_801FD748 */
MATCH s8 Scene_LandJumpMove(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags) {
    s16 distance;
    s16 z;

    distance = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    z        = COORD_INT(SELF(Actor)->pos.z);
    if (distance < z - 0x240) {
        COORD_INT(SELF(Actor)->pos.z) = z + (SELF(Actor)->vel.z >> 8);
        SELF(Actor)->vel.z += vz_delta;
        return 1;
    }
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) + 0x240;
    SELF(Actor)->vars[1]          = 0;
    return 0;
}

/* func_801FD800 */
MATCH s8 Scene_CheckRhapalaStep(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_WYNDIA_CASTLE) {
        if ((x == TO_COORD(49) || x == TO_COORD_HALF(49)) && (u32)(y - TO_COORD(39)) <= TO_COORD_HALF(2)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 10;
            g_ScenarioState.sub_step = 5;
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            g_ScenarioState.step = 2;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 7) && SYS_TestFlag(g_SceneFlags, 8) == 0 &&
            (y == TO_COORD(55) || y == TO_COORD_HALF(55)) && (u32)(x - TO_COORD(67)) <= TO_COORD_HALF(1)) {
            SYS_SetFlag(g_SceneFlags, 8);
            Game_SetScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 3;
        }
    }
    if (g_GameArea.area_id == AREA_ID_RHAPALA_ENTRANCE && SYS_TestFlag(g_SceneFlags, 16) &&
        SYS_TestFlag(g_SceneFlags, 17) == 0 && (y == TO_COORD(82) || y == TO_COORD_HALF(82)) &&
        (u32)(x - TO_COORD(39)) <= TO_COORD_HALF(11)) {
        Game_SetScriptActive();
        SCRIPT_VARS_CLEAR_ALL();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 5;
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_MAEKYSS_GORGE && SYS_TestFlag(g_SceneFlags, 0) == 0 &&
        (y == TO_COORD(31) || y == TO_COORD_HALF(31)) && (u32)(x - TO_COORD(28)) <= TO_COORD_HALF(3)) {
        Game_SetScriptActive();
        SCRIPT_VARS_CLEAR_ALL();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 12;
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_LIGHTHOUSE_INSIDE) {
        if (SYS_TestFlag(g_SceneFlags, 40) == 0 && SYS_TestFlag(g_SceneFlags, 39) &&
            (x == TO_COORD(48) || x == TO_COORD_HALF(49)) && (u32)(y - TO_COORD(4)) <= TO_COORD_HALF(5)) {
            Game_SetScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 14;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 42) == 0 && SYS_TestFlag(g_SceneFlags, 39) &&
            (x == TO_COORD_HALF(27) || x == TO_COORD(28)) && (u32)(y - TO_COORD(4)) <= TO_COORD_HALF(5)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 20;
            g_ScenarioState.sub_step = 20;
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            g_ScenarioState.step = 14;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_RHAPALA_DOCK) {
        if (SYS_TestFlag(g_SceneFlags, 13) && SYS_TestFlag(g_SceneFlags, 14) == 0 &&
            (x == TO_COORD(67) || x == TO_COORD_HALF(67)) && (u32)(y - TO_COORD(50)) <= TO_COORD_HALF(2)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 10;
            g_ScriptVars[0]          = 0;
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            g_ScenarioState.step = 4;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 30) == 0) {
            if ((x == TO_COORD_HALF(27) || x == TO_COORD(28)) && (u32)(y - TO_COORD(61)) <= TO_COORD_HALF(2)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 30;
                g_ScriptVars[0]          = 0;
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                g_ScenarioState.step = 4;
                return 1;
            }
        } else if (SYS_TestFlag(g_SceneFlags, 36) == 0 && (x == TO_COORD_HALF(27) || x == TO_COORD(28)) &&
                   (u32)(y - TO_COORD(61)) <= TO_COORD_HALF(2)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 20;
            g_ScenarioState.sub_step = 5;
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            g_ScenarioState.step = 10;
            return 1;
        }
    }
    return 0;
}

/* func_801FDD14 */
MATCH s8 Scene_CheckRhapalaCell(s32 x, s32 y) {
    SCENE_PROBE_POSITION(g_SceneRhapalaCells, 4, g_SceneRhapalaHooks);
}

/* func_801FDD7C */
MATCH s32 Scene_CheckFlameChrysm(void) {
    if (Item_Count(ITEM_CATEGORY_WEAPON, WEAPON_FLAME_CHRYSM, 0) == 0) {
        Game_SetScriptActive();
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 0xB;
        return 1;
    }

    Game_SetScriptActive();
    g_ScenarioState.sub_step = 5;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 0xB;
    return 1;
}

/* func_801FDE2C */
MATCH void Scene_RhapalaHookIdle(void) {
}

/* func_801FDE34 */
MATCH s32 Scene_TriggerGenerator(void) {
    if (!SYS_TestFlag(g_SceneFlags, 39)) {
        Game_SetScriptActive();
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 0xD;
        return 1;
    }
    return 1;
}

/* func_801FDEA4 */
MATCH s32 Scene_TriggerBeacon(void) {
    if (SYS_TestFlag(g_SceneFlags, 0x27) == 0) {
        Game_SetScriptActive();
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 15;
        return 1;
    } else if (SYS_TestFlag(g_SaveData.scene_event_flags, 5) == 0 ||
               SYS_TestFlag(g_SaveData.scene_event_flags, 6) == 0) {
        Game_SetScriptActive();
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 15;
        return 1;
    } else if (SYS_TestFlag(g_SceneFlags, 0x2C) == 0) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 5;
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.step     = 15;
        return 1;
    } else {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 30;
        g_ScenarioState.step     = 15;
        return 1;
    }
}

/* func_801FDFFC */
MATCH void Party_LoadRyuMomo(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_RYU_YOUNG);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
}

/* func_801FE048 */
MATCH void Party_LoadMomo(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
}

/* func_801FE08C */
MATCH void Party_LoadNinaYoung(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
    Party_LoadPalettes();
}

/* func_801FE0D0 */
MATCH void Party_LoadNinaMomo(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
}

/* func_801FE11C */
MATCH void Party_JoinMomo(void) {
    Party_MemberJoin(CHAR_ID_MOMO);
}

/* func_801FE13C */
MATCH void Party_JoinPeco(void) {
    Party_MemberJoin(CHAR_ID_PECO);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinNina.inc.c"

/* func_801FE198 */
MATCH void Party_LoadGarr(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_GARR, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_GARR);
}

/* func_801FE1D4 */
MATCH void Scene_JoinNinaSlot8(void) {
    SCENE_JOIN_NINA();
}

/* func_801FE210 */
MATCH void Party_LoadNinaGarr(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_GARR, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
    Party_MemberJoin(CHAR_ID_GARR);
}

/* func_801FE254 */
MATCH void Scene_RemoveRyuGarr(void) {
    Party_MemberRemove(CHAR_ID_RYU_YOUNG);
    Party_MemberRemove(CHAR_ID_GARR);
    Party_LoadPalettes();
}

/* func_801FE284 */
MATCH void Scene_RemoveRyuMomo(void) {
    Party_MemberRemove(CHAR_ID_RYU_YOUNG);
    Party_MemberRemove(CHAR_ID_MOMO);
    Party_LoadPalettes();
}

/* func_801FE2B4 */
MATCH void Scene_RemoveRyuPeco(void) {
    Party_MemberRemove(CHAR_ID_RYU_YOUNG);
    Party_MemberRemove(CHAR_ID_PECO);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RemoveGarr.inc.c"

#include "overlays/scenario/shared/Scene_RemovePeco.inc.c"

/* func_801FE334 */
MATCH void Scene_RemovePecoGarr(void) {
    Party_MemberRemove(CHAR_ID_PECO);
    Party_MemberRemove(CHAR_ID_GARR);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RemoveMomo.inc.c"

/* func_801FE38C */
MATCH void Scene_RemoveMomoPeco(void) {
    Party_MemberRemove(CHAR_ID_MOMO);
    Party_MemberRemove(CHAR_ID_PECO);
    Party_LoadPalettes();
}
