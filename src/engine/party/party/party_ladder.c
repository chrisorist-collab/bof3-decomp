/* The party ladder transit: up and down. */
#include "engine/game/00/game_00.h"

/* func_801B78B4 */
/* Runs the ladder transit for the actor's climb direction. */
/* func_801B78B4 */
MATCH void Party_LadderTransitUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 3;
    g_PartyLadderTransits[SELF(Actor)->vars[0]]();
}

/* func_801B790C */
/* Runs the up-ladder sub-step the actor's unk_04 selects. */
/* func_801B790C */
MATCH void Party_LadderUpRun(void) {
    Callback handler = g_PartyLadderUpStepHandlers[SELF(Actor)->vars[1]];
    handler();
}

/* func_801B7950 */
/* Grabs the ladder and starts the climb. */
/* func_801B7950 */
MATCH void Party_LadderUpGrab(void) {
    Actor* actor;

    Area_ClimbStartGrab();
    actor = SELF(Actor);
    actor->vars[1]++;
}

/* func_801B7988 */
/* Climbs the actor up out of the area and requests the area change. */
/* func_801B7988 */
MATCH void Party_LadderUpLeave(void) {
    u16 next;

    next = COORD_INT(SELF(Actor)->pos.z);
    next += 0x10;
    COORD_INT(SELF(Actor)->pos.z) = next;
    if ((s16)next > Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) + 0x200)
        g_GameRequest = GAME_REQUEST_AREA_CHANGE;
    Script_AnimStepLoop();
}

/* func_801B79F8 */
/* Places the actor below the ground at the ladder foot, ready to climb up. */
/* func_801B79F8 */
MATCH void Party_LadderUpEnter(void) {
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) - 0x200;
    SELF(Actor)->pos.x.fixed -=
        g_FacingOffsets[SELF(Actor)->direction].x * ((SELF(Actor)->voice_flags.scene_flag + 1) << 5);
    SELF(Actor)->pos.y.fixed -=
        g_FacingOffsets[SELF(Actor)->direction].y * ((SELF(Actor)->voice_flags.scene_flag + 1) << 5);
    if (SELF(Actor)->direction == FACING_LEFT) {
        Script_Request(0x3C);
    } else {
        Script_Request(0x3D);
    }
    if (SELF(Actor)->vars[2] != 0) {
        ACTOR_BEGIN_FADE_IN();
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1] = PARTY_LADDER_UP_STEP_WAIT_FADE_IN;
    } else {
        SELF(Actor)->vars[1] = PARTY_LADDER_UP_STEP_CLIMB;
    }
}

/* func_801B7B54 */
/* Raises the actor up the ladder to the dismount height. */
/* func_801B7B54 */
MATCH void Party_LadderUpClimb(void) {
    u16 next;

    next = COORD_INT(SELF(Actor)->pos.z);
    next += 0x10;
    LOHU(COORD_INT(SELF(Actor)->pos.z)) = next;
    if ((s16)next >= Area_HeightRead(g_PartyGatherOriginX, g_PartyGatherOriginY) -
                         g_AreaClimbHeightOffsets[g_Game.current->chr.character_id]) {
        Area_ClimbDismountBegin();
        SELF(Actor)->vars[1]++;
    } else {
        Script_AnimStepLoop();
    }
}

/* func_801B7C10 */
MATCH void Party_LadderUpDismount(void) {
    if (Area_ClimbDismountRise() & BYTE_MASK) {
        SELF(Actor)->vars[1]++;
    }
}

/* func_801B7C58 */
/* Begins stepping off the ladder. */
/* func_801B7C58 */
MATCH void Party_LadderUpExitBegin(void) {
    if (Area_ClimbDismountExitBegin() & BYTE_MASK) {
        SELF(Actor)->vars[1]++;
    }
}

/* func_801B7CA0 */
/* Steps off the ladder, then clears the entry flag. */
/* func_801B7CA0 */
MATCH void Party_LadderUpExit(void) {
    if ((Area_ClimbDismountExit() & BYTE_MASK) && (SELF(Actor)->vars[2] == 0)) {
        g_AreaWalkFlags &= ~AREA_WALK_ENTRY_ACTIVE;
    }
}

/* func_801B7D00 */
/* Runs the down-ladder sub-step the actor's unk_04 selects. */
/* func_801B7D00 */
MATCH void Party_LadderDownUpdate(void) {
    g_PartyLadderDownStepHandlers[SELF(Actor)->vars[1]]();
}

