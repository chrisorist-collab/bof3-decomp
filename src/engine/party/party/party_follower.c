/* The follower run and its helpers. */
#include "engine/game/00/game_00.h"

/* func_801BBE48 */
/* Runs a follower's frame: the per-frame helper, then the mode handler. */
/* func_801BBE48 */
MATCH void Party_UpdateFollower(void) {
    Party_RestoreFlashPalette();
    /* Native builds skip the reserved follower modes instead of calling through NULL. */
    PORT(if (g_PartyFollowerModeHandlers[SELF(Actor)->header.mode] == NULL) return;)
    g_PartyFollowerModeHandlers[SELF(Actor)->header.mode]();
}

/* func_801BBE98 */
MATCH void Party_FollowerStart(void) {
    Actor* actor;
    Actor* work2;
    /* FAKE: post-call reload must land in a0 for the retail schedule. */
    FAKE_REG(Actor*, ptr, "a0");
    s16 ret;

    Actor_ClearVelocity();

    actor               = SELF(Actor);
    actor->vars[3]      = actor->vars[2] - 1;
    work2               = SELF(Actor);
    actor->args[0]      = 0;
    actor->args[1]      = 0;
    actor->gravity      = 0;
    work2->option_flags = 0;

    work2 = SELF(Actor);
    ret   = Area_HeightRead(work2->pos.x.fixed, work2->pos.y.fixed);

    actor                       = SELF(Actor);
    actor->tint.rgb.r           = 0;
    ptr                         = SELF(Actor);
    COORD_INT(actor->pos.z)     = ret;
    ptr->tint.rgb.g             = 0;
    SELF(Actor)->tint.rgb.b     = 0;
    SELF(Actor)->tint.rgb.flags = 2;

    g_Game.current->u.field.counter.value = 3;
    g_Game.current->u.field.mode.value    = 0;
    g_Game.current->u.field.step.value    = 0;

    Script_Select(SELF(Actor)->direction);

    actor = SELF(Actor);
    actor->header.mode++;
    ACTOR_CLEAR_STEP();
}

/* func_801BBFB4 */
MATCH void Party_FollowerRun(void) {
    Callback handler = g_PartyFollowerStepHandlers[SELF(Actor)->header.step];
    handler();
    Script_AnimStepLoop();
}

/* func_801BC000 */
MATCH void Party_FollowerWalk(void) {
    s32    temp0;
    s32    not_zero;
    s32    bit;
    s32    temp1;
    s32    temp2;
    s32    val0;
    u8     ret;
    u8     temp3;
    u8     temp4;
    Actor* temp5;
    Actor* temp6;
    Actor* temp7;
    Actor* temp8;
    Actor* temp9;
    Actor* temp10;
    Actor* temp11;
    Actor* temp12;

    temp5 = SELF(Actor);
    if (g_GameRequest == GAME_REQUEST_SCENE_CAMERA) {
        temp5->header.mode = 0xE;
        temp7              = SELF(Actor);
        temp7->header.step = 0;
        return;
    }
    if (g_Game.walk_flags & AREA_WALK_TRANSITION) {
        temp5->header.mode       = 5;
        SELF(Actor)->header.step = PARTY_FOLLOWER_STEP_WALK;
        temp9                    = SELF(Actor);
        temp9->param.value       = 0;
        return;
    }
    bit = g_Game.walk_flags & AREA_WALK_LEADER_SWITCH_ACTIVE;
    if (!bit && !(g_Game.walk_flags & AREA_WALK_MENU_ACTIVE)) {
        ret = Party_TestFloorDamageHeavy(1) & BYTE_MASK;
        if (ret != 0) {
            return;
        }
        ret = Party_TestFloorDamageMedium(1) & BYTE_MASK;
        if (ret != 0) {
            return;
        }
        {
            {
                if (*g_PartyLeaderMode == 0xA) {
                    Script_Request(SELF(Actor)->direction);
                    SELF(Actor)->header.mode = 7;
                    temp7                    = SELF(Actor);
                    temp7->header.step       = 0;
                    return;
                }
                if ((Area_TryFollowerIdleAction() & BYTE_MASK) == 0) {
                    temp2 = Area_UpdateFollowerFollow() & BYTE_MASK;
                    if (temp2 < 5) {
                        not_zero = temp2 != 0;
                        if (not_zero) {
                            goto case_b;
                        }
                        if (temp2 == 0) {
                            goto case_a;
                        }
                        return;
                    }
                    if (temp2 == 6) {
                        goto case_6;
                    }
                    if (temp2 < 6) {
                        goto case_5;
                    }
                    return;
                case_a:
                    if ((Area_GetActorFacingStepX() << 0x18) != 0) {
                        Script_Request(SELF(Actor)->direction);
                        temp7              = SELF(Actor);
                        temp7->header.step = 0;
                        return;
                    }
                    if (!(g_SaveData.characters[g_Game.current->character_index].status & STATUS_CONFUSED)) {
                        g_Game.current->u.field.step.value = 0;
                    }
                    Area_SetWalkVelocity();
                    Area_CheckWalkStepHeight();
                    Script_Request((SELF(Actor)->direction + 8) & BYTE_MASK);
                    if (g_Game.current->chr.character_id == CHAR_ID_GARR) {
                        temp10 = SELF(Actor);
                        temp3  = temp10->timer;
                        Area_HeightRead(temp10->pos.x.fixed + (temp10->vel.x * temp3),
                                        temp10->pos.y.fixed + (temp10->vel.y * temp3));
                    }
                    temp11        = SELF(Actor);
                    temp11->timer = (temp11->timer - 1);
                    Actor_MovementUpdate();
                    g_Game.current->u.field.mode.value = 1;
                    temp6                              = SELF(Actor);
                    temp6->header.step                 = 1;
                    return;
                case_b:
                    Actor_ClearVelocity();
                    Script_Request(SELF(Actor)->direction);
                    g_Game.current->u.field.mode.value = 0;
                    temp7                              = SELF(Actor);
                    temp7->header.step                 = 0;
                    return;
                case_5:
                    g_Game.current->u.field.counter.value = 3;
                    Script_Request(SELF(Actor)->direction);
                    g_Game.current->u.field.mode.value = 4;
                    SELF(Actor)->header.mode           = 2;
                    temp8                              = SELF(Actor);
                    temp8->header.step                 = PARTY_MOVE_STEP_JUMP;
                    return;
                case_6:
                    g_Game.current->u.field.counter.value = 3;
                    Script_Request(SELF(Actor)->direction);
                    g_Game.current->u.field.mode.value = 3;
                    SELF(Actor)->header.mode           = FIELD_TASK_MODE_CLIMB;
                    temp12                             = SELF(Actor);
                    temp4                              = temp12->direction;
                    if ((temp4 == FACING_UP) || (temp4 == FACING_LEFT)) {
                        temp12->header.step = 0;
                        return;
                    }
                    temp12->header.step = 1;
                    return;
                }
                return;
            }
        }
    }
    return;
}
