/* The leader switch, menu, camera look and scene camera requests, the input read and the rock probe. */
#include "engine/game/00/game_00.h"

/* func_801B5684 */
MATCH bool Game_LeaderSwitchRequest(void) {
    if (g_Game.party_size >= 2U) {
        if (!((g_Game.flags | g_Game.walk_flags) & AREA_WALK_ACCEPT_LOCK) &&
            (g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_SWITCH_LEADER])) {
            if (Party_CanSwitchLeader() & BYTE_MASK) {
                SELF(Actor)->header.mode = FIELD_TASK_MODE_LEADER_SWITCH;
                SELF(Actor)->header.step = 0;
                SELF(Actor)->vars[0]     = 0;
                g_Game.walk_flags |= AREA_WALK_LEADER_SWITCH_ACTIVE;
                return 1;
            }
        }
    }
    return 0;
}

/* func_801B5758 */
/* Opens the field menu on the menu button; true when requested. */
/* func_801B5758 */
MATCH bool Game_MenuRequestField(void) {
    if (g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_MENU]) {
        if (!(g_Game.flags & GAME_FLAG_MENU_LOCK)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
            g_Game.walk_flags |= AREA_WALK_MENU_ACTIVE;
            Actor_RequestRoute(SELF(Actor)->direction);
            SELF(Actor)->header.mode = FIELD_TASK_MODE_MENU;
            SELF(Actor)->header.step = 0;
            return 1;
        }
    }
    return 0;
}

/* func_801B57F8 */
MATCH static s32 Game_CanAcceptFieldRequest(void) {
    u32 mode;

    if (((g_Game.flags | g_Game.walk_flags) & AREA_WALK_BUSY_ALL) != 0) {
        return 0;
    }
    mode = g_Game.party_size;
    if (mode <= 1u || (g_Game.members[1].header.mode != 1 && g_Game.members[1].header.mode != 6) || mode != 3 ||
        g_Game.members[2].header.mode == 1 || g_Game.members[2].header.mode == 6) {
        return 1;
    }
    return 0;
}

/* func_801B5884 */
/* Starts the camera look state on the view button; true when requested. */
/* func_801B5884 */
MATCH bool Game_CameraLookRequest(void) {
    if (!(g_Game.flags & 0x2000) && (g_Game.input & g_InputMasks[FIELD_INPUT_VIEW])) {
        g_GameRequest = GAME_REQUEST_CAMERA_LOOK;
        Actor_RequestRoute(SELF(Actor)->direction);
        SELF(Actor)->header.mode = 1;
        ACTOR_CLEAR_STEP();
        return 1;
    }
    return 0;
}

/* func_801B5910 */
/* Starts the scene camera state unless the area load flags forbid it; true when requested. */
/* func_801B5910 */
MATCH bool Game_SceneCameraRequest(void) {
    if (!(g_Game.flags & 0x2000)) {
        if (!(g_GameRequestFlags & (AREA_LOAD_FLAG_WORLD_MAP | AREA_LOAD_FLAG_FISHING | AREA_LOAD_FLAG_NO_ACTOR_SCRIPT |
                                    AREA_LOAD_FLAG_SHOP)) &&
            (g_PadStates[0].pressed & PADstart)) {
            Actor_RequestRoute(SELF(Actor)->direction);
            g_GameRequest            = GAME_REQUEST_SCENE_CAMERA;
            SELF(Actor)->header.mode = 0xE;
            SELF(Actor)->header.step = 0;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* func_801B59B4 */
MATCH bool Game_GetInput(void) {
    s32 type;

    type = g_Game.input & INPUT_DIRECTIONAL;
    switch (type) {
        case PADLup:
            SELF(Actor)->direction = FACING_UP_LEFT;
            break;
        case PADLup | PADLright:
            SELF(Actor)->direction = FACING_UP;
            break;
        case PADLright:
            SELF(Actor)->direction = FACING_UP_RIGHT;
            break;
        case PADLright | PADLdown:
            SELF(Actor)->direction = FACING_RIGHT;
            break;
        case PADLdown:
            SELF(Actor)->direction = FACING_DOWN_RIGHT;
            break;
        case PADLdown | PADLleft:
            SELF(Actor)->direction = FACING_DOWN;
            break;
        case PADLleft:
            SELF(Actor)->direction = FACING_DOWN_LEFT;
            break;
        case PADLleft | PADLup:
            SELF(Actor)->direction = FACING_LEFT;
            break;
        default:
            return 0;
    }
    return 1;
}

/* func_801B5AE4 */
MATCH s8 Game_FindRockAhead(void) {
    s32 index;
    s32 route;
    s32 pos_x;
    s32 pos_y;

    index = 0;
    route = SELF(Actor)->direction;
    pos_x = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[route].x;
    pos_y = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[route].y;
    do {
        if (g_SpawnedActors[index].header.flags != 0 && g_SpawnedActors[index].type == ACTOR_TYPE_ROCK) {
            /* FAKE: Actor_IsInRange reads the row through the field actor layout. */
            if (Actor_IsInRange(pos_x, pos_y, COORD_INT(SELF(Actor)->pos.z), 0, (Actor*)&g_SpawnedActors[index]) &
                BYTE_MASK) {
                return index;
            }
        }
        index += 1;
    } while (index < 20U);
    return -1;
}
