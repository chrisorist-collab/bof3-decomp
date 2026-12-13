/* The facing probe and the actors that read the facing step offsets. */
#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

static u8 Actor_FacingCheckHit(void);

/* func_8019EAF4 */
MATCH void Actor_FacingCheckRun(void) {
    g_ActorFacingCheckModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019EB38 */
MATCH void Actor_FacingCheckStart(void) {
    Actor* work;
    Actor* flags;
    Actor* state;
    s32    step;

    SELF(Actor)->direction = (u8)g_Game.members[0].facing;
    work                   = SELF(Actor);
    work->pos.x.fixed      = g_Game.members[0].pos.x.fixed + g_FacingStepOffsets[work->direction].x;
    work->pos.y.fixed      = g_Game.members[0].pos.y.fixed + g_FacingStepOffsets[work->direction].y;
    COORD_INT(work->pos.z) = (s16)((u16)COORD_INT(g_Game.members[0].pos.z) + 0xC0);
    work->vel.x            = g_FacingOffsets[work->direction].x * 0x10;
    step                   = g_FacingOffsets[work->direction].y * 0x10;
    work->counter          = 0xE;
    flags                  = SELF(Actor);
    work->vel.y            = step;
    flags->param.value     = 0;
    state                  = SELF(Actor);
    state->header.mode     = (u8)(state->header.mode + 1);
}

/* func_8019EC20 */
MATCH void Actor_FacingCheckMove(void) {
    Actor* work;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->pos.y.fixed += work->vel.y;
    if (AREA_MAP_GRID_ROW(COORD_INT(work->pos.y))[COORD_INT(work->pos.x)] != 0) {
        if (Actor_FacingCheckHit()) {
            Actor_CopyLeaderSprite();
            SELF(Actor)->clut_select = g_Game.members[0].clut_select;
            Script_Select(0x4A);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 14));
            SELF(Actor)->header.mode++;
            return;
        }
        if (--SELF(Actor)->counter != 0) {
            return;
        }
    }
    Actor_Clear();
}

/* func_8019ED40 */
MATCH void Actor_FacingCheckHitRun(void) {
    if (g_SysThreads[0].tail.game_entry.request != GAME_REQUEST_IDLE) {
        if (SELF(Actor)->param.value == 0u) {
            return;
        }
        if (Script_AnimStepOnce() != 0u) {
            SELF(Actor)->param.value = 1;
        }
        if (SELF(Actor)->param.value != 2u) {
            return;
        }
    } else if ((Script_AnimStepOnce() != 0u) || (SELF(Actor)->param.value != 0u)) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

/* func_8019EE10 */
MATCH void Actor_CopyLeaderSprite(void) {
    Actor* work;
    Actor* next;

    SELF(Actor)->active_flags   = 1;
    SELF(Actor)->script_section = g_Game.members[0].script_section.value;
    SELF(Actor)->palette_8bit   = PALETTE_TYPE_CELLS_2;
    SELF(Actor)->sprite_section = g_Game.members[0].linked;
    SELF(Actor)->rotation       = 1;
    SELF(Actor)->draw_layer     = g_Game.members[0].draw_layer;
    /* The work pointer cell is re-read once per store; the second read is kept in its own local so both reads stay in the original load-then-store order. */
    work                        = SELF(Actor);
    work->sheet_page            = 0x1D;
    next                        = SELF(Actor);
    work->voice_flags.raw       = 0;
    next->sheet_row             = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->tint.rgb.flags = 0;
    SELF(Actor)->scale_flag     = 0;
}

/* func_8019EEE4 */
MATCH static u8 Actor_FacingCheckHit(void) {
    s16 distance;
    s8  slot;
    u8  found;
    u32 roll;
    s32 index;

    found    = 0;
    distance = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    slot     = Actor_FindInRange(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
    if (slot != -1) {
        g_Actors[slot].interaction_flags |= ACTOR_INTERACTION_PENDING;
        return true;
    }
    if (COORD_INT(g_Game.members[0].pos.z) - distance >= 129) {
        return false;
    }
    if (distance - COORD_INT(g_Game.members[0].pos.z) >= 257) {
        return true;
    }
    if ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) & BYTE_MASK) == 0x11) {
        return true;
    }
    if ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) & BYTE_MASK) == 0xFD) {
        found = 1;
        Area_CellClear(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    }
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && !found) {
        if ((Area_CellGetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y)) &
             BYTE_MASK) == 0xFD) {
            found = 1;
            Area_CellClear((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y));
        }
    }
    if ((COORD_FRAC(SELF(Actor)->pos.y) != 0) && !found &&
        ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1)) & BYTE_MASK) ==
         0xFD)) {
        found = 1;
        Area_CellClear(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
    }
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && (COORD_FRAC(SELF(Actor)->pos.y) != 0) && !found) {
        if ((Area_CellGetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                              (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1)) &
             BYTE_MASK) == 0xFD) {
            found = 1;
            Area_CellClear((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                           (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        }
    }
    if (found) {
        roll = RANDOM_MASK(0xF);
        if (roll >= 0xD) {
            SELF(Actor)->param.value = 2;
            if (roll == 0xF) {
                Game_RewardZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 0xA, SOURCE_PICKUP));
            } else {
                Game_RewardZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 5, SOURCE_PICKUP));
            }
            index = (s8)Actor_FindFreeSpawned();
            if (index != -1) {
                g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[index].type         = 0x34;
                g_SpawnedActors[index].header.mode  = 1;
                g_SpawnedActors[index].pos.x.fixed  = SELF(Actor)->pos.x.fixed;
                g_SpawnedActors[index].pos.y.fixed  = SELF(Actor)->pos.y.fixed;
                COORD_INT(g_SpawnedActors[index].pos.z) =
                    Area_HeightSample(g_SpawnedActors[index].pos.x.fixed, g_SpawnedActors[index].pos.y.fixed) + 0x100;
                g_SpawnedActors[index].link = 0;
            }
            g_Game.members[0].fade.vars = 1;
        } else {
            SELF(Actor)->param.value = 0;
        }
        return true;
    }
    return false;
}
