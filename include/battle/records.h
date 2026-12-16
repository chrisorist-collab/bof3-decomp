#ifndef BATTLE_RECORDS_H
#define BATTLE_RECORDS_H

/* The battle records that the two battle overlays (emi/battle/battle/03
 * and emi/battle/battle/15) declare alike: one definition per record, here,
 * so the two overlays read the same bytes through the same members.
 *
 * Both overlays declare these globals with these types, so the same objects
 * are read through the same members and not through two look-alikes.
 *
 *   g_Battle.action   BattleAction *        battle family header (src/overlays/battle/battle.h)
 *   g_EncounterEnemies   EncounterEnemy[]   battle/battle/15 image header, etc/game/00 image header
 *   D_801ED9B0   PanelOwner[]  battle family header (src/overlays/battle/battle.h)
 *   g_AbilityTraits   BattleSelectionType[]    battle family header (src/overlays/battle/battle.h)
 *
 * Where the two overlays name one member differently, the retail access
 * decides: the comment on each member records which unit reads it. */

#include "battle/handlers.h"
#include "match/match.h"
#include "common/callback.h"
#include "common/fixed.h"
#include "common/geometry.h"
#include "game/character.h"
#include "game/enemy.h"
#include "game/gene.h"
#include "game/records.h"
#include "game/state.h"
#include "menu/panel.h"
#include "sys/actor.h"
#include "types.h"
#include "sys/task.h"

/* The signed stat modifier bytes an enemy battler carries from +0x108. */
#define ENEMY_STAT_MULTIPLIER_COUNT     8
#define BATTLE_EFFECT_COUNT             48
#define BATTLE_ENEMY_SLOT_COUNT         8
#define BATTLE_CALC_STATS_COUNT         2
#define BATTLE_COMMAND_SLOT_COUNT       6
#define BATTLE_PANEL_WIDTH_COUNT        7
#define BATTLE_TURN_SLOT_COUNT          (PARTY_SLOT_COUNT + BATTLE_ENEMY_SLOT_COUNT)
#define BATTLE_TURN_PRIORITY_TIER_COUNT 6
#define BATTLE_SIDE_COUNT               2

/* The enemy battler work record (stride 0x118 at 0x801EB630).
 *
 * Both battle overlays declare g_BattleEnemyBattlers as EnemyBattler and read the same
 * table, so this is one record: the union of both overlays' halves.
 *
 * The cells from +0x06 to +0x5F are the ones the slot setup (Battle_InitEnemy
 * and Battle_AddEnemy) clears when it arms an enemy slot; their widths follow
 * those accesses. No reader names them yet, so they keep the address names. */

/* Ask whether the battler's status word carries the flag, a STATUS_* value or a mask. */
#define HAS_STATUS(battler, flag)       (((battler).chr.status & (flag)) != 0)

/* Increment the current effect's tint counter, reset on wrap, and update the palette tint. */
#define EFFECT_DIM_UP()                                      \
    PartyMember* work;                                       \
    work = SELF(PartyMember);                                \
    work->arg.count++;                                       \
    if (work->arg.count == 0) {                              \
        Effect_Reset();                                      \
    }                                                        \
    Area_PaletteUpdateTint((s8)SELF(PartyMember)->arg.count)

/* The active battler's row. Each battle overlay declares the active-battler
 * byte itself, so the macro expands where it is used. */
#define BATTLE_ACTIVE_PARTY             (g_Game.members[g_Battle.active_battler])

/* Record behind the g_Battle.action cell; +0x01 is the action type and +0x02 the action id. */
#define BATTLE_ACTION_PAD_00_BYTES      1
#define BATTLE_ACTION_PAD_04_BYTES      4
#define ENCOUNTER_ENEMY_PAD_02_BYTES    2
#define BATTLE_SELECTION_TYPE_PAD_BYTES 0x12
#define BATTLE_EFFECT_PAD_25_BYTES      2
#define BATTLE_EFFECT_PAD_2A_BYTES      4
#define BATTLE_EFFECT_PAD_40_BYTES      8
#define BATTLE_EFFECT_PAD_49_BYTES      2
#define BATTLE_EFFECT_PAD_5A_BYTES      2
#define BATTLE_EFFECT_PAD_64_BYTES      0x10
#define ENEMY_BATTLER_PAD_09_BYTES      0x3
#define ENEMY_BATTLER_PAD_25_BYTES      0x4
#define ENEMY_BATTLER_PAD_2A_BYTES      0x1
#define ENEMY_BATTLER_PAD_2C_BYTES      0x2
#define ENEMY_BATTLER_PAD_40_BYTES      0x8
#define ENEMY_BATTLER_PAD_49_BYTES      0x2
#define ENEMY_BATTLER_PAD_60_BYTES      0x14
#define ENEMY_BATTLER_PAD_F2_BYTES      2
#define ENEMY_BATTLER_PAD_110_BYTES     2
#define ENEMY_BATTLER_PAD_116_BYTES     0x2
#define BATTLE_RANGE_PAD_00_BYTES       0x08
#define BATTLE_RANGE_PAD_0A_BYTES       0x02
#define BATTLE_RANGE_PAD_14_BYTES       0x1A
#define BATTLE_RANGE_PAD_3C_BYTES       2
#define BATTLE_DROP_SLOT_COUNT          16
#define BATTLE_OUTCOME_PAD_06_BYTES     2
#define BATTLE_STATE_PAD_25_BYTES       3
#define BATTLE_STATE_PAD_29_BYTES       3
#define BATTLE_STATE_PAD_37_BYTES       11
#define BATTLE_STATE_UNK_84_BYTES       16
#define BATTLE_STATE_PAD_B5_BYTES       7
#define BATTLE_STATE_PAD_D6_BYTES       2
#define BATTLE_STATE_PAD_DB_BYTES       3
#define BATTLE_TARGET_SLOT_COUNT        6
#define GENE_COMBO_SLOT_COUNT           12
#define BATTLE_ENEMIES_SPAN_BYTES       0xA20

typedef struct BattleAction {
    u8  pad_00[BATTLE_ACTION_PAD_00_BYTES];
    u8  type; /* +0x01 mirrors g_Battle.action_type */
    u16 ability_id;
    u8  pad_04[BATTLE_ACTION_PAD_04_BYTES];
    u8  drain_flags; /* +0x08 step byte: Battle_DrainHP sets 1, Battle_DrainAP sets 2 */
    u8  pad_09;
} BattleAction;

ASSERT_OFFSET(BattleAction, type, 0x01);

ASSERT_OFFSET(BattleAction, ability_id, 0x02);
ASSERT_OFFSET(BattleAction, drain_flags, 0x08);
ASSERT_SIZE(BattleAction, 0x0A);

/* One 16-byte active or target battler slot swapped on a reprisal turn. */
typedef struct BattleActorSlot {
    u8                  battler;
    u8                  action_type;
    s16                 screen_x;
    s16                 screen_y;
    s16                 screen_depth;
    struct PartyMember* actor;
    BattleAction*       action;
} BattleActorSlot;

ASSERT_PSX_SIZE(BattleActorSlot, 0x10);

/* One entry of the candidate table at 0x801463DC: eight rows of 0x0C bytes
 * that the game overlay fills before a wild encounter and the battle overlay
 * walks to place the enemy.
 *
 *   emi/etc/game/00 Area_EncounterRollEnemies   writes the id at +0x01 and the live flag
 *                                    at +0x00
 *   emi/etc/game/00 Area_EncounterPlaceEnemies   writes the encounter position at +0x04
 *                                    and +0x08
 *   emi/battle/battle/15 Battle_InitEnemies reads all three and hands the id, the
 *                                    x and the y to Battle_InitEnemy
 *
 * The id is the index of one 0x88-byte enemy record (Battle_InitEnemy reads
 * &D_800E405E + id * 0x88), so +0x01 is that index and 0xFF means none. */
typedef struct EncounterEnemy {
    u8      active; /* 0x00 - set by the game overlay, cleared when the candidate is out of reach */
    u8      id;     /* 0x01 - the enemy-record index; 0xFF means none */
    u8      pad_02[ENCOUNTER_ENEMY_PAD_02_BYTES];
    Offset2 pos; /* 0x04 encounter position, 16.16 */
} EncounterEnemy;

