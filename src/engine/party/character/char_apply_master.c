/* The master bonus of a character, the stat rebuild and the equipment preview. */
#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* func_801648A0 */
MATCH void Char_ApplyMaster(Character* character) {
    u8* pc;
    u8* val;
    u8  op;

    if (character->master_id == GAME_NONE) {
        return;
    }
    pc = (u8*)g_CharMasterModifiers[character->master_id];
    if (pc == NULL) {
        return;
    }
    op = *pc;
    if ((op & BYTE_MASK) == MASTER_MOD_END) {
        return;
    }
    val = pc + 1;
    do {
        switch (op & BYTE_MASK) {
            case RES_INDEX_FIRE:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_FIRE], (s8)*val);
                break;
            case RES_INDEX_FROST:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_FROST], (s8)*val);
                break;
            case RES_INDEX_ELECTRIC:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_ELECTRIC], (s8)*val);
                break;
            case RES_INDEX_EARTH:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_EARTH], (s8)*val);
                break;
            case RES_INDEX_WIND:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_WIND], (s8)*val);
                break;
            case RES_INDEX_HOLY:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_HOLY], (s8)*val);
                break;
            case RES_INDEX_PSIONIC:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_PSIONIC], (s8)*val);
                break;
            case RES_INDEX_STATUS:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_STATUS], (s8)*val);
                break;
            case RES_INDEX_DEATH:
                Char_AddResistance(&character->stats.resistances[RES_INDEX_DEATH], (s8)*val);
                break;
            case MASTER_MOD_SURPRISE_CHANCE:
                Char_AddPercent(&character->stats.surprise_chance, *val);
                break;
            case MASTER_MOD_REPRISAL_CHANCE:
                Char_AddPercent(&character->stats.reprisal_chance, *val);
                break;
            case MASTER_MOD_CRITICAL_CHANCE:
                Char_AddPercent(&character->stats.critical_chance, *val);
                break;
            case MASTER_MOD_EVASION:
                Char_AddPercent(&character->stats.evasion, *val);
                break;
            case MASTER_MOD_ACCURACY:
                Char_AddPercent(&character->stats.accuracy, *val);
                break;
            default:
                break;
        }
        pc += 2;
        val += 2;
        op = *pc;
    } while ((op & BYTE_MASK) != MASTER_MOD_END);
}

/* Copies the base block over the live block, refreshes derived state, then retunes per-slot values against the matching table entry. */
/* func_80164A44 */
MATCH void Char_RebuildStats(Character* record) {
    s32 prod;
    s32 quot;
    s32 next;
    u16 current;
    u8  index;
    u8* entry;

    record->stats = record->base;

    Char_ApplyWeapon(record);
    Char_ApplyArmor(record);
    Char_ApplyAccessories(record);
    Char_ApplyMaster(record);

    prod                 = record->base.max_hp * record->fatigue;
    quot                 = (prod + 5) / 10;
    next                 = record->stats.max_hp - quot;
    record->stats.max_hp = next;
    current              = next;
    if (current < record->hp) {
        record->hp = current;
    }

    if (record->inoculations & 0x1) {
        Char_AddResistance(&record->stats.resistances[0], 2);
    }
    if (record->inoculations & 0x2) {
        Char_AddResistance(&record->stats.resistances[1], 2);
    }
    if (record->inoculations & 0x4) {
        Char_AddResistance(&record->stats.resistances[2], 2);
    }
    if (record->inoculations & 0x8) {
        Char_AddResistance(&record->stats.resistances[3], 2);
    }
    if (record->inoculations & 0x10) {
        Char_AddResistance(&record->stats.resistances[4], 2);
    }
    if (record->inoculations & 0x20) {
        Char_AddResistance(&record->stats.resistances[6], 2);
    }
    if (record->inoculations & 0x40) {
        Char_AddResistance(&record->stats.resistances[7], 2);
    }
    if (record->inoculations & 0x80) {
        Char_AddResistance(&record->stats.resistances[8], 2);
    }

    for (index = 0; index < CHAR_INDEX_COUNT; index++) {
        if (record == &g_SaveData.characters[index]) {
            entry = g_CharStatBonuses + index * 5;
            if (record->stats.surprise_chance != 0) {
                Char_AddPercent(&record->stats.surprise_chance, entry[0]);
            }
            if (record->stats.reprisal_chance != 0) {
                Char_AddPercent(&record->stats.reprisal_chance, entry[1]);
            }
            if (record->stats.critical_chance != 0) {
                Char_AddPercent(&record->stats.critical_chance, entry[2]);
            }
            if (record->stats.evasion != 0) {
                Char_AddPercent(&record->stats.evasion, entry[3]);
            }
            if (record->stats.accuracy != 0) {
                Char_AddPercent(&record->stats.accuracy, entry[4]);
            }
        }
    }
    (void)HOOK_EVENT(HOOK_STATS, record);
}

/* Previews equipping item_id in a slot. */
/* func_80164D2C */
MATCH void Char_PreviewEquip(u8 character_id, u8 slot, u8 item_id, u8* flags, u16* values) {
    Character  preview;
    u16*       before[EQUIP_PREVIEW_STAT_COUNT];
    u16*       after[EQUIP_PREVIEW_STAT_COUNT];
    Character* character;
    u8         i;
    s32        j;

    character                          = &g_SaveData.characters[character_id];
    before[EQUIP_PREVIEW_POWER]        = &character->stats.power;
    before[EQUIP_PREVIEW_DEFENSE]      = &character->stats.defense;
    before[EQUIP_PREVIEW_INTELLIGENCE] = &character->stats.intelligence;
    before[EQUIP_PREVIEW_AGILITY]      = &character->stats.agility;
    after[EQUIP_PREVIEW_POWER]         = &preview.stats.power;
    after[EQUIP_PREVIEW_DEFENSE]       = &preview.stats.defense;
    after[EQUIP_PREVIEW_INTELLIGENCE]  = &preview.stats.intelligence;
    after[EQUIP_PREVIEW_AGILITY]       = &preview.stats.agility;
    preview                            = *character;
    switch (slot) {
        case EQUIP_SLOT_WEAPON:
            preview.equip.weapon = item_id;
            break;
        case EQUIP_SLOT_SHIELD:
            preview.equip.shield = item_id;
            break;
        case EQUIP_SLOT_HELMET:
            preview.equip.helmet = item_id;
            break;
        case EQUIP_SLOT_ARMOR:
            preview.equip.armor = item_id;
            break;
        case EQUIP_SLOT_ACCESSORY_1:
            preview.equip.accessories[0] = item_id;
            break;
        case EQUIP_SLOT_ACCESSORY_2:
            preview.equip.accessories[1] = item_id;
            break;
    }
    Char_RebuildStats(&preview);
    for (i = 0; i < EQUIP_PREVIEW_STAT_COUNT; i++) {
        j         = i & BYTE_MASK;
        flags[j]  = 0;
        values[j] = *after[j];
        if (*before[j] < *after[j])
            flags[j] = EQUIP_PREVIEW_HIGHER;
        if (*before[j] > *after[j])
            flags[j] = EQUIP_PREVIEW_LOWER;
    }
}
