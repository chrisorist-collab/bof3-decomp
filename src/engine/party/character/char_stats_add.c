/* The stat adds of a character: capped stat, willpower, stat, points, resistance and percent. */
#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* Adds delta to *value unless already 999, clamps at 999. */
/* func_8016546C */
MATCH s32 Char_AddCappedStat(u16* value, s32 delta) {
    u16 current;
    u16 next;

    current = *value;
    if ((current & HALF_MASK) == HOOK_VALUE(HOOK_LIMIT_STAT, 0x3E7)) {
        return 0;
    }
    next   = (current + delta);
    *value = next;
    if ((next & HALF_MASK) >= HOOK_VALUE(HOOK_LIMIT_STAT, 0x3E7U) + 1) {
        *value = HOOK_VALUE(HOOK_LIMIT_STAT, 0x3E7);
    }
    return 1;
}

/* Adds delta to *value unless already 99, clamps at 99. delta is unsigned: a decrement is not representable in this path, so a negative delta would wrap to a large byte and clamp to 99. */
/* func_801654B0 */
MATCH s32 Char_AddWillpower(u8* value, u16 delta) {
    u8 current;
    u8 next;

    current = *value;
    if ((current & BYTE_MASK) == PERCENT_FULL - 1) {
        return 0;
    }
    next   = (current + delta);
    *value = next;
    if ((next & BYTE_MASK) >= (PERCENT_FULL + 0U)) {
        *value = PERCENT_FULL - 1;
    }
    return 1;
}

/* Moves the 16-bit record value toward its 999/0 bounds by delta, clamping at the crossed bound and returning the remaining distance. */
/* func_801654F4 */
MATCH s16 Char_AddStat(u16* value, s32 change) {
    u16 current;
    u16 next;
    s16 delta = change;

    current = *value;
    if (delta > 0) {
        if (current != HOOK_VALUE(HOOK_LIMIT_STAT, 0x3E7)) {
            next   = (current + delta);
            *value = next;
            if (next >= HOOK_VALUE(HOOK_LIMIT_STAT, 0x3E7U) + 1) {
                *value = HOOK_VALUE(HOOK_LIMIT_STAT, 0x3E7);
                return HOOK_VALUE(HOOK_LIMIT_STAT, 0x3E7) - current;
            }
        }
        return 0;
    }
    if (delta < 0) {
        if (current != 0) {
            next   = (current + delta);
            *value = next;
            if ((s16)next >= 0) {
                return 0;
            }
            *value = 0;
            return -current;
        }
    }
    return 0;
}

/* Steps *value toward limit by delta, clamping upward at limit and downward at zero. */
/* func_80165570 */
MATCH s16 Char_AddPoints(u16* value, u16 limit, s16 delta) {
    u16 current;
    u16 next;

    current = *value;
    if (delta > 0) {
        if (current == limit)
            return 0;
        next   = (current + delta);
        *value = next;
        if (limit < next) {
            *value = limit;
            return (limit - current);
        }
        return delta;
    }
    if (delta < 0) {
        if (current == 0)
            return 0;
        next   = (current + delta);
        *value = next;
        if ((s16)next < 0) {
            *value = 0;
            return (0 - current);
        }
        return delta;
    }
    return 0;
}

/* Modifies a bounded byte counter by a signed delta: positive delta: increment counter, cap at 6 negative delta: decrement counter, floor at 0 zero delta:     set counter to 7 (special max) Returns 1 if the counter value changed, 0 otherwise. */
/* func_801655F4 */
MATCH s32 Char_AddResistance(u8* counter, s32 delta) {
    s32 signed_delta;

    signed_delta = (s8)delta;

    if (signed_delta > 0) {
        if (*counter >= 6) {
            return 0;
        }
        *counter = (*counter + delta);
        if (*counter >= 7) {
            *counter = 6;
        }
        return 1;
    }

    if (signed_delta < 0) {
        if (*counter >= 6) {
            return 0;
        }
        *counter = (*counter + delta);
        if ((s8)*counter < 0) {
            *counter = 0;
        }
        return 1;
    }

    if (*counter >= 7) {
        return 0;
    }
    *counter = 7;
    return 1;
}

/* Moves the 8-bit record value toward its 100/0 bounds by delta, clamping at the crossed bound; a value already at 100 stays put. */
/* func_80165694 */
MATCH u32 Char_AddPercent(u8* value, u8 delta) {
    u8 current;

    current = *value;
    if ((current & BYTE_MASK) == PERCENT_FULL) {
        return 0;
    }
    current = (current + delta);
    *value  = current;
    if ((s8)current < 0) {
        *value = 0;
    }
    if (*value < (PERCENT_FULL + 1U)) {
        return 1;
    }
    *value = PERCENT_FULL;
    return 1;
}
