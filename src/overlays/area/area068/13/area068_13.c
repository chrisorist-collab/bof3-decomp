/* area068: one source file; the bytes show no boundary inside this image. */
#include "area068_13.h"

/* Frames the lowering and raising phases last, picked at random by Well_Begin. */
u8 g_WellTimeLimits[WELL_TIME_LIMIT_COUNT] = {
    0x5F, 0x64, 0x69, 0x55, 0x50, 0x50, 0x5F, 0x64, 0x69, 0x55, 0x50, 0x4B, 0x5F, 0x64, 0x69, 0x69,
};

/* func_801F2C04 */
MATCH static void Well_RunPoseMode(void) {
    SYS_DISPATCH_BYTE(g_WellPoseStepHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Well_PoseInitTimer(void) {
    Actor* work;

    work              = (Actor*)SELF(volatile Actor);
    work->timer       = 180;
    work              = SELF(Actor);
    work->header.mode = 1;
}

/* func_801F2C6C */
MATCH void Well_PoseStartPullAnim(void) {
    Actor* task;

    task = SELF(Actor);
    if (g_ScriptVars[1] != 0) {
        g_GameState = g_Game.members;
        SELF_SET(g_Game.members);
        g_Game.members[0].u.turn.command.target |= 0x40;
        Script_Select(0x6FU);
        SELF_SET(task);
        g_Game.members[0].fade.vars &= 0x11;
        task->header.mode = 2;
    }
}

/* Point the mode record and the work cell at the first party record, then once
 * the two scene flags line up run script 0x6E and hand the previous work row
 * back with its step set to 3. */
/* func_801F2CF8 */
MATCH void Well_PoseStartHoldAnim(void) {
    Actor* actor;

    actor       = SELF(Actor);
    g_GameState = g_Game.members;
    SELF_SET(g_Game.members);
    if (g_Game.members[0].script_pc == 0xC && g_Game.members[0].anim_delay == 1) {
        Script_Select(0x6E);
        SELF_SET(actor);
        g_Game.members[0].fade.vars &= 0x11;
        actor->header.mode = 3;
    }
}

/* func_801F2D88 */
MATCH static void Well_PoseResetTrigger(void) {
    g_ScriptVars[1]          = 0;
    SELF(Actor)->header.mode = 1;
}

/* func_801F2DA4 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2DE8 */
MATCH static void Well_Begin(void) {
    u8 pick;

    pick                     = RANDOM_MASK(WELL_TIME_LIMIT_MASK);
    g_WellLowerTimer         = g_WellTimeLimits[pick];
    g_WellRaiseTimer         = g_WellTimeLimits[pick];
    g_WellIdleFrames         = 0;
    g_WellSwishStep          = 0;
    g_WellSwishButtons       = 0;
    g_WellPressCount         = 0;
    g_WellLowerCount         = 0;
    SELF(Actor)->header.mode = WELL_MODE_LOWER_READY;
}

/* func_801F2E68 */
MATCH static void Well_LowerReady(void) {
    WELL_TICK_LOWER(WELL_CUE_LOWER_END_READY, WELL_MODE_LOWER_COUNT, WELL_MODE_LOWER_READY);
}

/* func_801F2F1C */
MATCH static void Area_DoNothing(void) {
}

/* func_801F2F24 */
MATCH static void Well_LowerCount(void) {
    Actor* work;
    u8     step;

    if (g_PadStates[0].pressed == PADRup) {
        g_WellPressCount++;
    }
    g_WellIdleFrames++;
    if (g_WellIdleFrames >= WELL_IDLE_FRAMES_MAX) {
        work = SELF(Actor);
        step = WELL_MODE_FAIL;
    } else {
        work = SELF(Actor);
        step = WELL_MODE_LOWER_REPEAT;
    }
    work->header.mode = step;
}

/* func_801F2F98 */
MATCH static void Well_LowerRepeat(void) {
    WELL_TICK_LOWER(WELL_CUE_LOWER_END_REPEAT, WELL_MODE_LOWER_READY, WELL_MODE_LOWER_COUNT);
}

/* func_801F304C */
MATCH static void Area_DoNothing5(void) {
}

/* func_801F3054 */
MATCH static void Area_DoNothing6(void) {
}

/* func_801F305C */
MATCH static void Area_DoNothing7(void) {
}

/* func_801F3064 */
MATCH static void Area_DoNothing8(void) {
}

/* func_801F306C */
MATCH static void Area_DoNothing9(void) {
}

/* func_801F3074 */
MATCH static void Well_EndLowering(void) {
    if (g_WellLowerCount == 0) {
        SELF(Actor)->header.mode = WELL_MODE_FAIL;
    } else {
        g_WellIdleFrames         = 0;
        SELF(Actor)->header.mode = WELL_MODE_SWISH_INPUT;
    }
}

/* func_801F30B0 */
MATCH static void Well_ReadSwishInput(void) {
    Actor* work;
    u16*   input;

    if (g_PadStates[0].pressed == PADLup || g_PadStates[0].pressed == PADLdown || g_PadStates[0].pressed == PADLright ||
        g_PadStates[0].pressed == PADLleft || g_PadStates[0].pressed == (PADLup | PADLright) ||
        g_PadStates[0].pressed == (PADLdown | PADLright) || g_PadStates[0].pressed == (PADLup | PADLleft) ||
        g_PadStates[0].pressed == (PADLdown | PADLleft)) {
        input              = &g_PadStates[0].pressed;
        g_WellSwishButtons = *input;
        SND_SEPlay(WELL_CUE_SWISH);
        switch (*input) {
            case PADLup:
            case (PADLup | PADLright):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.y.fixed -= 0x800;
                SELF_SET(work);
                break;
            case PADLright:
            case (PADLdown | PADLright):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.x.fixed += 0x800;
                SELF_SET(work);
                break;
            case PADLdown:
            case (PADLleft | PADLdown):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.y.fixed += 0x800;
                SELF_SET(work);
                break;
            case PADLleft:
            case (PADLleft | PADLup):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.x.fixed -= 0x800;
                SELF_SET(work);
                break;
        }
        SELF(Actor)->header.mode = WELL_MODE_SWISH_DELAY;
        SELF(Actor)->timer       = WELL_SWISH_DELAY_FRAMES;
    }
}

/* func_801F32CC */
MATCH static void Well_WaitSwishDelay(void) {
    Actor* work;
    u8     timer;

    work        = SELF(Actor);
    timer       = work->timer;
    work->timer = timer + 0xFF;
    if (timer == 0) {
        SELF(Actor)->header.mode = WELL_MODE_SWISH_STEP;
    }
}

/* func_801F3304 */
MATCH static void Well_StepSwish(void) {
    Actor* work;

    if (++g_WellSwishStep >= WELL_SWISH_STEPS) {
        work        = SELF(Actor);
        g_GameState = g_Game.members;
        SELF_SET(g_Game.members);
        g_Game.members[0].pos.y.fixed &= 0xFFFFF000;
        g_Game.members[0].pos.x.fixed &= 0xFFFFF000;
        SELF_SET(work);
        work->header.mode = WELL_MODE_RAISE_BEGIN;
        g_WellPressCount  = 0;
        g_WellSwishStep   = 0;
    } else {
        switch (g_WellSwishButtons) {
            case PADLup:
            case (PADLup | PADLright):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.y.fixed += 0x800;
                SELF_SET(work);
                break;
            case PADLright:
            case (PADLdown | PADLright):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.x.fixed -= 0x800;
                SELF_SET(work);
                break;
            case PADLdown:
            case (PADLleft | PADLdown):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.y.fixed -= 0x800;
                SELF_SET(work);
                break;
            case PADLleft:
            case (PADLleft | PADLup):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.x.fixed += 0x800;
                SELF_SET(work);
                break;
        }
        SELF(Actor)->header.mode = WELL_MODE_SWISH_INPUT;
    }
}

/* func_801F3530 */
MATCH static void Area_DoNothing14(void) {
}

/* func_801F3538 */
MATCH static void Well_BeginRaise(void) {
    if (g_PadStates[0].pressed == PADRdown) {
        g_WellPressCount += 1;
        SELF(Actor)->header.mode = WELL_MODE_RAISE_READY;
    }
}

/* func_801F3578 */
MATCH static void Well_RaiseReady(void) {
    u8* counter;

    if (--g_WellRaiseTimer == 0) {
        SELF(Actor)->header.mode = WELL_MODE_RAISE_CHECK;
    } else if (g_PadStates[0].pressed == PADRdown) {
        g_WellIdleFrames = 0;
        g_WellPressCount += 1;
        SELF(Actor)->header.mode = WELL_MODE_RAISE_COUNT;
        counter                  = &g_ScriptVars[1];
        *counter += 1;
    } else if (++g_WellIdleFrames >= WELL_IDLE_FRAMES_MAX) {
        SELF(Actor)->header.mode = WELL_MODE_FAIL;
    } else {
        SELF(Actor)->header.mode = WELL_MODE_RAISE_READY;
    }
}

/* func_801F3658 */
MATCH static void Well_RaiseCount(void) {
    Actor* work;
    u8     step;

    if (g_PadStates[0].pressed == PADRdown) {
        g_WellPressCount++;
    }
    g_WellIdleFrames++;
    if (g_WellIdleFrames >= WELL_IDLE_FRAMES_MAX) {
        work = SELF(Actor);
        step = WELL_MODE_FAIL;
    } else {
        work = SELF(Actor);
        step = WELL_MODE_RAISE_REPEAT;
    }
    work->header.mode = step;
}

/* func_801F36CC */
MATCH static void Well_RaiseRepeat(void) {
    u8 timer;

    timer            = g_WellRaiseTimer - 1;
    g_WellRaiseTimer = timer;
    if (timer == 0) {
        g_WellRaiseTimer         = 0;
        SELF(Actor)->header.mode = WELL_MODE_RAISE_CHECK;
    } else if (g_PadStates[0].pressed == PADRdown) {
        g_WellIdleFrames = 0;
        g_WellPressCount++;
        SELF(Actor)->header.mode = WELL_MODE_RAISE_READY;
    } else {
        SELF(Actor)->header.mode = WELL_MODE_RAISE_COUNT;
    }
}

/* func_801F375C */
MATCH static void Area_DoNothing19(void) {
}

/* func_801F3764 */
MATCH static void Well_TestRaiseCount(void) {
    u16 lower;
    u16 raise;

    lower = g_WellLowerCount;
    raise = g_WellPressCount;
    if (raise >= lower - 1 && raise <= lower + 1) {
        g_WellIdleFrames         = 0;
        SELF(Actor)->header.mode = WELL_MODE_SUCCESS;
    } else {
        SELF(Actor)->header.mode = WELL_MODE_FAIL;
    }
}

/* func_801F37BC */
MATCH static void Well_EndPass(void) {
    g_ScriptVars[0]          = 0;
    g_ScenarioState.sub_step = 0xF;
    Actor_Clear();
}

/* func_801F37F0 */
MATCH static void Well_EndFail(void) {
    g_ScenarioState.sub_step = 8;
    Actor_Clear();
}

/* func_801F381C */
MATCH static void Area_AnswerPickMessageScript(void) {
    s8 state;

    state                    = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaAnswerScriptMessages[state];
    switch (state) {
        case 0:
            g_ScriptVars[0] = 0x14;
            break;
        case 1:
            g_ScriptVars[0] = 3;
            break;
        default:
            return;
    }
}

/* func_801F386C */
MATCH static void Area_AnswerPickScript2(void) {
    s32 sel;
    u8  value;

    sel                      = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaCafeWellAnswerMessages[sel];
    switch (sel) {
        case 0:
            g_ScriptVars[0] = 0;
            break;
        case 1:
            value           = 0xFF;
            g_ScriptVars[0] = value;
            break;
        default:
            break;
    }
}

/* func_801F38C8 */
MATCH static void Area_AnswerMasterApprentice(void) {
    u16 message;

    if (g_UIMessageChoice == 0) {
        if ((Item_CountHeld(1) & BYTE_MASK) >= 15U) {
            g_UIMessageState.request = MSG_AREA068_MASTER_ACCEPT_APPRENTICE;
            return;
        }
        message = MSG_AREA068_MASTER_NEEDS_ITEM;
    } else {
        message = MSG_AREA068_MASTER_FAREWELL;
    }
    g_UIMessageState.request = message;
    g_MenuMasterStep         = MASTER_STEP_APPLY_MODE;
}

/* Area_RingSlotsStart */
/* func_801F3930 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
/* func_801F3960 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F3990 */
MATCH static void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA068_MASTER_FAREWELL);
}

