/* The zenny reward and the personal action requests: rock kick and push. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* func_801B5E58 */
MATCH void Game_RewardZenny(s32 zenny) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    TEXT_Format(g_TextVariables[0], g_GameRewardZennyFormat, zenny);
    UI_MessageRequest(MSG_SYSTEM_FOUND_ZENNY);
    g_GameRequest = GAME_REQUEST_MESSAGE;
    Party_AddZenny(zenny, 0);
}

/* func_801B5EBC */
MATCH bool Game_RequestPersonalAction(void) {
    u8 type;

    type = g_Game.current->chr.character_id;
    if (type == CHAR_ID_GARR || type == CHAR_ID_REI)
        return 0;
    if (type == CHAR_ID_RYU_PAJAMAS || type == CHAR_ID_WHELP)
        return 0;
    if (!(g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_PERSONAL_ACTION]))
        return 0;
    if (g_GameRequestFlags & AREA_LOAD_FLAG_WORLD_MAP)
        return 0;
    SELF(Actor)->header.mode = FIELD_TASK_MODE_PERSONAL_ACTION;
    ACTOR_CLEAR_STEP();
    g_Game.current->u.field.mode.unsigned_value = GAME_PANEL_MODE_PERSONAL_ACTION;
    return 1;
}

/* func_801B5F68 */
MATCH bool Game_RequestRockKick(s32 walk_speed) {
    s32 type;
    s8  result;

    type = g_Game.current->chr.character_id;
    if (type != CHAR_ID_TEEPO && type != CHAR_ID_PECO)
        return false;
    if (!(SELF(Actor)->direction & 0x1))
        return false;
    if ((walk_speed & BYTE_MASK) != FIELD_SPEED_RUN)
        return false;
    result = Game_FindRockAhead();
    if (result == -1)
        return false;
    g_Game.current->u.field.mode.unsigned_value = GAME_PANEL_MODE_PERSONAL_ACTION;
    SELF(Actor)->param.value                    = result;
    SELF(Actor)->header.mode                    = FIELD_TASK_MODE_PERSONAL_ACTION;
    SELF(Actor)->header.step                    = 1;
    SELF(Actor)->vars[0]                        = 0;
    return true;
}

/* func_801B6044 */
MATCH bool Game_RequestGarrPush(void) {
    if (g_Game.current->chr.character_id != CHAR_ID_GARR) {
        return 0;
    }
    if ((SELF(Actor)->direction & 0x1) == 0) {
        return 0;
    }
    SELF(Actor)->param.value++;
    if (SELF(Actor)->param.value != GARR_PUSH_HOLD_FRAMES) {
        return 0;
    }
    SELF(Actor)->header.mode                    = FIELD_TASK_MODE_PERSONAL_ACTION;
    SELF(Actor)->header.step                    = 0;
    g_Game.current->u.field.mode.unsigned_value = GAME_PANEL_MODE_PERSONAL_ACTION;
    return 1;
}

/* func_801B60DC */
MATCH static void Game_StartInteract(s32 actor_index) {
    s32 index;

    index = actor_index & BYTE_MASK;
    if (g_Actors[index].vars[3] != 9) {
        g_Actors[index].interaction_flags |= ACTOR_INTERACTION_SCRIPT_PENDING;
        Actor_RequestRoute(SELF(Actor)->direction);
        ACTOR_CLEAR_STEP();
        g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
        return;
    }
    if ((LOBU(g_GameRequestFlags) & (AREA_LOAD_FLAG_NO_ACTOR_SCRIPT | AREA_LOAD_FLAG_WORLD_MAP)) != 1) {
        if (!(g_GameRequestFlags & AREA_LOAD_FLAG_NO_ACTOR_SCRIPT)) {
            if (s_RouteSlotAlternates[g_Game.current->chr.character_id] != 0) {
                Script_Request((SELF(Actor)->direction >> 1) + 0x34);
            } else {
                Script_Request(SELF(Actor)->direction);
            }
        }
        g_Game.current->status.field.slot = actor_index;
        SELF(Actor)->header.mode          = 0xB;
        ACTOR_CLEAR_STEP();
    }
}

