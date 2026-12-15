#ifndef OVERLAY_ETC_COMMU00_00_H
#define OVERLAY_ETC_COMMU00_00_H

/* The fairy-village communication minigame's local declarations: the 60 stat
 * rows at 0x801F2700 and the 60 job rows at 0x801455C8, the culture and reward
 * tables, its handlers and prototypes. The 720-entry roster record is in
 * game/fairy.h; @source: wiki:data/records#area-data has the reward offsets. Only
 * this image includes the file. */

#include "shared/etc.h"
#include "platform/platform.h"

/* The fairy-village roster this overlay owns: the 60 stat rows at 0x801F2700
 * and the 60 job rows that pair with them at 0x801455C8. */
#define FAIRY_VILLAGE_COUNT                   60

#define FAIRY_EXPLORE_SUCCESS_NEAR            65
#define FAIRY_EXPLORE_SUCCESS_MIDDLE          55
#define FAIRY_EXPLORE_SUCCESS_FAR             15

#define FAIRY_LABEL_CAP_NEAR                  15
#define FAIRY_LABEL_CAP_MIDDLE                20
#define FAIRY_LABEL_CAP_FAR                   25

/* The fairy job row: 8 bytes, the stride the village code walks
 * (Fairy_UpdateFoodStock, Fairy_QueueCopyJobs). */
#define FAIRY_VARIANT_SIZE                    0x6
#define FAIRY_VILLAGE_OVERLAY_HEADER_SIZE     0xC
#define FAIRY_EXPLORE_TRIP_COUNT              3
#define FAIRY_REWARD_ROLL_SIZE                4
#define FAIRY_VILLAGE_REWARDS_SIZE            0x60
#define FAIRY_VILLAGE_FMT_SIZE                4

/* The overlay's shared data block at 0x801F24FC..0x801F2950, read through the
 * symbol views in the data block. Each define is one member's row count. */
#define FAIRY_VILLAGE_DATA_SIZE               0x6C
#define FAIRY_VILLAGE_RESOURCE_ID_COUNT       6
#define FAIRY_VILLAGE_ROOM_TYPE_COUNT         12
#define FAIRY_CULTURE_LEVEL_COUNT             7
#define FAIRY_VILLAGE_JOB_PROGRESS_CAP_COUNT  13
#define FAIRY_VILLAGE_COPY_CLASS_COUNT        8
#define FAIRY_VILLAGE_COPY_CLASS_FIELD_COUNT  3
#define FAIRY_VILLAGE_MUSIC_LEVEL_CAP_COUNT   8
#define FAIRY_VILLAGE_TASK_ROW_COUNT          20
#define FAIRY_VILLAGE_TASK_ROW_FIELD_COUNT    3
#define FAIRY_VILLAGE_VARIANT_ROW_COUNT       8
#define FAIRY_VILLAGE_VARIANT_ROW_FIELD_COUNT 3
#define FAIRY_VILLAGE_VARIANT_VARIANT_COUNT   3
#define FAIRY_COMMU01_STEP_COUNT              6
#define FAIRY_GIFT_STEP_COUNT                 3
#define FAIRY_EXPLORE_REWARD_STEP_COUNT       2
#define FAIRY_COMMU02_STEP_COUNT              5
#define FAIRY_COMMU02_ENTRY_COUNT             4
#define FAIRY_COMMU03_STEP_COUNT              5
#define FAIRY_COMMU04_STEP_COUNT              7
#define FAIRY_COMMU05_STEP_COUNT              5
#define FAIRY_VILLAGE_COPY_ITEM_COUNT         16
#define FAIRY_COPY_OUTCOME_COUNT              5
#define FAIRY_BATTLE_WINDOW_NAME_PAD          0x38

#define FAIRY_VILLAGE_VARIANT_COUNTER_COUNT   8
#define FAIRY_VILLAGE_LABEL_ROW_COUNT         3
#define FAIRY_VILLAGE_LABEL_FIELD_COUNT       3

/* The loaded work-area pointer; the pointee is the unit's Actor. */
#define FAIRY_VILLAGE_ACTIVE_UI               g_FairyActiveActor

/* The type table read without volatile semantics: the cell is declared
 * volatile for its other users, so the units that walk it take a plain view. */
/* Byte at the start of each 8-byte record-type entry. */
#define VILLAGE_ROOM_SUBTYPE(index)           (g_FairyRoomSubtypes[(index) * 8])
/* Unsigned view: the cell is declared s8, but the original reads and writes it
 * unsigned (lbu/sb). */
/* FAKE: retail reads the state byte unsigned. */
#define FAIRY_EVENT_STEP                      (*(u8*)&g_SaveData.scene_event.step)

#define FAIRY_UPDATES_BYTES                   ((u8*)g_FairyVillageUpdates)

