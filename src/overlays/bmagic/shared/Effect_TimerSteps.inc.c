/* Counts the timer up and advances the step at 30. */
/* func_801EFBA4 (magic056), func_801F0410 (magic103) */
MATCH void Effect_HoldShadowStep(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 30) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* Raises the effect timer (work byte 0x09) by one up to 0x2E, counts the effect counter (0x0A) down, and finishes the effect at zero like Effect_CountDownTimer. */
/* Effect_CountDownTimerCapped (magic056, magic103) */
/* func_801EFBF4 (magic056), func_801F0460 (magic103) */
MATCH void Effect_CountDownTimerCapped(void) {
    PartyMember* first;
    PartyMember* work;
    PartyMember* active;
    u8           timer;
    u8           count;

    first = SELF(PartyMember);
    timer = first->arg.count;
    if (timer != 46) {
        first->arg.count = timer + 1;
    }
    work        = SELF(PartyMember);
    count       = work->timer - 1;
    work->timer = count;
    if (count == 0) {
        active = g_BattleEffectBattler;
        active->param.timer--;
        Effect_Reset();
    }
}
