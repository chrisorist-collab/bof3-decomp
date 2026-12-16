/* The climb mount and dismount steps of the ladder climb. */
#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

/* func_801B32D0 */
MATCH void Area_ClimbMount(void) {
    g_AreaClimbMountStepHandlers[SELF(Actor)->vars[0]]();
}

/* func_801B3314 */
/* Mount phase 0: begins the approach, scrolls the area for the leader and moves to phase 1. */
/* func_801B3314 */
MATCH void Area_ClimbMountApproachBeginStep(void) {
    Area_ClimbMountApproachBegin();
    if ((SELF(Actor)->vars[2] == 0) &&
        ((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE)) == 0) {
        Area_ScrollUpdateWalk();
    }
    SELF(Actor)->vars[0] = AREA_CLIMB_MOUNT_STEP_APPROACH;
}

/* func_801B3388 */
/* Mount phase 1: runs the approach and moves to phase 2 when it ends. */
/* func_801B3388 */
MATCH void Area_ClimbMountApproachStep(void) {
    if (Area_ClimbMountApproach() & BYTE_MASK) {
        SELF(Actor)->vars[0] = AREA_CLIMB_MOUNT_STEP_TURN;
    }
}

/* func_801B33C4 */
/* Mount phase 2: runs the turn and moves to phase 3 when it ends. */
/* func_801B33C4 */
MATCH void Area_ClimbMountTurnStep(void) {
    if (Area_ClimbMountTurn() & BYTE_MASK) {
        SELF(Actor)->vars[0] = AREA_CLIMB_MOUNT_STEP_TURN_WAIT;
    }
}

/* func_801B3400 */
/* Mount phase 3: waits out the turn animation and moves to phase 4. */
/* func_801B3400 */
MATCH void Area_ClimbMountTurnWaitStep(void) {
    if (Area_ClimbMountTurnWait() & BYTE_MASK) {
        SELF(Actor)->vars[0] = AREA_CLIMB_MOUNT_STEP_LOWER;
    }
}

/* func_801B343C */
/* Mount phase 4: lowers the actor onto the ladder; once it holds, the member climbs (step 2, phase 0). */
/* func_801B343C */
MATCH void Area_ClimbMountLowerStep(void) {
    if (Area_ClimbMountLower() & BYTE_MASK) {
        SELF(Actor)->header.step = 2;
        SELF(Actor)->vars[0]     = AREA_CLIMB_MOUNT_STEP_APPROACH_BEGIN;
    }
}

/* FAKE: retail reads the row through a non-volatile pointer. */
/* func_801B3488 */
MATCH void Area_ClimbLadder(void) {
    if (g_Game.input & PADLup) {
        Area_ClimbUp();
    } else if (g_Game.input & PADLdown) {
        Area_ClimbDown();
    } else if (g_Game.input & g_InputMasks[FIELD_INPUT_INTERACT]) {
        Area_ClimbJumpOff();
    }
    if (!((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE))) {
        Area_ScrollAdvance(COORD_INT(SELF(Actor)->pos.z));
        Area_ScrollUpdateWalk();
    }
}

/* func_801B3540 */
MATCH void Area_ClimbDismount(void) {
    Callback handler = g_AreaClimbDismountStepHandlers[SELF(Actor)->vars[0]];
    handler();
}

/* func_801B3584 */
/* Dismount phase 0: begins the dismount and moves to phase 1. */
/* func_801B3584 */
MATCH void Area_ClimbDismountBeginStep(void) {
    Area_ClimbDismountBegin();
    SELF(Actor)->vars[0] = AREA_CLIMB_DISMOUNT_STEP_RISE;
}

/* func_801B35B0 */
/* Dismount phase 1: runs the rise and moves to phase 2 when it ends. */
/* func_801B35B0 */
MATCH void Area_ClimbDismountRiseStep(void) {
    if (Area_ClimbDismountRise() & BYTE_MASK) {
        SELF(Actor)->vars[0] = AREA_CLIMB_DISMOUNT_STEP_EXIT_BEGIN;
    }
}

/* func_801B35EC */
/* Dismount phase 2: begins the exit, scrolls the area for the leader and moves to phase 3. */
/* func_801B35EC */
MATCH void Area_ClimbDismountExitBeginStep(void) {
    if (Area_ClimbDismountExitBegin() & BYTE_MASK) {
        if ((SELF(Actor)->vars[2] == 0) &&
            ((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE)) == 0) {
            Area_ScrollUpdateWalk();
        }
        SELF(Actor)->vars[0] = AREA_CLIMB_DISMOUNT_STEP_EXIT;
    }
}

/* func_801B3670 */
MATCH void Area_ClimbDismountExitStep(void) {
    Area_ClimbDismountExit();
}

