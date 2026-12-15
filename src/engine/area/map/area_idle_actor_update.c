/* The idle actor timer and update. */
#include "engine/game/00/game_00.h"

static void Area_WarpFollowerCloser(s32 target_x, s32 target_y);

static void Area_DirectionToPoint(s32 pos_x, s32 pos_y, s8* direction_out);

/* func_801BC760 */
MATCH u8 Area_UpdateFollowerFollow(void) {
    PartyMember* member;
    PartyMember* state;
    PartyMember* saved;
    s32          lead_x;
    s32          lead_y;
    s32          tgt_x;
    s32          tgt_y;
    s32          near_x;
    s32          near_y;
    s32          cell_x;
    s32          cell_y;
    s32          span;
    s32          dx;
    s32          dy;
    s32          result;
    u8           dir;
    u8           count;

    dir    = SELF(Actor)->direction;
    lead_x = g_Game.members[0].pos.x.fixed + g_Game.members[0].vars[0] * g_Game.members[0].arg.count;
    lead_y = g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count;
    if (g_Game.members[SELF(Actor)->vars[2] ^ 3].u.field.mode.unsigned_value != 9) {
        if (SELF(Actor)->vars[2] == 2) {
            if (g_Game.members[1].pad_06 != 0) {
                SELF(Actor)->vars[3] = 0;
            } else {
                SELF(Actor)->vars[3] = 1;
            }
        } else if (g_PartySize < 3) {
            SELF(Actor)->vars[3] = 0;
        } else {
            tgt_x = g_Game.members[2].pos.x.fixed + g_Game.members[2].vars[0] * g_Game.members[2].arg.count;
            tgt_y = g_Game.members[2].pos.y.fixed + g_Game.members[2].vars[1] * g_Game.members[2].arg.count;
            dx    = abs(SELF(Actor)->pos.x.fixed - lead_x) + abs(SELF(Actor)->pos.y.fixed - lead_y);
            dy    = abs(tgt_x - lead_x) + abs(tgt_y - lead_y);
            if (dy < dx) {
                SELF(Actor)->vars[3] = 2;
            } else {
                SELF(Actor)->vars[3] = 0;
            }
        }
    }
    member = &g_Game.members[SELF(Actor)->vars[3]];
    tgt_x  = member->pos.x.fixed + member->vars[0] * member->arg.count;
    tgt_y  = member->pos.y.fixed + member->vars[1] * member->arg.count;
    span   = TO_COORD(1) + COORD_HALF;
    near_x = tgt_x - g_FacingStepOffsets[member->facing].x * 2;
    near_y = tgt_y - g_FacingStepOffsets[member->facing].y * 2;
    if (member->speed != 0) {
        span = TO_COORD(2);
    }
    if (abs(SELF(Actor)->pos.x.fixed - tgt_x) <= span && abs(SELF(Actor)->pos.y.fixed - tgt_y) <= span) {
        return 1;
    }
    Area_WarpFollowerCloser(near_x, near_y);
    dx = abs(SELF(Actor)->pos.x.fixed - near_x);
    if (dx > TO_COORD(6) || (dy = abs(SELF(Actor)->pos.y.fixed - near_y)) > TO_COORD(6)) {
        g_GameState->u.field.counter.unsigned_value = 5;
    } else if (dx > TO_COORD(2) || dy > TO_COORD(2)) {
        g_GameState->u.field.counter.unsigned_value =
            g_Game.members[SELF(Actor)->vars[3]].u.field.counter.unsigned_value + 1;
    } else {
        g_GameState->u.field.counter.unsigned_value =
            g_Game.members[SELF(Actor)->vars[3]].u.field.counter.unsigned_value;
    }
    state = g_GameState;
    count = state->u.field.counter.unsigned_value;
    if (count >= 3) {
        if (count >= 6) {
            count = 5;
        }
    } else {
        count = 3;
    }
    state->u.field.counter.unsigned_value = count;
    Area_DirectionToPoint(near_x, near_y, (s8*)&SELF(Actor)->direction);
    result = Party_CheckWalkStep();
    if ((result & BYTE_MASK) != 1) {
        dy = abs(g_ScratchPad.cells.words[2] - near_x) + abs(g_ScratchPad.cells.words[3] - near_y);
        dx = abs(SELF(Actor)->pos.x.fixed - near_x) + abs(SELF(Actor)->pos.y.fixed - near_y);
        if (dx < dy) {
            SELF(Actor)->direction = dir;
            result                 = 1;
        }
        if ((result & BYTE_MASK) != 1) {
            return result;
        }
    }
    if (!((g_GameFlags | g_AreaWalkFlags) & 1)) {
        if (SELF(Actor)->header.flags & ACTOR_FLAG_OFFSCREEN) {
            saved       = g_GameState;
            g_GameState = g_Game.members;
            cell_x =
                (g_Game.members[0].pos.x.fixed + g_Game.members[0].vars[0] * g_Game.members[0].arg.count) & ~0x7FFF;
            cell_y =
                (g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count) & ~0x7FFF;
            if (!(Game_TestPlacement(cell_x, cell_y, SELF(Actor)->voice_flags.scene_flag,
                                     Area_HeightRead(cell_x, cell_y)) &
                  BYTE_MASK)) {
                g_GameState              = saved;
                SELF(Actor)->pos.x.fixed = cell_x;
                SELF(Actor)->pos.y.fixed = cell_y;
                SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
                g_GameState->status.field.flags.unsigned_value &= 0xFE;
                g_GameState->status.field.flags.unsigned_value |=
                    g_Game.members[0].status.field.flags.unsigned_value & 1;
                COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(cell_x, cell_y);
                SELF(Actor)->draw_layer       = g_Game.members[0].draw_layer;
                SELF(Actor)->header.mode      = 2;
                SELF(Actor)->header.step      = 2;
                return 0xFF;
            }
            g_GameState = saved;
        }
    }
    return result;
}