/* func_801F39D4 */
MATCH static void Area_AnswerFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA068_MASTER_FAREWELL);
}

/* Area_ClaimPartySlot1Type4 */
/* Area_ClaimPartySlot1Type4 */
/* func_801F3A18 */
MATCH static void Area_ClaimPartySlot1Type4(void) {
    Area_ClaimPartyActor(1, g_AreaCafeType4ActorSelections, 4);
}

/* Area_ClaimPartySlot2Type4 */
/* Area_ClaimPartySlot2Type4 */
/* func_801F3A98 */
MATCH static void Area_ClaimPartySlot2Type4(void) {
    Area_ClaimPartyActor(2, g_AreaCafeType4ActorSelections, 4);
}

/* func_801F3B18 */
MATCH void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaCafeSlideSmallStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F3B5C */
MATCH void Area_SlideStartSmall(void) {
    SELF(Actor)->counter = 0x10;
    SELF(Actor)->vars[1] = 1;
    g_Game.current->u.field.slide_counter -= 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideActorStep.inc.c"

/* func_801F3B9C */
MATCH void Area_SlideStepSmall(void) {
    AREA_SLIDE_ACTOR_STEP(g_AreaCafeSlideSmallOffsets);
}

/* func_801F3C2C */
MATCH static void Area_RunWideSlide(void) {
    SYS_DISPATCH_BYTE(g_AreaCafeSlideWideStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F3C70 */
MATCH static void Area_SlideStartWide(void) {
    SELF(Actor)->counter = 0x10;
    SELF(Actor)->vars[1] = 1;
    g_Game.current->u.field.slide_counter -= 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideActorStep.inc.c"

/* func_801F3CB0 */
MATCH void Area_SlideStepWide(void) {
    AREA_SLIDE_ACTOR_STEP(g_AreaCafeSlideWideOffsets);
}

/* Area_ClaimPartySlot1Type1 */
/* Area_ClaimPartySlot1Type1 */
/* func_801F3D40 */
MATCH static void Area_ClaimPartySlot1Type1(void) {
    Area_ClaimPartyActor(1, g_AreaCafeType13ActorSelections, 1);
}

/* Area_ClaimPartySlot2Type1 */
/* Area_ClaimPartySlot2Type1 */
/* func_801F3DC0 */
MATCH static void Area_ClaimPartySlot2Type1(void) {
    Area_ClaimPartyActor(2, g_AreaCafeType13ActorSelections, 1);
}

/* func_801F3E40 */
MATCH static void Area_DoNothing2(void) {
}

/* Area_ClaimPartySlot1Type3 */
/* Area_ClaimPartySlot1Type3 */
/* func_801F3E48 */
MATCH static void Area_ClaimPartySlot1Type3(void) {
    Area_ClaimPartyActor(1, g_AreaCafeType13ActorSelections, 3);
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F3EC8 */
MATCH static void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, g_AreaCafeType13ActorSelections, 3);
}

/* func_801F3F48 */
MATCH s32 Area_StartWellMasterEvent(void) {
    /* CLEANUP: the shift-and-subtract run is GCC's exact division of the pointer difference, so
     * the readable form is the actor index g_ScriptActor - g_Actors (the same as in
     * area059 func_801F2F34). */
    /* FAKE: the product needs the retail temporary registers. */
    FAKE_REG(s32, step, "v1");
    FAKE_REG(s32, part, "a0");
    s32    request;
    Actor* record1;
    Actor* record2;
    /* FAKE: pin carries the record row in a1 so the difference recycles
     * into it (subu a1,a1,v1). */
    FAKE_REG(Actor*, record, "a1");
    /* FAKE: pin carries the g_Actors row in v1; unpinned the address
     * materialization sinks and the schedule breaks. */
    FAKE_REG(sptr, base, "v1");

    Game_SetScriptActive();
    record1               = g_ScriptActor;
    request               = 4;
    record1->header.mode  = request;
    record2               = g_ScriptActor;
    record2->script_index = 5;
    record                = g_ScriptActor;
    base                  = (sptr)g_Actors;
    record->script_cursor = 0;
    AREA_WRITE_SCRIPT_RECORD_INDEX(record, base, part, step);
    step                             = 3;
    g_SaveData.scene_event.mode      = request;
    g_SaveData.scene_event.selection = step;
    return 0;
}

/* D_801F3FF4 */
Callback g_WellPoseStepHandlers[AREA068_WELL_POSE_STEP_COUNT] = {
    Well_PoseInitTimer,
    Well_PoseStartPullAnim,
    Well_PoseStartHoldAnim,
    Well_PoseResetTrigger,
};

/* D_801F4004 */
Callback g_AreaModeHandlers[AREA068_MODE_COUNT] = {
    Well_Begin,          Well_LowerReady,  Area_DoNothing,      Well_LowerCount, Well_LowerRepeat, Area_DoNothing5,
    Area_DoNothing6,     Area_DoNothing7,  Area_DoNothing8,     Area_DoNothing9, Well_EndLowering, Well_ReadSwishInput,
    Well_WaitSwishDelay, Well_StepSwish,   Area_DoNothing14,    Well_BeginRaise, Well_RaiseReady,  Well_RaiseCount,
    Well_RaiseRepeat,    Area_DoNothing19, Well_TestRaiseCount, Well_EndPass,    Well_EndFail,
};

/* g_AreaCafeType4ActorSelections */
/* D_801F4060 */
u8 g_AreaCafeType4ActorSelections[AREA068_CHAR_SELECTION_COUNT] ALIGNED(4) = {0, 0, 40, 0, 40, 38, 18, 32, 32, 0, 0, 0};
/* g_AreaCafeType13ActorSelections */
/* D_801F406C */
u8 g_AreaCafeType13ActorSelections[AREA068_CHAR_SELECTION_COUNT] ALIGNED(4) = {0,  0,  40, 0, 48, 40,
                                                                               20, 40, 40, 0, 0,  0};

u8 g_AreaExits[AREA068_AREAEXITS_SIZE] = {27,  24, 68, 0,  128, 28, 0,  95, 0,  2,  1,  0,  28, 96, 68, 0,
                                          128, 27, 0,  25, 0,   2,  5,  0,  35, 62, 65, 0,  0,  34, 0,  40,
                                          0,   3,  4,  0,  62,  33, 65, 0,  0,  37, 0,  39, 1,  3,  4,  0};

u8 g_AreaUnk2C[AREA068_AREAUNK2C_SIZE] = {10, 83, 1, 4, 1, 128, 0, 0, 23, 81, 1, 2, 68, 4, 0, 0};

u8 g_AreaSetupStream[AREA068_AREASETUPSTREAM_SIZE] = {
    179, 1,   45,  1,   26,  6,   0,   0,   0,   0,   0,   0,   255, 255, 21,  2,   196, 0,   3,   3,   0,   19,  0,
    21,  3,   2,   1,   64,  192, 8,   244, 0,   246, 5,   244, 8,   246, 1,   85,  0,   5,   3,   3,   0,   29,  0,
    91,  6,   0,   0,   64,  0,   79,  0,   1,   10,  80,  0,   32,  3,   3,   0,   27,  0,   91,  6,   0,   0,   88,
    0,   78,  0,   0,   1,   140, 0,   3,   0,   1,   16,  0,   83,  6,   0,   0,   0,   135, 0,   3,   0,   0,   26,
    0,   92,  6,   0,   0,   0,   16,  0,   134, 0,   3,   3,   0,   15,  0,   84,  6,   0,   0,   72,  0,   80,  17,
    0,   176, 0,   5,   5,   0,   15,  0,   90,  6,   0,   0,   64,  0,   81,  16,  0,   150, 0,   3,   3,   0,   11,
    0,   90,  6,   0,   0,   72,  0,   82,  23,  0,   2,   0,   3,   3,   0,   19,  0,   91,  3,   2,   1,   64,  0,
    83,  16,  0,   142, 0,   3,   3,   0,   16,  0,   88,  6,   0,   0,   72,  0,   84,  248, 246, 0,   241, 2,   0,
    16,  0,   147, 0,   1,   1,   0,   35,  0,   26,  6,   0,   0,   72,  0,   85,  16,  0,   146, 0,   1,   1,   0,
    38,  0,   27,  6,   0,   0,   72,  0,   86,  21,  1,   125, 0,   3,   3,   0,   31,  0,   25,  3,   2,   1,   0,
    0,   88,  253, 16,  0,   147, 0,   1,   1,   0,   35,  0,   26,  6,   0,   0,   72,  0,   85,  16,  0,   146, 0,
    1,   1,   0,   38,  0,   27,  6,   0,   0,   72,  0,   86,  21,  1,   125, 0,   1,   1,   0,   31,  0,   25,  3,
    2,   1,   0,   0,   88,  241, 2,   1,   0,   0,   174, 0,   1,   1,   0,   32,  5,   30,  4,   2,   0,   72,  255,
    255, 0,   5,   0,   176, 0,   1,   1,   1,   27,  0,   25,  4,   2,   0,   65,  255, 255, 1,   254, 254, 17,  0,
    35,  0,   1,   1,   5,   46,  0,   25,  6,   0,   0,   0,   0,   1,   241, 2,   1,   23,  0,   2,   0,   1,   1,
    0,   16,  0,   18,  3,   2,   1,   0,   0,   87,  254, 248, 245, 248, 246, 6,   244, 8,   246, 1,   85,  0,   5,
    3,   3,   0,   29,  0,   91,  6,   0,   0,   64,  0,   102, 0,   1,   10,  80,  0,   32,  3,   3,   0,   27,  0,
    91,  6,   0,   0,   88,  0,   78,  0,   0,   1,   140, 0,   3,   0,   1,   16,  0,   83,  6,   0,   0,   0,   135,
    0,   3,   0,   0,   26,  0,   92,  6,   0,   0,   0,   16,  0,   134, 0,   1,   1,   0,   15,  0,   84,  6,   0,
    0,   72,  0,   80,  17,  0,   176, 0,   1,   1,   0,   15,  0,   90,  6,   0,   0,   64,  0,   96,  16,  0,   150,
    0,   1,   1,   0,   11,  0,   90,  6,   0,   0,   72,  0,   82,  23,  0,   2,   0,   3,   3,   0,   19,  0,   91,
    3,   2,   1,   64,  0,   97,  16,  0,   142, 0,   1,   1,   0,   16,  0,   88,  6,   0,   0,   72,  0,   98,  248,
    246, 0,   16,  0,   147, 0,   1,   1,   0,   35,  0,   26,  6,   0,   0,   72,  0,   100, 16,  0,   146, 0,   1,
    1,   0,   38,  0,   27,  6,   0,   0,   72,  0,   99,  21,  1,   125, 0,   1,   1,   0,   31,  0,   25,  3,   2,
    1,   0,   0,   101, 17,  0,   35,  0,   1,   1,   5,   46,  0,   25,  6,   0,   0,   0,   0,   1,   248, 245, 248,
    246, 7,   246, 8,   244, 8,   246, 1,   85,  0,   5,   3,   3,   0,   29,  0,   91,  6,   0,   0,   64,  0,   102,
    0,   1,   10,  80,  0,   32,  3,   3,   0,   27,  0,   91,  6,   0,   0,   88,  0,   78,  0,   0,   1,   140, 0,
    3,   0,   1,   16,  0,   83,  6,   0,   0,   0,   135, 0,   3,   0,   0,   26,  0,   92,  6,   0,   0,   0,   16,
    0,   134, 0,   1,   1,   0,   15,  0,   84,  6,   0,   0,   72,  0,   80,  17,  0,   176, 0,   1,   1,   0,   15,
    0,   90,  6,   0,   0,   64,  0,   96,  16,  0,   150, 0,   1,   1,   0,   11,  0,   90,  6,   0,   0,   72,  0,
    82,  23,  0,   2,   0,   3,   3,   0,   19,  0,   91,  3,   2,   1,   64,  0,   97,  16,  0,   142, 0,   1,   1,
    0,   16,  0,   88,  6,   0,   0,   72,  0,   98,  248, 246, 0,   16,  0,   147, 0,   1,   1,   0,   35,  0,   26,
    6,   0,   0,   72,  0,   100, 16,  0,   146, 0,   1,   1,   0,   38,  0,   27,  6,   0,   0,   72,  0,   99,  21,
    1,   125, 0,   1,   1,   0,   31,  0,   25,  3,   2,   1,   0,   0,   101, 248, 245, 248, 246, 9,   246, 10,  246,
    12,  246, 13,  246, 14,  246, 15,  244, 8,   246, 1,   16,  0,   150, 0,   1,   1,   0,   16,  5,   88,  6,   0,
    0,   72,  0,   109, 16,  0,   147, 0,   1,   1,   5,   25,  0,   84,  6,   0,   0,   88,  0,   111, 16,  0,   134,
    0,   1,   1,   5,   14,  0,   84,  6,   0,   0,   72,  0,   110, 140, 0,   3,   0,   1,   16,  0,   83,  6,   0,
    0,   0,   135, 0,   3,   0,   0,   26,  0,   92,  6,   0,   0,   0,   85,  0,   5,   3,   3,   0,   29,  0,   91,
    6,   0,   0,   64,  0,   113, 0,   1,   10,  80,  0,   32,  3,   3,   0,   27,  0,   91,  6,   0,   0,   88,  0,
    112, 0,   0,   1,   248, 246, 0,   16,  0,   142, 0,   1,   1,   5,   27,  0,   29,  6,   0,   0,   72,  0,   108,
    21,  1,   125, 0,   5,   5,   0,   33,  0,   27,  3,   2,   1,   64,  0,   103, 19,  0,   176, 0,   1,   1,   0,
    35,  0,   26,  6,   0,   0,   64,  0,   104, 16,  0,   147, 0,   1,   1,   0,   32,  5,   30,  6,   0,   0,   72,
    0,   114, 16,  0,   146, 0,   1,   1,   0,   38,  0,   27,  6,   0,   0,   72,  0,   106, 21,  0,   6,   0,   1,
    1,   5,   23,  0,   25,  6,   0,   0,   64,  0,   107, 248, 245, 248, 246, 11,  244, 8,   246, 1,   16,  0,   150,
    0,   1,   1,   0,   16,  5,   88,  6,   0,   0,   72,  0,   109, 16,  0,   147, 0,   1,   1,   5,   25,  0,   84,
    6,   0,   0,   88,  0,   111, 16,  0,   134, 0,   1,   1,   5,   14,  0,   84,  6,   0,   0,   72,  0,   110, 140,
    0,   3,   0,   1,   16,  0,   83,  6,   0,   0,   0,   135, 0,   3,   0,   0,   26,  0,   92,  6,   0,   0,   0,
    85,  0,   5,   3,   3,   0,   29,  0,   91,  6,   0,   0,   64,  0,   113, 0,   1,   10,  80,  0,   32,  3,   3,
    0,   27,  0,   91,  6,   0,   0,   88,  0,   112, 0,   0,   1,   248, 246, 0,   16,  0,   142, 0,   1,   1,   5,
    27,  0,   29,  6,   0,   0,   72,  0,   108, 21,  1,   125, 0,   5,   5,   0,   33,  0,   27,  3,   2,   1,   64,
    0,   103, 19,  0,   176, 0,   1,   1,   0,   35,  0,   26,  6,   0,   0,   64,  0,   104, 16,  0,   147, 0,   1,
    1,   0,   32,  5,   30,  6,   0,   0,   72,  0,   114, 16,  0,   146, 0,   1,   1,   0,   38,  0,   27,  6,   0,
    0,   72,  0,   106, 21,  0,   6,   0,   1,   1,   5,   23,  0,   25,  6,   0,   0,   64,  0,   107, 241, 2,   7,
    1,   0,   35,  0,   1,   1,   5,   46,  0,   25,  4,   2,   0,   0,   128, 6,   2,   253, 241, 2,   8,   1,   0,
    35,  0,   1,   1,   5,   46,  0,   25,  4,   2,   0,   0,   128, 9,   3,   253, 1,   0,   35,  0,   1,   1,   5,
    46,  0,   25,  4,   2,   0,   0,   128, 7,   4,   254, 254, 248, 245, 248, 245, 255, 0,   0};

u8 g_AreaScript0[AREA068_AREASCRIPT0_SIZE] = {14,  7,  0,   0,   253, 161, 11, 14, 8,   0,   0,   253, 228, 28, 76,
                                              227, 13, 162, 161, 17,  147, 0,  40, 159, 162, 161, 25,  63,  63, 60,
                                              48,  40, 32,  24,  162, 161, 27, 47, 47,  162, 230, 0,   0,   0};

u8 g_AreaScript1[AREA068_AREASCRIPT1_SIZE] = {95, 95, 251, 235, 60,  227, 6,   162, 161, 7,
                                              95, 95, 28,  235, 252, 162, 230, 0,   0,   0};

u8 g_AreaScript2[AREA068_AREASCRIPT2_SIZE] = {161, 1, 145, 0, 30, 159, 227, 31, 162, 255, 0, 0};

u8 g_AreaScript3[AREA068_AREASCRIPT3_SIZE] = {255, 0, 0, 0};

u8 g_AreaScript4[AREA068_AREASCRIPT4_SIZE] = {255, 0, 0, 0};

u8 g_AreaScript5[AREA068_AREASCRIPT5_SIZE] = {255, 0, 0, 0};

u8* g_AreaScripts[AREA068_AREASCRIPTS_SIZE] = {g_AreaScript0, g_AreaScript1, g_AreaScript2,
                                               g_AreaScript3, g_AreaScript4, g_AreaScript5};

u8 g_AreaScript14_0[AREA068_AREASCRIPT14_0_SIZE] = {3, 0, 5, 1, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA068_AREASCRIPT14_1_SIZE] = {3, 2, 128, 128, 3, 4, 4, 0};

u8 g_AreaScript14_2[AREA068_AREASCRIPT14_2_SIZE] = {3, 2, 128, 128, 5, 6, 7, 0};

u8 g_AreaScript14_3[AREA068_AREASCRIPT14_3_SIZE] = {3, 2, 128, 128, 8, 9, 10, 0};

u8 g_AreaScript14_4[AREA068_AREASCRIPT14_4_SIZE] = {3, 2, 128, 128, 11, 12, 13, 0};

u8 g_AreaScript14_5[AREA068_AREASCRIPT14_5_SIZE] = {3, 2, 128, 128, 14, 15, 16, 0};

u8 g_AreaScript14_6[AREA068_AREASCRIPT14_6_SIZE] = {3, 2, 128, 128, 17, 18, 19, 0};

u8 g_AreaScript14_7[AREA068_AREASCRIPT14_7_SIZE] = {3, 2, 128, 128, 20, 21, 21, 0};

u8 g_AreaScript14_8[AREA068_AREASCRIPT14_8_SIZE] = {3, 2, 128, 128, 22, 23, 24, 0};

u8 g_AreaScript14_9[AREA068_AREASCRIPT14_9_SIZE] = {3, 2, 128, 128, 25, 21, 21, 0};

u8 g_AreaScript14_10[AREA068_AREASCRIPT14_10_SIZE] = {
    13,  29, 0,  30,  0,   72,  161, 3,   14, 43,  0,   0,   162, 161, 4,   146, 0,   28,  159, 161, 5,   14,
    7,   0,  0,  227, 9,   162, 147, 0,   28, 159, 161, 10,  147, 0,   36,  159, 161, 13,  228, 16,  24,  32,
    14,  22, 0,  0,   162, 161, 15,  145, 0,  28,  159, 161, 18,  146, 0,   28,  159, 161, 20,  147, 0,   28,
    159, 24, 16, 72,  95,  84,  162, 161, 22, 14,  51,  0,   0,   82,  14,  7,   0,   0,   82,  14,  43,  0,
    0,   82, 14, 7,   0,   0,   162, 161, 24, 228, 48,  161, 26,  147, 0,   28,  159, 162, 161, 29,  14,  48,
    0,   0,  82, 14,  4,   0,   0,   82,  14, 40,  0,   0,   82,  14,  4,   0,   0,   162, 161, 31,  228, 40,
    32,  24, 16, 162, 161, 40,  14,  28,  0,  0,   161, 44,  95,  95,  162, 161, 45,  239, 0,   0};

u8 g_AreaScript14_11[AREA068_AREASCRIPT14_11_SIZE] = {
    13,  27,  0,   29,  0,   56,  161, 1,   14, 49,  0,   0,  162, 161, 4,  146, 0,   40,  159, 161, 8,   14,  5,   0,
    0,   88,  14,  49,  0,   0,   82,  14,  5,  0,   0,   82, 14,  41,  0,  0,   82,  14,  5,   0,   0,   227, 12,  160,
    10,  161, 12,  228, 48,  40,  162, 161, 14, 145, 0,   40, 159, 227, 14, 48,  56,  227, 15,  162, 161, 16,  14,  49,
    0,   0,   82,  14,  5,   0,   0,   82,  14, 41,  0,   0,  82,  14,  5,  0,   0,   227, 17,  227, 18,  228, 48,  40,
    14,  82,  0,   0,   253, 227, 19,  162, 14, 3,   0,   0,  253, 161, 19, 14,  31,  0,   0,   90,  14,  3,   0,   0,
    227, 23,  162, 161, 21,  228, 48,  14,  32, 0,   0,   90, 14,  4,   0,  0,   162, 161, 23,  228, 40,  14,  31,  0,
    0,   82,  14,  3,   0,   0,   82,  14,  31, 0,   0,   82, 14,  3,   0,  0,   227, 25,  162, 228, 48,  83,  162, 161,
    32,  14,  32,  0,   0,   95,  85,  14,  48, 0,   0,   84, 14,  4,   0,  0,   82,  14,  40,  0,   0,   84,  14,  4,
    0,   0,   227, 29,  160, 40,  161, 41,  95, 95,  233, 0,  0,   0,   24, 248, 0,   255, 0,   227, 30,  162, 161, 43,
    14,  48,  0,   0,   82,  14,  4,   0,   0,  82,  14,  40, 0,   0,   82, 14,  4,   0,   0,   162, 161, 45,  239, 0};

u8 g_AreaScript14_12[AREA068_AREASCRIPT14_12_SIZE] = {
    13,  26,  0,  30,  0,   40,  161, 2,   14,  47,  0,   0,   162, 161, 4,  146, 0,   28,  159, 227,
    8,   162, 14, 3,   0,   0,   161, 6,   147, 0,   36,  159, 162, 161, 10, 147, 0,   36,  159, 81,
    162, 161, 14, 14,  47,  0,   0,   161, 15,  145, 0,   28,  159, 95,  84, 162, 161, 18,  146, 0,
    28,  159, 81, 227, 20,  162, 161, 24,  228, 48,  161, 28,  40,  32,  14, 22,  0,   0,   253, 227,
    28,  95,  85, 162, 161, 30,  147, 0,   32,  159, 162, 161, 40,  14,  30, 0,   0,   253, 95,  95,
    162, 161, 42, 14,  2,   0,   0,   253, 95,  95,  162, 161, 45,  239, 0,  0};

u8 g_AreaScript14_13[AREA068_AREASCRIPT14_13_SIZE] = {161, 2, 147, 0, 48, 159, 95, 227, 32, 160, 3, 161, 99, 239, 0, 0};

u8 g_AreaScript14_14[AREA068_AREASCRIPT14_14_SIZE] = {161, 99, 239, 0};

u8 g_AreaScript14_15[AREA068_AREASCRIPT14_15_SIZE] = {
    201, 1,   13, 48,  5,   25,  5,   56,  14,  110, 0,   0,  253, 95,  95, 95,  95,  227, 33,  162, 161,
    2,   147, 0,  49,  159, 162, 161, 4,   80,  162, 95,  95, 95,  95,  95, 178, 0,   162, 145, 0,   48,
    159, 227, 35, 162, 161, 8,   222, 2,   178, 2,   222, 3,  2,   250, 4,  227, 37,  238, 14,  111, 0,
    1,   162, 95, 95,  95,  95,  162, 238, 14,  110, 0,   0,  253, 177, 6,  162, 161, 99,  239, 0,   0};

u8 g_AreaScript14_16[AREA068_AREASCRIPT14_16_SIZE] = {13,  46, 0,  23, 0,   56, 161, 1, 14,  49, 0,   0, 222, 0,
                                                      161, 3,  14, 5,  0,   0,  161, 7, 14,  33, 0,   0, 82,  14,
                                                      5,   0,  0,  82, 161, 11, 222, 4, 161, 99, 239, 0};

u8 g_AreaScript14_17[AREA068_AREASCRIPT14_17_SIZE] = {
    13,  48, 0,  23, 0, 56, 161, 1,  14, 41, 0, 0,  222, 1,  95,  95,  162, 161, 3, 14,  5,  0,   0,  227, 34, 162,
    161, 7,  14, 33, 0, 0,  82,  14, 5,  0,  0, 82, 227, 36, 162, 161, 11,  222, 5, 227, 38, 161, 99, 239, 0,  0};

u8 g_AreaScript14_18[AREA068_AREASCRIPT14_18_SIZE] = {
    14,  110, 0,  0,   201, 1,  253, 161, 4,   80,  162, 95, 95,  95,  95, 95,  178, 0,   162, 145, 0, 48,
    159, 227, 35, 162, 161, 8,  222, 2,   178, 2,   222, 3,  2,   250, 4,  227, 37,  238, 14,  111, 0, 1,
    162, 95,  95, 95,  95,  95, 162, 238, 14,  110, 0,   0,  253, 177, 6,  162, 161, 99,  239, 0};

u8 g_AreaScript14_19[AREA068_AREASCRIPT14_19_SIZE] = {161, 7,  14,  33, 0,   0, 82,  14, 5,   0,
                                                      0,   82, 161, 11, 222, 4, 161, 99, 239, 0};

u8 g_AreaScript14_20[AREA068_AREASCRIPT14_20_SIZE] = {161, 3,  95,  217, 227, 34, 162, 161, 7,   14, 33,
                                                      0,   0,  82,  14,  5,   0,  0,   82,  227, 36, 162,
                                                      161, 11, 222, 5,   227, 38, 161, 99,  239, 0};

u8 g_AreaScript14_21[AREA068_AREASCRIPT14_21_SIZE] = {201, 1,   13, 46, 5,   23,  5, 56,  95, 95,  95, 227,
                                                      41,  145, 0,  48, 159, 160, 1, 161, 1,  201, 0,  239};

u8 g_AreaScript14_22[AREA068_AREASCRIPT14_22_SIZE] = {13, 46, 0, 22, 0, 56, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_23[AREA068_AREASCRIPT14_23_SIZE] = {13, 47, 0, 22, 0, 56, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_24[AREA068_AREASCRIPT14_24_SIZE] = {201, 1, 95, 95, 162, 161, 2, 227, 45, 162, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_25[AREA068_AREASCRIPT14_25_SIZE] = {161, 3, 222, 7, 161, 99, 239, 0};

u8 g_AreaScript14_26[AREA068_AREASCRIPT14_26_SIZE] = {161, 3, 222, 8, 95, 95, 160, 5, 161, 99, 239, 0};

u8 g_AreaScript14_27[AREA068_AREASCRIPT14_27_SIZE] = {201, 1, 13,  46, 5,   23, 5,   56, 95,  95, 95,  95, 227, 46,
                                                      160, 1, 161, 2,  227, 47, 160, 3,  161, 3,  201, 0,  239, 0};

u8 g_AreaScript14_28[AREA068_AREASCRIPT14_28_SIZE] = {13, 46, 0, 22, 0, 56, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_29[AREA068_AREASCRIPT14_29_SIZE] = {13, 47, 5, 22, 0, 56, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_30[AREA068_AREASCRIPT14_30_SIZE] = {161, 1, 147, 0, 48, 159, 95, 160, 3, 161, 99, 239};

u8 g_AreaScript14_31[AREA068_AREASCRIPT14_31_SIZE] = {161, 99, 239, 0};

u8 g_AreaScript14_32[AREA068_AREASCRIPT14_32_SIZE] = {201, 1,  13, 48, 5,   25, 5,   56, 14,  110, 0, 0,
                                                      253, 95, 95, 95, 227, 44, 161, 99, 239, 0,   0, 0};

u8 g_AreaScript14_33[AREA068_AREASCRIPT14_33_SIZE] = {13, 46, 0, 23, 0, 56, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_34[AREA068_AREASCRIPT14_34_SIZE] = {13, 48, 0, 23, 0, 56, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_35[AREA068_AREASCRIPT14_35_SIZE] = {145, 0, 48, 159, 160, 1, 161, 99, 239, 0, 0, 0};

u8* g_AreaScripts14[AREA068_AREASCRIPTS14_SIZE] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35};

u8 g_AreaCameraScript0[AREA068_AREACAMERASCRIPT0_SIZE] = {239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA068_AREACAMERASCRIPTS_SIZE] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA068_AREASETUPCHAIN0_SIZE] = {241, 2, 2, 208, 0, 0, 81, 253, 208, 0, 0, 96, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA068_AREASETUPCHAIN1_SIZE] = {241, 2, 2, 208, 0, 0, 83, 253, 208, 0, 0, 97, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA068_AREASETUPCHAIN2_SIZE] = {241, 2, 2, 208, 0, 0, 84, 253, 208, 0, 0, 98, 254, 255, 0, 0};

u8 g_AreaSetupChain3[AREA068_AREASETUPCHAIN3_SIZE] = {241, 2, 2, 208, 0, 0, 85, 253, 208, 0, 0, 100, 254, 255, 0, 0};

u8 g_AreaSetupChain4[AREA068_AREASETUPCHAIN4_SIZE] = {241, 2, 2, 208, 0, 0, 86, 253, 208, 0, 0, 99, 254, 255, 0, 0};

u8 g_AreaSetupChain5[AREA068_AREASETUPCHAIN5_SIZE] = {241, 2, 2, 208, 0, 0, 88, 253, 208, 0, 0, 101, 254, 255, 0, 0};

u8 g_AreaSetupChain6[AREA068_AREASETUPCHAIN6_SIZE] = {249, 11, 241, 2, 6,   208, 0,   0,   2, 253, 241,
                                                      11,  2,  208, 0, 0,   3,   253, 208, 0, 255, 255,
                                                      208, 8,  128, 3, 254, 254, 255, 0,   0, 0};

u8 g_AreaSetupChain7[AREA068_AREASETUPCHAIN7_SIZE] = {249, 11, 241, 11, 2,   208, 0,   0,  49,  253,
                                                      208, 0,  0,   48, 208, 8,   128, 14, 254, 255};

u8 g_AreaSetupChain8[AREA068_AREASETUPCHAIN8_SIZE] = {208, 0, 255, 255, 208, 8, 128, 25, 255, 0, 0, 0};

u8 g_AreaSetupChain9[AREA068_AREASETUPCHAIN9_SIZE] = {249, 11, 241, 11, 2,   208, 0,   0,  42,  253,
                                                      208, 0,  0,   43, 208, 8,   128, 14, 254, 255};

u8* g_AreaSetupLists[AREA068_AREASETUPLISTS_SIZE] = {
    g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2, g_AreaSetupChain3, g_AreaSetupChain4,
    g_AreaSetupChain5, g_AreaSetupChain6, g_AreaSetupChain7, g_AreaSetupChain8, g_AreaSetupChain9};

PanelPiece g_AreaDefTarget0[AREA068_DEF_TARGET0_COUNT] = {
    {12, {{16, 32, 0}, {-16, 32, 0}, {16, 32, -208}, {-16, 32, -208}},       {0, ONE, 0},   {0xFA13, 0xFA0C, 0xAC13, 0xAC0C}},
    {12, {{-16, 0, 0}, {-16, 0, -208}, {-16, 32, 0}, {-16, 32, -208}},       {-ONE, 57, 0}, {0xFF00, 0xAC00, 0xFF06, 0xAC06}},
    {12, {{16, 0, 0}, {16, 32, 0}, {16, 0, -208}, {16, 32, -208}},           {ONE, 0, 0},   {0xFF00, 0xFF06, 0xAA00, 0xAA06}},
    {12,
     {{-16, 160, -224}, {-16, 0, -224}, {16, 160, -224}, {16, 0, -224}},
     {0, 336, -4082},
     {0xBA33, 0xBB18, 0xB033, 0xB018}                                                                                       },
    {12,
     {{16, 160, -208}, {16, 160, -224}, {16, 0, -208}, {16, 0, -224}},
     {ONE, -9, 0},
     {0xC932, 0xC332, 0xCA17, 0xBE17}                                                                                       },
    {12,
     {{-16, 160, -208}, {-16, 0, -208}, {-16, 160, -224}, {-16, 0, -224}},
     {-ONE, 9, 0},
     {0xCA32, 0xCA18, 0xC332, 0xBE18}                                                                                       },
    {12,
     {{-16, 160, -208}, {-16, 160, -224}, {16, 160, -208}, {16, 160, -224}},
     {-63, ONE, 0},
     {0xD418, 0xCB18, 0xD421, 0xCC21}                                                                                       },
    {12,
     {{0, 144, -192}, {0, 144, -144}, {0, 80, -192}, {0, 80, -144}},
     {-ONE, 0, -23},
     {0xD833, 0xF133, 0xD821, 0xF121}                                                                                       },
};

AreaDefRow g_AreaDefRows[AREA068_AREADEFROWS_SIZE] = {
    {{8, 0, 0, 0}, g_AreaDefTarget0}
};

Callback g_AreaAreaScripts[AREA068_AREAAREASCRIPTS_SIZE] = {
    Area_ClaimPartySlot1Type4, Area_ClaimPartySlot2Type4, Area_RunSubStep,
    Area_RunWideSlide,         Area_ClaimPartySlot1Type1, Area_ClaimPartySlot2Type1,
    Area_DoNothing2,           Area_ClaimPartySlot1Type3, Area_ClaimPartySlot2Type3};

/* D_801F4D64 */
/* D_801F4D64 */
u16 g_AreaAnswerScriptMessages[AREA068_ANSWER_MESSAGE_COUNT] ALIGNED(4)   = {39, 0xFFFF};
/* g_AreaCafeWellAnswerMessages */
/* D_801F4D68 */
u16 g_AreaCafeWellAnswerMessages[AREA068_ANSWER_MESSAGE_COUNT] ALIGNED(4) = {0xFFFF, 49};

Callback g_AreaSteps[AREA068_AREASTEPS_SIZE] = {
    Area_AnswerPickMessageScript, Area_AnswerPickScript2,    Area_AnswerMasterApprentice, Area_AnswerMasterSubStep3,
    Area_AnswerMasterSubStep5,    Area_AnswerMasterFarewell, Area_AnswerFarewell};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[10],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       3,
                       1,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F4DCC */
Callback g_AreaCafeSlideSmallStepHandlers[AREA068_SLIDE_STEP_COUNT] = {Area_SlideStartSmall, Area_SlideStepSmall};

/* D_801F4DD4 */
s8 g_AreaCafeSlideSmallOffsets[AREA068_SLIDE_OFFSET_COUNT] = {-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0};

/* D_801F4DE4 */
Callback g_AreaCafeSlideWideStepHandlers[AREA068_SLIDE_STEP_COUNT] = {Area_SlideStartWide, Area_SlideStepWide};

/* D_801F4DEC */
s8 g_AreaCafeSlideWideOffsets[AREA068_SLIDE_OFFSET_COUNT] = {-2, 0, 2, 0, -2, 0, 2, 0, -2, 0, 2, 0, -2, 0, 2, 0};

/* D_801F4DFC */
u8 g_WellLowerTimer    ALIGNED(4) = 0;
/* D_801F4E00 */
u8 g_WellRaiseTimer    ALIGNED(4) = 0;
/* D_801F4E04 */
u16 g_WellPressCount   ALIGNED(4) = 0;
/* D_801F4E08 */
u16 g_WellLowerCount   ALIGNED(4) = 0;
/* D_801F4E0C */
u8 g_WellIdleFrames    ALIGNED(4) = 0;
/* D_801F4E10 */
u8 g_WellSwishStep     ALIGNED(4) = 0;
/* D_801F4E14 */
u16 g_WellSwishButtons ALIGNED(4) = 0;
