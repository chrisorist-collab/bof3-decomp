#ifndef AREA_FISHING_H
#define AREA_FISHING_H

/* The fishing tables:
 *
 * | Table | Address | Record | Rows | Reader |
 * | --- | --- | ---: | ---: | --- |
 * | rod table | `0x801E2914` (base `-46*10` = `0x801E2748`) | 10 bytes | 6 | `emi/world00/area030/04@0x801DDE2C` |
 * | lure table | `0x801E2950` (base `-28*20` = `0x801E2720`) | 20 bytes | 18 | `emi/world00/area030/04@0x801DDE2C` |
 * | pond rows | `0x80146888` | 0x98 bytes | 30 | `emi/world00/area030/04@0x801DBBAC`, `@0x801E026C`, `@0x801DE5EC` |
 * | caught-fish bytes | `0x80144FE4` | 1 byte | — | `emi/world00/area030/04@0x801D5048`, `@0x801D4884`, `@0x801DB554` |
 *
 * A pond is an entity-table record (`include/sys/actor.h`, 30 records at `0x80146888`); the fishing code reads the
 * stamina, facing and fish bytes of each. "Pond" is a community name, not a retail string.
 */

#include "types.h"

/*
 * Fishing state. The rod table holds 6 rows (ACCESSORY_WOODEN_ROD..ACCESSORY_MASTERS_ROD,
 * pre-biased by -46 * 10) and the lure table holds 18 rows (ACCESSORY_WORM..ACCESSORY_DING_FROG,
 * pre-biased by -28 * 20), read by Fishing_SelectGear. Record fields:
 * @source: wiki:data/field#fairy-village-and-fishing.
 */

/* The equipped lure, how many of it are held, and the equipped rod. */
typedef struct FishingEquipment {
    /* 0x00 */ u8 lure_id;    /* accessory id; its row is the FISHING_LURE_STRIDE entry of the lure table */
    /* 0x01 */ u8 lure_count; /* lures held; Item_Count adds it to the lure's item count */
    /* 0x02 */ u8 rod_id;     /* accessory id; its row is the FISHING_ROD_STRIDE entry of the rod table */
} FishingEquipment;

ASSERT_OFFSET(FishingEquipment, lure_id, 0x00);
ASSERT_OFFSET(FishingEquipment, lure_count, 0x01);
ASSERT_OFFSET(FishingEquipment, rod_id, 0x02);
ASSERT_SIZE(FishingEquipment, 0x03);

#define FISHING_RECORD_COUNT               32 /* func_801E0B6C walks all 32 bytes */
/* [inferred] the six rod accessories, ids 46 to 51; no code bounds the rod selector. */
#define FISHING_ROD_STRIDE                 0x0a
#define FISHING_LURE_STRIDE                0x14

/* Lure rows are 20 bytes. The notes span the three float-rate groups as
 * `+1..3`, `+4..7`, and `+8..11` while calling each a 16-bit value, so the
 * groups keep their byte spans and their widths stay unresolved. */
#define FISHING_LURE_IDLE_FLOAT_OFFSET     0x01u
#define FISHING_LURE_REELING_FLOAT_OFFSET  0x04u
#define FISHING_LURE_SIDEWAYS_FLOAT_OFFSET 0x08u

/* Rod table row; every field is one byte (@source: wiki:data/field#fairy-village-and-fishing). */
typedef struct FishingRod {
    u8 cast_power_speed;
    u8 cast_sweep_direction; /* 0 linear bidirectional, 1 linear
                                   unidirectional, 2 quadratic bidirectional */
    u8 max_distance;         /* half the value in metres */
    u8 reel_cursor_size;
    s8 cursor_return_speed;
    s8 cursor_left_speed;
    s8 cursor_right_speed;
    s8 cursor_fast_return_speed;
    u8 snap_left_tension;
    u8 snap_right_tension;
} FishingRod;

ASSERT_OFFSET(FishingRod, cast_power_speed, 0x00);
ASSERT_OFFSET(FishingRod, cast_sweep_direction, 0x01);
ASSERT_OFFSET(FishingRod, max_distance, 0x02);
ASSERT_OFFSET(FishingRod, reel_cursor_size, 0x03);
ASSERT_OFFSET(FishingRod, cursor_return_speed, 0x04);
ASSERT_OFFSET(FishingRod, cursor_left_speed, 0x05);
ASSERT_OFFSET(FishingRod, cursor_right_speed, 0x06);
ASSERT_OFFSET(FishingRod, cursor_fast_return_speed, 0x07);
ASSERT_OFFSET(FishingRod, snap_left_tension, 0x08);
ASSERT_OFFSET(FishingRod, snap_right_tension, 0x09);
ASSERT_SIZE(FishingRod, FISHING_ROD_STRIDE);

typedef struct FishingLure {
    u8 unk_00;
    u8 idle_float[3];
    u8 reeling_float[4];
    u8 sideways_float[4];
    u8 unk_0C[8];
} FishingLure;

ASSERT_OFFSET(FishingLure, idle_float, FISHING_LURE_IDLE_FLOAT_OFFSET);
ASSERT_SIZE(FishingLure, FISHING_LURE_STRIDE);
ASSERT_OFFSET(FishingLure, reeling_float, FISHING_LURE_REELING_FLOAT_OFFSET);
ASSERT_OFFSET(FishingLure, sideways_float, FISHING_LURE_SIDEWAYS_FLOAT_OFFSET);

/* The trades the fishing shop offers: the item the player gets for the fish it asks for. */
#define FISHING_TRADE_FISH_COUNT 3

/* The two bytes of FishingTrade.give. */
typedef enum FishingTradeGive {
    FISHING_TRADE_GIVE_ID,
    FISHING_TRADE_GIVE_CATEGORY,
} FishingTradeGive;

/* The two runs of FishingTrade.need: the fish ids from ITEM_JELLYFISH (GAME_NONE after the last), then their counts. */
typedef enum FishingTradeNeed {
    FISHING_TRADE_NEED_FISH,
    FISHING_TRADE_NEED_COUNT,
} FishingTradeNeed;

typedef struct FishingTrade {
    /* 0x00 */ u8 give[2];
    /* 0x02 */ u8 need[2][FISHING_TRADE_FISH_COUNT];
} FishingTrade;

ASSERT_OFFSET(FishingTrade, need, 0x02);
ASSERT_SIZE(FishingTrade, 0x08);

#endif
