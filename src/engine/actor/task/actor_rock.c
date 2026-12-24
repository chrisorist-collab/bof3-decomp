/* The pushed rock task: run, wait, settle, hit and the blocked tests. */
#include "engine/game/00/game_00.h"

static void Actor_RockSetTarget(s32 step_byte);

static void Actor_RockReleaseCamera(void);

static s32 Actor_RockIsPointBlocked(s32 x, s32 y);

static s32 Actor_RockIsBlockedAhead(void);

static bool Actor_RockHit(void);

static void Actor_RockClaimCell(void);

static u8 Actor_ProjectileTestHit(void);

typedef enum ActorRockBlockState {
    ACTOR_ROCK_BLOCK_NONE     = 0,
    ACTOR_ROCK_BLOCK_AHEAD    = 1,
    ACTOR_ROCK_BLOCK_AT_POINT = 2,
} ActorRockBlockState;

/* Runs the mode of the current type 0x17 rock actor. */
/* func_8019B364 */
MATCH void Actor_RockUpdate(void) {
    g_ActorRockModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019B3A8 */
/* Starts a rock: blocks its cell, selects its sprite and clears its motion. */
/* func_8019B3A8 */
MATCH void Actor_RockStart(void) {
    Actor* work;

    Area_SceneSelectRecord(SELF(Actor)->param.scene_id);
    Actor_RockClaimCell();
    SELF(Actor)->draw_layer   = 6;
    SELF(Actor)->scale_flag   = 1;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    ACTOR_CLEAR_TINT();
    work                 = SELF(Actor);
    work->option_flags   = 0;
    work->vel.x          = 0;
    work->vel.y          = 0;
    work->vel.z          = 0;
    work->args[0]        = 0;
    work->args[1]        = 0;
    work->gravity        = 0;
    SELF(Actor)->counter = 0;
    Script_Select(0);
    SELF(Actor)->header.mode++;
}

/* func_8019B4A0 */
/* Waits for a kick; sets the roll velocity from its strength and facing, or ends the rock when the way ahead is blocked. */
/* func_8019B4A0 */
MATCH void Actor_RockWait(void) {
    u16* state;
    s32  vx;
    s32  vy;
    s32  span;

    /* Non-volatile view of the shared state word (see Game_LoadCampMenu). */
    state = (u16*)&g_SysThreads[0].tail.game_entry.state;
    if (*state != 1) {
        if (SELF(Actor)->counter != 0) {
            if ((Actor_RockIsBlockedAhead() & BYTE_MASK) == 0) {
                Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y),
                                 SELF(Actor)->param.value);
                SELF(Actor)->counter = (u8)((SELF(Actor)->counter + 1) >> 1);
                vx                   = g_FacingOffsets[SELF(Actor)->direction].x;
                span                 = (SELF(Actor)->counter - 1) * 0xC00;
                SELF(Actor)->vel.x   = vx * 4;
                if ((vx * 4) > 0) {
                    SELF(Actor)->vel.x = vx * 4 + span;
                } else if ((vx * 4) < 0) {
                    SELF(Actor)->vel.x = vx * 4 - span;
                }
                vy                 = g_FacingOffsets[SELF(Actor)->direction].y;
                SELF(Actor)->vel.y = vy * 4;
                if ((vy * 4) > 0) {
                    SELF(Actor)->vel.y = vy * 4 + span;
                } else if ((vy * 4) < 0) {
                    SELF(Actor)->vel.y = vy * 4 - span;
                }
                SELF(Actor)->gravity = 0;
                SELF(Actor)->vel.z   = 0;
                if (SELF(Actor)->vel.x > 0) {
                    SELF(Actor)->args[0] = -0x400;
                } else if (SELF(Actor)->vel.x < 0) {
                    SELF(Actor)->args[0] = 0x400;
                } else {
                    SELF(Actor)->args[0] = 0;
                }
                if (SELF(Actor)->vel.y > 0) {
                    SELF(Actor)->args[1] = -0x400;
                } else if (SELF(Actor)->vel.y < 0) {
                    SELF(Actor)->args[1] = 0x400;
                } else {
                    SELF(Actor)->args[1] = 0;
                }
                SELF(Actor)->gravity = 0;
                Script_Select(1);
                SELF(Actor)->timer       = 0;
                SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
            } else {
                Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y),
                                 SELF(Actor)->param.value);
                SELF(Actor)->timer       = 0;
                SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
            }
        } else if (g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_AREA_CHANGE) {
            Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), SELF(Actor)->param.value);
        }
    }
    Area_SetDrawMode();
}