ASSERT_OFFSET(EncounterEnemy, id, 0x01);
ASSERT_OFFSET(EncounterEnemy, pos, 0x04);
ASSERT_SIZE(EncounterEnemy, 0x0C);

/* One entry of the selection-type table at 0x801CA71C: a mask halfword and the rest of the 0x14-byte row, which battle/battle/15 reads byte by byte. */
typedef struct BattleSelectionType {
    u16 mask;
    u8  pad_02[BATTLE_SELECTION_TYPE_PAD_BYTES];
} BattleSelectionType;

ASSERT_OFFSET(BattleSelectionType, mask, 0x00);
ASSERT_SIZE(BattleSelectionType, 0x14);
/* D_801CA71C */
FAKE_ALIAS_DECL(volatile BattleSelectionType g_AbilityTraits[ABILITY_COUNT]);

/* The word at +0x60 of a queued slot. battle/battle/15 stores the action's target
 * index there (Battle_QueueActionEffect) and battle/battle/03 reads the low halfword of it to
 * draw the capture count (Battle_UpdateDamageNumber loads it with `lhu` and hands it to
 * func_801D9684), so the cell carries both widths. */
typedef union BattleTargetIndex {
    s32 target_index;  /* the action's target index, as battle/battle/15 stores it */
    u16 capture_count; /* the low halfword, as battle/battle/03 draws it */
} BattleTargetIndex;

ASSERT_SIZE(BattleTargetIndex, 0x4);

/* What a queued effect acts on: a party or enemy battler, another effect, or a payload address. */
typedef union BattleEffectTarget {
    struct PartyMember*  party;
    struct EnemyBattler* enemy;
    struct BattleEffect* effect;
    u8*                  bytes;
    uptr                 address;
} BattleEffectTarget;

ASSERT_PSX_SIZE(BattleEffectTarget, 0x4);

/* The byte at +0x07 of an effect slot: what a damage number slot draws, or the sound a hit slot plays. */
typedef union BattleEffectDetail {
    u8 label;
    u8 sound;
} BattleEffectDetail;

ASSERT_SIZE(BattleEffectDetail, 1);

/* The byte a spawner sets for its effect: the count it starts at, or the row of a menu panel; on a battler's home row it is the signed sway of a confused battler, -11 to 12. */
typedef union BattleEffectArg {
    u8 count;
    u8 row;
    s8 sway;
} BattleEffectArg;

ASSERT_SIZE(BattleEffectArg, 1);

/* One queued action slot of the table at 0x801EC330 (stride 0x78). */
typedef struct BattleEffect {
    TaskHeader         header; /* 0x00 */
    BattleTaskSubStep  sub;    /* +0x03 */
    BattleTaskSelector pick;   /* +0x04 */
    u8 effect_type; /* +0x05 the effect's type: picks its routine in the mode's effect table; Battle_AllocEffect stores it */
    u8 slot_mode; /* +0x06 the mode of the slot: picks the table that runs it; Battle_AllocEffect stores it */
    BattleEffectDetail detail; /* +0x07 */
    u8                 facing; /* +0x08 the facing of the battler the effect follows */
    BattleEffectArg    arg;
    u8                 timer; /* +0x0A */
    BattlerParam       param; /* +0x0B */
    s32                vars
        [BATTLER_VAR_COUNT]; /* +0x0C the cells of the routine that owns the effect; each routine uses them for its own purpose */
    u8       active_flags; /* +0x24 the task's ActorActiveFlags byte; magic064 sets 0x88 on the effects it queues */
    u8       pad_25[BATTLE_EFFECT_PAD_25_BYTES];
    u8       palette; /* +0x27 the palette row a damage number draws with */
    u8       palette_8bit;
    u8       action_step; /* +0x29 Battle_StartBattlerGhosts stores an action step here */
    u8       pad_2A[BATTLE_EFFECT_PAD_2A_BYTES];
    s16      screen_x;
    s16      screen_y;
    u16      depth;
    WorldPos pos; /* +0x34 x, y and z; bmagic stores the z span halfword (+0x3E) */
    u8       pad_40[BATTLE_EFFECT_PAD_40_BYTES];
    u8       scale_flag;
    u8       pad_49[BATTLE_EFFECT_PAD_49_BYTES];
    u8       cell_index;        /* +0x4B the panel cell index battle/battle/15 stores */
    struct PartyMember* linked; /* +0x4C a linked battle task; magic078 hands its phase to it through param */
    u8*                 script;
    s8*                 range_54;
    u16                 script_pc;
    u8                  pad_5A[BATTLE_EFFECT_PAD_5A_BYTES];
    ActorTint           tint;         /* +0x5C Battle_StartBattlerGhosts clears it */
    BattleTargetIndex   target_index; /* +0x60 the target index: a word, a low halfword */
    u8                  pad_64[BATTLE_EFFECT_PAD_64_BYTES];
    BattleEffectTarget  target; /* +0x74 the battler the effect acts on */
} BattleEffect;

ASSERT_OFFSET(BattleEffect, detail, 0x07);
ASSERT_OFFSET(BattleEffect, facing, 0x08);
ASSERT_OFFSET(BattleEffect, vars, 0x0C);
ASSERT_OFFSET(BattleEffect, active_flags, 0x24);
ASSERT_OFFSET(BattleEffect, screen_x, 0x2E);
ASSERT_OFFSET(BattleEffect, screen_y, 0x30);
ASSERT_OFFSET(BattleEffect, depth, 0x32);
ASSERT_OFFSET(BattleEffect, pos, 0x34);
ASSERT_PSX_OFFSET(BattleEffect, script_pc, 0x58);
ASSERT_PSX_SIZE(BattleEffect, 0x78);
DECOMP_STATIC_ASSERT(BattleEffect_script_parity,
                     DECOMP_OFFSETOF(BattleEffect, script) == DECOMP_OFFSETOF(Actor, script));
DECOMP_STATIC_ASSERT(BattleEffect_tint_parity, DECOMP_OFFSETOF(BattleEffect, tint) == DECOMP_OFFSETOF(Actor, tint));
DECOMP_STATIC_ASSERT(BattleEffect_target_index_parity,
                     DECOMP_OFFSETOF(BattleEffect, target_index) == DECOMP_OFFSETOF(Actor, screen_depth));

/* The effect_type of a magic effect (slot mode 1): the index into g_BattleMagicEffectStepHandlers of the routine that runs it. */
typedef enum BMagicEffectType {
    BMAGIC_EFFECT_SUPER_COMBO        = 1,
    BMAGIC_EFFECT_NOTING             = 3,
    BMAGIC_EFFECT_WHELP_BREATH       = 15,
    BMAGIC_EFFECT_FLARE              = 22,
    BMAGIC_EFFECT_INTIMIDATE         = 24,
    BMAGIC_EFFECT_SKILL_STRIKE       = 31,
    BMAGIC_EFFECT_SHIELD             = 34,
    BMAGIC_EFFECT_CHARGE_FLYING_KICK = 35,
    BMAGIC_EFFECT_FIREBLAST          = 40,
    BMAGIC_EFFECT_SIMOON             = 45,
    BMAGIC_EFFECT_EBONFIRE           = 52,
    BMAGIC_EFFECT_WALL_OF_FIRE       = 54,
    BMAGIC_EFFECT_INFLUENCE          = 57,
    BMAGIC_EFFECT_COUNTER            = 62,
    BMAGIC_EFFECT_BONE_DANCE         = 65,
    BMAGIC_EFFECT_ACCESSION          = 68,
    BMAGIC_EFFECT_SHADOW_BREATH      = 78,
    BMAGIC_EFFECT_MAGIC_BALL         = 81,
    BMAGIC_EFFECT_SACRIFICE          = 85,
    BMAGIC_EFFECT_GLOOM              = 88,
    BMAGIC_EFFECT_METEOR_STRIKE      = 95,
    BMAGIC_EFFECT_COMBUSTION         = 96,
    BMAGIC_EFFECT_TEMPTATION         = 101,
    BMAGIC_EFFECT_KAISER_BREATH      = 105
} BMagicEffectType;

/* Battle effect work records (stride 0x78). */
extern BattleEffect g_BattleEffects[BATTLE_EFFECT_COUNT];