/* func_801B7D44 */
/* Starts the approach to the ladder top and marks the area entry active. */
/* func_801B7D44 */
MATCH void Party_LadderDownApproachBegin(void) {
    Area_ClimbMountApproachBegin();
    g_AreaWalkFlags |= AREA_WALK_ENTRY_ACTIVE;
    SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_APPROACH;
}

/* func_801B7D84 */
/* Walks the actor to the ladder top. */
/* func_801B7D84 */
MATCH void Party_LadderDownApproach(void) {
    if (Area_ClimbMountApproach() & BYTE_MASK) {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_TURN;
    }
}

/* func_801B7DC0 */
MATCH void Party_LadderDownTurn(void) {
    if (Area_ClimbMountTurn() & BYTE_MASK) {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_TURN_WAIT;
    }
}

/* func_801B7DFC */
MATCH void Party_LadderDownTurnWait(void) {
    if (Area_ClimbMountTurnWait() & BYTE_MASK) {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_LOWER;
    }
}

/* func_801B7E38 */
MATCH void Party_LadderDownLower(void) {
    if (Area_ClimbMountLower() & BYTE_MASK) {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_LEAVE;
    }
}

/* func_801B7E74 */
/* Climbs the actor down out of the area and requests the area change. */
/* func_801B7E74 */
MATCH void Party_LadderDownLeave(void) {
    u16 next;

    next = COORD_INT(SELF(Actor)->pos.z);
    next -= 0x10;
    LOHU(COORD_INT(SELF(Actor)->pos.z)) = next;
    if ((s16)next < Area_HeightRead(g_PartyGatherOriginX, g_PartyGatherOriginY) - 0x200)
        g_GameRequest = GAME_REQUEST_AREA_CHANGE;
    Script_AnimStepLoop();
}

/* func_801B7EF0 */
/* Places the actor above the ground at the ladder top, ready to climb down. */
/* func_801B7EF0 */
MATCH void Party_LadderDownEnter(void) {
    s32 script_id;

    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) + 0x200;
    script_id                     = 0x3D;
    if (SELF(Actor)->direction == FACING_RIGHT) {
        script_id = 0x3C;
    }
    Script_Request(script_id);
    if (SELF(Actor)->vars[2] != 0) {
        ACTOR_BEGIN_FADE_IN();
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_WAIT_FADE_IN;
    } else {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_DESCEND;
    }
}

/* func_801B7FE0 */
/* Lowers the actor down the ladder to the ground. */
/* func_801B7FE0 */
MATCH void Party_LadderDownDescend(void) {
    Actor* work;
    Actor* store;
    s16    floor_z;
    u8     arg;

    work = SELF(Actor);
    COORD_INT(work->pos.z) -= 16;
    if ((s16)COORD_INT(work->pos.z) < Area_HeightRead(work->pos.x.fixed, work->pos.y.fixed)) {
        floor_z                 = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
        store                   = SELF(Actor);
        store->timer            = 2;
        COORD_INT(store->pos.z) = floor_z;
        SELF(Actor)->counter    = 0;
        Script_Request((SELF(Actor)->direction == FACING_RIGHT) ? 7 : 1);
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_DISMOUNT;
    }
    Script_AnimStepLoop();
}

/* func_801B80B4 */
/* Steps the dismount frames, then returns the actor to mode 1. */
/* func_801B80B4 */
MATCH void Party_LadderDownDismount(void) {
    s32 next_step;

    SELF(Actor)->timer = (SELF(Actor)->timer - 1);
    if (SELF(Actor)->timer != 0) {
        return;
    }
    SELF(Actor)->counter = (SELF(Actor)->counter + 1);
    if (SELF(Actor)->direction == FACING_RIGHT) {
        next_step = 7;
        next_step -= SELF(Actor)->counter;
    } else {
        next_step = SELF(Actor)->counter;
        next_step += 1;
    }
    Script_Request(next_step);
    if (SELF(Actor)->counter == 4) {
        if (SELF(Actor)->vars[2] == 0) {
            g_AreaWalkFlags &= ~AREA_WALK_ENTRY_ACTIVE;
        }
        SELF(Actor)->timer       = 0;
        SELF(Actor)->counter     = 0;
        SELF(Actor)->header.mode = 1;
        ACTOR_CLEAR_STEP();
        SELF(Actor)->vars[0] = 0;
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_APPROACH_BEGIN;
    } else {
        SELF(Actor)->timer = 2;
    }
}

/* func_801B81EC */
/* Waits for the fade-in to end, then advances the ladder sub-step. */
/* func_801B81EC */
MATCH void Party_LadderWaitFadeIn(void) {
    if (Area_StepFadeIn(8) & BYTE_MASK) {
        SELF(Actor)->vars[1]++;
    }
}
