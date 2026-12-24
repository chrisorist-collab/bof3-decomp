/* The encounter build, pick, roll and placement of party and enemies. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

#define ENCOUNTER_REACH_PAD_BYTES 0x20

static s32 Area_EncounterRollEnemies(EncounterFormation* formation);

static bool Area_EncounterPlaceEnemies(void);

static bool Area_EncounterPlaceParty(void);

static s32 Area_EncounterPick(void);

static bool Area_EncounterFilterReachableEnemies(void);
static bool Area_EncounterPlacePartySlot(s32 table_index, s32 table_slot, s32 entry_index, s32 selection);
static s32  Area_EncounterPartySlotClear(s32 entity_index);
static s32  Area_EncounterPartySlotReachable(s32 record_index);
static bool Area_EncounterEnemySpotClear(s32 entry_count, s32 pos_x, s32 pos_y, s32 reach);

/* func_801C60E0 */
MATCH s32 Area_EncounterBuild(u8 work_mode, s32 work_index) {
    s32 result;
    /* FAKE: both loops' counter; retail keeps it in s2 while the record pointers take s1/s0 (allocation only, no source shape reached it). */
    FAKE_REG(u8, i, "s2");
    s32             x;
    s32             y;
    s32             reach;
    u8              type;
    u8              slot;
    s32             off;
    EncounterEnemy* entry;
    u8*             fields;

    result = 1;
    SELF_SET(&g_EncounterBuildActor);
    if ((work_mode & BYTE_MASK) >= 4U) {
        g_EncounterScrollDir = (g_EncounterScrollDir + 1) & 0x3;
    } else {
        g_EncounterScrollDir = work_mode;
    }
    if ((work_index & BYTE_MASK) == 0) {
        g_AreaEncounterPlacement.origin.x.fixed = g_AreaCamera.scroll_x.fixed & 0xFFFF8000;
        g_AreaEncounterPlacement.origin.y.fixed = g_AreaCamera.scroll_y.fixed & 0xFFFF8000;
    }
    g_EncounterFormation        = PSX_PACK_ADDR(&ENCOUNTER_FORMATIONS[Area_EncounterPick() & BYTE_MASK]);
    g_EncounterRolledEnemyCount = Area_EncounterRollEnemies(PSX_UNPACK_ADDR(EncounterFormation, g_EncounterFormation));
    if (!(g_EncounterRolledEnemyCount & BYTE_MASK)) {
        return 0;
    }
    g_Battle.scroll_dir = g_EncounterScrollDir;
    if (result & BYTE_MASK) {
        if (!(Area_EncounterPlaceParty() & BYTE_MASK)) {
            result = 0;
        }
    }
    if (result & BYTE_MASK) {
        if ((Area_EncounterPlaceEnemies() << 0x18) == 0) {
            result = 0;
        }
    }
    if (result & BYTE_MASK) {
        if (!(Area_EncounterFilterReachableEnemies() & BYTE_MASK)) {
            result = 0;
        }
    }
    PushMatrix();
    Camera_SetEncounter(g_EncounterScrollDir);
    i = 0;
scan_loop:
    if ((i & BYTE_MASK) < (Party_CountOrder(PARTY_ORDER_BATTLE) & BYTE_MASK)) {
        type = g_SaveData.party.order[PARTY_ORDER_BATTLE][i & BYTE_MASK];
        x    = g_AreaEncounterPlacement.party[i & BYTE_MASK].x.fixed;
        y    = g_AreaEncounterPlacement.party[i & BYTE_MASK].y.fixed;
        if ((type == CHAR_ID_GARR) || (type == CHAR_ID_PECO)) {
            reach = 1;
        } else {
            reach = 0;
        }
        if (!(Area_IsFootprintOnScreen(x, y, reach, 32) & BYTE_MASK)) {
            goto after_check;
        }
        i += 1;
        goto scan_loop;
    }
    entry  = g_EncounterEnemies;
    i      = 0;
    fields = (u8*)g_EncounterEnemies + 8;
retry_loop:
    slot = fields[-7];
    off  = slot * ENEMY_STRIDE;
    if (entry->active != 0) {
        if (!(Area_IsFootprintOnScreen(*(s32*)(fields - 4), *(s32*)(fields), ENCOUNTER_ENEMY_AT(off)->reach,
                                       ENCOUNTER_ENEMY_AT(off)->height) &
              BYTE_MASK)) {
            entry->active = 0;
            g_EncounterPlacedEnemyCount -= 1;
        }
        fields += 0xC;
        goto next_step;
    }
    fields += 0xC;
next_step:
    i += 1;
    entry++;
    if ((u32)(i & BYTE_MASK) < 8U) {
        goto retry_loop;
    }
    if (g_EncounterPlacedEnemyCount != 0) {
        PopMatrix();
        return result;
    }
after_check:
    PopMatrix();
    return 0;
}

