/* magic062: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic062_03.h"

#include "overlays/bmagic/shared/Effect_DispatchMode.inc.c"

/* func_801EEC94 */
MATCH void BMagic_CelerityStart(void) {
    PartyMember* actor;
    u16*         dest;
    u16*         src;
    PartyMember* owner;
    PartyMember* spawner;
    u8           i;
    u8           slot;

    actor                     = g_Battle.selected_actor;
    SELF(PartyMember)->facing = actor->facing;
    COORD3_COPY(SELF(PartyMember)->pos, actor->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 16;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 74);
    owner                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 0;
    g_BattleEffects[slot].target.party = owner;
    COORD3_COPY(g_BattleEffects[slot].pos, SELF(PartyMember)->pos);
    SELF(PartyMember)->param.timer += 1;
    for (i = 0; i < 4; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 74);
        spawner                            = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].param.timer  = i * 8;
        g_BattleEffects[slot].pick.vars    = i;
        g_BattleEffects[slot].arg.count    = i * 8 + 1;
        g_BattleEffects[slot].target.party = spawner;
        g_BattleEffects[slot].timer        = SELF(PartyMember)->arg.count;
        SELF(PartyMember)->param.timer += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

#include "overlays/bmagic/shared/Effect_ReplacePaletteFade.inc.c"
