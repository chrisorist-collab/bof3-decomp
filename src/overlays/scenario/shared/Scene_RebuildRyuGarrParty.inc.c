/* Rebuilds the three-member party around the fixed members Ryu (adult) and Garr. */
/* func_801FDF54 (scena09), func_801FE4F0 (scena10) */
MATCH void Scene_RebuildRyuGarrParty(void) {
    s32 slot;
    u8  character;
    u8  id;

    slot      = 0;
    character = CHAR_ID_NINA_ADULT;
    for (; (u32)(slot & BYTE_MASK) < 3U; slot++) {
        id = g_StashedPartyIds[slot & BYTE_MASK];
        if (id != CHAR_ID_RYU_ADULT && id != CHAR_ID_GARR) {
            character = id;
        }
        g_StashedPartyIds[slot & BYTE_MASK] = 0;
    }
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_GARR, character & BYTE_MASK, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_GARR);
    Party_MemberJoin(character & BYTE_MASK);
    Party_LoadPalettes();
}
