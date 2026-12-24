#include "commu00_00.h"

#include "overlays/commu/shared/Fairy_CountFairies.inc.c"

static void Fairy_SetupJobActor(u8 source_index, u8 task_index);
static void Fairy_SpawnWorker(u8 source_index, u8 task_index);

/* 60 rows of 9 bytes (0x21C bytes); only the leading byte is read here. */

/* func_801F0320 */
MATCH void Fairy_SumClearBuildPower(void) {
    u8* sum_10;
    u8* sum_11;
    s32 i;
    u8* saved_value;
    u8* new_var2;
    u8  type;
    s32 type_10;
    s32 type_11;

    type_10                = FAIRY_JOB_CLEAR;
    type_11                = FAIRY_JOB_BUILD;
    sum_10                 = &g_SaveData.fairy_job_sum;
    sum_11                 = sum_10 + 1;
    *sum_10                = 0;
    saved_value            = sum_10;
    new_var2               = sum_11;
    g_FairyBuildPowerTotal = 0;

    for (i = 0; i < FAIRY_VILLAGE_COUNT; i++) {
        if (g_SaveData.fairy_jobs[i].active != 0) {
            type = g_SaveData.fairy_jobs[i].type;
            if (type == type_10) {
                *saved_value += g_FairyBuildStats[i][0];
            } else if (type == type_11) {
                *new_var2 += g_FairyBuildStats[i][0];
            }
        }
    }
}

/* func_801F03D0 */
MATCH void Fairy_RollType8Labels(void) {
    u8  caps[FAIRY_EXPLORE_TRIP_COUNT];
    s32 row;
    s32 count;
    s32 i;
    s32 value;
    s16 candidate;

    memcpy(caps, g_FairyFortuneLabelCaps, sizeof(caps));

    for (row = 0; row < 3; row++) {
        for (count = 2; count >= 0; count--) {
            g_FairyFortuneMessages[row][count] = 0;
        }
    }

    for (row = 0; row < 3; row++) {
        count = 0;
        while (count < 3) {
            value = RANDOM_MASK(0x1F);
            while (1) {
                if (caps[row] >= (u8)value) {
                    break;
                }
                value -= RANDOM_MASK(0xF);
            }
            candidate = (value & BYTE_MASK) + 0x9B;
            for (i = 0; i < 3; i++) {
                if ((u16)candidate == g_FairyFortuneMessages[row][i]) {
                    break;
                }
            }
            if ((u32)(candidate - 0x9F) < 2 || i < 3) {
                continue;
            }
            g_FairyFortuneMessages[row][count] = candidate;
            count++;
        }
    }
}

/* func_801F0534 */
MATCH void Fairy_StartJobs(void) {
    s32 record;
    s32 task;
    u8  type;
    u8  variant;
    u16 label;
    u16 scene;
    u8* types;

    record = 7;
    types  = (u8*)&g_FairyRoomTypeCounts[7];
    while (record >= 0) {
        *types = 0;
        types--;
        record--;
    }

    record = 0;
    task   = 0;
    for (; record < FAIRY_VILLAGE_COUNT; record++) {
        if (g_SaveData.fairy_jobs[record].active == 0) {
            continue;
        }

        type = g_SaveData.fairy_jobs[record].type;
        if (type == FAIRY_JOB_IDLE) {
            Fairy_SetLabelRoomType0(task);
            Fairy_SetupJobActor(record, task);
            task++;
        } else if (type < FAIRY_JOB_HUNT) {
            Fairy_SpawnWorker(record, task);
            task++;
        } else if (type == FAIRY_JOB_CLEAR) {
            if (g_GameArea.area_id >= AREA_ID_FAIRY_VILLAGE_182) {
                label = 0xCD;
            } else {
                variant = RANDOM_MASK(0x7);
                if (variant >= 6) {
                    variant -= 5;
                }
                label = ((variant & BYTE_MASK) + 0xB6);
            }

            g_Actors[task].message_id = label;
            Fairy_SetupJobActor(record, task);
            task++;
        } else if (type == FAIRY_JOB_BUILD) {
            scene = g_GameArea.area_id;
            if (scene == AREA_ID_FAIRY_VILLAGE_DOLPHIN || scene == AREA_ID_FAIRY_VILLAGE_178 ||
                scene == AREA_ID_FAIRY_VILLAGE_181 || scene == AREA_ID_FAIRY_VILLAGE_185) {
                label = 0xCE;
            } else {
                variant = RANDOM_MASK(0x7);
                if (variant >= 6) {
                    variant -= 5;
                }
                label = ((variant & BYTE_MASK) + 0xBC);
            }

            g_Actors[task].message_id = label;
            Fairy_SetupJobActor(record, task);
            task++;
        }
    }

    while (task < 20) {
        g_Actors[task].header.flags = 0;
        task++;
    }
}