/* Steps a sliding rock: moves it along its push axis, settles it on the ground and stops it when blocked. */
/* func_8019B704 */
MATCH void Actor_RockRoll(void) {
    s32    saved;
    s32    acc;
    s32    gap;
    s16    dist;
    s16    temp;
    Actor* self;

    SELF(Actor)->vars[3]      = 0;
    SELF(Actor)->option_flags = 0;
    if (SELF(Actor)->vel.x != 0) {
        s32 sum;

        saved              = SELF(Actor)->vel.x;
        acc                = saved + SELF(Actor)->args[0];
        SELF(Actor)->vel.x = acc;
        acc                = ABS(acc);
        if (acc < ONE) {
            SELF(Actor)->vel.x   = saved;
            SELF(Actor)->args[0] = 0;
        }
        self  = SELF(Actor);
        sum   = self->pos.x.fixed;
        saved = self->vel.x;
        sum += saved;
        self->pos.x.fixed = sum;
        gap               = abs(sum - g_Game.members[0].pos.x.fixed);
    } else {
        s32 sum;

        saved              = SELF(Actor)->vel.y;
        acc                = saved + SELF(Actor)->args[1];
        SELF(Actor)->vel.y = acc;
        acc                = ABS(acc);
        if (acc < ONE) {
            SELF(Actor)->vel.y   = saved;
            SELF(Actor)->args[1] = 0;
        }
        self  = SELF(Actor);
        sum   = self->pos.y.fixed;
        saved = self->vel.y;
        sum += saved;
        self->pos.y.fixed = sum;
        gap               = abs(sum - g_Game.members[0].pos.y.fixed);
    }
    if ((SELF(Actor)->args[0] == 0) && (SELF(Actor)->args[1] == 0)) {
        SELF(Actor)->vars[3]      = 1;
        SELF(Actor)->option_flags = 0;
    }
    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
    if ((g_AreaCameraMoving == 0) && (gap > TO_COORD(4)) && (g_AreaScrollTargetX == g_Game.members[0].pos.x.fixed) &&
        (g_AreaScrollTargetY == g_Game.members[0].pos.y.fixed)) {
        if (SELF(Actor)->vel.x > 0) {
            g_AreaTargetCellX = (s16)(g_AreaTargetCellX + 5);
        } else if (SELF(Actor)->vel.x < 0) {
            g_AreaTargetCellX = (s16)(g_AreaTargetCellX - 5);
        } else if (SELF(Actor)->vel.y > 0) {
            g_AreaTargetCellY = (s16)(g_AreaTargetCellY + 5);
        } else if (SELF(Actor)->vel.y < 0) {
            g_AreaTargetCellY = (s16)(g_AreaTargetCellY - 5);
        }
        temp                    = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
        g_AreaCameraHeightDelta = 0;
        if (temp < (s16)g_AreaCameraHeight) {
            g_AreaCameraHeightDelta = (s16)((temp - (s16)g_AreaCameraHeight) / 20);
        }
        g_AreaCameraSpeed  = 0x40;
        SELF(Actor)->timer = 20;
    }
    dist = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (dist < (s16)COORD_INT(SELF(Actor)->pos.z)) {
        SELF(Actor)->gravity = -8;
    } else {
        SELF(Actor)->vel.z            = 0;
        SELF(Actor)->gravity          = 0;
        COORD_INT(SELF(Actor)->pos.z) = (u16)dist;
    }
    if ((Actor_RockHit() & BYTE_MASK) == 0) {
        if ((Actor_RockIsPointBlocked(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) & BYTE_MASK) != 0) {
            SELF(Actor)->vars[3]      = 1;
            SELF(Actor)->option_flags = ACTOR_ROCK_BLOCK_AT_POINT;
        } else if ((Actor_RockIsBlockedAhead() & BYTE_MASK) != 0) {
            SELF(Actor)->vars[3]      = 1;
            SELF(Actor)->option_flags = ACTOR_ROCK_BLOCK_AHEAD;
        }
        if (SELF(Actor)->vars[3] != 0) {
            switch (SELF(Actor)->option_flags) {
                case ACTOR_ROCK_BLOCK_NONE:
                    if ((COORD_FRAC(SELF(Actor)->pos.x) == 0) && (COORD_FRAC(SELF(Actor)->pos.y) == 0)) {
                        SELF(Actor)->option_flags = ACTOR_ROCK_BLOCK_NONE;
                        SELF(Actor)->counter      = 0;
                        Script_Select(0);
                        SELF(Actor)->header.mode = ACTOR_ROCK_MODE_REST;
                    } else {
                        Actor_RockSetTarget(0);
                    }
                    break;
                case ACTOR_ROCK_BLOCK_AHEAD:
                    Actor_RockSetTarget(0);
                    break;
                case ACTOR_ROCK_BLOCK_AT_POINT:
                    Actor_RockSetTarget(1);
                    break;
            }
        }
        Script_AnimStepLoop();
        Area_SetDrawMode();
    }
}

