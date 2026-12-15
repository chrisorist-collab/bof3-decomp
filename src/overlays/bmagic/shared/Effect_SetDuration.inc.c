/* Reloads the effect timer (work byte 0x09) with the value EFFECT_TIMER_RELOAD returns and advances the effect step (work byte 0x02). */
/* Effect_SetDuration (magic009 through EFFECT_TIMER_RELOAD, magic004, magic008, magic021, magic065, magic154, magic161), Effect_ReloadTimerAndStep2 (magic008). */
/* The function whose return value reloads the timer; an image header sets it, the default is func_800AFF98 (magic009 uses Battle_SelectAltStepRule, the second table). */
#ifndef EFFECT_TIMER_RELOAD
#  define EFFECT_TIMER_RELOAD Battle_SelectStepRule
#endif
/* The statements of Effect_SetDuration; each member has no locals. */
#define BMAGIC_RELOAD_TIMER_AND_STEP()                                  \
    SELF(PartyMember)->arg.count   = EFFECT_TIMER_RELOAD();             \
    SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1

/* func_801EF024 (magic161), func_801EF0BC (magic021), func_801EF2E0 (magic065), func_801EF544 (magic154), func_801EF740 (magic009), func_801EF9A0 (magic004), func_801F133C (magic008) */
MATCH void Effect_SetDuration(void) {
    BMAGIC_RELOAD_TIMER_AND_STEP();
}
