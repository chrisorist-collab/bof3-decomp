#include "engine/game/00/game_00.h"
#include "hooks/online.h"

/* func_801C7498 */
MATCH bool Area_IsWithinReach(s32 from_x, s32 from_y, s32 to_x, s32 to_y, u8 reach, u8 other_reach) {
    s32 combined_limit;
    s32 extent;
    s32 delta_x;
    s32 other_extent;
    s32 combined_limit_y;
    s32 delta_y;

    extent         = (reach + 1) << 0xF;
    other_extent   = (other_reach + 1) << 0xF;
    delta_x        = from_x - to_x;
    combined_limit = extent + other_extent;
    if (delta_x > 0) {
        if (delta_x < combined_limit) {
            goto check_y;
        }
        goto outside_reach;
    }
    if ((to_x - from_x) >= combined_limit) {
        goto outside_reach;
    }
check_y:
    delta_y          = from_y - to_y;
    combined_limit_y = extent + other_extent;
    if (delta_y > 0) {
        if (delta_y < combined_limit_y) {
            goto within_reach;
        }
        goto outside_reach;
    }
    if ((to_y - from_y) >= combined_limit_y) {
        goto outside_reach;
    }
within_reach:
    return 0;
outside_reach:
    return 1;
}

/* func_801C7518 */
MATCH s32 Area_CheckReach(s32 pos_x, s32 pos_y, s32 reach) {
    s32 off;
    s32 xa;
    s32 ya;
    u8  tile;
    u8  index;
    u16 px;
    u16 py;
    u16 fracy;

    PORT(if (HOOK_ONLINE_CUSTOM_REACH(pos_x,pos_y,reach)) return 0;)
    xa    = pos_x + 0x8000;
    off   = ((reach & BYTE_MASK) + 1) << 0xF;
    off   = -off;
    xa    = off + xa;
    ya    = pos_y + 0x8000;
    ya    = off + ya;
    px    = xa;
    py    = ya;
    xa    = xa >> 0x10;
    ya    = ya >> 0x10;
    tile  = Area_GetWidth(xa, ya) & BYTE_MASK;
    index = ((reach << 2) | 0x1) & BYTE_MASK;
    if (tile < index) {
        return 0;
    }
    if (tile < index + 4) {
        if (px & HALF_MASK) {
            goto px_case;
        }
        if (py & HALF_MASK) {
            goto py_case;
        }
        if (tile != index) {
            return 0;
        }
    }
accept:
    FAKE_BARRIER(); /* FAKE: keep the shared return-1 block distinct from px_case's. */
    return 1;
px_case:
    if (py & HALF_MASK) {
        return 0;
    }
    if (tile == index + 1) {
        goto accept;
    }
    if (tile != index + 3) {
        return 0;
    }
    FAKE_BARRIER(); /* FAKE: stop jump.c folding the px_case return into a setcc. */
    return 1;
py_case:
    if (tile == index + 2) {
        goto accept;
    }
    if (tile == index + 3) {
        goto accept;
    }
    return 0;
}

/* func_801C7608 */
MATCH bool Area_CanStepBetween(s16 x0, s16 y0, s16 x1, s16 y1) {
    s16 temp;
    s16 dx;
    s16 dy;
    s32 prod;
    s32 blocked;
    u32 probe_a;
    u32 probe_b;
    u32 class_a;
    u32 cls;

    PORT(if (HOOK_ONLINE_CUSTOM_STEP(x0,y0,x1,y1)) return 0;)
    if (x0 == x1 && y0 == y1) {
        return 1;
    }
    if (x0 > x1 || (x0 == x1 && y0 > y1)) {
        temp = x0;
        x0   = x1;
        x1   = temp;
        temp = y0;
        y0   = y1;
        /* FAKE: the block steers regalloc */
        do {
            y1 = temp;
        } while (0);
    }
    if (x0 != x1) {
        if (y0 == y1) {
            cls = Area_GetWidth(x0, y0) & BYTE_MASK;
            if (cls >= 2 && cls != 3) {
                return 1;
            }
            return 0;
        }
    }
    if (x0 == x1) {
        if (y0 != y1) {
            return (Area_GetWidth(x0, y0) & BYTE_MASK) >= 3;
        }
    }
    dx   = x1 - x0;
    dy   = y1 - y0;
    prod = dx * dy;
    if (prod > 0) {
        blocked = (Area_GetWidth(x0, y0) & BYTE_MASK) < 5;
    } else {
        probe_a = Area_GetWidth(x0, y0);
        probe_b = Area_GetWidth(x0, y1) & BYTE_MASK;
        if (probe_b >= 4) {
            goto pass;
        }
        class_a = probe_a & BYTE_MASK;
        if (class_a < 2) {
            return 0;
        }
        if (class_a == 3) {
            return 0;
        }
        blocked = (Area_GetWidth(x0, y1) & BYTE_MASK) < 3;
    }
    if (!blocked) {
    pass:
        return 1;
    }
    return 0;
}

/* func_801C7824 */
MATCH s32 Area_CanWalkBetween(s16 from_x, s16 from_y, s16 to_x, s16 to_y) {
    s16 step_x;
    s16 step_y;
    s16 dx;
    s16 dy;
    u16 x;
    u16 y;
    s8  total;
    u8  moved;
    u8  tries;

    for (tries = 0; tries < 2; tries++) {
        dx     = to_x - from_x;
        step_x = Area_SignOfDelta(dx);
        dy     = to_y - from_y;
        step_y = Area_SignOfDelta(dy);
        x      = from_x;
        y      = from_y;
        total  = Area_AbsDelta(dx) + Area_AbsDelta(dy);
        while (total >= 0) {
            moved = 0;
            if ((s16)x != to_x) {
                if (Area_CanStepBetween(x, y, x + step_x, y) & BYTE_MASK) {
                    x += step_x;
                    total--;
                    moved = 1;
                }
            }
            if ((s16)x == to_x && (s16)y == to_y) {
                return 1;
            }
            if ((s16)y != to_y) {
                if (Area_CanStepBetween(x, y, x, y + step_y) & BYTE_MASK) {
                    y += step_y;
                    total--;
                    moved = 1;
                }
            }
            if ((s16)x == to_x && (s16)y == to_y) {
                return 1;
            }
            if (!moved) {
                break;
            }
        }
        from_x ^= to_x;
        to_x ^= from_x;
        from_x ^= to_x;
        from_y ^= to_y;
        to_y ^= from_y;
        from_y ^= to_y;
    }
    return 0;
}
