#include "commu00_00.h"

static void Fairy_RaiseType4BaseLevel(void);

static void Fairy_JoinVillage(void);
static void Fairy_AddRooms(void);
static void Fairy_UpdateFoodStock(s32 battle_count);
static void Fairy_RaiseType4SubtypeLevel(void);
static void Fairy_RunVillageUpkeep(u32 row);
static void Fairy_ResolveExploreTrips(void);
static void Fairy_QueueCopyJobs(void);
static s32  Fairy_ProgressType11Rooms(void);
static void Fairy_LoseRandomFairy(void);

/* NOTE: plain views; the volatile declarations elsewhere make the status loads
 * schedule before the raw store that retail keeps ahead of them. */
/* ABI view: the callee truncates its count to u8, but this caller keeps the
 * word result (`move` before the explicit & 0xFF) as retail does. */

/* func_801EECA4 */
MATCH void Fairy_InitVillage(void) {
    s32 active_count;
    s32 i;

    if (g_GameAreaId != g_GameLastAreaId) {
        active_count = Fairy_CountFairies();
        Fairy_RollType8Labels();
        active_count &= BYTE_MASK;
        g_FairyDeathCount               = 0;
        g_FairyVillagePendingQueueCount = 0;
        g_FairyVillageUpdateCount       = 0;
        if (active_count == 0) {
            for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                Fairy_JoinVillage();
            }
            g_SaveData.fairy_count           = 0xA;
            g_SaveData.fairy_group_timers[0] = 0;
            g_SaveData.fairy_job_progress    = 1;
            g_SaveData.fairy_culture         = 0;
            g_SaveData.fairy_job_sum         = 0;
            g_SaveData.fairy_job_target      = 0;
            g_SaveData.fairy_group_timers[1] = g_SaveData.battle_count;
            g_SaveData.fairy_group_timers[2] = g_SaveData.battle_count;
            g_SaveData.fairy_group_timers[3] = g_SaveData.battle_count;
            g_SaveData.fairy_group_timers[4] = g_SaveData.battle_count;
            g_SaveData.fairy_group_timers[5] = g_SaveData.battle_count;
            g_FairyVisitedAreaId             = g_GameAreaId;
        } else {
            Fairy_AddRooms();
            Fairy_UpdateFoodStock(active_count);
            Fairy_RaiseType4SubtypeLevel();
            Fairy_RaiseType4BaseLevel();
            Fairy_RunVillageUpkeep(active_count);
            Fairy_ResolveExploreTrips();
            Fairy_QueueCopyJobs();
            Fairy_ProgressType5Rooms();
            Fairy_ProgressType11Rooms();
            Fairy_SumClearBuildPower();
        }
    }
    Fairy_StartJobs();
}

/* func_801EEDF8 */
MATCH static void Fairy_AddRooms(void) {
    s32 flags;
    s32 index;
    s32 type;

    flags = 0;
    if (g_GameAreaId > g_FairyVisitedAreaId) {
        index = g_FairyVisitedAreaId + 1;
        if (g_GameAreaId >= index) {
            do {
                type = g_FairyVillage.room_types[index - AREA_ID_FAIRY_VILLAGE_176];
                if (type == 4) {
                    if (!(flags & 1)) {
                        g_FairyVillageUpdates[g_FairyVillageUpdateCount].type = type;
                        flags |= 1;
                        g_FairyVillageUpdateCount += 1;
                    }
                } else if (type == 5 && !(flags & 2)) {
                    g_FairyVillageUpdates[g_FairyVillageUpdateCount].type = 5;
                    flags |= 2;
                    g_FairyVillageUpdateCount += 1;
                }
                index += 1;
            } while (g_GameAreaId >= index);
        }
        g_FairyVisitedAreaId = g_GameAreaId;
    }
}

