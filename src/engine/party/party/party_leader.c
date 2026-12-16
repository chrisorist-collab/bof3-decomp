/* The party leader run and the leader input routines. */
#include "engine/game/00/game_00.h"

static void Party_UpdateWalkSpeed(void);

/* func_801B00F8 */
/* Runs the leader's frame: the per-frame helper, the countdown byte, then the mode handler. */
/* func_801B00F8 */
MATCH void Party_UpdateLeader(void) {
    u8 countdown;

    Party_RestoreFlashPalette();
    countdown = g_GameActionCooldown;
    if (countdown != 0) {
        g_GameActionCooldown = countdown - 1;
    }
    Party_ReadFieldInput();
    g_PartyLeaderModeHandlers[SELF(Actor)->header.mode]();
}

/* func_801B016C */
MATCH void Party_LeaderStart(void) {
    Actor* work;
    Actor* work2;
    Actor* pos;

    Actor_ClearVelocity();
    work           = SELF(Actor);
    work->timer    = 0;
    work2          = SELF(Actor);
    work->args[0]  = 0;
    work->args[1]  = 0;
    work->gravity  = 0;
    work2->counter = 0;

    SELF(Actor)->vars[3]      = 0;
    SELF(Actor)->option_flags = 0;
    SELF(Actor)->param.value  = 0;

    pos                                      = SELF(Actor);
    COORD_INT(SELF(Actor)->pos.z)            = Area_HeightRead(pos->pos.x.fixed, pos->pos.y.fixed);
    g_Game.current->u.field.counter.value    = 3;
    g_Game.current->u.field.step.value       = 0;
    g_Game.current->u.field.mode.value       = 0;
    g_Game.current->status.field.flags.value = 0;
    SELF(Actor)->script_record               = GAME_NONE;
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_NO_ACTOR_SCRIPT) {
        SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->header.mode = 0xC;
    } else if (LOHU(g_GameArea.area_id) == AREA_ID_DESERT_OF_DEATH_MAP) {
        SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->header.mode = 0xD;
    } else {
        Actor_RequestRoute(SELF(Actor)->direction);
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
    ACTOR_CLEAR_STEP();
}

/* func_801B0320 */
MATCH void Party_LeaderRun(void) {
    Callback handler = g_PartyLeaderStepHandlers[SELF(Actor)->header.step];
    handler();
    Script_AnimStepLoop();
}

/* func_801B036C */
MATCH void Party_LeaderIdle(void) {
    if (!(g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE) && !(g_AreaWalkFlags & AREA_WALK_ENTRY_PENDING) &&
        (g_GameRequest != GAME_REQUEST_AREA_CHANGE) && !(Party_TestFloorDamageHeavy(1) & BYTE_MASK) &&
        !(Party_TestFloorDamageMedium(1) & BYTE_MASK)) {
        if (Area_TryLeaderIdleAction() & BYTE_MASK) {
            g_Game.current->u.field.step.value = 0;
            return;
        }
        if ((g_Game.input != 0) && !(g_SaveData.characters[g_Game.current->character_index].status & STATUS_CONFUSED)) {
            g_Game.current->u.field.step.value = 0;
        }
        if (!(Game_WorldMapRequest() & BYTE_MASK) && !(Game_RequestInteract() & BYTE_MASK) &&
            !(Game_LeaderSwitchRequest() & BYTE_MASK) && !(Game_MenuRequestField() & BYTE_MASK) &&
            !(Game_RequestPersonalAction() & BYTE_MASK) && !(Game_CameraLookRequest() & BYTE_MASK) &&
            !(Game_SceneCameraRequest() & BYTE_MASK) && (g_Game.input != 0)) {
            Game_GetInput();
            SELF(Actor)->option_flags = 0;
            SELF(Actor)->counter      = 2;
            SELF(Actor)->param.value  = 0;
            Actor_RequestRoute(SELF(Actor)->direction);
            SELF(Actor)->header.step = 1;
        }
    }
}