/* func_801B3690 */
MATCH void Area_PersonalActionUpdate(void) {
    u8 hint;

    hint = g_SaveData.emi_loaded_character_index;
    g_PersonalActions[hint & 0x7F]();
    if (g_Game.current->u.field.mode.unsigned_value == 0) {
        Script_Request(SELF(Actor)->direction);
        Party_BattlersClearState(CHAR_INDEX_RYU);
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801B371C */
MATCH void Area_SearchRun(void) {
    Callback handler = g_AreaSearchStepHandlers[SELF(Actor)->header.step];

    handler();
    Script_AnimStepLoop();
}

/* Spawn counter with no registry row. */

/* func_801B3768 */
MATCH void Area_SearchGive(void) {
    Actor* work;
    Actor* saved_work;
    s32    index;
    s32    low;
    u8     byte_index;
    u32    packed;
    u32    high;
    u8     selector;
    u8*    item;
    u8     type;
    u8     current_type;
    u8     actor_slot;
    u32*   spawn_count;

    if (SYS_TestFlag(g_SearchSpotFlags, g_Actors[g_Game.current->status.field.slot].vars[2]) != 0) {
        UI_MessageRequest(MSG_SYSTEM_NOTHING_FOUND);
    } else {
        packed   = g_Actors[g_Game.current->status.field.slot].args[0];
        high     = packed >> 8;
        selector = packed;
        low      = selector;
        if (low == GAME_NONE) {
            Game_RewardZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, (high & BYTE_MASK) * 0x28, SOURCE_SEARCH));
            current_type = g_Actors[g_Game.current->status.field.slot].vars[2];
            if (current_type != low) {
                SYS_SetFlag(g_SearchSpotFlags, current_type);
            }
            g_SearchSpotsFound += 1;
        } else {
            item  = Item_GetRecord(low, high & BYTE_MASK);
            index = 0;
            do {
                byte_index                     = index & BYTE_MASK;
                g_TextVariables[0][byte_index] = item[byte_index];
                index += 1;
            } while ((index & BYTE_MASK) < 0xCU);
            g_TextVariableNameEnd[0] = 0;
            if (Item_Add(selector, high & BYTE_MASK,
                         HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_SEARCH, selector, high & BYTE_MASK), 0) &
                BYTE_MASK) {
                type = g_Actors[g_Game.current->status.field.slot].vars[2];
                if (type != GAME_NONE) {
                    SYS_SetFlag(g_SearchSpotFlags, type);
                }
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                UI_MessageRequest(GAME_TEXT_SEARCH_FOUND);
                /* Retail increments through a pointer here; a plain `+= 1` merges with the tail above. */
                spawn_count = &g_SearchSpotsFound;
                *spawn_count += 1;
            } else {
                UI_MessageRequest(GAME_TEXT_SEARCH_NO_ROOM);
            }
        }
        actor_slot = g_Game.current->status.field.slot;
        if (!(g_Actors[actor_slot].param.value & 0x1)) {
            saved_work = SELF(Actor);
            SELF_SET(&g_Actors[actor_slot]);
            Script_Select(1U);
            SELF_SET(saved_work);
        }
    }
    work              = SELF(Actor);
    g_GameRequest     = GAME_REQUEST_MESSAGE;
    work->header.step = (work->header.step + 1);
}

/* Per-slot field columns over the work-area array; one shared byte offset, each column keeping its own absolute base for slot addressing. */

/* func_801B3A3C */
MATCH void Area_SearchEnd(void) {
    Actor* saved;
    /* FAKE: pin armed work pointer to v0 so the constant keeps v1. */
    FAKE_REG(Actor*, work, "v0");
    s32 slot;

    if (g_GameRequest != GAME_REQUEST_IDLE) {
        return;
    }
    if (g_UIMessageState.request == 3u) {
        slot = g_Game.current->status.field.slot;
        if (!(g_Actors[slot].param.value & 0x1u)) {
            saved = SELF(Actor);
            SELF_SET(&g_Actors[slot]);
            Script_Select(0u);
            SELF_SET(saved);
        }
    } else {
        slot = g_Game.current->status.field.slot;
        if (g_Actors[slot].param.value & 0x1u) {
            g_Actors[slot].header.flags = 0u;
        } else if ((COORD_FRAC(g_Actors[slot].pos.x) == 0u) && (COORD_FRAC(g_Actors[slot].pos.y) == 0u)) {
            Area_CellSetCode(COORD_INT(g_Actors[slot].pos.x), COORD_INT(g_Actors[slot].pos.y), 0x10);
        }
    }
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_NO_ACTOR_SCRIPT) {
        work              = SELF(Actor);
        work->header.mode = 0x0Cu;
    } else {
        Script_Request(SELF(Actor)->direction);
        SELF(Actor)->header.mode = 1u;
    }
    ACTOR_CLEAR_STEP();
}

/* func_801B3BFC */
MATCH void Area_RunLadderStep(void) {
    AREA_DISPATCH_TIDAL_CAVES(func_801F45BC, func_801F4B00);
}
