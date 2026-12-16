/* Copies the character id of every party member into D_80144908 and a local list. */
/* func_801FE234 (scena09), func_801FE6F4 (scena10) */
MATCH void Scene_StashPartyExceptRyuAdult(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;

    for (slot = 0; slot < g_PartySize; slot++) {
        ids[slot] = g_StashedPartyIds[slot] = g_Game.members[slot].chr.character_id;
    }
    for (slot = 0; slot < 3; slot++) {
        if (ids[slot] != CHAR_ID_RYU_ADULT) {
            Party_MemberRemove(ids[slot]);
        }
    }
    Party_LoadPalettes();
}