/* func_801B0568 */
MATCH void Party_LeaderWalk(void) {
    s32    temp0;
    s32    val0;
    s32    temp1;
    s32    temp2;
    u8     temp3;
    s32    temp10;
    u8     temp4;
    Actor* temp5;
    Actor* temp6;
    Actor* temp7;
    Actor* temp8;
    Actor* temp9;

    if (!GAME_SCRIPT_ACTIVE() && !(g_AreaWalkFlags & AREA_WALK_ENTRY_PENDING) &&
        !(Game_RequestInteract() & BYTE_MASK) && !(Game_LeaderSwitchRequest() & BYTE_MASK) &&
        !(Game_MenuRequestField() & BYTE_MASK) && !(Game_RequestPersonalAction() & BYTE_MASK) &&
        !(Game_CameraLookRequest() & BYTE_MASK) && !(Game_SceneCameraRequest() & BYTE_MASK)) {
        temp9 = SELF(Actor);
        temp4 = temp9->counter;
        if (temp4 != 0) {
            temp9->counter = (temp4 - 1);
            return;
        }
        if (!(Game_GetInput() & BYTE_MASK)) {
            Actor_RequestRoute(SELF(Actor)->direction);
            g_Game.current->u.field.counter.unsigned_value = 3U;
            g_Game.current->u.field.mode.value             = 0;
            Actor_ClearVelocity();
            SELF(Actor)->option_flags = 0;
            SELF(Actor)->timer        = 0U;
            SELF(Actor)->param.value  = 0;
            g_AreaCameraSpeed         = 0;
            g_AreaCameraHeightDelta   = 0;
            SELF(Actor)->header.step  = 0;
            return;
        }
        temp0 = Actor_StepWalk() & BYTE_MASK;
        if (temp0 == 3) {
            goto case_3;
        }
        if (temp0 < 4) {
            if (temp0 == 1) {
                goto case_1;
            }
            if (temp0 >= 2) {
                goto case_2;
            }
            if (temp0 == 0) {
                goto case_0;
            }
            return;
        }
        if (temp0 == 5) {
            goto case_5;
        }
        if (temp0 < 5) {
            return;
        }
        if (temp0 == 6) {
            goto case_6;
        }
        if (temp0 == GAME_NONE) {
            goto case_255;
        }
        return;
        {
        case_0:
            if ((Area_GetActorFacingStepX() << 0x18) != 0) {
                g_Game.current->u.field.mode.value = 0;
                Actor_RequestRoute(SELF(Actor)->direction);
                goto next_step;
            }
            SELF(Actor)->param.value = 0;
            Party_UpdateWalkSpeed();
            Area_RunWalk();
            Area_CheckWalkStepHeight();
            SELF(Actor)->param.value = 0;
            if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
                if (g_Game.walk_flags & (AREA_WALK_TRANSITION | 0x2000)) {
                    temp5          = SELF(Actor);
                    temp1          = temp5->timer;
                    temp2          = temp5->pos.x.fixed + (temp5->vel.x * temp1);
                    temp10         = temp5->pos.y.fixed + (temp5->vel.y * temp1);
                    temp5->vars[3] = (temp5->vars[3] - 1);
                    if ((SELF(Actor)->vars[3] == 0) ||
                        (Area_CellGetCode((temp2 >> 0x10), (temp10 >> 0x10)) & BYTE_MASK)) {
                        g_EncounterSteps = 0;
                        g_AreaWalkFlags &= ~(AREA_WALK_TRANSITION | 0x2000);
                        Area_EncounterRollThreshold(0U);
                    }
                } else if (Area_EncounterCanStart() & BYTE_MASK) {
                    Game_SetBattlefieldEntry();
                    g_GameEntryPosX      = TO_COORD(25);
                    g_GameEntryPosY      = TO_COORD(25);
                    g_GameEntryFacing    = 4;
                    SELF(Actor)->vars[3] = 4U;
                    g_Game.walk_flags |= AREA_WALK_TRANSITION;
                }
            }
            Actor_RequestRoute((SELF(Actor)->direction + 8) & BYTE_MASK);
            temp6        = SELF(Actor);
            temp6->timer = (temp6->timer - 1);
            Actor_MovementUpdate();
            g_Game.current->u.field.mode.value = 1;
            SELF(Actor)->header.step           = 2;
            return;
        case_1:
            if (Game_RequestRockKick(g_Game.current->u.field.counter.unsigned_value) & BYTE_MASK) {
                return;
            }
            g_Game.current->u.field.mode.value             = 0;
            g_Game.current->u.field.counter.unsigned_value = 3U;
            SELF(Actor)->timer                             = 0U;
            Actor_RequestRoute(SELF(Actor)->direction);
            g_Game.current->u.field.mode.value = 0;
        next_step:
            SELF(Actor)->header.step = 1;
            Game_RequestGarrPush();
            return;
        case_2:
            g_Game.current->u.field.counter.unsigned_value = 3U;
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->header.mode = 2;
            SELF(Actor)->header.step = PARTY_MOVE_STEP_LADDER_TRANSIT;
            temp7                    = SELF(Actor);
            temp2                    = temp7->direction;
            if ((temp2 == FACING_UP) || (temp2 == FACING_LEFT)) {
                temp7->vars[0] = PARTY_LADDER_TRANSIT_UP;
            } else {
                temp7->vars[0] = PARTY_LADDER_TRANSIT_DOWN;
            }
            g_Game.current->u.field.mode.value = 3;
            g_Game.current->status.field.flags.unsigned_value =
                (g_Game.current->status.field.flags.unsigned_value | 0x2);
            g_AreaWalkFlags |= 0x80;
            return;
        case_3:
            val0                                           = 2;
            g_Game.current->u.field.counter.unsigned_value = 2U;
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->header.mode           = 2;
            SELF(Actor)->header.step           = PARTY_MOVE_STEP_WALK_TRANSIT;
            g_Game.current->u.field.mode.value = 2;
            g_Game.current->status.field.flags.unsigned_value =
                (g_Game.current->status.field.flags.unsigned_value | 0x2);
            g_Game.walk_flags |= 0x100;
            return;
        case_5:
            val0                                           = 3;
            g_Game.current->u.field.counter.unsigned_value = 3U;
            Script_Request(SELF(Actor)->direction);
            g_Game.current->u.field.mode.value = 4;
            SELF(Actor)->header.mode           = 2;
            SELF(Actor)->header.step           = PARTY_MOVE_STEP_JUMP;
            return;
        case_6:
            val0                                           = 3;
            g_Game.current->u.field.counter.unsigned_value = 3U;
            Script_Request(SELF(Actor)->direction);
            g_Game.current->u.field.mode.value = 3;
            SELF(Actor)->header.mode           = FIELD_TASK_MODE_CLIMB;
            temp8                              = SELF(Actor);
            temp3                              = temp8->direction;
            if ((temp3 == FACING_UP) || (temp3 == FACING_LEFT)) {
                temp8->header.step = 0;
                return;
            }
            temp8->header.step = 1;
            return;
        case_255:
            g_Game.current->u.field.mode.value             = 0;
            g_Game.current->u.field.counter.unsigned_value = 3U;
            SELF(Actor)->timer                             = 0U;
            SELF(Actor)->param.value                       = 0;
            Actor_RequestRoute(SELF(Actor)->direction);
            g_Game.current->u.field.mode.value = 0;
            return;
        }
    }
}