/* func_801BCD60 */
MATCH static void Area_WarpFollowerCloser(s32 target_x, s32 target_y) {
    s8  direction;
    s32 start_x;
    s32 start_y;
    s32 far;
    s32 far_y;
    s32 tries;
    s32 left;
    s32 i;
    s32 tried;
    s32 tried_y;
    s16 here;
    s16 height;

    if (!(SELF(Actor)->header.flags & 0x80)) {
        return;
    }
    if ((g_GameFlags | g_AreaWalkFlags) & 1) {
        return;
    }
    if (g_Game.members[0].status.field.flags.value & 1) {
        return;
    }
    start_x = SELF(Actor)->pos.x.fixed;
    start_y = SELF(Actor)->pos.y.fixed;
    far     = abs(start_x - target_x);
    far_y   = abs(start_y - target_y);
    if (far < far_y) {
        far = far_y;
    }
    if (far > 0xFFFFF) {
        tries = ((far - 0xF0000) >> 16) + 1;
    } else {
        tries = 1;
    }
    here = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    tries -= abs(here - Area_HeightRead(target_x, target_y)) >> 8;
    if (tries <= 0) {
        tries = 1;
    }
    for (left = tries; left > 0; left--) {
        Area_DirectionToPoint(target_x, target_y, &direction);
        SELF(Actor)->pos.x.fixed = start_x + (g_FacingStepOffsets[(u8)direction].x << 1) * left;
        /* FAKE: non-const view of the facing table on the second read keeps retail's store order. */
        SELF(Actor)->pos.y.fixed = start_y + ((*(Offset2(*)[8])g_FacingStepOffsets)[(u8)direction].y << 1) * left;
        height = Area_HeightReadStep(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (u8)direction);
        if (!(Game_TestPlacement(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                 SELF(Actor)->voice_flags.scene_flag, height) &
              BYTE_MASK)) {
            break;
        }
        tried = SELF(Actor)->pos.x.fixed;
        for (i = 1; i < tries - left - 1; i++) {
            SELF(Actor)->pos.x.fixed = tried + (i << 16);
            height                   = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
            if (!(Game_TestPlacement(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, height) &
                  BYTE_MASK)) {
                break;
            }
            SELF(Actor)->pos.x.fixed = tried - (i << 16);
            height                   = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
            if (!(Game_TestPlacement(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, height) &
                  BYTE_MASK)) {
                break;
            }
        }
        if (i < tries - left - 1) {
            break;
        }
        tried_y                  = SELF(Actor)->pos.y.fixed;
        SELF(Actor)->pos.x.fixed = tried;
        for (i = 1; i < tries - left - 1; i++) {
            SELF(Actor)->pos.y.fixed = tried_y + (i << 16);
            height                   = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
            if (!(Game_TestPlacement(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, height) &
                  BYTE_MASK)) {
                break;
            }
            SELF(Actor)->pos.y.fixed = tried_y - (i << 16);
            height                   = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
            if (!(Game_TestPlacement(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, height) &
                  BYTE_MASK)) {
                break;
            }
        }
        if (i < tries - left - 1) {
            break;
        }
    }
    if (left == 0) {
        goto reset;
    }
    if (abs(SELF(Actor)->pos.x.fixed - g_Game.members[0].pos.x.fixed) > 0x60000 ||
        abs(SELF(Actor)->pos.y.fixed - g_Game.members[0].pos.y.fixed) > 0x60000) {
        if (Area_GetWidth(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) & BYTE_MASK) {
            g_GameState->status.field.flags.unsigned_value &= 0xFE;
            SELF(Actor)->draw_layer = g_AreaDrawMode;
            SELF(Actor)->direction  = direction;
        } else {
        reset:
            SELF(Actor)->pos.x.fixed = start_x;
            SELF(Actor)->pos.y.fixed = start_y;
        }
    } else {
        SELF(Actor)->pos.x.fixed = start_x;
        SELF(Actor)->pos.y.fixed = start_y;
    }
    SELF(Actor)->pos.x.fixed &= ~0x7FFF;
    SELF(Actor)->pos.y.fixed &= ~0x7FFF;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
}

