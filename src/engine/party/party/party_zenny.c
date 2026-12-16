/* The zenny spend and add. */
#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* Subtracts amount from the g_SaveData.zenny counter when it is large enough, reporting success. unused is unused; every caller passes 0. */
/* func_8016663C */
MATCH bool Party_SpendZenny(u32 amount, s32 unused) {
    u32  held;
    s32  remaining;
    u32* zenny;

    zenny = &g_SaveData.zenny;

    held = zenny[0];
    if (held >= amount) {
        remaining = held - amount;
        zenny[0]  = remaining;
        return 1;
    }
    return 0;
}

/* Adds amount to the g_SaveData.zenny accumulator (and to D_80145030 when skip_earned is zero), clamping the accumulator at 0x98967F. */
/* func_8016666C */
MATCH s32 Party_AddZenny(s32 amount, s32 skip_earned) {
    u32  sum;
    u32* zenny;

    zenny = &g_SaveData.zenny;

    sum      = zenny[0] + amount;
    zenny[0] = sum;
    if ((skip_earned & BYTE_MASK) == 0) {
        g_TotalZennyEarned = g_TotalZennyEarned + amount;
    }
    if (HOOK_VALUE(HOOK_LIMIT_ZENNY, 0x98967FU) < sum) {
        zenny[0] = HOOK_VALUE(HOOK_LIMIT_ZENNY, 0x98967F);
        return 0;
    }
    return 1;
}