ASSERT_OFFSET(BattleEffect, effect_type, 0x05);
ASSERT_OFFSET(BattleEffect, palette, 0x27);
ASSERT_OFFSET(BattleEffect, action_step, 0x29);
ASSERT_OFFSET(BattleEffect, cell_index, 0x4B);
ASSERT_PSX_OFFSET(BattleEffect, linked, 0x4C);
ASSERT_PSX_OFFSET(BattleEffect, tint, 0x5C);
ASSERT_PSX_OFFSET(BattleEffect, target_index, 0x60);
ASSERT_PSX_OFFSET(BattleEffect, target, 0x74);

/* Stats of the two battlers a damage calculation reads. */
/* D_801EC2E8 */
extern Stats g_BattleCalcStats[BATTLE_CALC_STATS_COUNT];

/* The cell at +0x0A of a battle panel task. battle/battle/03 reads it as the
 * selected battler slot (the row index is slot - 3) and battle/battle/15 reads it
 * as the panel's slide mode (0 moves the panel right), so the cell carries
 * both readings. */
typedef union BattlePanelSelection {
    u8 slot;
    u8 mode;
} BattlePanelSelection;

ASSERT_SIZE(BattlePanelSelection, 0x1);

/* The battle panel entries at 0x80148332: one 0x24-byte entry a panel, which
 * battle/battle/03 opens and bmagic/magic151/03 fills. The base symbol is the
 * table's first byte, so the fields start at +0. */
typedef struct BattlePanel {
    u8  mode_00; /* +0x00 panel mode; Battle_OpenPanels writes 5 and 7 */
    u8  state;   /* +0x01 mirrors MenuPanelTask.state */
    s16 x_02;    /* +0x02 panel x */
    s16 y_04;    /* +0x04 panel y */
    u8  w;       /* +0x06 frame width in 8-pixel tiles */
    u8  h;       /* +0x07 frame height in 8-pixel tiles */
    u8  battler; /* +0x08 the battler the entry belongs to */
    u8  pad_09[sizeof(MenuPanelTask) - 0x09];
} BattlePanel;

ASSERT_OFFSET(BattlePanel, x_02, 0x02);
ASSERT_OFFSET(BattlePanel, y_04, 0x04);
ASSERT_OFFSET(BattlePanel, battler, 0x08);
ASSERT_PSX_SIZE(BattlePanel, 0x24);

/* The enemy script routine; mode 0, 1 or 2 selects the phase. */
typedef void (*EnemyScriptCallback)(s32 mode);

typedef struct EnemyBattler {
    TaskHeader header; /* 0x00 */
    u8         sub_step;
    u8         pick;
    u8         slot;      /* +0x05 battler slot; Battle_InitEnemy stores slot + 3 here */
    u8         unk_06;    /* +0x06 cleared when the slot is armed */
    u8         fade_slot; /* +0x07 cleared when the slot is armed */
    u8         facing;    /* +0x08 the battle index with its low bit flipped */
    u8         pad_09[ENEMY_BATTLER_PAD_09_BYTES];
    s32        vx;                    /* +0x0C cleared when the slot is armed */
    s32        vy;                    /* +0x10 cleared when the slot is armed */
    s32        vz;                    /* +0x14 cleared when the slot is armed */
    s32        args[ACTOR_ARG_COUNT]; /* +0x18 cleared when the slot is armed */
    s32        gravity;               /* +0x20 cleared when the slot is armed */
    u8         active_flags;          /* +0x24 cleared when the slot is armed */
    u8         pad_25[ENEMY_BATTLER_PAD_25_BYTES];
    u8         draw_layer; /* +0x29 set to 4 when the slot is armed */
    u8         pad_2A[ENEMY_BATTLER_PAD_2A_BYTES];
    u8         rotation; /* +0x2B cleared when the slot is armed */
    u8         pad_2C[ENEMY_BATTLER_PAD_2C_BYTES];
    s16        screen_x; /* +0x2E cleared when the slot is armed */
    s16        screen_y; /* +0x30 cleared when the slot is armed */
    s16        depth;    /* +0x32 cleared when the slot is armed */
    WorldPos   pos;      /* +0x34 the enemy's x, y and z; the slot setup stores the vertical span in z */
    u8         pad_40[ENEMY_BATTLER_PAD_40_BYTES];
    u8         scale_flag; /* +0x48 cleared when the slot is armed */
    u8         pad_49[ENEMY_BATTLER_PAD_49_BYTES];
    u8         script_record;  /* +0x4B set to 0xFF when the slot is armed */
    void*      sprite_section; /* +0x4C */
    u8*        anim_script;    /* +0x50 */
    s8*        range_54;       /* +0x54 */
    u16        script_pc;      /* +0x58 the halfword the boss end-of-battle setup copies to the spad record */
    u16        frame_cells;    /* +0x5A the halfword the boss end-of-battle setup copies to the spad record */
    ActorTint  tint;           /* +0x5C cleared when the slot is armed */
    u8         pad_60[ENEMY_BATTLER_PAD_60_BYTES];
    u8 name[ENEMY_NAME_LENGTH]; /* +0x74 the 8-character enemy name, drawn as text by Battle_DrawEnemyNamePanel */
    EnemyIdCode enemy_id;
    u8          choice_ai;
    u8          identified;  /* +0x7F battle/battle/03's cell; battle/battle/15 leaves it padded */
    u16         event_flags; /* +0x80 battle/battle/03's cell; battle/battle/15 leaves it padded */
    u16         status;      /* +0x82 StatusFlags; Battle_DefeatEnemy sets STATUS_KO when the enemy leaves the field */
    u16         zenny;       /* +0x84 added to the battle reward by Battle_DefeatEnemy */
    u16         exp;         /* +0x86 added to the battle reward by Battle_DefeatEnemy */
    u16         level;       /* +0x88 the turn-order ranking and the base damage read it */
    u16         scene_id;    /* +0x8A set from the area scene record when the slot is armed */
    u8  skills[ENEMY_SKILL_COUNT]; /* +0x8C the bytes Battle_ApplyEnemyEvent copies the event packet's tail into */
    u16 hp;
    u16 ap; /* +0x96 battle/battle/03's cell; battle/battle/15 leaves it padded */
    EnemyDrop drops[ENEMY_DROP_COUNT];
    Stats     stats; /* +0xA0 the live stats; the capture cap and the hit math read it */
    Stats     base;  /* +0xC0 the stats before buffs */
    u8        type;
    u8        triggered_events; /* +0xE1 one bit per event packet already applied */
    s8        panel_offset_x;   /* +0xE2 added to the panel's screen x, as the party's g_BattlePanelOffsets entry */
    s8        panel_offset_y;   /* +0xE3 added to the panel's screen y */
    EnemyScriptCallback script_handler; /* +0xE4 the enemy script routine; mode 0, 1 or 2 selects the phase */
    u16*       sound_ids; /* +0xE8 the sound effect ids the script plays, read as Battle_PlayEnemySE(sound_ids[n]) */
    u8*        script;
    u8         voice_bank_offset;
    u8         hit_sound_id;
    u8         pad_F2[ENEMY_BATTLER_PAD_F2_BYTES];
    BattleTurn turn; /* +0xF4 the action the enemy has queued and its outcome */
    s8         stat_multipliers
        [ENEMY_STAT_MULTIPLIER_COUNT]; /* +0x108 the first four modify power, defense, agility and intelligence */
    u8 pad_110[ENEMY_BATTLER_PAD_110_BYTES];
    u8 berserk_counter;
    u8 unk_113;
    u8 focus_counter;
    u8 meditation_counter;
    u8 pad_116[ENEMY_BATTLER_PAD_116_BYTES];
} EnemyBattler;