/* Runs the village upkeep for one row count: Fairy_JoinVillage per 10 battles or Fairy_LoseRandomFairy per 20 since the fairy_group_timers[1] and [2] stamps. */
/* func_801EEEF0 */
MATCH static void Fairy_RunVillageUpkeep(u32 row) {
    s8*  fairy_count;
    s32  slots;
    s32  fairies;
    s32  count;
    s32  i;
    u32  first;
    u32  battles;
    u32* battle_count;

    fairy_count = &g_SaveData.fairy_count;
    row &= BYTE_MASK;
    fairies = *fairy_count;
    if ((s32)(row * 4) < fairies) {
        battle_count = &g_SaveData.battle_count;
        battles      = *battle_count;
        if (battles - g_SaveData.fairy_group_timers[2] > 20) {
            g_SaveData.fairy_group_timers[2] = battles - 20;
        }
        if (row < 20) {
            slots = ((fairies - (s32)(row * 4)) >> 2) + 1;
            count = (battles - g_SaveData.fairy_group_timers[1]) / 10;
            if (slots < count) {
                count = slots;
            }
            if (count != 0) {
                for (i = 0; i < count; i++) {
                    first = row;
                    if (first + i == 20) {
                        break;
                    }
                    Fairy_JoinVillage();
                }
                battle_count                     = &g_SaveData.battle_count;
                g_SaveData.fairy_group_timers[1] = *battle_count;
            }
        }
    } else if (fairies == 0) {
        battles = g_SaveData.battle_count;
        if (battles - g_SaveData.fairy_group_timers[1] > 10) {
            g_SaveData.fairy_group_timers[1] = battles - 10;
        }
        if (row >= 2) {
            count = (battles - g_SaveData.fairy_group_timers[2]) / 20;
            if (count != 0) {
                for (i = 0; i < count; i++) {
                    first = row;
                    if (first - i == 1) {
                        break;
                    }
                    Fairy_LoseRandomFairy();
                }
                g_SaveData.fairy_group_timers[2] = g_SaveData.battle_count;
            }
        }
    } else {
        battles = g_SaveData.battle_count;
        if (battles - g_SaveData.fairy_group_timers[1] > 10) {
            g_SaveData.fairy_group_timers[1] = battles - 10;
        }
        if (battles - g_SaveData.fairy_group_timers[2] > 20) {
            g_SaveData.fairy_group_timers[2] = battles - 20;
        }
    }
}

/* func_801EF110 */
MATCH static void Fairy_UpdateFoodStock(s32 battle_count) {
    u32 dec;
    s32 total;
    s32 i;
    s32 j;
    s32 doubled_battle_count;
    s32 type;
    s32 term;
    s32 value;
    s32 result;

    dec = (g_SaveData.battle_count - g_SaveData.fairy_group_timers[3]) / 5u;
    if ((u16)dec != 0u) {
        doubled_battle_count = (battle_count & BYTE_MASK) * 2;
        total                = 0;
        /* FAKE: the local copy of the compared type is required; the bare
         * literal measures 98.46. */
        type                 = FAIRY_JOB_HUNT;
        j                    = 0;
        i                    = 0;
        do {
            if ((g_SaveData.fairy_jobs[i].active != 0) && (g_SaveData.fairy_jobs[i].type == type)) {
                term = *(g_Fairies[0] + 5 + j) + 3;
                total += term;
            }
            i += 1;
            j += 9;
        } while (i < FAIRY_VILLAGE_COUNT);

        value = g_SaveData.fairy_count + ((s16)total - doubled_battle_count) * (u16)dec;
        if (value >= 0) {
            result = 99;
            if (value < 100) {
                result = value;
            }
        } else {
            result = 0;
        }
        g_SaveData.fairy_count           = result;
        g_SaveData.fairy_group_timers[3] = g_SaveData.battle_count;
    }
}