/* func_8019BBA4 */
/* Moves the rock on to its target cell edge, drops it to the ground and rests it; ends it when it lands blocked or too fast. */
/* func_8019BBA4 */
MATCH void Actor_RockSettle(void) {
    s32 x;
    s32 y;
    s32 limit;
    s32 dist;

    x = SELF(Actor)->pos.x.fixed;
    y = SELF(Actor)->pos.y.fixed;
    if (SELF(Actor)->args[0] != 0) {
        if (SELF(Actor)->vel.x != 0) {
            SELF(Actor)->pos.x.fixed = x + SELF(Actor)->vel.x;
            if (SELF(Actor)->vel.x > 0) {
                if (SELF(Actor)->args[0] < SELF(Actor)->pos.x.fixed) {
                    SELF(Actor)->pos.x.fixed = SELF(Actor)->args[0];
                    SELF(Actor)->args[0]     = 0;
                }
            } else {
                if (SELF(Actor)->pos.x.fixed < SELF(Actor)->args[0]) {
                    SELF(Actor)->pos.x.fixed = SELF(Actor)->args[0];
                    SELF(Actor)->args[0]     = 0;
                }
            }
        } else {
            SELF(Actor)->pos.y.fixed = y + SELF(Actor)->vel.y;
            if (SELF(Actor)->vel.y > 0) {
                if (SELF(Actor)->args[0] < SELF(Actor)->pos.y.fixed) {
                    SELF(Actor)->pos.y.fixed = SELF(Actor)->args[0];
                    SELF(Actor)->args[0]     = 0;
                }
            } else {
                if (SELF(Actor)->pos.y.fixed < SELF(Actor)->args[0]) {
                    SELF(Actor)->pos.y.fixed = SELF(Actor)->args[0];
                    SELF(Actor)->args[0]     = 0;
                }
            }
        }
    }
    dist = (s16)Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (dist < (s16)COORD_INT(SELF(Actor)->pos.z)) {
        SELF(Actor)->gravity = -8;
    } else {
        SELF(Actor)->gravity = 0;
        SELF(Actor)->vel.z   = 0;
    }
    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
    if ((Actor_RockHit() & BYTE_MASK) == 0) {
        if ((s16)COORD_INT(SELF(Actor)->pos.z) < dist) {
            COORD_INT(SELF(Actor)->pos.z) = (u16)Area_HeightSample(x, y);
            SELF(Actor)->vel.z            = 0;
            SELF(Actor)->gravity          = 0;
        }
        if ((SELF(Actor)->args[0] == 0) && (SELF(Actor)->vel.z == 0)) {
            limit = SELF(Actor)->vel.x;
            limit = ABS(limit);
            if (limit >= 16385) {
                SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
            } else {
                limit = SELF(Actor)->vel.y;
                limit = ABS(limit);
                if (limit >= 16385) {
                    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
                } else if ((Actor_RockIsCellBlocked(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) &
                            BYTE_MASK) != 0) {
                    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
                } else {
                    SELF(Actor)->option_flags = 0;
                    SELF(Actor)->counter      = 0;
                    Actor_RockClaimCell();
                    Script_Select(0);
                    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_REST;
                }
            }
        }
        Script_AnimStepLoop();
        Area_SetDrawMode();
    }
}