/* Copy-shop outcome row: success message id, bag-full message id, and item count to grant. */
typedef union FairyCopyCount {
    u16 half;
    u8  byte;
} FairyCopyCount;

typedef struct FairyCopyOutcome {
    u16            message_id;
    u16            full_message_id;
    FairyCopyCount count;
} FairyCopyOutcome;

ASSERT_OFFSET(FairyCopyOutcome, message_id, 0x00);
ASSERT_OFFSET(FairyCopyOutcome, full_message_id, 0x02);
ASSERT_OFFSET(FairyCopyOutcome, count, 0x04);
ASSERT_SIZE(FairyCopyOutcome, FAIRY_VARIANT_SIZE);

/* The payload prologue at 0x801EEC00: the type-0 EMI loader compares the
 * first word with the archive TOC's cached first word
 * (@source: wiki:formats/emi). The two threshold arrays are read as signed
 * bytes: D_801EEC04[0..2] by Fairy_ResolveExploreTrips and D_801EEC08[0..2] by
 * Fairy_RollType8Labels. */
typedef struct FairyVillageOverlayHeader {
    OverlayHeader overlay; /* 0x00; module id 0x18 */
    s8            explore_threshold[FAIRY_EXPLORE_TRIP_COUNT +
                                    1];                /* 0x04 D_801EEC04; 65, 55, 15: the success roll per trip type */
    s8            label_cap[FAIRY_EXPLORE_TRIP_COUNT]; /* 0x08 D_801EEC08; values 15/20/25 */
    u8            pad_0B;
} FairyVillageOverlayHeader;

ASSERT_OFFSET(FairyVillageOverlayHeader, explore_threshold, 0x04);
ASSERT_OFFSET(FairyVillageOverlayHeader, label_cap, 0x08);
ASSERT_SIZE(FairyVillageOverlayHeader, FAIRY_VILLAGE_OVERLAY_HEADER_SIZE);

extern const FairyVillageOverlayHeader g_FairyVillageOverlayHeader;

/* One exploration reward row (Fairy_RollExploreReward): the roll the group starts at,
 * then the three group weights. */
typedef struct FairyRewardRoll {
    u8 value;
    u8 weights[FAIRY_EXPLORE_TRIP_COUNT];
} FairyRewardRoll;

ASSERT_OFFSET(FairyRewardRoll, weights, 0x01);
ASSERT_SIZE(FairyRewardRoll, FAIRY_REWARD_ROLL_SIZE);

/* The 96-byte header-data block: the "%d" format, the 20 gift rows
 * Fairy_GrantGift copies, and the 3 exploration reward rows Fairy_RollExploreReward
 * copies. */
typedef struct FairyVillageRewards {
    char            fmt[FAIRY_VILLAGE_FMT_SIZE];     /* 0x00 D_801EEC44 "%d" */
    FairyGift       gifts[FAIRY_GIFT_COUNT];         /* 0x04 D_801EEC48 */
    FairyRewardRoll rolls[FAIRY_EXPLORE_TRIP_COUNT]; /* 0x54 D_801EEC98 */
} FairyVillageRewards;

ASSERT_OFFSET(FairyVillageRewards, gifts, 0x04);
ASSERT_OFFSET(FairyVillageRewards, rolls, 0x54);
ASSERT_SIZE(FairyVillageRewards, FAIRY_VILLAGE_REWARDS_SIZE);

/* The overlay's shared prefix block, read through the symbol views beside each member. */
typedef struct FairyVillage {
    u16 resource_ids[FAIRY_VILLAGE_RESOURCE_ID_COUNT]; /* 0x000 D_801F24FC; source_index % 6 */
    u8  room_types[FAIRY_VILLAGE_ROOM_TYPE_COUNT];     /* 0x00C, indexed from area 176 */
    u16 culture_threshold[FAIRY_CULTURE_LEVEL_COUNT];  /* 0x018 D_801F2514; 15,18,21,24,27,30,40 */
    u8  pad_026;
    u8  job_progress_cap[FAIRY_VILLAGE_JOB_PROGRESS_CAP_COUNT]; /* 0x027 D_801F2523; the cap per job-progress step */
    u16 copy_class[FAIRY_VILLAGE_COPY_CLASS_COUNT]
                  [FAIRY_VILLAGE_COPY_CLASS_FIELD_COUNT];     /* 0x034 D_801F2530/D_801F2532/D_801F2534;
                                                     max price, battles, multiplier */
    u8  music_level_cap[FAIRY_VILLAGE_MUSIC_LEVEL_CAP_COUNT]; /* 0x064 D_801F2560; the level cap per culture */
} FairyVillage;