/* func_801C63B0 */
MATCH static bool Area_EncounterPlaceParty(void) {
    u8         mode;
    u8         count;
    u8         i;
    u8         j;
    u8         swapped;
    PartySlot* slot;
    u8         a;
    u8         b;
    s32        x;
    s32        y;
    /* FAKE: retail frame reserves 8 bytes no statement uses. */
    FAKE_STACK_PADS(u8, 8);

    mode  = g_SaveData.party.formation;
    count = Party_CountOrder(PARTY_ORDER_BATTLE);
    slot  = g_EncounterPartySlots;
    i     = 0;
    for (; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        s_PartySlotOrder[i] = i;
        slot->active        = 0;
        if (SEAM_EXPR(1, i < count && g_SaveData.party.order[PARTY_ORDER_BATTLE][i] < CHAR_ID_SLOT_COUNT) &&
            ((g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][i]] == 2) ||
             (g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][i]] == 6))) {
            slot->key = 1;
        } else {
            slot->key = 0;
        }
        slot++;
    }
    swapped = 0;
    for (i = 0; i < count; i++) {
        for (j = 0; j < count - i - 1; j++) {
            a = s_PartySlotOrder[j];
            b = s_PartySlotOrder[j + 1];
            if (g_EncounterPartySlots[a].key < g_EncounterPartySlots[b].key) {
                swapped                 = 1;
                s_PartySlotOrder[j]     = b;
                s_PartySlotOrder[j + 1] = a;
            }
        }
    }
    if (swapped) {
        for (i = 0; i < ARRAY_COUNT(s_EncounterOriginNudges); i++) {
            x = g_EncounterOriginX + s_EncounterOriginNudges[i].x;
            y = g_EncounterOriginY + s_EncounterOriginNudges[i].y;
            if (((Area_CheckReach(x, y, 1) & BYTE_MASK) != 0) &&
                ((Area_CanWalkBetween(g_EncounterOriginCellY, g_EncounterOriginCellY, FIX_INT(x), FIX_INT(y)) &
                  BYTE_MASK) != 0)) {
                break;
            }
        }
        g_EncounterOriginX = x;
        g_EncounterOriginY = y;
    }
    for (i = 0; i < count; i++) {
        if ((Area_EncounterPlacePartySlot(mode, s_PartySlotOrder[i], (u8)(count - 1), g_EncounterScrollDir) &
             BYTE_MASK) == 0) {
            return 0;
        }
    }
    return 1;
}

/* func_801C6658 */
MATCH static bool Area_EncounterPlacePartySlot(s32 table_index, s32 table_slot, s32 entry_index, s32 selection) {
    u8* entry;
    s32 arg2b;
    s32 index;
    /* FAKE: retail keeps current_a in s7 while s6 carries sel. */
    FAKE_REG(s32, current_a, "s7");
    s32 current_b;
    s32 step_a;
    s32 step_b;
    s32 sel;
    s32 flip;
    s32 sub;
    s32 count;
    s32 origin_y;
    s32 temp;
    s32 neg_a;
    s32 mask_a;
    s32 neg_b;

    arg2b     = entry_index & BYTE_MASK;
    index     = arg2b * arg2b + (table_index & BYTE_MASK);
    entry     = ((table_slot & BYTE_MASK) * 8) + ((u8*)g_FormationPartyOffsets + (index * 0x18));
    current_a = *(s32*)entry;
    neg_a     = -current_a;
    current_b = *(s32*)(entry + 4);
    if (neg_a <= 0) {
        s32 shifted = neg_a >> 0x1F;

        mask_a = -0x8000;
        step_a = shifted & mask_a;
    } else {
        step_a = 0x8000;
    }
    neg_b = -(*(s32*)(entry + 4));
    if (neg_b <= 0) {
        step_b = (neg_b >> 0x1F) & ~0x7FFF;
    } else {
        step_b = 0x8000;
    }
    sel = selection;
    if ((sel & BYTE_MASK) != 2) {
        s32 two = 2;
        temp    = current_a;
        do {
            current_a = current_b;
            current_b = -temp;
            temp      = step_a;
            step_a    = step_b;
            step_b    = -temp;
            sel       = (sel + 1) & 0x3;
            temp      = current_a;
        } while (sel != two);
    }
    flip = RANDOM_MASK(1);
    sel  = 0;
    sub  = table_slot & BYTE_MASK;
    do {
        origin_y                                    = g_AreaEncounterPlacement.origin.y.fixed;
        count                                       = 0;
        g_AreaEncounterPlacement.party[sub].x.fixed = g_AreaEncounterPlacement.origin.x.fixed + current_a;
        g_AreaEncounterPlacement.party[sub].y.fixed = origin_y + current_b;
        do {
            if (((Area_EncounterPartySlotClear(sub) & BYTE_MASK) != 0) &&
                ((Area_EncounterPartySlotReachable(sub) & BYTE_MASK) != 0)) {
                g_EncounterPartySlots[sub].active = 1;
                return 1;
            }
            if ((sel & BYTE_MASK) != flip) {
                g_AreaEncounterPlacement.party[sub].x.fixed += step_a;
            } else {
                g_AreaEncounterPlacement.party[sub].y.fixed += step_b;
            }
            count += 1;
        } while ((count & BYTE_MASK) < 8U);
        sel += 1;
    } while ((sel & BYTE_MASK) < 2U);
    return 0;
}