/* func_8019BE28 */
/* Scales the rock up each frame and removes it once it has doubled and the camera is still. */
/* func_8019BE28 */
MATCH void Actor_RockEnd(void) {
    Actor* work;

    SELF(Actor)->scale_flag = 2;
    work                    = SELF(Actor);
    work->scale.x += 0x4000;
    work->scale.y += 0x4000;
    if (work->timer != 0) {
        if (g_AreaCameraMoving == 0) {
            work->timer = (work->timer - 1);
        }
    }
    if (SELF(Actor)->scale.x > 131071) {
        if ((g_AreaCameraMoving == 0) && (SELF(Actor)->timer == 0)) {
            Actor_RockReleaseCamera();
            Actor_Clear();
        }
    } else {
        Area_SetDrawMode();
    }
}

/* func_8019BEFC */
/* Counts the rest timer down and returns the camera and the rock to waiting. */
/* func_8019BEFC */
MATCH void Actor_RockRest(void) {
    Actor* work;
    u8     count;
    work  = SELF(Actor);
    count = work->timer;
    if (count != 0) {
        work->timer = (count - 1);
    }
    if (g_AreaCameraMoving == 0) {
        work = SELF(Actor);
        if (work->timer == 0) {
            work->header.mode = ACTOR_ROCK_MODE_WAIT;
            Actor_RockReleaseCamera();
        }
    }
    Script_AnimStepLoop();
    Area_SetDrawMode();
}

/* func_8019BF78 */
/* Saves the cell code under the rock and marks the cell 0x10. */
/* func_8019BF78 */
MATCH static void Actor_RockClaimCell(void) {
    SELF(Actor)->param.value = (u8)Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0x10);
}

/* func_8019BFD4 */
/* Sends the camera back to the leader and reverses its height delta. */
/* func_8019BFD4 */
MATCH static void Actor_RockReleaseCamera(void) {
    s32 neg;

    g_AreaCameraSpeed           = 0x40;
    g_AreaCameraMoving          = 1;
    g_AreaCamera.scroll_x.fixed = g_Game.members[0].pos.x.fixed;
    g_AreaCamera.scroll_y.fixed = g_Game.members[0].pos.y.fixed;
    neg                         = -g_AreaCameraHeightDelta;
    g_AreaCameraHeightDelta     = neg;
}

