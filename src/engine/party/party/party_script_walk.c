/* The party move step and the script walk: align, read, move, message and fades. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* func_801B69C0 */
/* Runs the handler of the actor's current step in mode 2. */
/* func_801B69C0 */
MATCH void Party_UpdateMoveStep(void) {
    g_PartyMoveStepHandlers[SELF(Actor)->header.step]();
}

/* func_801B6A04 */
/* Runs the script walk sub-step, then advances the actor's animation. */
/* func_801B6A04 */
MATCH void Party_ScriptWalkUpdate(void) {
    Actor* work;

    g_Game.current->status.field.flags.unsigned_value |= 4;
    g_PartyScriptWalkStepHandlers[SELF(Actor)->vars[0]]();
    work = SELF(Actor);
    if ((work->option_flags & ACTOR_OPT_WAIT_STREAM) == 0) {
        if (work->header.flags & ACTOR_FLAG_STEP_MOVE) {
            Script_AnimStepLoop();
        } else {
            Script_AnimStepOnce();
        }
    }
}

/* func_801B6AB0 */
/* Snaps the actor onto the half-cell grid, then starts reading its script. */
/* func_801B6AB0 */
MATCH void Party_ScriptWalkAlign(void) {
    s32 x;

    x = SELF(Actor)->pos.x.fixed;
    if ((((x & 0x7FFF) != 0) || ((SELF(Actor)->pos.y.fixed & 0x7FFF) != 0)) &&
        ((SELF(Actor)->active_flags & 0x20) == 0)) {
        SELF(Actor)->pos.x.fixed = (x + 0x4800) & ~0x7FFF;
        SELF(Actor)->pos.y.fixed = (SELF(Actor)->pos.y.fixed + 0x4800) & ~0x7FFF;
        COORD_INT(SELF(Actor)->pos.z) =
            Area_HeightReadStep(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->direction);
        Script_Request((SELF(Actor)->direction + 8) & BYTE_MASK);
        if (((SELF(Actor)->pos.x.fixed & 0x7FFF) == 0) && ((SELF(Actor)->pos.y.fixed & 0x7FFF) == 0)) {
            Script_Request(SELF(Actor)->direction);
        }
    } else {
        Actor_ClearVelocity();
        SELF(Actor)->vars[0]++;
        Party_ScriptWalkRead();
    }
}

/* func_801B6BC8 */
/* Reads the next script record and picks the sub-step it asks for. */
/* func_801B6BC8 */
MATCH void Party_ScriptWalkRead(void) {
    Actor* work;
    u8     sel;
    u8     flags;
    u8     delay;

    delay = g_GameState->u.field.countdown;
    if (delay != 0) {
        g_GameState->u.field.countdown = (delay - 1);
        return;
    }
    sel = Script_Run((ScriptState*)&g_GameState->u.field.flags, PSX_UNPACK_ADDR(u8, g_GameState->u.field.index));
    if (sel != GAME_NONE) {
        flags = g_GameState->u.field.flags;
        if (flags & 0x8) {
            g_GameState->u.field.flags = (flags & 0xF7);
            if (!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE)) {
                g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            }
            Script_Request(SELF(Actor)->direction);
            g_Game.current->status.field.flags.unsigned_value &= 0xFB;
            Party_SetFieldFlagsByStatus();
            SELF(Actor)->header.mode = 1;
            ACTOR_CLEAR_STEP();
            SELF(Actor)->vars[0]      = PARTY_SCRIPT_WALK_STEP_ALIGN;
            SELF(Actor)->vars[1]      = 0;
            SELF(Actor)->option_flags = 0;
            SELF(Actor)->vars[3]      = 0;
            return;
        }
        if (flags & 0x20) {
            if (!(SELF(Actor)->option_flags & ACTOR_OPT_NO_SCRIPT_START)) {
                if (!(SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED)) {
                    SELF(Actor)->direction = sel;
                    Script_Request(SELF(Actor)->direction);
                }
                SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_WAIT_MESSAGE;
                return;
            }
        }
        flags = g_GameState->u.field.flags;
        if (flags & 0x2) {
            SELF(Actor)->direction = sel;
            Actor_SetSemiTransparent();
            SELF(Actor)->tint.delta.r   = -0x40;
            SELF(Actor)->tint.delta.g   = -0x40;
            SELF(Actor)->tint.delta.b   = -0x40;
            SELF(Actor)->tint.rgb.flags = 1;
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_FADE_OUT;
            return;
        }
        if (flags & 0x4) {
            SELF(Actor)->direction = sel;
            Actor_SetSemiTransparent();
            SELF(Actor)->tint.rgb.flags = 1;
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_FADE_IN;
            return;
        }
        work = SELF(Actor);
        if (work->timer != 0) {
            delay = g_GameState->u.field.wait;
            if (delay != 0) {
                g_GameState->u.field.wait = (delay - 1);
            }
            SELF(Actor)->direction = sel;
            SELF(Actor)->vars[0]   = PARTY_SCRIPT_WALK_STEP_MOVE;
            sel += 8;
            SELF(Actor)->timer = (SELF(Actor)->timer - 1);
            Actor_MovementUpdate();
        } else {
            work->direction      = sel;
            SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_READ;
        }
        if ((g_Game.current->u.field.flags & 0x40) == 0) {
            Script_Request(sel);
        }
    }
}

