/* Counts the effect timer (work byte 0x09) down; at zero it ticks the effect ticker (work byte 0x0B) of the g_BattleEffectBattler and runs the effect step. */
/* Effect_TickOnTimerZero (magic172 and magic173 through EFFECT_TIMER_TICK, magic006, magic041, magic060, magic062, magic067, magic076, magic082, magic088, magic110, magic111, magic126, magic131, magic137, magic167, magic222, magic223). */
/* The effect timer's drop per tick in the member the header defines; an image header sets it, the default is 1. */
#ifndef EFFECT_TIMER_TICK
#  define EFFECT_TIMER_TICK 1
#endif
/* The statements of Effect_TickOnTimerZero; each member declares work and passes the amount the effect timer drops per tick. */
#define BMAGIC_TICK_ON_TIMER_ZERO(step)                          \
    work            = SELF(PartyMember);                         \
    work->arg.count = work->arg.count - (step);                  \
    if (work->arg.count == 0) {                                  \
        work              = (PartyMember*)g_BattleEffectBattler; \
        work->param.timer = work->param.timer - 1;               \
        Effect_Reset();                                          \
    }

/* func_801EF0BC (magic126), func_801EF18C (magic223), func_801EF2D4 (magic111), func_801EF41C (magic006), func_801EF454 (magic167), func_801EF4BC (magic172), func_801EF564 (magic041), func_801EF61C (magic062), func_801EF630 (magic088), func_801EF63C (magic076), func_801EF6C4 (magic082), func_801EF770 (magic222), func_801EF93C (magic110), func_801EFD9C (magic137), func_801F0068 (magic067), func_801F00D0 (magic060), func_801F02B0 (magic131), func_801F0700 (magic173) */
MATCH void Effect_TickOnTimerZero(void) {
    PartyMember* work;

    BMAGIC_TICK_ON_TIMER_ZERO(EFFECT_TIMER_TICK);
}