ASSERT_OFFSET(FairyVillage, culture_threshold, 0x018);
ASSERT_OFFSET(FairyVillage, job_progress_cap, 0x027);
ASSERT_OFFSET(FairyVillage, copy_class, 0x034);
ASSERT_OFFSET(FairyVillage, music_level_cap, 0x064);
ASSERT_SIZE(FairyVillage, FAIRY_VILLAGE_DATA_SIZE);

/* Retail-address data symbols, in address order. */
/* D_801448F2 */
extern u8 g_CasinoPayoutSet;
/* D_801455C6 */
FAKE_ALIAS_DECL(u8 g_FairyBuildPowerTotal);
extern ShopStock             g_GameShopStock[SHOP_COUNT];
/* D_801EEC08 */
extern s8                    g_FairyFortuneLabelCaps[FAIRY_EXPLORE_TRIP_COUNT];
/* D_801EEC44 */
extern const char            g_FairyRecordFormat[FAIRY_VILLAGE_FMT_SIZE];
/* D_801EEC48 */
extern const FairyGift       g_FairyGifts[FAIRY_GIFT_COUNT];
/* D_801EEC98 */
extern const FairyRewardRoll g_FairyExploreRewardRolls[FAIRY_EXPLORE_TRIP_COUNT];
/* D_801F24FC */
extern FairyVillage          g_FairyVillage;
/* D_801F2514 */
extern u16                   g_FairyCultureThresholds[FAIRY_CULTURE_LEVEL_COUNT];
/* D_801F2523 */
extern u8                    g_FairyJobProgressCaps[FAIRY_VILLAGE_JOB_PROGRESS_CAP_COUNT];
/* D_801F2560 */
extern u8                    g_FairyMusicLevelCaps[FAIRY_VILLAGE_MUSIC_LEVEL_CAP_COUNT];
/* D_801F2568 */
extern u8                    g_FairyJobSpawnSpots[FAIRY_VILLAGE_TASK_ROW_COUNT][FAIRY_VILLAGE_TASK_ROW_FIELD_COUNT];
/* D_801F25A4 */
extern u8       g_FairyWorkerSpawnSpots[FAIRY_VILLAGE_VARIANT_ROW_COUNT][FAIRY_VILLAGE_VARIANT_ROW_FIELD_COUNT]
                                       [FAIRY_VILLAGE_VARIANT_VARIANT_COUNT];
/* D_801F25EC */
extern Callback g_FairyCommu01StepHandlers[FAIRY_COMMU01_STEP_COUNT];
/* D_801F2604 */
extern Callback g_FairyGiftStepHandlers[FAIRY_GIFT_STEP_COUNT];
/* D_801F2610 */
extern Callback g_FairyExploreRewardStepHandlers[FAIRY_EXPLORE_REWARD_STEP_COUNT];
/* D_801F2618 */
extern u8       g_FairyExploreRewards[FAIRY_EXPLORE_COUNT * 2];
/* D_801F2619 */
FAKE_ALIAS_DECL(u8 g_FairyExploreRewardTypes[FAIRY_EXPLORE_COUNT * 2]);
/* D_801F2678 */
extern Callback         g_FairyCommu02StepHandlers[FAIRY_COMMU02_STEP_COUNT];
/* D_801F268C */
extern Callback         g_FairyCommu02Events[FAIRY_COMMU02_ENTRY_COUNT];
/* D_801F269C */
extern Callback         g_FairyCommu03StepHandlers[FAIRY_COMMU03_STEP_COUNT];
/* D_801F26B0 */
extern Callback         g_FairyCommu04StepHandlers[FAIRY_COMMU04_STEP_COUNT];
/* D_801F26CC */
extern FairyCopyOutcome g_FairyCopyOutcomes[FAIRY_COPY_OUTCOME_COUNT];
/* D_801F26EC */
extern Callback         g_FairyCommu05StepHandlers[FAIRY_COMMU05_STEP_COUNT];
/* D_801F2706 */
extern u8               g_FairyBuildStats[FAIRY_VILLAGE_COUNT][FAIRY_STRIDE];
/* D_801F2708 */
extern u8               g_FairyScholarStats[FAIRY_VILLAGE_COUNT * FAIRY_STRIDE];
/* D_801F2928 */
extern volatile u8      g_FairyRoomTypeCounts[FAIRY_VILLAGE_VARIANT_COUNTER_COUNT];
/* Fortune-teller message rows are the three age buckets; each row holds one entry per
 * record variant. */
/* D_801F2930 */
extern u16              g_FairyFortuneMessages[FAIRY_VILLAGE_LABEL_ROW_COUNT][FAIRY_VILLAGE_LABEL_FIELD_COUNT];
/* D_801F2944 */
extern u8               g_CommuChoicePrimary;
/* D_801F2945 */
extern u8               g_CommuChoiceSecondary;
/* D_801F294D */
extern u8               g_CommuSubStep;
/* D_801F294E */
extern u8               g_CommuSubSubStep;
/* D_801F294F */
extern u8               g_CommuExitFlag;

