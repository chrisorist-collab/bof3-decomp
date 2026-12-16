#ifndef MENU_SAVE_DATA_H
#define MENU_SAVE_DATA_H

#include "types.h"
#include "area/fishing.h"
#include "game/character.h"
#include "game/fairy.h"
#include "game/script.h"
#include "menu/clock.h"
#include "menu/inventory.h"
#include "scenario/party.h"
#include "scenario/flags.h"
#include "scenario/state.h"

/* The persistent block: 4,272 bytes. */
#define SAVE_BLOCK_SIZE            0x10B0u
#define SCENE_EVENT_FLAG_BYTES     40
#define BESTIARY_FLAG_WORDS        8
#define ABILITY_FLAG_WORDS         8
#define SEARCH_SPOT_FLAG_BYTES     0x20
#define CHEST_FLAG_BYTES           0x20
#define BATTLE_ABILITY_CURSOR_COLS 3
#define BATTLE_TARGET_ROW_COUNT    6
#define BATTLE_TARGET_COL_COUNT    4
#define GENE_COMBO_BYTES           0x30
#define MASTER_FLAG_BYTES          3
#define SAVE_INPUT_MASK_COUNT      9
#define FAIRY_GROUP_TIMER_COUNT    6
#define FAIRY_ROOM_COUNT           16
#define FAIRY_ROOM_SLOT_COUNT      4

/* The Desert of Death crossing: area150 resets it on the way in, area189 runs it on every step. */
typedef struct DesertCrossing {
    /* 0x0 */ u16 clock;   /* walk ticks into the day: dusk at 480, the next day at 960 */
    /* 0x2 */ u8  days;    /* days the crossing has taken */
    /* 0x3 */ u8  reserve; /* 0xF0 on the way in; each step spends 3 by day and 1 by night */
} DesertCrossing;

ASSERT_SIZE(DesertCrossing, 0x4);

/* The world-map spot a field trip returns to: the start menu, the fairy entry and the desert keep it. */
typedef struct ReturnPoint {
    /* 0x0 */ u32 x; /* 16.16 */
    /* 0x4 */ u32 y;
    /* 0x8 */ u16 area_id;
    /* 0xA */ u8  pending; /* nonzero while the trip is away from the spot */
    /* 0xB */ u8  facing;
} ReturnPoint;

ASSERT_OFFSET(ReturnPoint, x, 0x00);
ASSERT_OFFSET(ReturnPoint, y, 0x04);
ASSERT_OFFSET(ReturnPoint, area_id, 0x08);
ASSERT_OFFSET(ReturnPoint, pending, 0x0A);
ASSERT_OFFSET(ReturnPoint, facing, 0x0B);
ASSERT_SIZE(ReturnPoint, 0xc);

/* What the save slot list shows of a save, kept in the save block at SaveData.summary: the leader's name (frame
 * offset 0xEA0), the three party portraits (0xEA5), the leader's level (0xEA8), the slot timer (0xEAC) and the
 * leader's experience. The memory card menu reads these bytes from the file with SAVE_AccessFile(..., 0x1C, 0xEA0). */
#define SAVE_SUMMARY_PAD_15_BYTES    3
#define SAVE_SUMMARY_PAD_18_BYTES    4
#define SAVE_UNK_10_BYTES            2
#define SAVE_UNK_18_BYTES            2
#define SAVE_PAD_1B_BYTES            5
#define SAVE_STASHED_PART_TAIL_BYTES 2
#define SAVE_PAD_38_BYTES            0x38
#define SAVE_PAD_72_BYTES            6
#define SAVE_UNK_7F_BYTES            0x11
#define SAVE_PAD_752_BYTES           2
#define SAVE_PAD_C15_BYTES           5
#define SAVE_PAD_C7A_BYTES           2
#define SAVE_PAD_C84_BYTES           0x1C
#define SAVE_PAD_CCE_BYTES           2
#define SAVE_PAD_103C_BYTES          0x74

