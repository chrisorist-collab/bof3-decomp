#ifndef GAME_FAIRY_H
#define GAME_FAIRY_H

#include "types.h"
#include "match/match.h"
#include "game/records.h"

#define FAIRY_JOB_COUNT            60
#define FAIRY_JOB_STRIDE           0x8
#define FAIRY_NAME_LENGTH          5
#define FAIRY_ROOM_BYTES           0x40
#define FAIRY_ROSTER_LIST_SIZE     0x14
#define FAIRY_VILLAGE_UPDATE_COUNT 24
#define FAIRY_AREA_LIMIT_COUNT     12

/* The fairy village's data tables: the 720-fairy roster and the reward tables
 * that the communication minigame reads. `FAIRY_*` in game/records.h holds the
 * counts and strides. @source: wiki:data/records#area-data (all 720
 * roster entries; the reward offsets).
 *
 * The roster lives in `COMMU00.EMI`; the gift shop's 20 unlocks are at
 * `0x848` and the 48 exploration rewards at `0x4218`. The prize table is in
 * `COMMU02.EMI` at `0x2D900`; its runtime load mapping is unverified. */

typedef struct Fairy {
    u8 name[5];
    u8 stats[4]; /* four stat bytes; the roles are unknown */
} Fairy;

ASSERT_SIZE(Fairy, FAIRY_STRIDE);

/* Gift-shop unlocks are battle counts; exploration rewards use the same item IDs. */
typedef struct FairyGift {
    u16 num_battles; /* battles before the gift unlocks */
    u8  item_index;
    u8  item_type;
} FairyGift;

ASSERT_SIZE(FairyGift, FAIRY_GIFT_STRIDE);

/* One exploration reward: an item id and its category. */
typedef struct FairyExploreReward {
    u8 item_index;
    u8 item_type;
} FairyExploreReward;

ASSERT_SIZE(FairyExploreReward, FAIRY_EXPLORE_STRIDE);

typedef enum FairyJobType {
    FAIRY_JOB_IDLE  = 0,
    FAIRY_JOB_HUNT  = 9,
    FAIRY_JOB_CLEAR = 10,
    FAIRY_JOB_BUILD = 11,
} FairyJobType;

/* Fairy Village room types stored at g_FairyRooms[room * 8]; labels in commu01 g_FairyMenuText. */
typedef enum FairyRoomType {
    FAIRY_ROOM_EMPTY    = 0,
    FAIRY_ROOM_SCHOLAR  = 4,
    FAIRY_ROOM_MERCHANT = 5,
    FAIRY_ROOM_INN      = 6,
    FAIRY_ROOM_GIFT     = 7,
    FAIRY_ROOM_FORTUNE  = 8,
    FAIRY_ROOM_EXPLORER = 9,
    FAIRY_ROOM_ANTIQUES = 10,
    FAIRY_ROOM_MUSIC    = 11,
    FAIRY_ROOM_CASINO   = 12,
    FAIRY_ROOM_COPY     = 13,
} FairyRoomType;

/* A village job and the battle count when it last advanced. */
typedef struct FairyJob {
    u8  active;
    u8  type;
    u8  record_state;
    u8  copy_slot_state;
    u32 progress_anchor;
} FairyJob;

ASSERT_OFFSET(FairyJob, active, 0x00);
ASSERT_OFFSET(FairyJob, type, 0x01);
ASSERT_OFFSET(FairyJob, record_state, 0x02);
ASSERT_OFFSET(FairyJob, progress_anchor, 0x04);
ASSERT_SIZE(FairyJob, FAIRY_JOB_STRIDE);

/* D_801455C8 */
FAKE_ALIAS_DECL(FairyJob g_FairyJobs[FAIRY_JOB_COUNT]);

/* One queued fairy village update: its room type and the fairy it names. */
typedef struct FairyVillageUpdate {
    u8 type;
    u8 fairy;
} FairyVillageUpdate;

ASSERT_SIZE(FairyVillageUpdate, 0x2);

/* The fairy-village scratch block (flush before g_Game). */
typedef struct FairyVillageState {
    u8                 roster_slots[0x14];  /* 0x00 - D_80145E30 */
    u8                 roster_count;        /* 0x14 - D_80145E44 */
    u8                 pad_15[3];           /* 0x15 */
    u8                 active_list[0x14];   /* 0x18 - D_80145E48 */
    u8                 pending_queue_count; /* 0x2C - g_FairyVillagePendingQueueCount */
    u8                 update_count;        /* 0x2D - g_FairyVillageUpdateCount */
    u8                 pad_2E[2];           /* 0x2E */
    FairyVillageUpdate updates[24];         /* 0x30 - D_80145E60 */
} FairyVillageState;

ASSERT_OFFSET(FairyVillageState, roster_count, 0x14);
ASSERT_OFFSET(FairyVillageState, active_list, 0x18);
ASSERT_OFFSET(FairyVillageState, pending_queue_count, 0x2C);
ASSERT_OFFSET(FairyVillageState, update_count, 0x2D);
ASSERT_OFFSET(FairyVillageState, updates, 0x30);
ASSERT_SIZE(FairyVillageState, 0x60);

/* D_80145E30 */
extern u8                 g_FairyDeathList[FAIRY_ROSTER_LIST_SIZE];
/* D_80145E48 */
extern u8                 g_FairyJoinedList[FAIRY_ROSTER_LIST_SIZE];
/* D_80145E60 */
extern FairyVillageUpdate g_FairyVillageUpdates[FAIRY_VILLAGE_UPDATE_COUNT];

#endif
