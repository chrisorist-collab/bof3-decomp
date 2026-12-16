/* When the effect ticker runs down. */
/* func_801EF6AC (magic008), func_801EF150 (magic015), func_801EF594 (magic015) */
#define EFFECT_RESTORE_PALETTE_AND_RELEASE_ACTIVE()                             \
    if (SELF(PartyMember)->param.timer == 0) {                                  \
        Battle_CopyPalette();                                                   \
        Battle_SelectActiveBattlerScript(4, 0);                                 \
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY; \
        SELF(PartyMember)->header.mode += 1;                                    \
    }