/* func_801EF214 */
MATCH static void Fairy_RaiseType4SubtypeLevel(void) {
    s32 count;
    s32 total;
    s32 room;
    s32 room_off;
    s32 room_next;
    s32 job;
    s32 weight_off;
    s16 wait;
    u8* level;
    s32 type;

    total = 0;
    count = 0;
    if (g_SaveData.fairy_culture < 7) {
        room     = 0;
        type     = 4;
        room_off = 0;
        for (; room < 8; room++, room_off += 8) {
            if (g_FairyRooms[room_off] == type && g_FairyRoomSubtypes[room_off] != 0) {
                room_next  = room + 1;
                weight_off = 0;
                for (job = 0; job < FAIRY_VILLAGE_COUNT; job++) {
                    if (g_SaveData.fairy_jobs[job].active != 0 && g_SaveData.fairy_jobs[job].type == room_next) {
                        count += 1;
                        total += g_FairyScholarStats[weight_off];
                    }
                    weight_off += 9;
                }
            }
        }
        if ((count & BYTE_MASK) != 0) {
            level = &g_SaveData.fairy_culture;
            wait  = (g_FairyCultureThresholds[*level] - total);
            if (wait <= 0) {
                wait = 1;
            }
            if ((g_SaveData.battle_count - g_SaveData.fairy_group_timers[4]) >= wait) {
                (*level) += 1;
                g_SaveData.fairy_group_timers[4] += wait;
                g_FairyVillageUpdates[g_FairyVillageUpdateCount].type = 7;
                g_FairyVillageUpdateCount += 1;
            }
        }
    }
}

/* func_801EF398 */
MATCH static void Fairy_RaiseType4BaseLevel(void) {
    s32 sum = 0;
    s32 count;
    s32 outer;
    s32 val;
    s32 step;
    s32 next;
    s32 job;
    s32 off;
    s16 amount;

    count = 0;
    if (g_SaveData.fairy_job_progress < 10U) {
        outer = 0;
        val   = 4;
        step  = 0;
        do {
            if ((g_FairyRooms[step] == val) && (g_FairyRoomSubtypes[step] == 0)) {
                next = outer + 1;
                off  = 0;
                job  = 0;
                do {
                    if ((g_SaveData.fairy_jobs[job].active != 0) && (g_SaveData.fairy_jobs[job].type == next)) {
                        count += 1;
                        sum += g_FairyScholarStats[off];
                    }
                    job += 1;
                    off += 9;
                } while (job < FAIRY_VILLAGE_COUNT);
            }
            outer += 1;
            step += 8;
        } while (outer < 8);
        if (count & BYTE_MASK) {
            amount = 0x14 - sum;
            if (amount <= 0) {
                amount = 1;
            }
            if ((g_SaveData.battle_count - g_SaveData.fairy_group_timers[5]) >= amount &&
                g_SaveData.fairy_culture >= g_FairyJobProgressCaps[g_SaveData.fairy_job_progress & BYTE_MASK]) {
                g_SaveData.fairy_job_progress += 1;
                g_SaveData.fairy_group_timers[5] += amount;
                g_FairyVillageUpdates[g_FairyVillageUpdateCount].type = 6;
                g_FairyVillageUpdateCount += 1;
            }
        }
    }
}