/* func_801C6888 */
MATCH static s32 Area_EncounterPartySlotClear(s32 entity_index) {
    s32 base_x;
    s32 base_y;
    u8  half;
    s32 count;
    s32 cand_x;
    s32 cand_y;
    u8  cand_half;

    count  = 0;
    half   = g_EncounterPartySlots[entity_index & BYTE_MASK].key;
    base_x = g_AreaEncounterPlacement.party[entity_index & BYTE_MASK].x.fixed;
    base_y = g_AreaEncounterPlacement.party[entity_index & BYTE_MASK].y.fixed;
loop:
    if (((count & BYTE_MASK) != (entity_index & BYTE_MASK)) && (g_EncounterPartySlots[count & BYTE_MASK].active != 0)) {
        cand_half = g_EncounterPartySlots[count & BYTE_MASK].key;
        cand_x    = g_AreaEncounterPlacement.party[count & BYTE_MASK].x.fixed;
        cand_y    = g_AreaEncounterPlacement.party[count & BYTE_MASK].y.fixed;
        if ((Area_IsWithinReach(base_x, base_y, cand_x, cand_y, half, cand_half) & BYTE_MASK) == 0) {
            return 0;
        }
    }
    count += 1;
    if ((count & BYTE_MASK) < 3u) {
        goto loop;
    }
    return (Area_CanWalkBetween(COORD_INT(g_AreaEncounterPlacement.origin.x),
                                COORD_INT(g_AreaEncounterPlacement.origin.y),
                                COORD_INT(g_AreaEncounterPlacement.party[entity_index & BYTE_MASK].x),
                                COORD_INT(g_AreaEncounterPlacement.party[entity_index & BYTE_MASK].y)) &
            BYTE_MASK) != 0;
}

/* func_801C69C8 */
MATCH static s32 Area_EncounterPartySlotReachable(s32 record_index) {
    s32           index;
    FormationPos* slot;
    s32           mode;
    s32           result;
    /* Retail reserves 0x20 variable bytes and never reads them; the unused array reproduces that frame. */
    u8            frame_pad[ENCOUNTER_REACH_PAD_BYTES];

    index                    = record_index & BYTE_MASK;
    slot                     = &g_AreaEncounterPlacement.party[index];
    mode                     = g_EncounterPartySlots[index].key;
    result                   = 0;
    SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(slot->x.fixed, slot->y.fixed));
    if ((Area_CheckReach(slot->x.fixed, slot->y.fixed, mode) & BYTE_MASK) != 0) {
        result = Actor_FindInRange(slot->x.fixed, slot->y.fixed, mode) == -1;
    }
    return result;
}

/* func_801C6A7C */
MATCH static s32 Area_EncounterPick(void) {
    s32                 sum;
    EncounterFormation* formation;
    s32                 index;
    u8                  limit;
    s32                 masked;

    limit     = (RANDOM_MASK(0xF)) + 1;
    sum       = 0;
    formation = ENCOUNTER_FORMATIONS;
    index     = 0;
    masked    = limit & BYTE_MASK;
loop:
    sum += formation->weight;
    if ((sum & BYTE_MASK) < (u32)masked) {
        index += 1;
        formation++;
        if ((index & BYTE_MASK) < 8U) {
            goto loop;
        }
        return 0;
    }
    return (index & BYTE_MASK);
}

/* func_801C6AEC */
MATCH static s32 Area_EncounterRollEnemies(EncounterFormation* formation) {
    s32             slot;
    s32             index;
    s32             kept;
    EncounterEnemy* entry;
    u8              id;

    kept  = 0;
    entry = g_EncounterEnemies;
    index = 0;
    do {
        slot      = index & BYTE_MASK;
        id        = formation->enemies[slot];
        entry->id = id;
        if (id != GAME_NONE) {
            if ((RANDOM_MASK(0xF) + 1) <= s_EncounterSpawnChances[slot]) {
                entry->active = 1;
                kept += 1;
            } else {
                entry->active = 0;
            }
        } else {
            entry->active = 0;
        }
        index += 1;
        entry++;
    } while ((index & BYTE_MASK) < 8U);
    return kept & BYTE_MASK;
}