/* func_8019C028 */
/* Returns true when an actor or party member stands at the rock: flags it and ends the rock. */
/* func_8019C028 */
MATCH static bool Actor_RockHit(void) {
    s8 slot;
    s8 other;

    slot = Actor_FindInRange(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
    if (slot != -1) {
        g_Actors[slot].interaction_flags |= ACTOR_INTERACTION_PENDING;
    } else {
        other = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
        if (other == slot) {
            goto fail;
        }
        if (other != 0) {
            g_Game.members[other].header.step = 1;
        }
    }
    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
    Script_AnimStepLoop();
    Area_SetDrawMode();
    return 1;
fail:
    return 0;
}

/* func_8019C124 */
/* Sets the cell edge the rock rolls on to along its velocity and enters the settle mode. */
/* func_8019C124 */
MATCH static void Actor_RockSetTarget(s32 step_byte) {
    Actor* work;
    s32    vel;

    work = SELF(Actor);
    if (COORD_FRAC(work->pos.x) != 0) {
        vel = work->vel.x;
        if (vel > 0) {
            if ((step_byte & BYTE_MASK) == 0) {
                work->args[0] = (work->pos.x.fixed + TO_COORD(1)) & 0xFFFF0000;
                goto set_state;
            }
        } else if (vel < 0) {
            /* keep the current tile */
        } else {
            goto set_state;
        }
        work->args[0] = work->pos.x.fixed & 0xFFFF0000;
    } else if (COORD_FRAC(work->pos.y) != 0) {
        vel = work->vel.y;
        if (vel > 0) {
            if ((step_byte & BYTE_MASK) == 0) {
                work->args[0] = (work->pos.y.fixed + TO_COORD(1)) & 0xFFFF0000;
                goto set_state;
            }
        } else if (vel < 0) {
            /* keep the current tile */
        } else {
            goto set_state;
        }
        work->args[0] = work->pos.y.fixed & 0xFFFF0000;
    } else {
        return;
    }
set_state:
    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_SETTLE;
}

/* func_8019C1E4 */
/* Returns whether the cell two steps ahead of the rock blocks it. */
/* func_8019C1E4 */
MATCH static s32 Actor_RockIsBlockedAhead(void) {
    Actor* work;
    s32    x;
    s32    y;

    work = SELF(Actor);
    x    = work->pos.x.fixed + g_FacingStepOffsets[work->direction].x * 2;
    y    = work->pos.y.fixed + g_FacingStepOffsets[work->direction].y * 2;
    return Actor_RockIsPointBlocked(x, y) & BYTE_MASK;
}

/* func_8019C244 */
/* Returns whether the cell at the rock's leading edge blocks it. */
/* func_8019C244 */
MATCH s32 Actor_RockIsBlockedAtEdge(void) {
    Actor* work;
    s32    x;
    s32    y;
    s32    hi;

    work = SELF(Actor);
    x    = work->pos.x.fixed;
    y    = work->pos.y.fixed;
    switch (work->direction) {
        case FACING_UP:
            if ((((u32)y >> 15) & 0x1) == 0) {
                hi = FIX_INT(y);
                y &= HALF_MASK;
                hi -= 1;
                y |= hi << 0x10;
            }
            break;
        case FACING_RIGHT:
            if ((((u32)x >> 15) & 0x1) != 0) {
                hi = FIX_INT(x);
                x &= HALF_MASK;
                hi += 1;
                x |= hi << 0x10;
            }
            break;
        case FACING_DOWN:
            if ((((u32)y >> 15) & 0x1) != 0) {
                hi = FIX_INT(y);
                y &= HALF_MASK;
                hi += 1;
                y |= hi << 0x10;
            }
            break;
        case FACING_LEFT:
            if ((((u32)x >> 15) & 0x1) == 0) {
                hi = FIX_INT(x);
                x &= HALF_MASK;
                hi -= 1;
                x |= hi << 0x10;
            }
            break;
    }
    return Actor_RockIsPointBlocked(x, y) & BYTE_MASK;
}

/* func_8019C344 */
/* Returns whether the point blocks the rock: its own cell, the half cell it enters and any ground above the rock. */
/* func_8019C344 */
MATCH static s32 Actor_RockIsPointBlocked(s32 x, s32 y) {
    /* FAKE: retail homes the x high half in $s4. */
    FAKE_REG(s32, xh, "s4");
    /* FAKE: retail homes the y high half in $s1. */
    FAKE_REG(s32, yh, "s1");
    /* FAKE: retail homes the packed probe position in $s0. */
    FAKE_REG(s32, pos, "s0");
    /* FAKE: retail homes the x probe argument in $a0. */
    FAKE_REG(s32, next_x, "a0");
    /* FAKE: retail homes the y probe argument in $a1. */
    FAKE_REG(s32, next_y, "a1");

    xh = FIX_INT(x);
    yh = FIX_INT(y);
    if (Actor_RockIsCellBlocked(xh, yh) & BYTE_MASK) {
        return 1;
    }
    if (SELF(Actor)->vel.x != 0) {
        if ((x & HALF_MASK) == 0) {
            goto fail;
        }
        pos = TO_COORD(xh) | COORD_HALF;
        Area_HeightGet(pos, y, SELF(Actor)->direction);
        if (g_ScratchPad.cells.bytes[0] != 0) {
            if (COORD_INT(SELF(Actor)->pos.z) < Area_HeightSample(pos, y)) {
                return 1;
            }
        }
        if (SELF(Actor)->vel.x <= 0) {
            goto fail;
        }
        next_x = (s16)(FIX_INT(x) + 1);
        next_y = FIX_INT(y);
    } else {
        if ((y & HALF_MASK) == 0) {
            goto fail;
        }
        pos = TO_COORD(yh) | COORD_HALF;
        Area_HeightGet(x, pos, SELF(Actor)->direction);
        if (g_ScratchPad.cells.bytes[0] != 0) {
            if (COORD_INT(SELF(Actor)->pos.z) < Area_HeightSample(x, pos)) {
                return 1;
            }
        }
        if (SELF(Actor)->vel.y <= 0) {
            goto fail;
        }
        next_x = FIX_INT(x);
        next_y = (s16)(FIX_INT(y) + 1);
    }
    if (Actor_RockIsCellBlocked(next_x, next_y) & BYTE_MASK) {
        return 1;
    }
fail:
    return 0;
}

/* Callers pass words and the function narrows them on entry; stale_a3 arrives as the packed probe word whose high half takes the tile y. */
/* func_8019C4F0 */
/* Returns whether one map cell stops the rock: off the map, a cliff, a drop or a solid cell code. */
/* func_8019C4F0 */
MATCH s32 Actor_RockIsCellBlocked(s32 raw_x, s32 raw_y, s32 stale_a2, s32 stale_a3) {
    s16   x = raw_x;
    s16   y = raw_y;
    Coord org;
    s16   ix;
    s16   iy;
    s16   dist;
    s32   tile;
    s16   counter;

    iy = y;
    ix = x;
    if (AREA_MAP_GRID_ROW(iy)[ix] == 0) {
        return 1;
    }
    stale_a3 &= HALF_MASK;
    stale_a3 |= (u16)y << 16;
    COORD_FRAC(org) = 0;
    COORD_INT(org)  = x;
    dist            = Area_HeightSample(org.fixed, stale_a3 & 0xFFFF0000);
    tile            = Area_CellGetCode(ix, iy);
    counter         = COORD_INT(SELF(Actor)->pos.z);
    if (counter - dist < 257 && (tile & 0xF0) == 0xF0) {
        return 1;
    }
    counter = COORD_INT(SELF(Actor)->pos.z);
    if (counter == dist) {
        if ((tile & BYTE_MASK) == 0x10 || (tile & 0xF0) == 0x20 || (tile & 0xF0) == 0xA0) {
        found:
            return 1;
        }
        return 0;
    }
    if (counter < dist) {
        goto found;
    }
    return 0;
}

/* func_8019C620 */
MATCH void Actor_ProjectileUpdate(void) {
    g_ActorProjectileModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019C664 */
MATCH void Actor_ProjectileStart(void) {
    Actor* work;
    void*  flags;
    Actor* state;

    SELF(Actor)->direction = (u8)g_Game.members[0].facing;
    Actor_CopyLeaderSprite();
    SELF(Actor)->clut_select = 0x7B;
    Script_Select(((u8)SELF(Actor)->direction >> 1) + 0x4A);
    GFX_PaletteLoad(GAME_PALETTE_STAGE + 0xC0, 1);
    work                   = SELF(Actor);
    work->pos.x.fixed      = g_Game.members[0].pos.x.fixed;
    work->pos.y.fixed      = g_Game.members[0].pos.y.fixed;
    COORD_INT(work->pos.z) = (s16)((u16)COORD_INT(g_Game.members[0].pos.z) + 0xC0);
    work->vel.x            = (s32)(g_FacingOffsets[work->direction].x * 0x10);
    work->vel.y            = (s32)(g_FacingOffsets[work->direction].y * 0x10);
    if (g_Game.members[0].chr.character_id == CHAR_ID_NINA_YOUNG) {
        work->counter = 0xA;
    } else {
        work->counter = 0x12;
    }
    flags              = SELF(void);
    *(u8*)(flags)      = (u8)(*(u8*)(flags) | ACTOR_FLAG_SKIP_PALETTE_STAGE);
    state              = SELF(Actor);
    state->header.mode = (u8)(state->header.mode + 1);
}

/* func_8019C794 */
MATCH void Actor_ProjectileFly(void) {
    Actor* work;
    u8     code;
    u8     index;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->counter -= 1;
    work->pos.y.fixed += work->vel.y;
    if (SELF(Actor)->counter == 0 ||
        Seam_MapGridCell(AREA_MAP_GRID, COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y),
                         AREA_MAP_BUNDLE->width, AREA_MAP_BUNDLE->height) == 0) {
        code = 0x4E;
        goto report;
    }
    if (Actor_ProjectileTestHit() != 0) {
        code = 0x4F;
    report:
        Script_Select(code);
        SELF(Actor)->header.mode += 1;
    } else if ((SELF(Actor)->counter & 0x1) == 0) {
        index = Actor_FindFreeSpawned();
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[index].type         = 0x1B;
            g_SpawnedActors[index].header.mode  = 3;
        }
    }
    Script_AnimStepLoop();
    Area_SetDrawMode();
}