ASSERT_OFFSET(EnemyBattler, slot, 0x05);
ASSERT_OFFSET(EnemyBattler, unk_06, 0x06);
ASSERT_OFFSET(EnemyBattler, facing, 0x08);
ASSERT_OFFSET(EnemyBattler, vx, 0x0C);
ASSERT_OFFSET(EnemyBattler, gravity, 0x20);
ASSERT_OFFSET(EnemyBattler, active_flags, 0x24);
ASSERT_OFFSET(EnemyBattler, draw_layer, 0x29);
ASSERT_OFFSET(EnemyBattler, rotation, 0x2B);
ASSERT_OFFSET(EnemyBattler, screen_x, 0x2E);
ASSERT_OFFSET(EnemyBattler, screen_y, 0x30);
ASSERT_OFFSET(EnemyBattler, depth, 0x32);
ASSERT_OFFSET(EnemyBattler, pos, 0x34);
ASSERT_OFFSET(EnemyBattler, scale_flag, 0x48);
ASSERT_OFFSET(EnemyBattler, script_record, 0x4B);
ASSERT_PSX_OFFSET(EnemyBattler, script_pc, 0x58);
ASSERT_PSX_OFFSET(EnemyBattler, frame_cells, 0x5A);
ASSERT_PSX_OFFSET(EnemyBattler, tint, 0x5C);
DECOMP_STATIC_ASSERT(EnemyBattler_anim_script_parity,
                     DECOMP_OFFSETOF(EnemyBattler, anim_script) == DECOMP_OFFSETOF(Actor, script));
DECOMP_STATIC_ASSERT(EnemyBattler_tint_parity, DECOMP_OFFSETOF(EnemyBattler, tint) == DECOMP_OFFSETOF(Actor, tint));
DECOMP_STATIC_ASSERT(EnemyBattler_name_parity,
                     DECOMP_OFFSETOF(EnemyBattler, name) == DECOMP_OFFSETOF(Actor, interaction_flags));
ASSERT_PSX_OFFSET(EnemyBattler, enemy_id, 0x7C);
ASSERT_PSX_OFFSET(EnemyBattler, choice_ai, 0x7E);
ASSERT_PSX_OFFSET(EnemyBattler, status, 0x82);
ASSERT_PSX_OFFSET(EnemyBattler, zenny, 0x84);
ASSERT_PSX_OFFSET(EnemyBattler, exp, 0x86);
ASSERT_PSX_OFFSET(EnemyBattler, scene_id, 0x8A);
ASSERT_PSX_OFFSET(EnemyBattler, skills, 0x8C);
ASSERT_PSX_OFFSET(EnemyBattler, hp, 0x94);
ASSERT_PSX_OFFSET(EnemyBattler, stats, 0xA0);
ASSERT_PSX_OFFSET(EnemyBattler, base, 0xC0);
ASSERT_PSX_OFFSET(EnemyBattler, type, 0xE0);
ASSERT_PSX_OFFSET(EnemyBattler, sound_ids, 0xE8);
ASSERT_PSX_OFFSET(EnemyBattler, turn, 0xF4);
ASSERT_PSX_SIZE(EnemyBattler, 0x118);

/* Point a boss enemy at its script, event handler and step table. */
static inline void EnemyBattler_SetScript(EnemyBattler* enemy, u8* script, EnemyScriptCallback handler,
                                          u16* sound_ids) {
    enemy->script         = script;
    enemy->script_handler = handler;
    enemy->sound_ids      = sound_ids;
}

/* The type walk: `D_8014833A[i]` is the owner table's record `i` seen at +0x07
 * (0x8014833A = 0x80148333 + 7, stride 0x24). Kept as its own name because the
 * units index it as an array; battle/battle/03 (func_801DA69C) names both walks. */
typedef struct BattleOwner {
    u8 type;                              /* 0x00 - record +0x07 of the owner table */
    u8 pad_01[sizeof(MenuPanelTask) - 1]; /* 0x01-0x23 */
} BattleOwner;

ASSERT_PSX_SIZE(BattleOwner, 0x24);

/* The mode byte of each 0x24-byte owner record; the type byte sits at +0x07. */
FAKE_ALIAS_DECL(BattlePanel g_BattlePanels[MENU_PANEL_COUNT]);
FAKE_ALIAS_DECL(BattleOwner g_BattleOwners[MENU_PANEL_COUNT]);

/* The damage/status word: `damage_flags` of the enemy row, `damage_flags` of the
 * player row. Bit 6 marks a marked damage target; bit 7 runs the popup digits
 * and countdown; bit 8 makes the hit lethal and queues the reaction cue; bit 9
 * marks a damage row present; bit 12 skips the action gate; bit 15 counters;
 * bit 16 zeroes damage and the HP-bar numerator. */
typedef enum BattlerDamageFlags {
    BATTLER_DAMAGE_EXAMINING           = 1 << 0, /* the Examine command is queued: only Battle_ConfirmExamine sets it */
    BATTLER_DAMAGE_DEFENDING           = 1 << 1,
    BATTLER_DAMAGE_WILLPOWER_SURVIVED  = 1 << 2,
    BATTLER_DAMAGE_LEARNING            = 1 << 3, /* picked to learn the ability the active battler used */
    BATTLER_DAMAGE_UNK_4               = 1 << 4,
    BATTLER_DAMAGE_UNK_5               = 1 << 5,
    BATTLER_DAMAGE_TAKEN               = 1 << 6,
    BATTLER_DAMAGE_NUMBER              = 1 << 7,
    BATTLER_DAMAGE_HURT_REACTION       = 1 << 8,
    BATTLER_DAMAGE_ROW_PRESENT         = 1 << 9,
    BATTLER_DAMAGE_UNK_11              = 1 << 11,
    BATTLER_DAMAGE_SKIP_ACTION_STEP    = 1 << 12,
    BATTLER_DAMAGE_FORM_EFFECT_PLAYING = 1 << 13,
    BATTLER_DAMAGE_UNK_14              = 1 << 14,
    BATTLER_DAMAGE_REPRISAL            = 1 << 15,
    BATTLER_DAMAGE_IMMUNE              = 1 << 16,
} BattlerDamageFlags;

/* The action/pending word: `action_flags` of the enemy row, `action_flags` of the
 * player row. Bit 3 marks a mode handler action installed; bit 4 keeps the row
 * available during the suppression countdown; bit 6 applies the queued power
 * boost; bit 9 halves the damage; bits 11 and 13 zero the holy and fire
 * resistance; bit 14 charges the action; bit 15 marks a preemptive turn; bit 16
 * marks the berserk Kaiser form; bit 17 lets the player steer a Kaiser form,
 * otherwise the command cursor stays locked. */
typedef enum BattlerActionFlags {
    BATTLER_ACTION_DRAGON_FORM_QUEUED     = 1 << 0,
    BATTLER_ACTION_DRAGON_FORM            = 1 << 1,
    BATTLER_ACTION_ABILITY_ALT_POSE       = 1 << 2,
    BATTLER_ACTION_OWN_MODE               = 1 << 3,
    BATTLER_ACTION_SUPPRESSION_EXEMPT     = 1 << 4,
    BATTLER_ACTION_UNK_5                  = 1 << 5,
    BATTLER_ACTION_POWER_BOOST            = 1 << 6,
    BATTLER_ACTION_MEDITATION             = 1 << 7,
    BATTLER_ACTION_ALWAYS_HITS            = 1 << 8,
    BATTLER_ACTION_DAMAGE_HALVED          = 1 << 9,
    BATTLER_ACTION_SELECT_EXCLUDED        = 1 << 10,
    BATTLER_ACTION_HOLY_RESIST_ZERO       = 1 << 11,
    BATTLER_ACTION_SELECTION_BONUS        = 1 << 12,
    BATTLER_ACTION_FIRE_RESIST_ZERO       = 1 << 13,
    BATTLER_ACTION_CHARGING               = 1 << 14,
    BATTLER_ACTION_PREEMPTIVE_TURN        = 1 << 15,
    BATTLER_ACTION_DRAGON_FORM_BERSERK    = 1 << 16,
    BATTLER_ACTION_DRAGON_FORM_CONTROLLED = 1 << 17,
    BATTLER_ACTION_SELECTED               = 1 << 18,
} BattlerActionFlags;

/* BattleTurn.target_flags: what a hit did to its target. The HP bits (0, 2, 4) and the AP bits (1, 3, 5)
 * mirror each other: a hit starts with HIT_HP and HIT_HP_LANDED set, the miss rolls clear the LANDED bit, and a heal that
 * stops at the maximum sets the MAX bit. */
