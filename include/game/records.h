#ifndef GAME_RECORDS_H
#define GAME_RECORDS_H

#include "types.h"
#include "sys/actor.h"
#include "sys/task.h"
#include "common/fixed.h"
#include "common/geometry.h"

/* Counts, row sizes and array lengths of the fixed game tables, in the units
 * the loaders use. The loaders and the menu/party code index these; the record
 * types live beside their subsystem: character, item, ability, enemy, gene and
 * fairy. */

/* The field slot table at 0x80143FC8: 20 rows of 0x74 bytes. A slot is claimed
 * by Actor_FindFreeSpawned, filled by Actor_Create and PlChar_SpawnActor, and
 * cleared by Actor_Free(s). The frontend cues, the staged scene objects and
 * the area030 fishing actors all use the same rows. The position words are the
 * same 16.16 coordinates as the field actor's (sys/actor.h): the
 * ground height from Area_HeightSample sits in the halfword at +0x3E.
 *
 * The allocator's result is the actor slot. Callers test it against 0xFF for none. No retail string names the table. */
#define ACTOR_SLOT_SIZE                0x74
#define ACTOR_SLOT_COUNT               20

/* Lengths of the arrays inside the records. */
#define PARTY_SLOT_COUNT               3
#define CHARACTER_NAME_LENGTH          5
#define ITEM_NAME_LENGTH               12
#define ABILITY_NAME_LENGTH            12
#define SHOP_STOCK_MAX                 11
#define MANILLO_FISH_COUNT             3
#define MANILLO_TRADE_COUNT            10
#define MANILLO_TRADE_ROW_COUNT        55
#define MANILLO_SHOP_COUNT             17
#define CHARACTER_ACCESSORY_COUNT      2
#define CHARACTER_ABILITY_COUNT        10  /* per ability class: healing, assist, attack, skill */
#define ABILITY_STOCK_SLOT_COUNT       128 /* the abilities the party carries unequipped (SaveData.ability_stock) */
#define CHARACTER_LEVEL_MODIFIER_COUNT 6
#define MASTER_SKILL_COUNT             6
#define ENEMY_NAME_LENGTH              8
#define ENEMY_AI_PARAMETER_COUNT       7
#define ENEMY_SKILL_COUNT              8
#define ENEMY_AI_COUNT                 4
#define ENCOUNTER_ENEMY_COUNT          8

#define MASTER_COUNT                   17

#define FAIRY_GIFT_COUNT               20
#define FAIRY_EXPLORE_COUNT            48

#define ITEM_COUNT                     92
#define WEAPON_COUNT                   83
#define ARMOR_COUNT                    68
#define ACCESSORY_COUNT                52
#define VITAL_ITEM_COUNT               16
#define SHOP_COUNT                     40
#define ABILITY_COUNT                  228
#define LEVEL_GROWTH_CHARACTER_COUNT   7
#define LEVEL_GROWTH_LEVEL_COUNT       99

#define PARTY_RECORD_STRIDE            0xa4
#define MASTER_SKILLS_STRIDE           0x0c
#define MASTER_STATS_STRIDE            0x06
#define ENEMY_STRIDE                   0x88
#define ENCOUNTER_STRIDE               0x09
#define CHEST_STRIDE                   0x03
#define FAIRY_STRIDE                   0x09
#define MANILLO_ITEM_STRIDE            0x08
#define MANILLO_STOCK_STRIDE           0x0a
#define FAIRY_GIFT_STRIDE              0x04
#define FAIRY_EXPLORE_STRIDE           0x02
#define ITEM_STRIDE                    0x12
#define VITAL_ITEM_STRIDE              0x10
#define WEAPON_STRIDE                  0x18
#define ARMOR_STRIDE                   0x16
#define ACCESSORY_STRIDE               0x14
#define SHOP_STRIDE                    0x17
#define ABILITY_STRIDE                 0x14
#define LEVEL_STRIDE                   0x08

/* The SpawnedActor.type values that have a named handler in g_ActorTypes. */
typedef enum ActorType {
    ACTOR_TYPE_ROCK         = 0x17, /* a rock the personal action kicks */
    ACTOR_TYPE_BLOCK        = 0x30, /* a block Garr pushes */
    ACTOR_TYPE_FACING_CHECK = 0x3A,
} ActorType;

#define SPAWNED_ACTOR_PAD_25_BYTES 2
#define SPAWNED_ACTOR_PAD_2A_BYTES 2
#define SPAWNED_ACTOR_PAD_32_BYTES 2
#define SPAWNED_ACTOR_PAD_40_BYTES 0x0A
#define SPAWNED_ACTOR_PAD_60_BYTES 4
#define SPAWNED_ACTOR_PAD_70_BYTES 4