/* Shapes the bytes prove: the pair handed to Area_HeightSample is read through the
 * D_801468BC/D_801468C0 byte views of the slot's packed fields (a
 * g_Self-relative read emits a materialized base plus zero-displacement
 * loads instead); variant_state and the distance pair go through the
 * g_Actors array expression while mode, state, unk_34/36/38/3a/3e,
 * source_index and resource_id go through the g_Self scratch pointer; the
 * unk_3A store precedes unk_38 and the unk3E store precedes source_index. No
 * .rodata table is involved, so the jump-table alignment residual of
 * Fairy_SpawnWorker cannot apply here. */
/* Packed coordinate pair of each task slot, reached through its own byte view
 * (slot stride 0x98, pair at +0x34/+0x38). */
/* Per-task rows of three bytes; byte 2 is the mode selector and bytes 0-1 seed
 * the packed coordinate pair. */

/* func_801F0718 */
MATCH static void Fairy_SetupJobActor(u8 source_index, u8 task_index) {
    s16 distance;

    SELF_SET(&g_Actors[task_index]);
    SELF(Actor)->vars[3] = 1;

    if (g_FairyJobSpawnSpots[task_index][2] != 0) {
        SELF(Actor)->header.mode       = 0;
        g_Actors[task_index].move_mode = 2;
        SELF(Actor)->header.step       = 1;
    } else {
        SELF(Actor)->header.mode       = 6;
        g_Actors[task_index].move_mode = 0;
        ACTOR_CLEAR_STEP();
    }

    COORD_INT(SELF(Actor)->pos.x)  = g_FairyJobSpawnSpots[task_index][0];
    COORD_FRAC(SELF(Actor)->pos.x) = 0;
    COORD_INT(SELF(Actor)->pos.y)  = g_FairyJobSpawnSpots[task_index][1];
    COORD_FRAC(SELF(Actor)->pos.y) = 0;
    distance =
        Area_HeightSample(g_Actors[task_index & BYTE_MASK].pos.x.fixed, g_Actors[task_index & BYTE_MASK].pos.y.fixed);
    COORD_INT(SELF(Actor)->pos.z) = distance;
    SELF(Actor)->vars[2]          = source_index;
    Area_SceneSelectRecord(g_FairyVillage.resource_ids[SELF(Actor)->vars[2] % 6]);
    Script_DispatchSelector(SELF(Actor)->direction);
}

/* Variant rows: 8 record indices, 3 variants each, 3 bytes per variant. */