typedef enum BattleHitFlags {
    BATTLE_HIT_HP        = 1 << 0,
    BATTLE_HIT_AP        = 1 << 1,
    BATTLE_HIT_HP_MAX    = 1 << 2,
    BATTLE_HIT_AP_MAX    = 1 << 3,
    BATTLE_HIT_HP_LANDED = 1 << 4,
    BATTLE_HIT_AP_LANDED = 1 << 5,
} BattleHitFlags;

typedef struct BattleRange {
    u8  pad_00[BATTLE_RANGE_PAD_00_BYTES];
    u8  facing;
    u8  timer;
    u8  pad_0A[BATTLE_RANGE_PAD_0A_BYTES];
    s32 vx;
    s32 vy;
    u8  pad_14[BATTLE_RANGE_PAD_14_BYTES];
    u16 screen_x;
    u16 screen_y;
    u16 depth;
    s32 range_x;
    s32 range_y;
    u8  pad_3C[BATTLE_RANGE_PAD_3C_BYTES]; /* 0x3C */
    u16 z_span;                            /* 0x3E vertical span; Battle_ProjectRange projects it negated */
} BattleRange;

ASSERT_OFFSET(BattleRange, range_x, 0x34);
ASSERT_OFFSET(BattleRange, range_y, 0x38);
ASSERT_OFFSET(BattleRange, z_span, 0x3E);
ASSERT_SIZE(BattleRange, 0x40);

/* Shared battle RAM layout: work-record bases and strides, call tables, ring and type records
 * (@source: wiki:data/battle#where-the-records-are) */

/* retail addresses */

/*
 * Common to battle/battle/03 and battle/battle/15. Per-image headers keep
 * their own target-specific accessors; these names describe addresses common
 * to both targets. Strides are struct sizes (hex). Addresses are fixed RAM
 * (hex).
 */

#define BATTLE_OUTCOME_SIZE 0x40

/* Raise a bit in the battle state word. A bare statement macro: the member
 * declares `flags` and runs the follow-up the bit starts. Kept: as an inline
 * the member loses its 24-byte frame (first instruction differs in 17 members);
 * the do/while form moves bytes. */
#define BATTLE_RAISE_STATE(flag) \
    flags = &g_Battle.flags;     \
    *flags |= (flag)

/* The party rows 0-2 and enemy rows 3-10 share one battler index space. */
#define COMBATANT_COUNT               11
/* The drop list cap Battle_RollEnemyDrops walks. */
#define BATTLE_DROP_COUNT_MAX         15

/* Battle_FindLevelThreshold reads six threshold bytes per row. */
#define BATTLE_LEVEL_THRESHOLD_COUNT  6u

#define BATTLE_PARTY_CHARACTERS_COUNT 3 /* player slots 0-2; enemy slots start at 3 */
#define BATTLE_PARTY_STRIDE           0x140
#define BATTLE_ENEMY_STRIDE           0x118
#define BATTLE_EFFECT_STRIDE          0x78
#define BATTLE_RING_STRIDE            0x08

#define ENEMY_COMBATANT_BASE          0x801EB630u

/* The 0x40-stride action blocks GFX_PaletteLoad copies an action step into, one
 * per battler slot (index << 6). */
#define BATTLE_ACTION_BLOCK_TABLE     GAME_PALETTE_STAGE

/* The enemy battler row for a battler slot: enemy slots begin after the party
 * slots, so slot 3 is the first enemy row. An lvalue, so reads, writes and
 * member access all use it. */
#define ENEMY_COMBATANT(slot)         (g_BattleEnemyBattlers[(slot) - BATTLE_PARTY_CHARACTERS_COUNT])
/* A battler slot on the player side: slots 0-2 are the party rows. */
#define BATTLER_IS_PLAYER(slot)       ((slot) < BATTLE_PARTY_CHARACTERS_COUNT)

/* A random battle has encounter 0; a scripted battle holds its BattleEncounterId (s_BattleEncounters index). */
#define BATTLE_IS_RANDOM()            (g_Battle.encounter == BATTLE_ENC_RANDOM)
#define BATTLE_IS_SCRIPTED()          (g_Battle.encounter != BATTLE_ENC_RANDOM)

/* The battle ended with the party's victory: the result bit the ending step
 * sets when no enemy is left. */
#define BATTLE_IS_VICTORY()           (g_Battle.outcome.result & BATTLE_RESULT_VICTORY)

/* A hit's target answers with a reprisal when its reprisal roll passes
 * (Character.stats.reprisal_chance, or the enemy's event_flags bit 2): the hit's
 * ending step sets REPRISAL_PENDING, the turn's closing step hands the action
 * to that battler, and the answer's own ending step sets REPRISAL_DONE so the
 * answer is not itself answered (Battle_PartyDamageEnd, Battle_EnemyDamageEnd, func_801D43EC).
 * EFFECT_LOADING is held from the action's effect stream request
 * (EMI_ArchiveLoad) until the loader is ready (Battle_EndEffectLoad). */

/* The items a battle drops: ids and how many of each. Battle_RollEnemyDrops fills it. */
typedef struct BattleDrops {
    u16 items[BATTLE_DROP_SLOT_COUNT];       /* 0x00 dropped item ids */
    u8  item_counts[BATTLE_DROP_SLOT_COUNT]; /* 0x20 drops of each id */
} BattleDrops;

ASSERT_OFFSET(BattleDrops, item_counts, 0x20);
ASSERT_SIZE(BattleDrops, 0x30);

/* Scripted battle encounter index (g_Battle.encounter), indexing s_BattleEncounters and g_BattleLoadScriptedEncounterHandlers. */
typedef enum BattleEncounterId {
    BATTLE_ENC_RANDOM               = 0,
    BATTLE_ENC_GARY_MOGU            = 1,
    BATTLE_ENC_NUE_MOUNT_GLAUS      = 2,
    BATTLE_ENC_NUE_CAVE             = 3,
    BATTLE_ENC_MINER_ENGINEER       = 4,
    BATTLE_ENC_ENGINEER_FOREMAN     = 5,
    BATTLE_ENC_MINER_FOREMAN        = 6,
    BATTLE_ENC_WORKER_OPERATOR      = 7,
    BATTLE_ENC_TORAST               = 8,
    BATTLE_ENC_KASSEN               = 9,
    BATTLE_ENC_GALTEL               = 10,
    BATTLE_ENC_DOKSEN               = 11,
    BATTLE_ENC_AMALGAM              = 12,
    BATTLE_ENC_BALIO_SUNDER_CAPTURE = 13,
    BATTLE_ENC_ROCKY                = 14,
    BATTLE_ENC_POOCH                = 15,
    BATTLE_ENC_BALIO_SUNDER_RESCUE  = 16,
    BATTLE_ENC_MUTANT               = 17,
    BATTLE_ENC_CONTEST_CLAW         = 18,
    BATTLE_ENC_CONTEST_CAWER        = 19,
    BATTLE_ENC_CONTEST_PATRIO       = 20,
    BATTLE_ENC_CONTEST_EMITAI       = 21,
    BATTLE_ENC_CONTEST_GARR         = 22,
    BATTLE_ENC_BULLY                = 23,
    BATTLE_ENC_STALLION             = 24,
    BATTLE_ENC_BEYD_TRAINING_1      = 25,
    BATTLE_ENC_BEYD_TRAINING_2      = 26,
    BATTLE_ENC_BEYD_ZIG_DUEL        = 27,
    BATTLE_ENC_GAZER                = 28,
    BATTLE_ENC_DOLPHIN              = 29,
    BATTLE_ENC_GISSHAN              = 30,
    BATTLE_ENC_GARR_ANGEL_TOWER     = 31,
    BATTLE_ENC_DRAGON_ZOMBIE        = 32,
    BATTLE_ENC_WERETIGER            = 33,
    BATTLE_ENC_MIKBA                = 34,
    BATTLE_ENC_GAIST                = 35,
    BATTLE_ENC_ANGLER               = 36,
    BATTLE_ENC_ELDER                = 37,
    BATTLE_ENC_AMMONITE             = 38,
    BATTLE_ENC_SAMPLE_1             = 39,
    BATTLE_ENC_SAMPLE_2             = 40,
    BATTLE_ENC_SAMPLE_3             = 41,
    BATTLE_ENC_SAMPLE_4             = 42,
    BATTLE_ENC_SAMPLE_5             = 43,
    BATTLE_ENC_SAMPLE_6             = 44,
    BATTLE_ENC_SAMPLE_7             = 45,
    BATTLE_ENC_SAMPLE_8             = 46,
    BATTLE_ENC_SAMPLE_9             = 47,
    BATTLE_ENC_SAMPLE_10            = 48,
    BATTLE_ENC_MANMO                = 49,
    BATTLE_ENC_CHIMERA              = 50,
    BATTLE_ENC_ARWAN                = 51,
    BATTLE_ENC_DRAGON_LORD          = 52,
    BATTLE_ENC_HUGE_SLUG            = 53,
    BATTLE_ENC_SHROOM               = 54,
    BATTLE_ENC_MYRIA                = 55,
    BATTLE_ENC_COUNT                = 56,
} BattleEncounterId;

