/* The scene dispatch, init and step timer. */
#include "engine/slus/slus.h"

/* Installs the mode work area and dispatches through the g_AreaSceneModeHandlers table. */
/* func_80167344 */
MATCH void Area_SceneDispatch(void) {
    SELF_SET(&D_8014626C);
    g_GameState = g_Game.members;
    D_8014625C  = g_PadStates[0].held;
    g_AreaSceneModeHandlers[D_8014626D]();
}

/* Seeds the scratch work area for the incoming scene: clears work byte 0x5, copies D_80145FBC to byte 0xB, sets byte 0x11C of the local-work block, stores g_Game.members[0].pos.x.fixed/8/C at +0x34/+0x38/+0x3C and advances the work byte at 0x1. */
/* func_801673AC */
MATCH void Area_SceneInit(void) {
    Actor* work;

    SELF(Actor)->vars[2]                   = 0;
    SELF(Actor)->param.value               = g_Game.members[0].status.field.flags.unsigned_value;
    LOBU(g_Game.current->u.turn.hp_change) = 3; /* FAKE: retail stores the byte. */
    work                                   = SELF(Actor);
    work->pos.x.fixed                      = g_Game.members[0].pos.x.fixed;
    work->pos.y.fixed                      = g_Game.members[0].pos.y.fixed;
    work->pos.z.fixed                      = g_Game.members[0].pos.z.fixed;
    work->header.mode                      = work->header.mode + 1;
}

/* func_80167428 */
MATCH void Area_SceneCameraUpdate(void) {
    PartyMember* player;
    s32          dx;
    s32          dy;
    s32*         px;
    s32*         py;
    u16*         substate;
    u8           steps;
    s16          rise;
    u8           flag;

    if (g_PadStates[0].pressed & PADstart) {
        px                = &g_AreaScrollTargetX;
        g_AreaCameraSpeed = 0x20;
        player            = g_Game.current;
        dx                = abs(*px - player->pos.x.fixed);
        py                = &g_AreaScrollTargetY;
        dy                = abs(*py - player->pos.y.fixed);
        *px               = player->pos.x.fixed;
        *py               = player->pos.y.fixed;
        if (dx < dy) {
            dx = dy;
        }
        steps = (u32)dx >> 13;
        rise  = COORD_INT(player->pos.z);
        rise -= g_AreaCameraHeight;
        if (steps != 0) {
            g_AreaCameraHeightDelta = rise / steps;
        } else {
            g_AreaCameraHeightDelta = 0;
        }
        g_Game.current->u.field.counter.unsigned_value = 3;
        SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->header.mode = 3;
        return;
    }
    if (D_8014625C & g_InputMasks[FIELD_INPUT_VIEW]) {
        g_Game.current->u.field.counter.unsigned_value = 3;
        substate                                       = &g_GameEntrySubstate;
        (*substate)++;
        SELF(Actor)->header.mode = 1;
        SELF(Actor)->header.step = 0;
        return;
    }
    if (!(Game_GetInput() & BYTE_MASK)) {
        g_Game.current->u.field.counter.unsigned_value = 3;
        {
            Actor* w = SELF(Actor);
            w->timer = 0;
            w->vel.x = 0;
            w->vel.y = 0;
            w->vel.z = 0;
        }
        g_AreaCameraSpeed        = 0;
        g_AreaCameraHeightDelta  = 0;
        SELF(Actor)->header.mode = 1;
        return;
    }
    if (!Actor_StepWalk()) {
        {
            Actor* a = SELF(Actor);
            dx       = abs(g_Game.members[0].pos.x.fixed - (a->pos.x.fixed + g_FacingStepOffsets[a->direction].x));
            dy       = abs(g_Game.members[0].pos.y.fixed - (a->pos.y.fixed + g_FacingStepOffsets[a->direction].y));
        }
        if (dx > TO_COORD(6) || dy > TO_COORD(6) || g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
            {
                Actor* w = SELF(Actor);
                w->timer = 0;
                w->vel.x = 0;
                w->vel.y = 0;
                w->vel.z = 0;
            }
            g_AreaCameraSpeed        = 0;
            g_AreaCameraHeightDelta  = 0;
            SELF(Actor)->header.mode = 1;
        } else {
            flag = g_SaveData.auto_run;
            if (D_8014625C & g_InputMasks[FIELD_INPUT_RUN]) {
                if ((flag ^ 1) == 0) {
                    goto walk_speed;
                }
            } else {
                if (flag == 0) {
                    goto walk_speed;
                }
            }
            g_Game.current->u.field.counter.unsigned_value = 4;
            goto walk_done;
        walk_speed:
            g_Game.current->u.field.counter.unsigned_value = 3;
        walk_done:
            Area_RunWalk();
            Area_CheckWalkStepHeight();
            SELF(Actor)->timer--;
            Actor_MovementUpdate();
            SELF(Actor)->header.mode = 2;
        }
    } else {
        g_Game.current->u.field.counter.unsigned_value = 3;
        SELF(Actor)->timer                             = 0;
        SELF(Actor)->header.mode                       = 1;
    }
    g_GameRequest = GAME_REQUEST_SCENE_CAMERA;
    g_AreaWalkFlags &= 0x1F;
}

#define AREA_SCENE_TIMER_EXPIRED Area_SceneReset

/* Tick the scene timer and run Area_SceneReset when it expires, else the motion update. */
/* func_80167800 */
MATCH void Area_SceneStepTimer(void) {
    Actor* work;
    u8     timer;

    work  = SELF(Actor);
    timer = work->timer;
    if (timer == 0) {
        AREA_SCENE_TIMER_EXPIRED();
        return;
    }
    work->timer = timer - 1;
    Actor_MovementUpdate();
}