/* func_801F08D8 */
MATCH static void Fairy_SpawnWorker(u8 source_index, u8 task_index) {
    u8  variant_index;
    s32 record_index;
    u8  index;
    s16 distance;
    record_index = g_SaveData.fairy_jobs[source_index].type - 1;
    index        = record_index;
    SELF_SET(&g_Actors[task_index]);
    SELF(Actor)->vars[2]           = source_index;
    SELF(Actor)->header.mode       = 6;
    g_Actors[task_index].move_mode = 0;
    ACTOR_CLEAR_STEP();
    /* Each pair is written value half first, then the zero half the caller
     * reads back as one 32-bit coordinate word. */
    COORD_INT(SELF(Actor)->pos.x)  = g_FairyWorkerSpawnSpots[index][g_FairyRoomTypeCounts[index]][0];
    COORD_FRAC(SELF(Actor)->pos.x) = 0;
    variant_index                  = index;
    COORD_INT(SELF(Actor)->pos.y)  = g_FairyWorkerSpawnSpots[index][g_FairyRoomTypeCounts[index]][1];
    COORD_FRAC(SELF(Actor)->pos.y) = 0;
    distance = Area_HeightSample(LOWU(COORD_FRAC(SELF(Actor)->pos.x)), LOWU(COORD_FRAC(SELF(Actor)->pos.y)));
    COORD_INT(SELF(Actor)->pos.z) = distance;
    SELF(Actor)->direction        = g_FairyWorkerSpawnSpots[variant_index][g_FairyRoomTypeCounts[variant_index]][2];
    SELF(Actor)->scale_flag       = 0;
    Area_SceneSelectRecord(g_FairyVillage.resource_ids[SELF(Actor)->vars[2] % 6]);
    Script_DispatchSelector(SELF(Actor)->direction);
    switch (g_FairyRooms[variant_index * 8]) {
        case FAIRY_ROOM_EMPTY:
            Fairy_SetLabelRoomType0(task_index);
            break;

        case FAIRY_ROOM_SCHOLAR:
            Fairy_SetLabelRoomType4(task_index, record_index);
            break;

        case FAIRY_ROOM_MERCHANT:
            Fairy_SetLabelRoomType5(task_index, record_index);
            break;

        case FAIRY_ROOM_INN:
            Fairy_SetLabelRoomType6(task_index, record_index);
            break;

        case FAIRY_ROOM_GIFT:
            Fairy_SetLabelRoomType7(task_index);
            break;

        case FAIRY_ROOM_FORTUNE:
            Fairy_SetLabelRoomType8(source_index, task_index, record_index);
            break;

        case FAIRY_ROOM_EXPLORER:
            Fairy_SetLabelRoomType9(source_index, task_index, record_index);
            break;

        case FAIRY_ROOM_ANTIQUES:
            Fairy_SetLabelRoomType10(task_index, record_index);
            break;

        case FAIRY_ROOM_MUSIC:
            Fairy_SetLabelRoomType11(task_index, record_index);
            break;

        case FAIRY_ROOM_CASINO:
            Fairy_SetLabelRoomType12(task_index, record_index);
            break;

        case FAIRY_ROOM_COPY:
            Fairy_SetLabelRoomType13(task_index);
            break;
    }

    g_FairyRoomTypeCounts[(u8)record_index] += 1;
}

/* D_801EEC44 */
const char g_FairyRecordFormat[FAIRY_VILLAGE_FMT_SIZE] = "%d";

/* D_801EEC48 */
const FairyGift g_FairyGifts[FAIRY_GIFT_COUNT] = {
    {1,   ITEM_HEALING_HERB,      ITEM_CATEGORY_ITEM     },
    {2,   ITEM_ANTIDOTE,          ITEM_CATEGORY_ITEM     },
    {4,   ITEM_VITAMIN,           ITEM_CATEGORY_ITEM     },
    {7,   ITEM_FISH_HEAD,         ITEM_CATEGORY_ITEM     },
    {8,   ITEM_VITAMIN,           ITEM_CATEGORY_ITEM     },
    {11,  ITEM_PANACEA,           ITEM_CATEGORY_ITEM     },
    {16,  ITEM_MULTIVITAMIN,      ITEM_CATEGORY_ITEM     },
    {21,  ITEM_FIRECRACKER,       ITEM_CATEGORY_ITEM     },
    {26,  ITEM_ICICLE,            ITEM_CATEGORY_ITEM     },
    {31,  ITEM_LIFE_SHARD,        ITEM_CATEGORY_ITEM     },
    {41,  ITEM_MAGIC_SHARD,       ITEM_CATEGORY_ITEM     },
    {51,  ITEM_POWER_FOOD,        ITEM_CATEGORY_ITEM     },
    {61,  ITEM_PROTEIN,           ITEM_CATEGORY_ITEM     },
    {71,  ITEM_SWALLOW_EYE,       ITEM_CATEGORY_ITEM     },
    {77,  ACCESSORY_COUPONS,      ITEM_CATEGORY_ACCESSORY},
    {78,  ITEM_SWALLOW_EYE,       ITEM_CATEGORY_ITEM     },
    {81,  ITEM_FISH_HEAD,         ITEM_CATEGORY_ITEM     },
    {91,  ITEM_WISDOM_FRUIT,      ITEM_CATEGORY_ITEM     },
    {201, ACCESSORY_SHAMANS_RING, ITEM_CATEGORY_ACCESSORY},
    {500, ACCESSORY_SPIRIT_RING,  ITEM_CATEGORY_ACCESSORY},
};

/* D_801EEC98 */
const FairyRewardRoll g_FairyExploreRewardRolls[FAIRY_EXPLORE_TRIP_COUNT] = {
    {65, {30, 5, 100} },
    {55, {25, 20, 100}},
    {25, {30, 30, 15} },
};