/* func_801EF52C */
MATCH void Fairy_ProgressType5Rooms(void) {
    s32 more_group_rows;
    s32 active_job_count;
    /* FAKE: the group byte offset stays in a3 so the table bases stay direct; the plain form is 143 rows off. */
    FAKE_REG(s32, group_byte_offset, "a3");
    s32                    group_number;
    s32                    job;
    s32                    queue_record_index;
    s32                    record_group_number;
    s32                    queue_group_number;
    FairyBattleSaveWindow* save_window;
    u32*                   timer_ptr;
    u16                    weighted_progress;
    u32                    battle_delta;
    u8                     current_progress;
    u32                    updated_progress;
    u32                    queue_offset;
    u32                    queue_entry_offset;
    s16                    limit;

    group_number      = 1;
    save_window       = (FairyBattleSaveWindow*)&g_SaveData.battle_count;
    timer_ptr         = &save_window->first_room_timer;
    group_byte_offset = 0;
    do {
        weighted_progress = 0;
        active_job_count  = 0;
        if (g_FairyRooms[group_byte_offset] == 5) {
            current_progress = g_FairyRoomLevels[group_byte_offset];
            if (current_progress == 0) {
                g_FairyRoomLevels[group_byte_offset] = 1;
                *timer_ptr                           = save_window->battle_count;
            } else if (current_progress < 11) {
                record_group_number = group_number;
                for (job = 0; job < FAIRY_JOB_COUNT; job++) {
                    if (g_SaveData.fairy_jobs[job].active != 0 &&
                        g_SaveData.fairy_jobs[job].type == record_group_number) {
                        active_job_count += 1;
                        weighted_progress += g_Fairies[job][7];
                    }
                }
                if ((u8)active_job_count != 0) {
                    battle_delta = save_window->battle_count - *timer_ptr;
                    limit        = g_FairyRoomStyles[group_byte_offset] * 6 - (weighted_progress - 12);
                    if (limit < 5) {
                        limit = 5;
                    }
                    battle_delta /= limit;
                    limit = save_window->fairy_culture + 4;
                    if (battle_delta != 0 && g_FairyRoomLevels[group_byte_offset] < limit) {
                        updated_progress                     = g_FairyRoomLevels[group_byte_offset] + battle_delta;
                        g_FairyRoomLevels[group_byte_offset] = updated_progress;
                        if (limit < (s32)(updated_progress & BYTE_MASK)) {
                            g_FairyRoomLevels[group_byte_offset] = limit;
                        }
                        queue_record_index                                    = 0;
                        queue_group_number                                    = group_number;
                        queue_offset                                          = g_FairyVillageUpdateCount * 2;
                        *(u32*)((u8*)&g_FairyRoomTimers + group_byte_offset)  = save_window->battle_count;
                        g_FairyVillageUpdates[g_FairyVillageUpdateCount].type = 0;
                        while (queue_record_index < FAIRY_VILLAGE_COUNT) {
                            if (g_SaveData.fairy_jobs[queue_record_index].active != 0 &&
                                g_SaveData.fairy_jobs[queue_record_index].type == queue_group_number) {
                                break;
                            }
                            queue_record_index += 1;
                        }
                        queue_entry_offset                                     = g_FairyVillageUpdateCount * 2;
                        g_FairyVillageUpdates[g_FairyVillageUpdateCount].fairy = queue_record_index;
                        g_FairyVillageUpdateCount += 1;
                    }
                }
            }
        }
        group_number += 1;
        timer_ptr += 2;
        more_group_rows = (sptr)timer_ptr < (sptr)g_SaveData.fairy_names;
        group_byte_offset += 8;
    } while (more_group_rows != 0);
}

/* The exploration success roll of each trip type, copied out of the overlay header. */
typedef struct FairyTripRolls {
    u8 roll[FAIRY_EXPLORE_TRIP_COUNT];
} FairyTripRolls;

/* Queues finished exploration trips and removes fairies lost on a trip. */
/* func_801EF784 */
MATCH static void Fairy_ResolveExploreTrips(void) {
    FairyTripRolls threshold;
    s32            entry;
    s32            room;
    s32            index;
    u8             trip;
    u8             roll;
    u8             chance;

    threshold = *(FairyTripRolls*)g_FairyVillageOverlayHeader.explore_threshold;
    for (room = 0; room < 8; room++) {
        if (g_FairyRooms[room * 8] != 9) {
            continue;
        }
        for (index = 0, entry = room * 8; index < FAIRY_JOB_COUNT; index++) {
            if (g_SaveData.fairy_jobs[index].active == 0 || g_SaveData.fairy_jobs[index].type != room + 1) {
                continue;
            }
            if (g_SaveData.battle_count - g_SaveData.fairy_jobs[index].progress_anchor >=
                (g_FairyRoomSubtypes[entry] + 1) * 6) {
                if (g_SaveData.fairy_jobs[index].record_state < 2) {
                    trip   = g_FairyRoomSubtypes[entry] * 2 + 1;
                    chance = trip * 10 - g_Fairies[index][5] * trip;
                    roll   = RANDOM_MASK(0x7F);
                    if (roll > 100) {
                        roll -= 100;
                    }
                    if (chance > roll) {
                        if ((u8)Fairy_CountFairies() >= 2) {
                            g_SaveData.fairy_jobs[index].active = 0;
                            g_FairyDeathList[g_FairyDeathCount] = index | 0x80;
                            g_FairyDeathCount++;
                            continue;
                        }
                        g_SaveData.fairy_jobs[index].record_state                 = 3;
                        FAIRY_UPDATES_BYTES[(u16)(g_FairyVillageUpdateCount * 2)] = 2;
                    } else {
                        roll = RANDOM_MASK(0x7F);
                        if (roll > 100) {
                            roll -= 100;
                        }
                        if (roll < threshold.roll[g_FairyRoomSubtypes[entry]]) {
                            g_SaveData.fairy_jobs[index].record_state = 3;
                        } else {
                            g_SaveData.fairy_jobs[index].record_state = 2;
                        }
                        FAIRY_UPDATES_BYTES[(u16)(g_FairyVillageUpdateCount * 2)] = 2;
                    }
                    g_FairyVillageUpdates[g_FairyVillageUpdateCount].fairy = index;
                    g_FairyVillageUpdateCount++;
                }
            } else {
                g_SaveData.fairy_jobs[index].record_state = 1;
            }
        }
    }
}

