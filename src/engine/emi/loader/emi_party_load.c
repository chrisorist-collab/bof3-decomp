/* The party archive, code and family loads. */
#include "engine/slus/slus.h"

static u8 EMI_PartyFindArchive(u8 member_a, u8 member_b, u8 member_c);

/* func_80166E88 */
MATCH void EMI_PartyLoadArchives(u8 member_a, u8 member_b, u8 member_c, u8 family) {
    if (family == 0) {
        EMI_PartyLoadCode(member_a, member_b, member_c);
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1u);
        }
    }
    EMI_PartyLoad(member_a, member_b, member_c, family);
    while (EMI_IsReady() == 0) {
        SYS_ThreadWait(1u);
    }
}

/* Loads the PLPxxx character program for the three members when its archive index differs from the one in the low seven bits of g_EmiLoadedCharacterIndex. */
/* func_80166F3C */
MATCH void EMI_PartyLoadCode(u8 member_a, u8 member_b, u8 member_c) {
    u8 slot;

    slot = EMI_PartyFindArchive(member_a, member_b, member_c);
    if ((g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) != slot) {
        EMI_ArchiveLoadFamily(slot, EMI_FAMILY_PLP);
    }
}

/* Loads the party's character data for the three members. */
/* func_80166F84 */
MATCH void EMI_PartyLoad(u8 member_a, u8 member_b, u8 member_c, u8 family) {
    u8  slot;
    s32 hint;

    slot = EMI_PartyFindArchive(member_a, member_b, member_c);
    hint = g_SaveData.emi_loaded_character_index;
    if (family != 0u) {
        if (hint != slot) {
            goto rearm;
        }
        return;
    }
    if (hint == (slot | 0x80u)) {
        return;
    }
rearm:
    EMI_ArchiveLoadFamily(slot, family);
}

/* func_80166FF8 */
MATCH static u8 EMI_PartyFindArchive(u8 member_a, u8 member_b, u8 member_c) {
    s32       i;
    s32       j;
    s32       count;
    s32       first;
    s32       last;
    s32       slot;
    s32       found;
    u8        member;
    u8        result;
    u8*       party;
    u8*       loaded;
    u8*       swap;
    u8*       current;
    const u8* archive;

    loaded                      = &g_SaveData.emi_loaded_character_index;
    party                       = g_ScratchPad.cells.bytes;
    *party                      = member_a;
    g_ScratchPad.cells.bytes[1] = member_b;
    g_ScratchPad.cells.bytes[2] = member_c;
    if (*loaded != GAME_NONE) {
        for (i = 0; i < 3; i++, party++) {
            member = *party;
            if (member != GAME_NONE) {
                current = &g_SaveData.emi_loaded_character_index;
                archive = g_PartyArchiveMembers[*current & EMI_LOADED_INDEX_MASK];
                for (j = 0; j < 3; j++, archive++) {
                    if (member == *archive) {
                        break;
                    }
                }
                if (j >= 3) {
                    break;
                }
            }
        }
        if (i >= 3) {
            return g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK;
        }
    }
    i     = 0;
    count = 0;
    do {
        if (g_ScratchPad.cells.bytes[i] != GAME_NONE) {
            count++;
        }
        i++;
    } while (i < 3);
    swap = &g_ScratchPad.cells.bytes[4];
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (g_ScratchPad.cells.bytes[j] < g_ScratchPad.cells.bytes[i]) {
                *swap                       = g_ScratchPad.cells.bytes[i];
                g_ScratchPad.cells.bytes[i] = g_ScratchPad.cells.bytes[j];
                g_ScratchPad.cells.bytes[j] = *swap;
            }
        }
    }
    first = 0;
    last  = 19;
    slot  = 0;
    found = GAME_NONE;
    i     = 0;
    do {
        for (j = (u8)first; j < (u8)last; j++) {
            if (g_ScratchPad.cells.bytes[slot] == g_PartyArchiveMembers[j][i]) {
                if (slot == (u8)count - 1) {
                    found = j;
                    break;
                }
                first = j;
                for (; j < 19; j++) {
                    if (g_ScratchPad.cells.bytes[slot] != g_PartyArchiveMembers[j][i]) {
                        break;
                    }
                }
                last = j;
                slot++;
            }
        }
        result = found;
        i++;
        if (result != GAME_NONE) {
            goto done;
        }
    } while (i < 3);
    SYS_ShowFileNotFound();
done:
    return result;
}

/* Maps a BOF3 content family plus index into the slot id used by the EXE loader path. */
/* func_8016728C */
MATCH void EMI_ArchiveLoadFamily(u8 index, u8 family) {
    /* FAKE: retail holds the switch index in a0. */
    FAKE_REG(u8, archive_index, "a0");
    u8* hint;
    u32 emi_id;

    archive_index = index;
    if (family != 3u) {
        hint = &g_SaveData.emi_loaded_character_index;
        if (family == 0u) {
            *hint = index | EMI_LOADED_PL;
        } else {
            *hint = archive_index;
        }
    }

    switch (family) {
        case EMI_FAMILY_PL:
            emi_id = archive_index + EMI_SLOT_PL;
            break;
        case EMI_FAMILY_BPLD:
            emi_id = archive_index + EMI_SLOT_BPLD;
            break;
        case EMI_FAMILY_BPLU:
            emi_id = archive_index + EMI_SLOT_BPLU;
            break;
        case EMI_FAMILY_PLP:
            emi_id = archive_index + EMI_SLOT_PLP;
            break;
        default:
            return;
    }

    EMI_ArchiveLoad(emi_id);
}