/* func_801B0C88 */
MATCH static void Party_UpdateWalkSpeed(void) {
    s32 index;
    s32 total;
    u8  sel;
    s32 flag;
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    total = Party_CountOrder(PARTY_ORDER_FIELD);
    index = 0;
    if ((total & BYTE_MASK) > 0) {
        do {
            sel = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][index]];
            if (g_SaveData.characters[sel].status & STATUS_POISONED) {
                goto store3;
            }
            index++;
        } while (index < (total & BYTE_MASK));
    }
    if (!(g_Game.flags & 0x200)) {
        flag = g_SaveData.auto_run;
        if (g_Game.input & g_InputMasks[FIELD_INPUT_RUN]) {
            if ((flag ^ 0x1) == 0) {
                goto store3;
            }
        } else {
            if (flag == 0) {
                goto store3;
            }
        }
    check_button:
        if (!(g_Game.walk_flags & 0x20)) {
            g_Game.current->u.field.counter.value = 4;
            return;
        }
    store3:
        g_Game.current->u.field.counter.value = 3;
    }
}

/* func_801B0DA0 */
MATCH void Party_LeaderMoveTimer(void) {
    Actor* work;
    u8     count;

    g_Game.current->u.field.mode.unsigned_value = 1;
    work                                        = SELF(Actor);
    count                                       = work->timer;
    if (count == 0) {
        Actor_EndFieldStep();
    } else {
        work->timer = count - 1;
        Actor_MovementUpdate();
    }
}