/* Bits of g_Battle.outcome.options, seeded from s_BattleEncounters[encounter].options. */
typedef enum BattleOptionFlags {
    BATTLE_OPT_KEEP_CAMERA       = 1 << 0, /* skip the start-of-battle camera shift and height pitch */
    BATTLE_OPT_KEEP_SCROLL       = 1 << 1, /* skip scrolling back to the leader on exit */
    BATTLE_OPT_SKIP_WALK_IN      = 1 << 2, /* skip fading out and walking party members into formation */
    BATTLE_OPT_UNK_3             = 1 << 3, /* set on Gary/Mogu, Nue (Mt. Glaus) and Balio/Sunder Capture */
    BATTLE_OPT_SKIP_SPRITES      = 1 << 4, /* skip streaming BPLU/BPLD sprites and waiting for entrance anim */
    BATTLE_OPT_SKIP_VICTORY_POSE = 1 << 5, /* keep the current pose instead of switching to the victory pose */
    BATTLE_OPT_KEEP_BGM          = 1 << 6, /* do not pause or stop the field BGM across the battle */
    BATTLE_OPT_RUN_SCENE_PARTY   = 1 << 7, /* run Scene_SetupParty(g_Game.battle_order) when returning to the field */
} BattleOptionFlags;

/* One row of s_BattleEncounters, indexed by BattleEncounterId. */
typedef struct BattleEncounter {
    u8 options;     /* 0x00 - BATTLE_OPT_* flags seeded into g_Battle.outcome.options */
    u8 scroll_dir;  /* 0x01 - g_Battle.scroll_dir */
    u8 enemy_group; /* 0x02 - index into PSX_ARENA_ENCOUNTER table */
    u8 boss_slot;   /* 0x03 - index into g_BossArchiveSlots */
} BattleEncounter;

ASSERT_SIZE(BattleEncounter, 4);

/* D_801CD78C */
extern BattleEncounter s_BattleEncounters[BATTLE_ENC_COUNT];

/* `header.mode` of an enemy battler task, indexing g_BattleEnemyModeHandlers and each boss overlay's mode table. */
typedef enum BattleEnemyMode {
    BATTLE_ENEMY_MODE_INIT         = 0,  /* Battle_EnemyModeInit / Boss_Init*Script */
    BATTLE_ENEMY_MODE_ENTRANCE     = 1,  /* Battle_EnemyRunEntrance / boss entrance step */
    BATTLE_ENEMY_MODE_STANCE       = 2,  /* Battle_EnemyRequestStance */
    BATTLE_ENEMY_MODE_IDLE         = 3,  /* Battle_EnemyUpdateIdle */
    BATTLE_ENEMY_MODE_START_ACTION = 4,  /* Battle_EnemyModeStartAction */
    BATTLE_ENEMY_MODE_STRIKE       = 5,  /* Battle_EnemyUpdateStrike */
    BATTLE_ENEMY_MODE_HIT          = 6,  /* Battle_EnemyUpdateHit / Boss_RunStep */
    BATTLE_ENEMY_MODE_CAST         = 7,  /* Battle_EnemyUpdateCast */
    BATTLE_ENEMY_MODE_ACTION       = 8,  /* Battle_EnemyUpdateAction */
    BATTLE_ENEMY_MODE_ESCAPE       = 9,  /* Battle_EnemyRunEscapeStep */
    BATTLE_ENEMY_MODE_UNK_10       = 10, /* Battle_EnemyDoNothing */
    BATTLE_ENEMY_MODE_REACT = 11, /* damage/flinch reaction (Battle_EnemyReact; boss001 overrides with collapse) */
    BATTLE_ENEMY_MODE_COUNT = 12,
} BattleEnemyMode;

/* How the battle went at 0x80146324. */
typedef struct BattleOutcome {
    u8          surprise;    /* 0x00 */
    u8          options;     /* 0x01 BattleOptionFlags */
    u8          attempts;    /* 0x02 escape attempts; battle/battle/15 reads this byte */
    u8          drop_count;  /* 0x03 listed drops, capped at BATTLE_DROP_COUNT_MAX */
    u8          result;      /* 0x04 battle result flags */
    u8          event_flags; /* 0x05 flags of the battle events that fired */
    u8          pad_06[BATTLE_OUTCOME_PAD_06_BYTES];
    u32         reward_exp;   /* 0x08 */
    s32         reward_zenny; /* 0x0C */
    BattleDrops drops;        /* 0x10 */
} BattleOutcome;

ASSERT_OFFSET(BattleOutcome, drop_count, 0x03);
ASSERT_OFFSET(BattleOutcome, reward_exp, 0x08);
ASSERT_OFFSET(BattleOutcome, drops, 0x10);
ASSERT_SIZE(BattleOutcome, BATTLE_OUTCOME_SIZE);

/* The battle modes, the rows of g_BattleModeHandlers: set-up and entrance once, then rounds of commands, turn order, actions and round end, then the result. */
typedef enum BattleMode {
    BATTLE_MODE_ENTRANCE   = 0,
    BATTLE_MODE_COMMANDS   = 1,
    BATTLE_MODE_TURN_SETUP = 2,
    BATTLE_MODE_TURNS      = 3,
    BATTLE_MODE_ROUND_END  = 4,
    BATTLE_MODE_RESULT     = 5,
} BattleMode;

/* The battle's phase tuple at 0x801462E0: the mode selects the g_BattleModeHandlers handler, the step runs inside it and
 * the sub-step inside the step. Battle_SetEnding writes the three bytes together; the intro and panel code reset
 * step and sub-step together and advance the mode through one base. */
typedef struct BattlePhase {
    u8 mode;     /* 0x00 BattleMode */
    u8 step;     /* 0x01 */
    u8 sub_step; /* 0x02 */
} BattlePhase;

ASSERT_OFFSET(BattlePhase, step, 0x01);
ASSERT_OFFSET(BattlePhase, sub_step, 0x02);
ASSERT_SIZE(BattlePhase, 3);

/* The battle state word g_Battle.flags, read and written by both battle overlays
 * and the boss/bmagic handlers. Bit 3 (0x0008) is set by func_801D277C and
 * func_8009B828 and cleared by Battle_WaitVoiceSlots; no reader is known, so
 * it has no member. */
typedef enum BattleStateFlags {
    BATTLE_STATE_WINDOW_BUSY      = 1 << 1,
    BATTLE_STATE_EFFECT_PLAYING   = 1 << 2,
    BATTLE_STATE_COMMAND_ARMED    = 1 << 4,
    BATTLE_STATE_UNK_5            = 1 << 5,
    BATTLE_STATE_REPRISAL_PENDING = 1 << 6,
    BATTLE_STATE_CRITICAL         = 1 << 7,
    BATTLE_STATE_EFFECT_LOADING   = 1 << 10,
    BATTLE_STATE_AP_PAID          = 1 << 11,
    BATTLE_STATE_REPRISAL_DONE    = 1 << 12,
    BATTLE_STATE_DAMAGE_APPLIED   = 1 << 13,
    BATTLE_STATE_INFLUENCE        = 1 << 14,
    BATTLE_STATE_RELOAD_PARTY     = 1 << 15,
} BattleStateFlags;

/* The side mask held in BattleState.target_selector (and a command's target): the low values
 * are one battler slot (0-10); an all-target action sets a side. */
