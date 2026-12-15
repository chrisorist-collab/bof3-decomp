/* The follower climb and its ladder. */
#include "engine/game/00/game_00.h"

/* func_801BD7F8 */
/* Runs the follower's ladder step that header.step selects. */
/* func_801BD7F8 */
MATCH void Area_ClimbFollower(void) {
    g_AreaClimbFollowerStepHandlers[SELF(Actor)->header.step]();
}

/* func_801BD83C */
/* Compares the height of the member being followed with the actor's own and climbs up, climbs down or jumps off. */
/* func_801BD83C */
MATCH void Area_ClimbFollowerLadder(void) {
    s32 alt;
    s32 diff;
    s32 result;
    s32 type;
    u16 screen_y;
    u8  mode;
    s32 member;
    s32 value;

    member   = SELF(Actor)->vars[3];
    mode     = g_Game.members[member].u.field.mode.unsigned_value;
    screen_y = COORD_INT(g_Game.members[member].pos.z);
    if (mode == 3) {
        value = COORD_INT(SELF(Actor)->pos.z);
        diff  = value - (s16)screen_y;
        diff  = ABS(diff);
        if (diff >= 0x81) {
            result = (s16)screen_y < value;
        } else {
            result = 3;
        }
    } else {
        alt    = COORD_INT(SELF(Actor)->pos.z);
        result = ((s16)screen_y < alt) * 2;
    }
    type = result & BYTE_MASK;
    switch (type) {
        case AREA_CLIMB_UP:
            Area_ClimbUp();
            break;
        case AREA_CLIMB_DOWN:
            Area_ClimbDown();
            break;
        case AREA_CLIMB_JUMP_OFF:
            Area_ClimbJumpOff();
            break;
    }
}

/* func_801BD938 */
MATCH bool Area_TryFollowerIdleAction(void) {
    u8 index;
    u8 slot;

    if (g_Game.members[0].u.field.mode.unsigned_value == 8) {
        return 0;
    }
    if (g_GameRequest != GAME_REQUEST_IDLE) {
        return 0;
    }
    index = g_Game.current->character_index;
    if (g_SaveData.characters[index].status & STATUS_CONFUSED) {
        return 0;
    }
    g_Game.current->u.field.step.unsigned_value++;
    if (g_Game.current->u.field.step.unsigned_value < 0xF1U) {
        return 0;
    }
    g_Game.current->u.field.step.unsigned_value = 0;
    if (g_Game.members[0].u.field.mode.unsigned_value == 9) {
        return 0;
    }
    slot = SELF(Actor)->vars[2];
    if (g_Game.members[slot ^ 0x3].u.field.mode.unsigned_value == 9) {
        return 0;
    }
    if (slot == (RANDOM_MASK(1) + 1)) {
        g_Game.current->u.field.mode.unsigned_value = 9;
        Script_Request(SELF(Actor)->direction);
        SELF(Actor)->timer       = 2;
        SELF(Actor)->header.mode = 6;
        ACTOR_CLEAR_STEP();
        return 1;
    }
    return 0;
}

/* func_801BDAB8 */
MATCH void Area_QueuePartyDraw(void) {
    s32 index;
    s32 off;

    for (index = g_PartySize - 1; index >= 0; index--) {
        off = index * sizeof(PartyMember);
        if ((((u8*)g_Game.members)[off] & 0x40) == 0) {
            SELF_SET(((u8*)g_Game.members + off));
            if (g_GameRequest == GAME_REQUEST_BATTLE) {
                Area_SetDrawMode();
            } else {
                Area_AddGridActor();
            }
        }
    }
}