typedef struct SaveSlotSummary {
    /* 0x00 */ u8        name[CHARACTER_NAME_LENGTH];
    /* 0x05 */ u8        party_order[PARTY_SLOT_COUNT]; /* the three party portraits, the field order ids */
    /* 0x08 */ u8        level;
    /* 0x09 */ u8        window_style;
    /* 0x0A */ u8        window_clut;
    /* 0x0B */ u8        pad_0B;
    /* 0x0C */ GameClock play_clock; /* the slot timer */
    /* 0x10 */ u32       exp;
    /* 0x14 */ u8        event_flag;
    /* 0x15 */ u8        pad_15[SAVE_SUMMARY_PAD_15_BYTES];
    /* 0x18 */ u8        pad_18[SAVE_SUMMARY_PAD_18_BYTES]; /* copied with the rest into the 0x1C-byte slot row */
} SaveSlotSummary;

ASSERT_OFFSET(SaveSlotSummary, party_order, 0x05);
ASSERT_OFFSET(SaveSlotSummary, level, 0x08);
ASSERT_OFFSET(SaveSlotSummary, play_clock, 0x0C);
ASSERT_SIZE(SaveSlotSummary, 0x1C);

/* The persistent game state: SYS_StartFrontend clears it, SAVE_BuildSlotImage copies it to the memory card file
 * payload (file offset 0x200, so the frame-relative offsets of menu/save.h are these plus 0x200) and
 * SAVE_RunLoadRestore copies it back. */
