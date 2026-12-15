/* Counts the effect down; at zero it places the effect on a ring of 22 units around its battler, at the angle in the work byte 0x0B, and launches it upward (rise 0x40, gravity -4, a 12-frame timer). */
/* Effect_LaunchFromRing (magic062, magic082, magic083) */
/* func_801EFC4C (magic062), func_801EFDC0 (magic082), func_801EFEDC (magic083) */
MATCH void Effect_LaunchFromRing(void) {
    s16*         angle_cell;
    PartyMember* member;
    PartyMember* battler;
    u8           angle;
    s32          dy;

    if (--SELF(PartyMember)->arg.count == 0) {
        angle_cell                     = &g_ScratchPad.cells.halves[2];
        angle                          = SELF(PartyMember)->param.timer & 0x1F;
        *angle_cell                    = angle << 7;
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + ((rsin(angle << 7) * 0xB0) >> 3);
        dy                             = (rcos(*angle_cell) * 0xB0) >> 3;
        battler                        = g_BattleEffectBattler;
        member                         = SELF(PartyMember);
        member->pos.y.fixed            = battler->pos.y.fixed + dy;
        member->pos.z.fixed            = battler->pos.z.fixed;
        member->vars[2]                = 0x40;
        member->vars[5]                = -4;
        member->arg.count              = 0;
        SELF(PartyMember)->timer       = 12;
        SELF(PartyMember)->vars[0]     = 1;
        SELF(PartyMember)->vars[1]     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}