/* Queues every copy job the village can afford; unk_03's high nibble is the state: 1 waiting, 2/3/4 result. */
/* func_801EFA50 */
MATCH static void Fairy_QueueCopyJobs(void) {
    s32 room;
    s32 room_offset;
    s32 job;
    s32 type_index;
    u32 price;
    u32 wait;
    u8  flags;
    s16 value;
    s32 roll;
    s16 clamped;
    s16 chance;

    for (room = 0; room < 8; room++) {
        room_offset = room * 8;
        if (g_FairyRooms[room_offset] != 0xD) {
            continue;
        }
        for (job = 0; job < FAIRY_JOB_COUNT; job++) {
            if (g_SaveData.fairy_jobs[job].active == 0) {
                continue;
            }
            if (g_SaveData.fairy_jobs[job].type != room + 1) {
                continue;
            }
            if ((g_SaveData.fairy_jobs[job].copy_slot_state & 0xF0) != 0x10) {
                continue;
            }
            switch (g_SaveData.fairy_jobs[job].copy_slot_state & 0xF) {
                case ITEM_CATEGORY_ITEM:
                    price = g_Items[g_SaveData.fairy_jobs[job].record_state].price;
                    flags = g_Items[g_SaveData.fairy_jobs[job].record_state].flags;
                    break;
                case ITEM_CATEGORY_WEAPON:
                    price = g_Weapons[g_SaveData.fairy_jobs[job].record_state].price;
                    flags = g_Weapons[g_SaveData.fairy_jobs[job].record_state].header.flags;
                    break;
                case ITEM_CATEGORY_ARMOR:
                    price = g_Armors[g_SaveData.fairy_jobs[job].record_state].price;
                    flags = g_Armors[g_SaveData.fairy_jobs[job].record_state].header.flags;
                    break;
                default:
                    price = g_Accessories[g_SaveData.fairy_jobs[job].record_state].price;
                    flags = g_Accessories[g_SaveData.fairy_jobs[job].record_state].header.flags;
                    break;
            }
            for (type_index = 0; type_index < FAIRY_VILLAGE_COPY_CLASS_COUNT; type_index++) {
                if ((price & HALF_MASK) <= g_FairyVillage.copy_class[type_index][0]) {
                    break;
                }
            }
            wait = g_FairyVillage.copy_class[type_index][1];
            if ((u32)(g_SaveData.battle_count - g_SaveData.fairy_jobs[job].progress_anchor) < wait) {
                continue;
            }
            g_SaveData.fairy_jobs[job].copy_slot_state &= 0xF;
            if (flags & ITEM_UNSELLABLE) {
                g_SaveData.fairy_jobs[job].copy_slot_state |= 0x30;
                goto queue;
            }
            value = g_FairyVillage.copy_class[type_index][2] +
                    (g_FairyVillage.copy_class[type_index][2] * g_Fairies[job][8]) / 20;
            if (value >= 0) {
                clamped = value;
                if (value >= 0x65) {
                    clamped = 0x64;
                }
            } else {
                clamped = 0;
            }
            value  = clamped;
            roll   = RANDOM_MASK(0x7F);
            chance = roll;
            if (roll >= 0x65) {
                chance = roll - 0x1C;
            }
            if (value > chance) {
                g_SaveData.fairy_jobs[job].copy_slot_state |= 0x20;
            } else {
                value  = 30 - g_Fairies[job][8] * 2;
                roll   = RANDOM_MASK(0x7F);
                chance = roll;
                if (roll >= 0x65) {
                    chance = roll - 0x1C;
                }
                if (chance >= value) {
                    g_SaveData.fairy_jobs[job].copy_slot_state |= 0x30;
                } else {
                    g_SaveData.fairy_jobs[job].copy_slot_state = 0x40;
                    g_SaveData.fairy_jobs[job].record_state    = 0x37;
                }
            }
        queue:
            g_FairyVillageUpdates[g_FairyVillageUpdateCount].type  = 3;
            g_FairyVillageUpdates[g_FairyVillageUpdateCount].fairy = job;
            g_FairyVillageUpdateCount += 1;
        }
    }
}

