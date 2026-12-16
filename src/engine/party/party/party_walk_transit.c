/* The party walk transit: exit and enter. */
#include "engine/game/00/game_00.h"

/* func_801B8234 */
/* Runs the walk transit sub-step the actor's unk_03 selects. */
/* func_801B8234 */
MATCH void Party_WalkTransitUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 2;
    g_PartyWalkTransitStepHandlers[SELF(Actor)->vars[0]]();
}

/* func_801B828C */
/* Marks the area entry active and starts the walk animation. */
/* func_801B828C */
MATCH void Party_WalkExitBegin(void) {
    g_AreaWalkFlags |= AREA_WALK_ENTRY_ACTIVE;
    Script_Request((SELF(Actor)->direction + 8));
    SELF(Actor)->timer   = 0;
    SELF(Actor)->counter = 0;
    SELF(Actor)->vars[0] = (SELF(Actor)->vars[0] + 1);
}

/* func_801B830C */
/* Walks the actor out and requests the area change on the third step. */
/* func_801B830C */
MATCH void Party_WalkExit(void) {
    u8 step;

    if (SELF(Actor)->timer == 0) {
        step                 = SELF(Actor)->counter + 1;
        SELF(Actor)->counter = step;
        if (step == 3) {
            g_GameRequest = GAME_REQUEST_AREA_CHANGE;
        }
        Area_RunWalk();
    }
    SELF(Actor)->timer = SELF(Actor)->timer - 1;
    Actor_MovementUpdate();
    Script_AnimStepLoop();
}

/* func_801B8394 */
/* Places the actor a few steps back from its spot and starts the walk in. */
/* func_801B8394 */
MATCH void Party_WalkEnterBegin(void) {
    if (SELF(Actor)->voice_flags.scene_flag != 0) {
        SELF(Actor)->pos.x.fixed -= g_FacingOffsets[SELF(Actor)->direction].x * 0x60;
        SELF(Actor)->pos.y.fixed -= g_FacingOffsets[SELF(Actor)->direction].y * 0x60;
        SELF(Actor)->counter = 7;
    } else {
        SELF(Actor)->pos.x.fixed -= g_FacingOffsets[SELF(Actor)->direction].x * 0x40;
        SELF(Actor)->pos.y.fixed -= g_FacingOffsets[SELF(Actor)->direction].y * 0x40;
        SELF(Actor)->counter = 5;
    }
    SELF(Actor)->timer            = 0;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    g_Game.current->u.field.counter.unsigned_value = 2;
    Script_Request(SELF(Actor)->direction + 8);
    if (SELF(Actor)->vars[2] != 0) {
        ACTOR_BEGIN_FADE_IN();
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[0] = PARTY_WALK_TRANSIT_STEP_ENTER_FADE_WAIT;
    } else {
        SELF(Actor)->vars[0] = PARTY_WALK_TRANSIT_STEP_ENTER;
    }
}

/* func_801B8578 */
/* Waits for the fade-in to end, then advances the sub-step. */
/* func_801B8578 */
MATCH void Party_WalkEnterFadeWait(void) {
    if (Area_StepFadeIn(8) & BYTE_MASK) {
        SELF(Actor)->vars[0] = (SELF(Actor)->vars[0] + 1);
    }
}

/* func_801B85C0 */
/* Walks the actor in to its spot, then returns it to mode 1. */
/* func_801B85C0 */
MATCH void Party_WalkEnter(void) {
    u8           delay;
    PartyMember* record;

    if (SELF(Actor)->timer == 0) {
        delay                = SELF(Actor)->counter - 1;
        SELF(Actor)->counter = delay;
        if ((delay & BYTE_MASK) == 0) {
            if (SELF(Actor)->vars[2] == 0) {
                g_AreaWalkFlags &= ~AREA_WALK_ENTRY_ACTIVE;
            }
            g_Game.current->u.field.counter.value = 3;
            record                                = g_Game.current;
            SELF(Actor)->vel.x                    = 0;
            SELF(Actor)->vel.y                    = 0;
            record->u.field.mode.unsigned_value   = 0;
            SELF(Actor)->header.mode              = 1;
            ACTOR_CLEAR_STEP();
            SELF(Actor)->vars[0] = PARTY_WALK_TRANSIT_STEP_EXIT_BEGIN;
            SELF(Actor)->timer   = 0;
            SELF(Actor)->counter = 0;
            Script_Request(SELF(Actor)->direction);
            return;
        }
        Area_RunWalk();
    }
    SELF(Actor)->timer = (SELF(Actor)->timer - 1);
    Actor_MovementUpdate();
    Script_AnimStepLoop();
}