/* func_8019C910 */
MATCH void Actor_ProjectileEnd(void) {
    if (Script_AnimStepOnce() != 0u) {
        Actor_Clear();
        return;
    }
    Area_AddGridActor();
}

/* func_8019C954 */
MATCH void Actor_ProjectileTrailStart(void) {
    Actor* record;
    s32    index;
    s16    counter;

    index = g_Game.members[0].param.vars;
    SELF(Actor)->header.flags |= ACTOR_FLAG_SKIP_PALETTE_STAGE;
    SELF(Actor)->active_flags   = 1;
    record                      = (Actor*)&g_SpawnedActors[index];
    SELF(Actor)->script_section = record->script_section;
    SELF(Actor)->clut_select    = 0x7B;
    SELF(Actor)->palette_8bit   = PALETTE_TYPE_CELLS_2;
    SELF(Actor)->sheet_page     = 0x1D;
    SELF(Actor)->sheet_row      = 0;
    SELF(Actor)->sprite_section = record->sprite_section;
    SELF(Actor)->rotation       = 1;
    SELF(Actor)->draw_layer     = record->draw_layer;
    SELF(Actor)->scale_flag     = 0;
    {
        Actor* work;
        Actor* next;

        work                   = SELF(Actor);
        work->pos.x.fixed      = record->pos.x.fixed;
        work->pos.y.fixed      = record->pos.y.fixed;
        counter                = COORD_INT(record->pos.z);
        work->tint.rgb.r       = 0;
        next                   = SELF(Actor);
        COORD_INT(work->pos.z) = counter;
        next->tint.rgb.g       = 0;
    }
    SELF(Actor)->tint.rgb.b     = 0;
    SELF(Actor)->tint.rgb.flags = 0;
    Script_Select(0x4E);
    SELF(Actor)->header.mode = 2;
}

/* func_8019CAB4 */
MATCH static u8 Actor_ProjectileTestHit(void) {
    Actor* work;
    s8     id;
    u8     walkable;

    work = SELF(Actor);
    id   = Actor_FindInRange(work->pos.x.fixed, work->pos.y.fixed, 0);
    if (id != -1) {
        g_Actors[id].interaction_flags |= ACTOR_INTERACTION_PENDING;
        return 1;
    }
    if (COORD_INT(g_Game.members[0].pos.z) + 64 <
        Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed)) {
        walkable = 1;
    } else {
        work     = SELF(Actor);
        walkable = (Area_CellGetCode(COORD_INT(work->pos.x), COORD_INT(work->pos.y)) & BYTE_MASK) == 0x11;
    }
    return walkable;
}