/* func_801EFEA8 */
MATCH static s32 Fairy_ProgressType11Rooms(void) {
    s32 record_count_low_byte;
    s32 more_group_rows;
    s32 queue_scan_offset;
    s32 active_record_count;
    /* FAKE: retains the group byte offset in a2. */
    FAKE_REG(s32, group_byte_offset, "a2");
    s32                    group_number;
    s32                    job;
    s32                    queue_record_index;
    s32                    record_group_number;
    s32                    queue_group_number;
    FairyBattleSaveWindow* save_window;
    u32*                   timer_ptr;
    s16                    battle_delta;
    u8                     updated_progress;
    u8                     current_progress;
    u8                     progress_or_queue_count;
    u32                    queue_offset;
    u32                    queue_entry_offset;

    group_number      = 1;
    save_window       = (FairyBattleSaveWindow*)&g_SaveData.battle_count;
    timer_ptr         = &save_window->first_room_timer;
    group_byte_offset = 0;
    do {
        active_record_count = 0;
        if (g_FairyRooms[group_byte_offset] == 0xB) {
            current_progress = g_FairyRoomLevels[group_byte_offset];
            if (current_progress == 0) {
                g_FairyRoomLevels[group_byte_offset] = 5;
                *timer_ptr                           = save_window->battle_count;
            } else if (current_progress < g_FairyMusicLevelCaps[g_SaveData.fairy_culture]) {
                record_group_number = group_number;
                for (job = 0; job < FAIRY_JOB_COUNT; job++) {
                    if (g_SaveData.fairy_jobs[job].active != 0 &&
                        g_SaveData.fairy_jobs[job].type == record_group_number) {
                        active_record_count += 1;
                    }
                }
                record_count_low_byte = active_record_count & BYTE_MASK;
                if (record_count_low_byte != 0) {
                    battle_delta = (save_window->battle_count - *timer_ptr) / (6 - record_count_low_byte);
                    if (battle_delta != 0) {
                        updated_progress                     = battle_delta + g_FairyRoomLevels[group_byte_offset];
                        g_FairyRoomLevels[group_byte_offset] = updated_progress;
                        progress_or_queue_count              = g_FairyMusicLevelCaps[save_window->fairy_culture];
                        queue_record_index                   = 0;
                        if (progress_or_queue_count < (updated_progress & BYTE_MASK)) {
                            g_FairyRoomLevels[group_byte_offset] = progress_or_queue_count;
                        }
                        queue_group_number                                   = group_number;
                        progress_or_queue_count                              = g_FairyVillageUpdateCount;
                        queue_scan_offset                                    = 0;
                        *(u32*)((u8*)&g_FairyRoomTimers + group_byte_offset) = save_window->battle_count;
                        queue_offset                                         = progress_or_queue_count * 2;
                        g_FairyVillageUpdates[progress_or_queue_count].type  = 1;
                    scan_queue:
                        if (((u8*)g_SaveData.fairy_jobs)[queue_scan_offset] == 0 ||
                            ((u8*)g_SaveData.fairy_jobs)[queue_scan_offset + 1] != queue_group_number) {
                            queue_record_index += 1;
                            queue_scan_offset += 8;
                            if (queue_record_index < FAIRY_VILLAGE_COUNT) {
                                /* Continue until this group's active record is found. */
                                goto scan_queue;
                            }
                        }
                        queue_entry_offset                                     = g_FairyVillageUpdateCount * 2;
                        g_FairyVillageUpdates[g_FairyVillageUpdateCount].fairy = queue_record_index;
                        g_FairyVillageUpdateCount += 1;
                    }
                }
            }
        }
        group_number += 1;
        timer_ptr += 2;
        more_group_rows = (sptr)timer_ptr < (sptr)g_SaveData.fairy_names;
        group_byte_offset += 8;
    } while (more_group_rows != 0);
    return more_group_rows;
}

