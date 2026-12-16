#include "engine/slus/slus.h"

/* Copies one record, patches 6 bytes, recalculates it, then flags 4 field comparisons. */
/* func_80164EF8 */
MATCH void Char_PreviewEquipStats(s32 index, u8* patch, u8* flags, u16* values) {
    Character  copy;
    u16*       org[EQUIP_PREVIEW_STAT_COUNT];
    u16*       loc[EQUIP_PREVIEW_STAT_COUNT];
    Character* record;
    u8         i;

    record                    = &g_SaveData.characters[index & BYTE_MASK];
    org[0]                    = &record->stats.power;
    org[1]                    = &record->stats.defense;
    org[2]                    = &record->stats.intelligence;
    org[3]                    = &record->stats.agility;
    loc[0]                    = &copy.stats.power;
    loc[1]                    = &copy.stats.defense;
    loc[2]                    = &copy.stats.intelligence;
    loc[3]                    = &copy.stats.agility;
    copy                      = *record;
    copy.equip.weapon         = patch[0];
    copy.equip.shield         = patch[1];
    copy.equip.helmet         = patch[2];
    copy.equip.armor          = patch[3];
    copy.equip.accessories[0] = patch[4];
    copy.equip.accessories[1] = patch[5];
    Char_RebuildStats(&copy);
    for (i = 0; i < 4; i++) {
        flags[i]  = 0;
        values[i] = *loc[i];
        if (*org[i] < *loc[i]) {
            flags[i] = 3;
        }
        if (*org[i] > *loc[i]) {
            flags[i] = 2;
        }
    }
}