/* func_801BD290 */
MATCH static void Area_DirectionToPoint(s32 pos_x, s32 pos_y, s8* direction_out) {
    Actor* work;
    s32    dx;
    s32    dy;
    s8     direction;

    work = SELF(Actor);
    dx   = pos_x - work->pos.x.fixed;
    dy   = pos_y - work->pos.y.fixed;
    if (dx < 0 && dy < 0) {
        *direction_out = 0;
        return;
    }
    if (dx > 0 && dy > 0) {
        direction = 4;
    } else if (dx < 0 && dy > 0) {
        direction = 6;
    } else if (dx > 0 && dy < 0) {
        direction = 2;
    } else if (dx > 0 && dy == 0) {
        direction = 3;
    } else if (dx < 0 && dy == 0) {
        direction = 7;
    } else if (dx == 0 && dy > 0) {
        direction = 5;
    } else if (dx == 0 && dy < 0) {
        direction = 1;
    } else {
        return;
    }
    *direction_out = direction;
}

/* func_801BD32C */
MATCH void Area_WaitLeaderSwitch(void) {
    if (!(g_Game.walk_flags & AREA_WALK_LEADER_SWITCH_ACTIVE)) {
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801BD35C */
MATCH void Area_WaitMenu(void) {
    if (!(g_Game.walk_flags & AREA_WALK_MENU_ACTIVE)) {
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801BD38C */
MATCH void Area_FollowerDoNothing(void) {
}

/* func_801BD394 */
MATCH void Area_FollowerPersonalAction(void) {
    Actor* actor;
    Actor* slot;
    s32    x;
    s32    y;
    s32    range;
    s32    dx;
    s32    dy;
    u8     count;
    u8     flag;

    flag = 0;
    if (((g_Game.members[0].chr.character_id == CHAR_ID_TEEPO) ||
         (g_Game.members[0].chr.character_id == CHAR_ID_PECO)) &&
        ((*(u32*)g_Game.members & 0xFFFF00) == 0x10A00)) {
        flag = 1;
    }
    if (g_GameRequest != GAME_REQUEST_IDLE) {
        flag = 1;
    }
    actor = SELF(Actor);
    slot  = (Actor*)&g_Game.members[actor->vars[3]];
    count = slot->timer;
    x     = slot->pos.x.fixed + slot->vel.x * count;
    y     = slot->pos.y.fixed + slot->vel.y * count;
    range = TO_COORD(1) + COORD_HALF;
    if (slot->voice_flags.scene_flag != 0) {
        range = TO_COORD(2);
    }
    dx = actor->pos.x.fixed - x;
    dx = ABS(dx);
    if (dx > range) {
        flag = 1;
    } else {
        dy = actor->pos.y.fixed - y;
        dy = ABS(dy);
        if (dy > range) {
            flag = 1;
        }
    }
    if ((g_Game.walk_flags & (AREA_WALK_LEADER_SWITCH_ACTIVE | AREA_WALK_MENU_ACTIVE | AREA_WALK_TRANSITION)) || flag) {
        g_Game.current->u.field.mode.unsigned_value = 0;
    } else {
        g_PersonalActionHandlers[g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK]();
    }
    if (g_Game.current->u.field.mode.unsigned_value == 0) {
        Script_Request(SELF(Actor)->direction);
        SELF(Actor)->timer = 0;
        Party_BattlersClearState(SELF(Actor)->vars[2]);
        SELF(Actor)->header.mode = 1;
        SELF(Actor)->param.value = 0;
        Party_FollowerWalk();
    }
}

/* func_801BD5A4 */
MATCH void Area_FollowerSurpriseUpdate(void) {
    Actor*       work;
    Actor*       tail;
    PartyMember* member;

    work = SELF(Actor);
    switch (work->header.step) {
        case 0:
            if (g_Game.members[0].u.field.mode.unsigned_value != 8) {
                work->header.mode = 1;
                ACTOR_CLEAR_STEP();
            }
            break;
        case 1:
            SELF(Actor)->param.value = Actor_FindFreeSpawned();
            if (SELF(Actor)->param.value != GAME_NONE) {
                g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 6;
                g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot    = 1;
                tail                                                        = SELF(Actor);
                member                                                      = g_Game.current;
                g_SpawnedActors[tail->param.actor_slot].vx                  = 0;
                g_SpawnedActors[tail->param.actor_slot].selection           = D_80181B28[member->chr.character_id];
                g_SpawnedActors[tail->param.actor_slot].screen_x            = tail->screen_x;
                g_SpawnedActors[tail->param.actor_slot].screen_y            = tail->screen_y;
                tail->header.step                                           = 2;
            } else {
                ACTOR_CLEAR_STEP();
            }
            break;
        case 2:
            if (g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags == 0) {
                ACTOR_CLEAR_STEP();
            }
            break;
    }
    Script_AnimStepLoop();
}