/* func_801C6BB4 */
MATCH static bool Area_EncounterPlaceEnemies(void) {
    EncounterEnemy* entry;
    Enemy*          type;
    s16             index;
    s16             i;
    s16             slot;
    s32             x;
    s32             y;
    s32             temp;

    entry                       = g_EncounterEnemies;
    index                       = 0;
    g_EncounterPlacedEnemyCount = 0;
    do {
        if (entry->active) {
            i = g_EncounterScrollDir;
            slot =
                g_EncounterPlacedEnemyCount + ((g_EncounterRolledEnemyCount * (g_EncounterRolledEnemyCount - 1)) >> 1);
            y    = s_EncounterEnemyOffsets[slot].y;
            x    = s_EncounterEnemyOffsets[slot].x + TO_COORD(5);
            type = ENCOUNTER_ENEMIES + entry->id;
            while (i != 0) {
                temp = x;
                x    = y;
                y    = -temp;
                i    = (i + 1) & 0x3;
            }
            for (i = 0; i < ENTITY_SPAWN_SEARCH_COUNT; i++) {
                entry->pos.x = g_EncounterOriginX + x + (s_EncounterSpawnOffsets[i].x << 15);
                entry->pos.y = g_EncounterOriginY + y + (s_EncounterSpawnOffsets[i].y << 15);
                if ((Area_CheckReach(entry->pos.x, entry->pos.y, type->reach) & BYTE_MASK) &&
                    (Area_EncounterEnemySpotClear((u8)index, entry->pos.x, entry->pos.y, type->reach) & BYTE_MASK)) {
                    g_EncounterPlacedEnemyCount++;
                    break;
                }
            }
            if (i == ENTITY_SPAWN_SEARCH_COUNT) {
                entry->active = 0;
            }
        }
        entry++;
        index++;
    } while (index < 8);
    return g_EncounterPlacedEnemyCount != 0;
}

/* func_801C6DCC */
MATCH static bool Area_EncounterFilterReachableEnemies(void) {
    s16             outer;
    s16             inner;
    u8              flag;
    EncounterEnemy* record;
    u8*             field;

    record                      = g_EncounterEnemies;
    outer                       = 0;
    field                       = (u8*)g_EncounterEnemies + 0xA;
    g_EncounterPlacedEnemyCount = 0;
    do {
        flag = 0;
        if (record->active != 0) {
            inner = 0;
            for (;;) {
                if (inner >= (Party_CountOrder(PARTY_ORDER_BATTLE) & BYTE_MASK)) {
                    break;
                }
                if ((Area_CanWalkBetween(COORD_INT(g_AreaEncounterPlacement.party[inner].x),
                                         COORD_INT(g_AreaEncounterPlacement.party[inner].y), *(s16*)(field - 4),
                                         *(s16*)field) &
                     BYTE_MASK) != 0) {
                    flag = 1;
                    g_EncounterPlacedEnemyCount += 1;
                    break;
                }
                inner += 1;
            }
            record->active = flag;
        }
        field += 0xC;
        outer += 1;
        record++;
    } while (outer < 8);
    return g_EncounterPlacedEnemyCount != 0;
}

/* func_801C6EE0 */
MATCH static bool Area_EncounterEnemySpotClear(s32 entry_count, s32 pos_x, s32 pos_y, s32 reach) {
    s32             index;
    s32             count;
    s32             probe_reach;
    u8*             fields;
    EncounterEnemy* entry;

    entry       = g_EncounterEnemies;
    index       = 0;
    count       = entry_count;
    probe_reach = reach;
    if (count & BYTE_MASK) {
        fields = (u8*)g_EncounterEnemies + 8;
    scan_loop:
        if (entry->active != 0) {
            u8 slot;

            slot = fields[-7];
            if (!(Area_IsWithinReach(pos_x, pos_y, *(s32*)(fields - 4), *(s32*)(fields), probe_reach & BYTE_MASK,
                                     ENCOUNTER_ENEMIES[slot].reach) &
                  BYTE_MASK)) {
                return 0;
            }
            fields += 0xC;
        } else {
            fields += 0xC;
        }
        index += 1;
        entry++;
        if ((index & BYTE_MASK) < (u32)(count & BYTE_MASK)) {
            goto scan_loop;
        }
    }
    return 1;
}