typedef enum BattleTargetFlags {
    BATTLE_TARGET_ENEMY_SIDE = 1 << 6,
    BATTLE_TARGET_PARTY_SIDE = 1 << 7,
    BATTLE_TARGET_BOTH_SIDES = BATTLE_TARGET_ENEMY_SIDE | BATTLE_TARGET_PARTY_SIDE,
} BattleTargetFlags;

enum {
    BATTLE_ABILITY_ATTACK_POSE = 1 << 11,
};

/* The battle result byte g_BattleResult. */
typedef enum BattleResultFlags {
    BATTLE_RESULT_DEFEAT  = 1 << 0,
    BATTLE_RESULT_VICTORY = 1 << 1,
    BATTLE_RESULT_NO_BGM  = 1 << 3,
} BattleResultFlags;

/* One four-byte target-row or gene-combo entry in g_SaveData. */
typedef struct BattleSlot {
    u8 slot_00;
    u8 slot_01;
    u8 slot_02;
    u8 gate_03;
} BattleSlot;

ASSERT_SIZE(BattleSlot, 0x4);

FAKE_ALIAS_DECL(BattleSlot g_BattleTargetRows[BATTLE_TARGET_SLOT_COUNT]);
FAKE_ALIAS_DECL(BattleSlot g_GeneCombos[GENE_COMBO_SLOT_COUNT]);
FAKE_ALIAS_DECL(uptr g_GfxFieldSceneOTHead);
/* Pointer to the active animation-stream bank (area, battle or battle magic). */
/* D_801459F0 */
FAKE_ALIAS_DECL(volatile u32 g_Scripts);
/* Count of queued VRAM transfers. */
/* D_80145A00 */
extern u8         g_GfxTransferCount;
/* D_80145A04 */
extern PsxAddress g_GfxTransferSources[GFX_TRANSFER_QUEUE_COUNT];
/* FAKE: g_Battle.selection as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattleSelection);
/* FAKE: g_Battle.boss_flags as a global of its own; the sites that set a bit in it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattleBossFlags);
/* FAKE: g_Battle.party_count as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattlePartyCount);
/* FAKE: g_Battle.living_party_count as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattleLivingPartyCount);

/* The Accession gene picker's cursor: row (GAME_NONE on the confirm line) and column. */
typedef struct GeneCursor {
    u8 row;
    u8 column;
} GeneCursor;

ASSERT_SIZE(GeneCursor, 2);

/* The battle's state at 0x801462E0, from the phase tuple to the pending status. */
typedef struct BattleState {
    /* 0x00 */ BattlePhase phase;
    /* 0x03 */ u8          ui_step; /* step of the battle UI */
    /* 0x04 */ u8          ui_mode; /* index of the battle UI state handler */
                                    /* 0x05 */
    u8 selection; /* the party member the command menu is on, or the battler the panel shows; bit 7 marks an active selection */

    /* 0x06 */ union {
        u8         panel_entry; /* the selected entry of the battle panel */
        GeneCursor gene;        /* the gene picker's cursor in Accession */
    } cursor;

    /* 0x08 */ u16               flags; /* BattleStateFlags */
    /* 0x0A */ u8                encounter;
    /* 0x0B */ u8                pad_0B;
    /* 0x0C */ u8                scroll_dir;
    /* 0x0D */ u8                boss_flags;
    /* 0x0E */ u8                member_index;
    /* 0x0F */ u8                selection_latch;
    /* 0x10 */ u8                party_count;
    /* 0x11 */ u8                living_party_count;
    /* 0x12 */ u8                enemy_count;
    /* 0x13 */ u8                living_enemy_count;
    /* 0x14 */ u8                panel_slot;
    /* 0x15 */ u8                pad_15;
    /* 0x16 */ u8                command_order[BATTLE_COMMAND_SLOT_COUNT]; /* D_801462F6 */
    /* 0x1C */ u8                panel_widths[BATTLE_PANEL_WIDTH_COUNT];
    /* 0x23 */ u8                command_count;
    /* 0x24 */ u8                blink_down;
    /* 0x25 */ u8                pad_25[BATTLE_STATE_PAD_25_BYTES];
    /* 0x28 */ u8                blink;
    /* 0x29 */ u8                pad_29[BATTLE_STATE_PAD_29_BYTES];
    /* 0x2C */ u8                turn_order[BATTLE_TURN_SLOT_COUNT];
    /* 0x37 */ u8                pad_37[BATTLE_STATE_PAD_37_BYTES];
    /* 0x42 */ u8                turn_cursor;
    /* 0x43 */ u8                turn_count;
    /* 0x44 */ BattleOutcome     outcome;
    /* 0x84 */ u8                unk_84[BATTLE_STATE_UNK_84_BYTES];
    /* 0x94 */ u8                active_battler;
    /* 0x95 */ u8                action_type;
    /* 0x96 */ s16               active_screen_x;
    /* 0x98 */ s16               active_screen_y;
    /* 0x9A */ u16               active_screen_depth;
    /* 0x9C */ PartyMember*      active_actor; /* the active battler's record: a party member or an enemy row */
    /* 0xA0 */ BattleAction*     action;
    /* 0xA4 */ u8                target_selector;
    /* 0xA5 */ u8                target_action_type;
    /* 0xA6 */ s16               target_screen_x;     /* D_80146386 */
    /* 0xA8 */ s16               target_screen_y;     /* D_80146388 */
    /* 0xAA */ s16               target_screen_depth; /* D_8014638A */
    /* 0xAC */ PartyMember*      selected_actor;
    /* 0xB0 */ BattleTurn*       active_turn; /* D_80146390 */
    /* 0xB4 */ u8                target;
    /* 0xB5 */ u8                pad_B5[BATTLE_STATE_PAD_B5_BYTES];
    /* 0xBC */ PartyMember*      actor_self; /* D_8014639C */
    /* 0xC0 */ BattleTurn*       target_record;
    /* 0xC4 */ Callback          choose_ending_hook;
    /* 0xC8 */ Callback          end_hook;
    /* 0xCC */ BossEventCallback boss_event_hook;
    /* 0xD0 */ u16               step_counter; /* D_801463B0 */
    /* 0xD2 */ u16               level;        /* the victory level-up panel: the level of the cursor character */
    /* 0xD4 */ u16 level_shown; /* that level plus Battle_GetLevelUpGain(column, 0), the number the panel prints */
    /* 0xD6 */ u8  pad_D6[BATTLE_STATE_PAD_D6_BYTES];
    /* 0xD8 */ u8  gene_ap_cost; /* D_801463B8 */
    /* 0xD9 */ u8  dragon_palette;
    /* 0xDA */ u8  preemptive_turn_active; /* D_801463BA */
    /* 0xDB */ u8  pad_DB[BATTLE_STATE_PAD_DB_BYTES];
    /* 0xDE */ u16 work; /* boss055 reads the script index here; boss001 counts frames in it */
    /* 0xE0 */ u16 action_id;
    /* 0xE2 */ u16 pending_slot_flags; /* D_801463C2 */
    /* 0xE4 */ u8  genes[DRAGON_GENE_SLOTS];
    /* 0xE7 */ u8  gene_count;
    /* 0xE8 */ u8  ap_cost;
    /* 0xE9 */ u8  dragon_form;
    /* 0xEA */ u8  influence_battler;
    /* 0xEB */ u8  influence_target;
    /* 0xEC */ u8  pad_EC;
    /* 0xED */ u8  last_action;
    /* 0xEE */ u8  action_lock;
    /* 0xEF */ u8  saved_party_count;
    /* 0xF0 */ u32 round;
    /* 0xF4 */ u8  saved_form_slot;
    /* 0xF5 */ u8  saved_form_sub;
    /* 0xF6 */ u8  super_combo_hits;
    /* 0xF7 */ u8  enemy_event_selector;
    /* 0xF8 */ u16 pending_status;
    /* 0xFA */ s16 wake_cure_flags; /* D_801463DA; EncounterEnemy g_EncounterEnemies[8] starts at +0xFC */
} BattleState;

