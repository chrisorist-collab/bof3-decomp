/* The member join and removal. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* func_801C187C */
MATCH s32 Party_MemberJoin(s32 char_id) {
    s32 id;

    Char_ClearBattleAbilityCursors();
    id = char_id & BYTE_MASK;
    /* FAKE: retail reads g_CharSlot as u8[]. */
    g_SaveData.characters[((u8*)g_CharSlot)[id]].party_flags |= PARTY_FLAG_JOINED;
    if (g_PartySize < PARTY_SLOT_COUNT) {
        g_SaveData.party.order[PARTY_ORDER_FIELD][g_PartySize]  = char_id;
        g_SaveData.party.order[PARTY_ORDER_BATTLE][g_PartySize] = char_id;
        g_Game.members[g_PartySize].header.flags                = PARTY_MEMBER_FLAG_OCCUPIED;
        Party_BattlersClearState(g_PartySize);
        SELF_SET(&g_Game.members[g_PartySize]);
        SELF(Actor)->active_flags = 1;
        Party_MemberLoadSprite(id, g_Game.party_size);
        /* FAKE: retail reads g_CharSlot as u8[]. */
        g_Game.members[g_Game.party_size].chr             = g_SaveData.characters[((u8*)g_CharSlot)[id]];
        SELF(Actor)->vars[2]                              = g_PartySize;
        SELF(Actor)->script_record                        = GAME_NONE;
        /* FAKE: retail reads g_CharSlot as u8[]. */
        g_Game.members[g_Game.party_size].character_index = ((u8*)g_CharSlot)[char_id & BYTE_MASK];
        /* FAKE: retail keeps the incremented party count in v0. */
        do {
            g_PartySize += 1;
        } while (0);
        return 0;
    }
    g_GameRequest = GAME_REQUEST_SHOP;
    return 1;
}

/* func_801C1ABC */
/* Takes a character out of both party orders, closes the gap in the member records and drops the formation it no longer fits. */
/* func_801C1ABC */
MATCH void Party_MemberRemove(s32 character_id) {
    s32 slot;

    Char_ClearBattleAbilityCursors();
    Psx_PartyRemoveGuardOrContinue(g_PartySize, PARTY_SLOT_COUNT, g_SaveData.party.order[PARTY_ORDER_FIELD],
                                   character_id & BYTE_MASK);
    slot = 0;
    while (slot < g_PartySize && g_SaveData.party.order[PARTY_ORDER_BATTLE][slot] != (u8)character_id) {
        slot++;
    }
    PORT(if (slot >= g_PartySize || slot >= PARTY_SLOT_COUNT) return;)
    g_SaveData.party.order[PARTY_ORDER_BATTLE][slot] = GAME_NONE;
    for (; slot < g_PartySize - 1; slot++) {
        if (g_SaveData.party.order[PARTY_ORDER_BATTLE][slot] == GAME_NONE) {
            g_SaveData.party.order[PARTY_ORDER_BATTLE][slot]     = g_SaveData.party.order[PARTY_ORDER_BATTLE][slot + 1];
            g_SaveData.party.order[PARTY_ORDER_BATTLE][slot + 1] = GAME_NONE;
        }
    }
    slot = 0;
    while (slot < g_PartySize && g_SaveData.party.order[PARTY_ORDER_FIELD][slot] != (u8)character_id) {
        slot++;
    }
    PORT(if (slot >= g_PartySize || slot >= PARTY_SLOT_COUNT) return;)
    g_SaveData.party.order[PARTY_ORDER_FIELD][slot] = GAME_NONE;
    for (slot = 0; slot < g_PartySize - 1; slot++) {
        if (g_SaveData.party.order[PARTY_ORDER_FIELD][slot] == GAME_NONE) {
            SELF_SET(&g_Game.members[slot]);
            g_SaveData.party.order[PARTY_ORDER_FIELD][slot]     = g_SaveData.party.order[PARTY_ORDER_FIELD][slot + 1];
            g_SaveData.party.order[PARTY_ORDER_FIELD][slot + 1] = GAME_NONE;
            g_Game.members[slot]                                = g_Game.members[slot + 1];
            SELF(Actor)->vars[2]                                = slot;
            SELF(Actor)->sheet_row                              = slot * 0x50;
            SELF(Actor)->clut_select                            = slot + 0x78;
            SELF(Actor)->script_record                          = GAME_NONE;
            g_Game.members[slot].character_index                = g_CharSlot[g_Game.members[slot].chr.character_id];
        }
    }
    g_Game.members[g_PartySize - 1].header.flags = 0;
    Party_BattlersClearState((g_PartySize - 1) & BYTE_MASK);
    if (g_PartySize == 3) {
        u8* formation = &g_SaveData.party.formation;

        if (*formation >= 3) {
            *formation = 0;
            goto done;
        }
    }
    if (g_PartySize == 2) {
        g_SaveData.party.formation = 0;
    }
done:
    g_PartySize = g_PartySize - 1;
}