typedef struct SaveData {
    /* 0x000 */ ScenarioState   scene_state; /* a snapshot of g_ScenarioState */
    /* 0x010 */ u8              unk_10[SAVE_UNK_10_BYTES];
    /* 0x012 */ u8              scene_step; /* D_801448EA */
    /* 0x013 */ SceneEventState scene_event;
    /* 0x016 */ u16             scene_event_timer; /* the scene event countdown, in thirtieths of a second */
    /* 0x018 */ u8              unk_18[SAVE_UNK_18_BYTES];
    /* 0x01A */ u8              casino_payout_set; /* g_CasinoPayoutSet */
    /* 0x01B */ u8              pad_1B[SAVE_PAD_1B_BYTES];
    /* 0x020 */ u8              script_vars[SCRIPT_VAR_COUNT]; /* a copy of g_ScriptVars[0..3] */
    /* 0x024 */ u16             area_id;                       /* the area the save resumes in */
    /* 0x026 */ u8              pad_26;
    /* 0x027 */ u8              entry_facing;
    /* 0x028 */ u32             entry_x; /* the party position in the area, 16.16 */
    /* 0x02C */ u32             entry_y;
    /* 0x030 */ u8              stashed_party_ids[PARTY_SLOT_COUNT];  /* D_80144908 */
    /* 0x033 */ u8              stashed_battle_ids[PARTY_SLOT_COUNT]; /* D_8014490B */
    /* 0x036 */ u8              stashed_part_stock_tail[SAVE_STASHED_PART_TAIL_BYTES];
    /* 0x038 */ u8              pad_38[SAVE_PAD_38_BYTES];
    /* 0x070 */ u16             checksum; /* zeroed while the payload is summed, then holds the sum */
    /* 0x072 */ u8              pad_72[SAVE_PAD_72_BYTES];
    /* 0x078 */ s8              message_speed;
    /* 0x079 */ u8              snd_mono;
    /* 0x07A */ u8              window_style; /* the last argument of UI_WindowDraw */
    /* 0x07B */ u8              window_clut;
    /* 0x07C */ u8              bgm_muted;        /* D_80144954 */
    /* 0x07D */ u8              battle_panel_off; /* D_80144955 */
    /* 0x07E */ u8              auto_run;
    /* 0x07F */ u8              unk_7F[SAVE_UNK_7F_BYTES];
    /* 0x090 */ Character       characters[CHAR_INDEX_COUNT];
    /* 0x5B0 */ u8  scene_flag_rows[SCENARIO_COUNT][SCENE_FLAG_ROW_BYTES]; /* the flag bits of each scenario */
    /* 0x650 */ u8  scene_event_flags[SCENE_EVENT_FLAG_BYTES];
    /* 0x678 */ u32 zenny;
    /* 0x67C */ DesertCrossing   desert;
    /* 0x680 */ PartyOrders      party;
    /* 0x688 */ u32              encountered_enemies[BESTIARY_FLAG_WORDS]; /* D_80144F60 */
    /* 0x6A8 */ u32              learned_abilities[ABILITY_FLAG_WORDS];
    /* 0x6C8 */ u32              identified_enemies[BESTIARY_FLAG_WORDS];
    /* 0x6E8 */ GameClock        play_clock;
    /* 0x6EC */ u8               search_spot_flags[SEARCH_SPOT_FLAG_BYTES]; /* D_80144FC4 */
    /* 0x70C */ u8               fish_best_catch[FISHING_RECORD_COUNT];
    /* 0x72C */ u8               chest_flags[CHEST_FLAG_BYTES]; /* D_80145004 */
    /* 0x74C */ u8               emi_loaded_character_index;
    /* 0x74D */ u8               game_flags; /* D_80145025 */
    /* 0x74E */ FishingEquipment fishing_equipment;
    /* 0x751 */ u8               snd_bgm_id;
    /* 0x752 */ u8               pad_752[SAVE_PAD_752_BYTES];
    /* 0x754 */ u32              battle_count;
    /* 0x758 */ u32              total_zenny_earned; /* D_80145030 */
    /* 0x75C */ u32              chests_opened;      /* D_80145034 */
    /* 0x760 */ u32              search_spots_found; /* D_80145038 */
    /* 0x764 */ u32              fishing_sessions;   /* D_8014503C */
    /* 0x768 */ ReturnPoint      return_point;
    /* 0x774 */ u8               inventory_ids[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
    /* 0x974 */ u8               inventory_counts[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
    /* 0xB74 */ u8               vital_item_ids[INV_VITAL_ITEM_SLOTS];
    /* 0xB94 */ u8
        ability_stock[ABILITY_STOCK_SLOT_COUNT]; /* the abilities the party carries unequipped, packed to the front */
    /* 0xC14 */ u8              fishing_rank;    /* D_801454EC */
    /* 0xC15 */ u8              pad_C15[SAVE_PAD_C15_BYTES];
    /* 0xC1A */ u8              world_banner_state;   /* D_801454F2 */
    /* 0xC1B */ u8              master_battle_streak; /* Fahl's 30-battle streak without resting at an inn */
    /* 0xC1C */ u8              battle_ability_cursors[PARTY_SLOT_COUNT][BATTLE_ABILITY_CURSOR_COLS]; /* D_801454F4 */
    /* 0xC25 */ u8              battle_item_category;                                                 /* D_801454FD */
    /* 0xC26 */ u8              battle_item_page;                                                     /* D_801454FE */
    /* 0xC27 */ u8              battle_item_cursor;                                                   /* D_801454FF */
    /* 0xC28 */ u8              battle_target_rows[BATTLE_TARGET_ROW_COUNT][BATTLE_TARGET_COL_COUNT];
    /* 0xC40 */ u8              gene_combos[GENE_COMBO_BYTES]; /* D_80145518 */
    /* 0xC70 */ u32             found_genes; /* bit n set: the dragon gene of picker cell n is found (18 genes) */
    /* 0xC74 */ u8              masters_met[MASTER_FLAG_BYTES];         /* D_8014554C */
    /* 0xC77 */ u8              masters_apprenticed[MASTER_FLAG_BYTES]; /* D_8014554F */
    /* 0xC7A */ u8              pad_C7A[SAVE_PAD_C7A_BYTES];
    /* 0xC7C */ GameClock       celerity_timer;
    /* 0xC80 */ GameClock       bonebreak_timer;
    /* 0xC84 */ u8              pad_C84[SAVE_PAD_C84_BYTES];
    /* 0xCA0 */ SaveSlotSummary summary;
    /* 0xCBC */ u16             input_masks[SAVE_INPUT_MASK_COUNT];
    /* 0xCCE */ u8              pad_CCE[SAVE_PAD_CCE_BYTES];
    /* 0xCD0 */ u32             fairy_group_timers[FAIRY_GROUP_TIMER_COUNT]; /* D_801455A8..D_801455BC */
    /* 0xCE8 */ u16             fairy_visited_area_id;                       /* D_801455C0 */
    /* 0xCEA */ s8              fairy_count;                                 /* fairies living in the village */
    /* 0xCEB */ u8              fairy_job_progress; /* the village job step; the copy shop opens at 0xA */
    /* 0xCEC */ u8              fairy_culture;      /* the village culture level; the fairy code tests it against 7 */
    /* 0xCED */ u8              fairy_job_sum;      /* D_801455C5 */
    /* 0xCEE */ u8              fairy_job_target;   /* D_801455C6 */
    /* 0xCEF */ u8              fairy_return_armed; /* D_801455C7 */
    /* 0xCF0 */ FairyJob        fairy_jobs[FAIRY_JOB_COUNT];
    /* 0xED0 */ u8              fairy_rooms[FAIRY_ROOM_COUNT][FAIRY_ROOM_SLOT_COUNT];
    /* 0xF10 */ u8              fairy_saved_names[FAIRY_JOB_COUNT][FAIRY_NAME_LENGTH]; /* D_801457E8 */
    /* 0x103C */ u8             pad_103C[SAVE_PAD_103C_BYTES];
} SaveData;

ASSERT_OFFSET(SaveData, scene_step, 0x012);
ASSERT_OFFSET(SaveData, scene_event, 0x013);
ASSERT_OFFSET(SaveData, scene_event_timer, 0x016);
ASSERT_OFFSET(SaveData, script_vars, 0x020);
ASSERT_OFFSET(SaveData, area_id, 0x024);
ASSERT_OFFSET(SaveData, entry_facing, 0x027);
ASSERT_OFFSET(SaveData, entry_x, 0x028);
ASSERT_OFFSET(SaveData, entry_y, 0x02C);
ASSERT_OFFSET(SaveData, stashed_party_ids, 0x030);
ASSERT_OFFSET(SaveData, checksum, 0x070);
ASSERT_OFFSET(SaveData, message_speed, 0x078);
ASSERT_OFFSET(SaveData, snd_mono, 0x079);
ASSERT_OFFSET(SaveData, window_style, 0x07A);
ASSERT_OFFSET(SaveData, window_clut, 0x07B);
ASSERT_OFFSET(SaveData, bgm_muted, 0x07C);
ASSERT_OFFSET(SaveData, battle_panel_off, 0x07D);
ASSERT_OFFSET(SaveData, auto_run, 0x07E);
ASSERT_OFFSET(SaveData, characters, 0x090);
ASSERT_OFFSET(SaveData, scene_flag_rows, 0x5B0);
ASSERT_OFFSET(SaveData, scene_event_flags, 0x650);
ASSERT_OFFSET(SaveData, zenny, 0x678);
ASSERT_OFFSET(SaveData, desert, 0x67C);
ASSERT_OFFSET(SaveData, party, 0x680);
ASSERT_OFFSET(SaveData, encountered_enemies, 0x688);
ASSERT_OFFSET(SaveData, play_clock, 0x6E8);
ASSERT_OFFSET(SaveData, search_spot_flags, 0x6EC);
ASSERT_OFFSET(SaveData, fish_best_catch, 0x70C);
ASSERT_OFFSET(SaveData, chest_flags, 0x72C);
ASSERT_OFFSET(SaveData, emi_loaded_character_index, 0x74C);
ASSERT_OFFSET(SaveData, game_flags, 0x74D);
ASSERT_OFFSET(SaveData, fishing_equipment, 0x74E);
ASSERT_OFFSET(SaveData, snd_bgm_id, 0x751);
ASSERT_OFFSET(SaveData, battle_count, 0x754);
ASSERT_OFFSET(SaveData, total_zenny_earned, 0x758);
ASSERT_OFFSET(SaveData, chests_opened, 0x75C);
ASSERT_OFFSET(SaveData, search_spots_found, 0x760);
ASSERT_OFFSET(SaveData, fishing_sessions, 0x764);
ASSERT_OFFSET(SaveData, return_point, 0x768);
ASSERT_OFFSET(SaveData, inventory_ids, 0x774);
ASSERT_OFFSET(SaveData, inventory_counts, 0x974);
ASSERT_OFFSET(SaveData, vital_item_ids, 0xB74);
ASSERT_OFFSET(SaveData, ability_stock, 0xB94);
ASSERT_OFFSET(SaveData, fishing_rank, 0xC14);
ASSERT_OFFSET(SaveData, world_banner_state, 0xC1A);
ASSERT_OFFSET(SaveData, battle_ability_cursors, 0xC1C);
ASSERT_OFFSET(SaveData, battle_item_category, 0xC25);
ASSERT_OFFSET(SaveData, gene_combos, 0xC40);
ASSERT_OFFSET(SaveData, found_genes, 0xC70);
ASSERT_OFFSET(SaveData, masters_met, 0xC74);
ASSERT_OFFSET(SaveData, masters_apprenticed, 0xC77);
ASSERT_OFFSET(SaveData, celerity_timer, 0xC7C);
ASSERT_OFFSET(SaveData, bonebreak_timer, 0xC80);
ASSERT_OFFSET(SaveData, summary, 0xCA0);
ASSERT_OFFSET(SaveData, fairy_group_timers, 0xCD0);
ASSERT_OFFSET(SaveData, fairy_job_progress, 0xCEB);
ASSERT_OFFSET(SaveData, fairy_culture, 0xCEC);
ASSERT_OFFSET(SaveData, fairy_job_sum, 0xCED);
ASSERT_OFFSET(SaveData, fairy_return_armed, 0xCEF);
ASSERT_OFFSET(SaveData, fairy_jobs, 0xCF0);
ASSERT_OFFSET(SaveData, fairy_saved_names, 0xF10);
ASSERT_SIZE(SaveData, SAVE_BLOCK_SIZE);

/* g_SaveCardStatus holds a CardEvent (0 to 4) from the card driver. */
enum {
    SAVE_WRITE_STATUS_NO_FILE       = 5,  /* GAME_TEXT_NO_SAVE_FILE */
    SAVE_WRITE_STATUS_WRITE_FAILED  = 6,  /* the write ended in a card error */
    SAVE_WRITE_STATUS_FORMAT_FAILED = 7,  /* the card format failed */
    SAVE_WRITE_STATUS_SAVED         = 8,  /* GAME_TEXT_SAVE_COMPLETE */
    SAVE_WRITE_STATUS_FORMATTED     = 9,  /* GAME_TEXT_INIT_COMPLETE */
    SAVE_WRITE_STATUS_CREATED       = 10, /* a new file was saved */
};

enum {
    SAVE_LOAD_STATUS_LOADED       = 5, /* the load verified; the slots show */
    SAVE_LOAD_STATUS_NO_FILE      = 6, /* the card directory has no save file */
    SAVE_LOAD_STATUS_BAD_CHECKSUM = 7, /* the loaded file failed its checksum */
    SAVE_LOAD_STATUS_NO_CARD      = 8, /* neither port holds a usable card */
};

/* D_801448D8 */
extern SaveData g_SaveData;

/* Memory card icon palette and 16x16 4bpp frame, copied as fixed blocks into the card header. */
#define SAVE_ICON_CLUT_SIZE 0x20
#define SAVE_ICON_SIZE      0x80

typedef struct SaveIconClut {
    u8 bytes[SAVE_ICON_CLUT_SIZE];
} SaveIconClut;

ASSERT_OFFSET(SaveIconClut, bytes, 0x00);
ASSERT_SIZE(SaveIconClut, SAVE_ICON_CLUT_SIZE);

typedef struct SaveIcon {
    u8 bytes[SAVE_ICON_SIZE];
} SaveIcon;

ASSERT_OFFSET(SaveIcon, bytes, 0x00);
ASSERT_SIZE(SaveIcon, SAVE_ICON_SIZE);

/* PsyQ software and hardware memory-card event descriptors opened by SYS_InitCard. */
typedef struct SysCardEvents {
    s32 software_io;      /* 0x00 */
    s32 software_timeout; /* 0x04 */
    s32 software_new;     /* 0x08 */
    s32 software_error;   /* 0x0C */
    s32 hardware_io;      /* 0x10 */
    s32 hardware_timeout; /* 0x14 */
    s32 hardware_error;   /* 0x18 */
} SysCardEvents;

ASSERT_OFFSET(SysCardEvents, hardware_io, 0x10);
ASSERT_SIZE(SysCardEvents, 0x1C);

#endif