/* func_801F00D4 */
MATCH static void Fairy_JoinVillage(void) {
    FairyBattleSaveWindow* save_window;
    /* FAKE: keeps the advanced destination pointer in v1. */
    FAKE_REG(u8*, dest, "v1");
    u8* src;
    u8* copy_src;
    u8* end;
    u32 dest_offset;
    u32 src_offset;
    u8  index;
    u8  one;
    u32 count;

    index = RANDOM_MASK(0x3F);
    if (index >= FAIRY_VILLAGE_COUNT) {
        index -= FAIRY_VILLAGE_COUNT;
    }
    one         = 1;
    save_window = (FairyBattleSaveWindow*)&g_SaveData.battle_count;
    /* The job names sit at save offset 0xF10; a g_SaveData member changes the code size. */
    dest        = save_window->saved_names[0];
    src         = g_Fairies[0];
    for (;;) {
        if (g_SaveData.fairy_jobs[index].active == 0) {
            dest_offset                                  = index * 5;
            dest                                         = (u8*)(dest_offset + (uptr)dest);
            src_offset                                   = index * 9;
            copy_src                                     = (u8*)(src_offset + (uptr)src);
            g_SaveData.fairy_jobs[index].active          = one;
            g_SaveData.fairy_jobs[index].type            = FAIRY_JOB_IDLE;
            count                                        = save_window->battle_count;
            end                                          = dest + 5;
            g_SaveData.fairy_jobs[index].record_state    = 0;
            g_SaveData.fairy_jobs[index].progress_anchor = count;

            do {
                *dest++ = *copy_src++;
            } while ((sptr)dest < (sptr)end);

            g_FairyJoinedList[g_FairyVillagePendingQueueCount] = index;
            g_FairyVillagePendingQueueCount++;
            return;
        }
        index++;
        if (index >= FAIRY_VILLAGE_COUNT) {
            index = 0;
        }
    }
}

/* func_801F01F4 */
MATCH static void Fairy_LoseRandomFairy(void) {
    u8 index;
    u8 start;
    u8 flag;

    flag  = 0;
    index = RANDOM_MASK(0x3F);
    if (index >= FAIRY_VILLAGE_COUNT) {
        index -= FAIRY_VILLAGE_COUNT;
    }
    start = index;
    for (;;) {
        if (g_SaveData.fairy_jobs[index].active != 0) {
            if (g_SaveData.fairy_jobs[index].type != FAIRY_JOB_HUNT || flag != 0) {
                g_SaveData.fairy_jobs[index].active = 0;
                g_FairyDeathList[g_FairyDeathCount] = index;
                g_FairyDeathCount                   = g_FairyDeathCount + 1;
                return;
            }
        }
        index = index + 1;
        if (index >= FAIRY_VILLAGE_COUNT) {
            index = 0;
        }
        if (index != start) {
            continue;
        }
        flag = 1;
    }
}
