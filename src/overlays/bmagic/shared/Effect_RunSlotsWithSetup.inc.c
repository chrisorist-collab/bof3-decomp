/* Runs the effect step the task mode selects (the setup step, then the image's start handler). */
/* func_801EEC04 (magic083), func_801EEC04 (magic087), func_801EEC04 (magic093), func_801EEC04 (magic158),
   func_801EEC04 (magic213) */
/* func_801EEC04 */
MATCH void Effect_RunSlotsWithSetup(void) {
    Callback     handlers[BMAGIC_TASK_PAIR_COUNT] = {BMAGIC_EFFECT_SETUP_HANDLER, BMAGIC_EFFECT_START_HANDLER};
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.mode);

    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        if (BMAGIC_EFFECT_SLOTS[i].header.flags & BMAGIC_EFFECT_IN_USE) {
            saved_task    = SELF(PartyMember);
            saved_battler = g_BattleEffectBattler;
            SELF_SET((PartyMember*)&BMAGIC_EFFECT_SLOTS[i]);
            g_BattleEffectBattler = BMAGIC_EFFECT_SLOTS[i].target.party;
            BMAGIC_EFFECT_SLOT_STEP();
            g_BattleEffectBattler = saved_battler;
            SELF_SET(saved_task);
        }
    }
}