/* func_801B6F1C */
/* Moves the actor for its remaining step frames, then reads the next record. */
/* func_801B6F1C */
MATCH void Party_ScriptWalkMove(void) {
    u8  count;
    u8  wait;
    u8  flags;
    u32 saved;

    count = SELF(Actor)->timer;
    if (count != 0) {
        SELF(Actor)->timer = (count - 1);
        Actor_MovementUpdate();
        return;
    }
    wait = g_Game.current->u.field.wait;
    if (wait == 0) {
        Party_ScriptWalkRead();
        return;
    }
    saved                        = SELF(Actor)->vel.z;
    g_Game.current->u.field.wait = (wait - 1);
    Area_RunWalk();
    flags = g_Game.current->u.field.flags;
    if (flags & 0x80) {
        SELF(Actor)->vel.z = saved;
    }
    count              = SELF(Actor)->timer;
    SELF(Actor)->timer = (count - 1);
    Actor_MovementUpdate();
}

/* func_801B6FDC */
/* Waits for the message window to close. */
/* func_801B6FDC */
MATCH void Party_ScriptWalkWaitMessage(void) {
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    g_Game.current->u.field.flags &= 0xDFu;
    SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_ALIGN;
}

/* func_801B7024 */
/* Fades the actor out until its tint reaches the end value. */
/* func_801B7024 */
MATCH void Party_ScriptWalkFadeOut(void) {
    u8 flags;

    if ((u8)Area_StepFadeOut(4) == 0)
        return;
    flags                         = g_Game.current->u.field.flags;
    g_Game.current->u.field.flags = (flags & 0xFD);
    SELF(Actor)->vars[0]          = PARTY_SCRIPT_WALK_STEP_READ;
}

/* func_801B707C */
/* Fades the actor back in and restores its palette. */
/* func_801B707C */
MATCH void Party_ScriptWalkFadeIn(void) {
    if (Area_StepFadeIn(4) & BYTE_MASK) {
        g_Game.current->u.field.flags &= 0xFB;
        SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_READ;
    }
}

/* func_801B70D4 */
/* Places the actor on party actor args[0], offset by row args[1], then runs the script walk. */
/* func_801B70D4 */
MATCH void Party_AttachRun(void) {
    Actor* work;
    s32    delta[VEC3_AXIS_COUNT];

    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->active_flags |= 0x20;
        work = SELF(Actor);
        COORD3_COPY(work->pos, g_PartyActors[Seam_PartyActorSlot(work->args[0], PARTY_ACTOR_COUNT)].pos);
        work->angle.x = g_PartyActors[Seam_PartyActorSlot(work->args[0], PARTY_ACTOR_COUNT)].angle.x;
        work->angle.y = g_PartyActors[Seam_PartyActorSlot(work->args[0], PARTY_ACTOR_COUNT)].angle.y;
        work->angle.z = g_PartyActors[Seam_PartyActorSlot(work->args[0], PARTY_ACTOR_COUNT)].angle.z;
        Area_GetRoutePointOffset(delta, LOBU(SELF(Actor)->args[1]));
        work = SELF(Actor);
        work->pos.x.fixed += delta[0];
        work->pos.y.fixed += delta[1];
        COORD_INT(work->pos.z) += delta[2];
    }
    Party_ScriptWalkUpdate();
}

/* func_801B726C */
/* Runs the fade-in sub-step the actor's unk_03 selects. */
/* func_801B726C */
MATCH void Party_FadeInUpdate(void) {
    g_PartyFadeInStepHandlers[SELF(Actor)->vars[0]]();
}

/* Shows the actor at the faded-out tint and begins fading it in. */
/* func_801B72B0 */
MATCH void Party_FadeInStart(void) {
    ACTOR_BEGIN_FADE_IN();
    g_Game.current->u.field.mode.unsigned_value = 7;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->vars[0] = PARTY_FADE_IN_STEP_WAIT;
}

/* func_801B7344 */
/* Waits for the fade-in to end, then returns the actor to mode 1. */
/* func_801B7344 */
MATCH void Party_FadeInWait(void) {
    if (Area_StepFadeIn(8) & BYTE_MASK) {
        g_Game.current->u.field.mode.unsigned_value = 0;
        SELF(Actor)->header.mode                    = 1;
        ACTOR_CLEAR_STEP();
        SELF(Actor)->vars[0] = PARTY_FADE_IN_STEP_START;
    }
}