ASSERT_OFFSET(BattleState, phase, 0x00);
ASSERT_OFFSET(BattleState, ui_step, 0x03);
ASSERT_OFFSET(BattleState, cursor, 0x06);
ASSERT_OFFSET(BattleState, flags, 0x08);
ASSERT_OFFSET(BattleState, encounter, 0x0A);
ASSERT_OFFSET(BattleState, party_count, 0x10);
ASSERT_OFFSET(BattleState, panel_slot, 0x14);
ASSERT_OFFSET(BattleState, command_order, 0x16);
ASSERT_OFFSET(BattleState, panel_widths, 0x1C);
ASSERT_OFFSET(BattleState, command_count, 0x23);
ASSERT_OFFSET(BattleState, turn_order, 0x2C);
ASSERT_OFFSET(BattleState, turn_cursor, 0x42);
ASSERT_OFFSET(BattleState, outcome, 0x44);
ASSERT_OFFSET(BattleState, active_battler, 0x94);
ASSERT_PSX_OFFSET(BattleState, active_actor, 0x9C);
ASSERT_PSX_OFFSET(BattleState, action, 0xA0);
ASSERT_PSX_OFFSET(BattleState, target_selector, 0xA4);
ASSERT_PSX_OFFSET(BattleState, target_screen_x, 0xA6);
ASSERT_PSX_OFFSET(BattleState, target_screen_y, 0xA8);
ASSERT_PSX_OFFSET(BattleState, target_screen_depth, 0xAA);
ASSERT_PSX_OFFSET(BattleState, selected_actor, 0xAC);
ASSERT_PSX_OFFSET(BattleState, active_turn, 0xB0);
ASSERT_PSX_OFFSET(BattleState, target, 0xB4);
ASSERT_PSX_OFFSET(BattleState, actor_self, 0xBC);
ASSERT_PSX_OFFSET(BattleState, target_record, 0xC0);
ASSERT_PSX_OFFSET(BattleState, choose_ending_hook, 0xC4);
ASSERT_PSX_OFFSET(BattleState, boss_event_hook, 0xCC);
ASSERT_PSX_OFFSET(BattleState, step_counter, 0xD0);
ASSERT_PSX_OFFSET(BattleState, gene_ap_cost, 0xD8);
ASSERT_PSX_OFFSET(BattleState, preemptive_turn_active, 0xDA);
ASSERT_PSX_OFFSET(BattleState, action_id, 0xE0);
ASSERT_PSX_OFFSET(BattleState, pending_slot_flags, 0xE2);
ASSERT_PSX_OFFSET(BattleState, genes, 0xE4);
ASSERT_PSX_OFFSET(BattleState, gene_count, 0xE7);
ASSERT_PSX_OFFSET(BattleState, dragon_form, 0xE9);
ASSERT_PSX_OFFSET(BattleState, action_lock, 0xEE);
ASSERT_PSX_OFFSET(BattleState, pending_status, 0xF8);
ASSERT_PSX_OFFSET(BattleState, wake_cure_flags, 0xFA);
ASSERT_PSX_SIZE(BattleState, 0xFC);

/* Swap the active and target BattleActorSlot fields of `battle`. */
/* FAKE: retail copies the two 16-byte spans via BattleActorSlot; native host swaps the fields explicitly because 64-bit pointer alignment pads active_battler..action differently from BattleActorSlot. */
#define BATTLE_SWAP_ACTOR_SLOTS(battle, saved)                                                                  \
    FAKE((saved)                                      = *(BattleActorSlot*)&(battle).active_battler;            \
         *(BattleActorSlot*)&(battle).active_battler  = *(BattleActorSlot*)&(battle).target_selector;           \
         *(BattleActorSlot*)&(battle).target_selector = (saved))                                                \
    PORT((saved).battler = (battle).active_battler; (battle).active_battler = (battle).target_selector;         \
         (battle).target_selector = (saved).battler; (saved).action_type = (battle).action_type;                \
         (battle).action_type = (battle).target_action_type; (battle).target_action_type = (saved).action_type; \
         (saved).screen_x = (battle).active_screen_x; (battle).active_screen_x = (battle).target_screen_x;      \
         (battle).target_screen_x = (saved).screen_x; (saved).screen_y = (battle).active_screen_y;              \
         (battle).active_screen_y = (battle).target_screen_y; (battle).target_screen_y = (saved).screen_y;      \
         (saved).screen_depth         = (s16)(battle).active_screen_depth;                                      \
         (battle).active_screen_depth = (u16)(battle).target_screen_depth;                                      \
         (battle).target_screen_depth = (saved).screen_depth; (saved).actor = (battle).active_actor;            \
         (battle).active_actor = (battle).selected_actor; (battle).selected_actor = (saved).actor;              \
         (saved).action = (battle).action; (battle).action = (BattleAction*)(battle).active_turn;               \
         (battle).active_turn                              = (BattleTurn*)(saved).action)

/* D_801462E0 */
extern BattleState g_Battle;

/* FAKE: the phase and the outcome of g_Battle as globals of their own; the functions that take the address of one
 * of their bytes match only with a separate symbol. */
FAKE_ALIAS_DECL(BattleOutcome g_BattleOutcome);

/* FAKE: g_Battle.outcome.result as a plain byte; the functions that set a bit in it (boss endings, func_801E51DC) match only with this base. */
FAKE_ALIAS_DECL(u8 g_BattleResult);

/* The action the active battler runs (g_Battle.action_type); mirrors BattleCommandType. */
typedef enum BattleActionType {
    BATTLE_ACTION_NONE    = 0,
    BATTLE_ACTION_ATTACK  = 1, /* a plain attack: Battle_ApplyDamage */
    BATTLE_ACTION_DEFEND  = 2, /* enemy defend (ENEMY_EVENT_DEFEND) */
    BATTLE_ACTION_ESCAPE  = 3, /* enemy escape (ENEMY_EVENT_ESCAPE) */
    BATTLE_ACTION_ABILITY = 4, /* g_Battle.action_id indexes the ability table g_AbilityTraits */
    BATTLE_ACTION_ITEM    = 5, /* g_Battle.action_id is category << 8 | item id */
} BattleActionType;

/* The selected battler's row (g_BattleSelectedActor), stored by func_801D3624. */
/* FAKE: g_Battle.selected_actor as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(PartyMember* g_BattleSelectedActor);
FAKE_ALIAS_DECL(u16 g_BattleLevel);
/* FAKE: g_Battle.action_id as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(volatile u16 g_BattleActionId);
FAKE_ALIAS_DECL(u16 g_BattlePendingSlotFlags);
/* The slot that owns the pending panel: battle/battle/15 latches the selected slot
 * into it (func_8009FAE4), battle/battle/03 clears the 0x4000 event bit when the
 * active row's slot matches it (Battle_DefeatEnemy). */
extern u16         g_BattleTurnPriorityMultipliers[BATTLE_TURN_PRIORITY_TIER_COUNT];
/* D_801EAF88 */
extern volatile u8 g_BattleLevelThresholds[BATTLE_SIDE_COUNT * BATTLE_LEVEL_THRESHOLD_COUNT];
/* Enemy battler record base for both battle overlays. */
/* D_801EB2E8 */
FAKE_ALIAS_DECL(u8 g_BattleEnemies[BATTLE_ENEMIES_SPAN_BYTES]);
/* The battler the running effect acts on: the pointer battle/battle/03 and the bmagic
 * overlays advance through the effect steps. It is a non-volatile view on
 * purpose: some retail stores rely on the plain form, for example the counter
 * store in the return-jump delay slot of Battle_EndFormRestore. */
extern PartyMember* g_BattleEffectBattler;
/* The selection slot byte; battle/battle/15 re-reads it through a pointer. */
FAKE_ALIAS_DECL(volatile u8 g_BattleGeneColumn);
/* The current battler's enemy work row (the row at ENEMY_COMBATANT_BASE that
 * the battle mode is running). battle/battle/03 stores it when it arms a slot
 * (func_801E2170) and battle/battle/15 reads its cells (Battle_TriggerEnemyEvents). */
/* D_801EB4E8 */
extern EnemyBattler* g_BattleCurrentEnemy;
/* Enemy battler work record (stride 0x118, indexed by slot - 3). */
extern EnemyBattler  g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
/* The last battle's stat gains, which the bate stat screen adds to its character. */
extern u32           D_801FE4E8;
extern u8            D_801FE4EF;
extern u32           D_801FE4F0;

#endif