/* func_801B6258 */
MATCH bool Game_RequestInteract(void) {
    s8     prev;
    s32    current;
    u8     saved;
    Actor* work;
    u8     sel;

    if (g_Game.action_cooldown != 0) {
        return 0;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_INTERACT]) == 0) {
        return 0;
    }
    saved = SELF(Actor)->direction;
    Area_TestCellCodeAhead(0x30);
    current = Area_FindInteractTarget();
    prev    = current;
    if ((prev != -1) || (SELF(Actor)->direction = saved, current = Area_FindInteractTarget(), (s8)current != prev)) {
        Game_StartInteract(current & BYTE_MASK);
        return 1;
    }
    if ((Area_TestCellCodeAhead(0x51) & BYTE_MASK) &&
        (Game_ScenarioCall(SP_REF(u16, 0x0u), GAME_ENTITY_ENTRY_DATA) != 0)) {
        Actor_RequestRoute(SELF(Actor)->direction);
        ACTOR_CLEAR_STEP();
        return 1;
    }
    SELF(Actor)->direction = saved;
    if (!((Area_TestCellCodeAhead(0x50) & BYTE_MASK) || (Area_TestCellCodeAhead(0x53) & BYTE_MASK) ||
          (Area_TestCellCodeAhead(0x55) & BYTE_MASK) || (Area_TestCellCodeAhead(0x52) & BYTE_MASK))) {
        return 0;
    }
    Psx_ReturnZeroIfNullExamine(Actor_FindExamineRecord(), &SELF(Actor)->direction, saved);
    sel  = ((TileRun*)Actor_FindExamineRecord())->flags & 0xF;
    work = SELF(Actor);
    if ((work->direction == sel) || (sel == 8)) {
        work->header.mode = 7;
        ACTOR_CLEAR_STEP();
        return 1;
    }
    work->direction = saved;
    return 0;
}

/* func_801B6418 */
MATCH void Game_SetBattlefieldEntry(void) {
    u16 world_id;
    s32 offset;

    world_id = g_GameAreaId;
    offset   = 0;
loop:
    if (world_id == *(u16*)(&g_WorldMapBattlefields.bytes[offset])) {
        g_GameEntryAreaId = *(u16*)(&g_WorldMapBattlefieldContexts[offset]);
        goto end; /* the routing table entry matched */
    }
    offset += 4;
    if (offset < 0x28) {
        goto loop;
    }
end:;
}

/* The world map supplies the cell code and the camp menu supplies the icon type. Neither affects the destination. */
/* func_801B6470 */
MATCH bool Game_TryWorldMapExit(s32 unused) {
    u16 world_id;
    s32 index;
    s32 i;
    s32 map_id;
    s32 x;
    s32 y;

    if ((g_Game.flags & 0x4000) == 0 && (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) != 0xC) {
        if (LOHU(g_GameAreaId) != AREA_ID_DESERT_OF_DEATH_MAP) {
            if ((Game_IsWorldMapExitBlockedCell(COORD_INT(g_Game.members[0].pos.x),
                                                COORD_INT(g_Game.members[0].pos.y)) &
                 BYTE_MASK) != 0) {
                return 0;
            }
            if ((g_Game.walk_flags & AREA_WALK_TRANSITION) != 0) {
                return 0;
            }
            world_id = g_GameAreaId;
            for (i = 0; i < WORLD_MAP_DESTINATION_COUNT; i++) {
                if (world_id == g_WorldMapDestinations[i].area_id) {
                    g_GameEntryFacing = 4;
                    g_GameEntryAreaId = g_WorldMapDestinations[i].map_id;
                    g_GameEntryPosX   = g_WorldMapDestinations[i].pos.x << 16;
                    g_GameEntryPosY   = g_WorldMapDestinations[i].pos.y << 16;
                    return 1;
                }
            }
            return 0;
        }
        index             = g_AreaSceneScriptActive == 0 ? 3 : 0;
        map_id            = s_AreaScenePositions[index];
        g_GameEntryAreaId = map_id;
        x                 = s_AreaScenePositions[index + 1];
        g_GameEntryPosX   = x << 16;
        y                 = s_AreaScenePositions[index + 2];
        g_GameEntryFacing = 4;
        g_GameEntryPosY   = y << 16;
        return 1;
    }
    return 0;
}

/* func_801B6610 */
MATCH bool Game_IsWorldMapExitBlockedCell(s16 map_x, s16 map_y) {
    s32 cell_code;
    s32 index;
    s32 sentinel;
    u8  entry;

    cell_code = Area_CellGetCode(map_x, map_y);
    index     = 0;
    sentinel  = 0xFF;
    cell_code &= BYTE_MASK;
    do {
        entry = s_AreaCellTypes[index];
        if (entry == sentinel)
            return 0;
        index += 1;
    } while (cell_code != entry);
    return 1;
}