typedef struct SpawnedActor {
    TaskHeader header;       /* 0x00 */
    u8         sub_step;     /* 0x03 */
    u8         slot_index;   /* 0x04 */
    u8         type;         /* 0x05 actor type: 0x0F/0x10/0x1E/0x32/0x69; handler index; accessory count */
    u8         area_slot;    /* 0x06 area id in area030; slot index in game00 */
    u8         owner_slot;   /* 0x07 */
    u8         direction;    /* 0x08 */
    u8         layer;        /* 0x09 layer: 0x20/0x40/0x60/0x90/0xFF */
    u8         counter;      /* 0x0A */
    u8         link;         /* 0x0B index of the linked slot */
    s32        vx;           /* 0x0C x velocity the spawned record starts with */
    s32        selection;    /* 0x10 frontend selection */
    s32        vz;           /* 0x14 */
    s32        counter_18;   /* 0x18 */
    s32        counter_1C;   /* 0x1C */
    s32        gravity;      /* 0x20 - seeded with 0x500000 */
    u8         active_flags; /* 0x24 */
    u8         pad_25[SPAWNED_ACTOR_PAD_25_BYTES]; /* 0x25-0x26 */
    u8         clut_select;                        /* 0x27 */
    u8         palette_8bit;                       /* 0x28 */
    u8         draw_layer;                         /* 0x29 cleared when the slot is rebuilt */
    u8         pad_2A[SPAWNED_ACTOR_PAD_2A_BYTES]; /* 0x2A-0x2B */
    u16        script_section;                     /* 0x2C */
    s16        screen_x;                           /* 0x2E HUD banner and marker screen x */
    s16        screen_y;                           /* 0x30 HUD banner and marker screen y */
    u8         pad_32[SPAWNED_ACTOR_PAD_32_BYTES]; /* 0x32-0x33 */
    Coord3     pos;                                /* 0x34 world position */
    u8         pad_40[SPAWNED_ACTOR_PAD_40_BYTES]; /* 0x40-0x49 */
    u8         anim_delay;                         /* 0x4A */
    u8         script_record;                      /* 0x4B */
    void*      sprite_section;                     /* 0x4C */
    u8*        script;                             /* 0x50 */
    ActorRange range_54;                           /* 0x54 */
    u16        script_pc;                          /* 0x58 */
    u16        frame_cells;                        /* 0x5A */
    ActorTint  tint;                               /* 0x5C */
    u8         pad_60[SPAWNED_ACTOR_PAD_60_BYTES]; /* 0x60-0x63 */
    Angle3     camera_angle;                       /* 0x64 */
    u8         pad_70[SPAWNED_ACTOR_PAD_70_BYTES]; /* 0x70-0x73 */
} SpawnedActor;

ASSERT_OFFSET(SpawnedActor, header, 0x00);
ASSERT_OFFSET(SpawnedActor, type, 0x05);
ASSERT_OFFSET(SpawnedActor, layer, 0x09);
ASSERT_OFFSET(SpawnedActor, vx, 0x0C);
ASSERT_OFFSET(SpawnedActor, selection, 0x10);
ASSERT_OFFSET(SpawnedActor, gravity, 0x20);
ASSERT_OFFSET(SpawnedActor, script_section, 0x2C);
ASSERT_OFFSET(SpawnedActor, pos, 0x34);
ASSERT_PSX_OFFSET(SpawnedActor, tint, 0x5C);
ASSERT_PSX_OFFSET(SpawnedActor, camera_angle, 0x64);
ASSERT_PSX_SIZE(SpawnedActor, ACTOR_SLOT_SIZE);
DECOMP_STATIC_ASSERT(SpawnedActor_script_parity,
                     DECOMP_OFFSETOF(SpawnedActor, script) == DECOMP_OFFSETOF(Actor, script));
DECOMP_STATIC_ASSERT(SpawnedActor_tint_parity, DECOMP_OFFSETOF(SpawnedActor, tint) == DECOMP_OFFSETOF(Actor, tint));
DECOMP_STATIC_ASSERT(SpawnedActor_camera_angle_parity,
                     DECOMP_OFFSETOF(SpawnedActor, camera_angle) == DECOMP_OFFSETOF(Actor, angle));

/* D_80143FC8 */
extern SpawnedActor g_SpawnedActors[ACTOR_SLOT_COUNT];

#endif