/* The scratchpad work pointer; each overlay types the pointee for its mode. */

void func_801D3568(void);
void func_801D5034(void);
void func_801D5D5C(void);
void Fairy_InitVillage(void);
/* func_801EF52C */
void Fairy_ProgressType5Rooms(void);
/* func_801F0320 */
void Fairy_SumClearBuildPower(void);
void Fairy_StartJobs(void);
/* func_801F0BF4 */
void Fairy_SetLabelRoomType0(u8 task_index);
/* func_801F0C6C */
void Fairy_SetLabelRoomType4(u8 task_index, u8 record_type_index);
/* func_801F0D3C */
void Fairy_SetLabelRoomType5(u8 task_index, u8 record_type_index);
/* func_801F0E1C */
void Fairy_SetLabelRoomType6(u8 task_index, u8 record_type_index);
/* func_801F0EC8 */
void Fairy_SetLabelRoomType7(u8 task_index);
/* func_801F0F08 */
void Fairy_SetLabelRoomType8(u8 source_index, u8 task_index, u8 record_type_index);
/* func_801F0FBC */
void Fairy_SetLabelRoomType9(u8 source_index, u8 task_index, u8 record_type_index);
/* func_801F1064 */
void Fairy_SetLabelRoomType10(u8 task_index, u8 record_type_index);
/* func_801F1110 */
void Fairy_SetLabelRoomType11(u8 task_index, u8 record_type_index);
/* func_801F1204 */
void Fairy_SetLabelRoomType12(u8 task_index, u8 record_type_index);
/* func_801F1254 */
void Fairy_SetLabelRoomType13(u8 task_index);
/* func_801F1684 */
void Scene_ClearEventState(void);
/* func_801F16F8 */
void Fairy_AskHelpTopic(void);
void Fairy_LoadCommu01(void);
/* func_801F17A4 */
void Fairy_EndEventLoad(void);
void Fairy_ReloadPartySprites(void);
/* func_801F1874 */
void Fairy_EndCommu01(void);
void Fairy_GrantGift(void);
/* func_801F1AFC */
void Fairy_EndGiftScene(void);
/* func_801F1B30 */
void Fairy_WarnGiftItemsFull(void);
void Fairy_RollExploreReward(void);
void Fairy_LoadCommu02(void);
/* func_801F1F10 */
void Fairy_UpdateCommu02Events(void);
/* func_801F1F4C */
void Fairy_EndCommu02Load(void);
void Fairy_LoadCommu03(void);
/* func_801F205C */
void Fairy_GrantCopyResult(void);
void Fairy_LoadCommu04(void);
void Fairy_LoadCommu05(void);
/* func_801F235C */
void Fairy_EndCommu05Load(void);

s32  Fairy_CountFairies(void);
void Fairy_RollType8Labels(void);

/* View of SaveData starting at battle_count (+0x754), matching the register base
 * Fairy_ProgressType5Rooms, Fairy_ProgressType11Rooms, and Fairy_JoinVillage keep for
 * battle_count, fairy_culture (+0xCEC), the first room timer (+0xED4), and saved names (+0xF10). */
typedef struct FairyBattleSaveWindow {
    /* 0x000 */ u32 battle_count;
    /* 0x004 */ u8  pad_004[0x594];
    /* 0x598 */ u8  fairy_culture;
    /* 0x599 */ u8  pad_599[0x1E7];
    /* 0x780 */ u32 first_room_timer;
    /* 0x784 */ u8  pad_784[FAIRY_BATTLE_WINDOW_NAME_PAD];
    /* 0x7BC */ u8  saved_names[FAIRY_VILLAGE_COUNT][FAIRY_NAME_LENGTH];
} FairyBattleSaveWindow;

ASSERT_OFFSET(FairyBattleSaveWindow, battle_count, 0x000);
ASSERT_OFFSET(FairyBattleSaveWindow, fairy_culture, 0x598);
ASSERT_OFFSET(FairyBattleSaveWindow, first_room_timer, 0x780);
ASSERT_OFFSET(FairyBattleSaveWindow, saved_names, 0x7BC);
ASSERT_SIZE(FairyBattleSaveWindow, 0x8E8);
DECOMP_STATIC_ASSERT(FairyBattleSaveWindow_layout,
                     DECOMP_OFFSETOF(SaveData, fairy_culture) - DECOMP_OFFSETOF(SaveData, battle_count) ==
                         DECOMP_OFFSETOF(FairyBattleSaveWindow, fairy_culture));

#endif
