#ifndef OVERLAY_BATTLE_BATTLE_15_H
#define OVERLAY_BATTLE_BATTLE_15_H

/* The battle/battle/15 overlay's local declarations: the command, step and damage dispatch tables, the actor views it shares with battle/battle/03 and the prototypes its units use. The common records are in battle/records. */

#include "battle/bmagic.h"
#include "overlays/battle/battle.h"

/* Struct & fake-alias padding / unknown spans */
#define BATTLE_STAT_DISPLAY_PAD_13_BYTES      5
#define BATTLE_TARGET_SELECTION_PAD_01_BYTES  0x0B
#define BATTLE_SELECTION_STATE_PAD_01_BYTES   0xA3
#define BATTLE_PANEL_EQUIP_PAD_26_BYTES       2
#define BATTLE_PANEL_GEOMETRY_PAD_00_BYTES    0x0A
#define BATTLE_PANEL_GEOMETRY_PAD_0B_BYTES    0x23
#define BATTLE_EQUIP_STACK_SCRATCH_BYTES      40
#define BATTLE_EQUIP_FRAME_PAD_BYTES          0x28
#define BATTLE_EQUIP_COMPARE_PAD_BYTES        32
#define BATTLE_EQUIP_COMPARE_FLAG_COUNT       8
#define BATTLE_RODATA_GAP_BYTES               4
#define BATTLE_EQUIP_LABEL_GAP_BYTES          8

/* Format strings */
#define BATTLE_FORMAT_SHORT_SIZE              4
#define BATTLE_FORMAT_LONG_SIZE               8

/* Command / step / mode callback handler counts */
#define BATTLE_ATTACK_COMMAND_STEP_COUNT      7
#define BATTLE_ABILITY_COMMAND_STEP_COUNT     17
#define BATTLE_EXAMINE_STEP_COUNT             4
#define BATTLE_ITEM_COMMAND_STEP_COUNT        12
#define BATTLE_ITEM_TARGET_MODE_COUNT         5
#define BATTLE_ITEM_TARGET_SIDE_MODE_COUNT    4
#define BATTLE_EQUIP_CHOICE_MODE_COUNT        4
#define BATTLE_EQUIP_ITEM_MODE_COUNT          5
#define BATTLE_EQUIP_COMMAND_MODE_COUNT       4
#define BATTLE_ESCAPE_COMMAND_STEP_COUNT      3
#define BATTLE_ESCAPE_FAIL_MODE_COUNT         4
#define BATTLE_ESCAPE_SCROLL_MODE_COUNT       3
#define BATTLE_JUMP_ATTACK_MODE_COUNT         7
#define BATTLE_OVERLAY_ACTOR_MODE_COUNT       2
#define BATTLE_AFTERIMAGE_MODE_COUNT          2
#define BATTLE_PANEL_MODE_COUNT               6
#define BATTLE_INVENTORY_PANEL_STEP_COUNT     5
#define BATTLE_ABILITY_LIST_PANEL_STEP_COUNT  3
#define BATTLE_EQUIP_COMPARE_PANEL_STEP_COUNT 4
#define BATTLE_EQUIP_CHOICE_PANEL_STEP_COUNT  4
#define BATTLE_DAMAGE_DELAY_MODE_COUNT        2
#define BATTLE_MEMBER_ACT_MODE_COUNT          2
#define BATTLE_GENE_ICON_STEP_COUNT           2
#define BATTLE_ACCESSION_ICON_STEP_COUNT      2

/* Gameplay, damage, sound, learn-odds, item-effect, and step-rule counts */
#define BATTLE_EQUIP_SLOT_CATEGORY_COUNT      8
#define BATTLE_ESCAPE_THRESHOLD_COUNT         8
#define BATTLE_ITEM_EFFECT_ID_COUNT           96
#define BATTLE_WEAPON_EFFECT_ID_COUNT         92
#define BATTLE_ARMOR_EFFECT_ID_COUNT          72
#define BATTLE_ACCESSORY_EFFECT_ID_COUNT      40
#define BATTLE_ITEM_EFFECT_COUNT              130
#define BATTLE_SUPER_COMBO_WEIGHT_COUNT       8
#define BATTLE_DAMAGE_RATE_COUNT              16
#define BATTLE_RESISTANCE_RATE_COUNT          8
#define BATTLE_DAMAGE_VARIANCE_COUNT          8
#define BATTLE_LEARN_DIFFICULTY_COUNT         8
#define BATTLE_LEARN_ODDS_COUNT               16
#define BATTLE_ATTACK_SOUND_HIT_STATE_COUNT   2
#define BATTLE_ATTACK_SOUND_ID_COUNT          7
#define BATTLE_CELL_PALETTE_TYPE_COUNT        8
#define BATTLE_PLAYER_STEP_RULE_COUNT         12
#define BATTLE_DRAGON_STEP_RULE_COUNT         28
#define BATTLE_DRAGON_BREATH_FORM_COUNT       28

/* UI draw, labels, sprite runs, gene grid, and range math */
#define BATTLE_AP_LABEL_WORD_COUNT            1
#define BATTLE_CHOICE_MARKER_HALFWORD_COUNT   4
#define BATTLE_CHOICE_LABEL_COUNT             3
#define BATTLE_CHOICE_LABEL_SIZE              6
#define BATTLE_FRAME_RUN_PART_COUNT           4
#define BATTLE_FRAME_TITLE_COUNT              2
#define BATTLE_FRAME_TITLE_SIZE               5
#define BATTLE_ABILITY_ICON_COUNT             25
#define BATTLE_ABILITY_LINE_RUN_PART_COUNT    4
#define BATTLE_PANEL_MARKER_PART_COUNT        2
#define BATTLE_PANEL_VALUE_RUN_PART_COUNT     14
#define BATTLE_MENU_TITLE_SIZE                8
#define BATTLE_ABILITY_TITLE_COUNT            4
#define BATTLE_PANEL_USE_LABEL_SIZE           4
#define BATTLE_PANEL_EQUIP_LABEL_SIZE         5
#define BATTLE_GENE_GRID_ROW_COUNT            4
#define BATTLE_GENE_GRID_COL_COUNT            6
#define BATTLE_COMMAND_GRID_SCROLL_COUNT      12
#define BATTLE_SVECTOR_HALFWORD_COUNT         4
#define BATTLE_RANGE_VECTOR_WORDS             8
#define BATTLE_AXIS_COUNT                     3
#define BATTLE_GTE_FLAG_COUNT                 2
#include "menu/save_data.h"
#include "platform/platform.h"

/* BattleAbilityPanel and BattleChoicePanel live in include/menu/panel.h. */

typedef StepHandlers3 BattleEffectStepHandlers;

ASSERT_PSX_SIZE(BattleEffectStepHandlers, 0x0C);

typedef ModeHandlers4 BattleSelectionEffectModeHandlers;

ASSERT_PSX_SIZE(BattleSelectionEffectModeHandlers, 0x10);

typedef ModeHandlers5 BattleChoicePanelModeHandlers;

ASSERT_PSX_SIZE(BattleChoicePanelModeHandlers, 0x14);

typedef StepHandlers3 BattleChoicePanelStepHandlers;

ASSERT_PSX_SIZE(BattleChoicePanelStepHandlers, 0x0C);

typedef StepHandlers5 BattleGeneListStepHandlers;

ASSERT_PSX_SIZE(BattleGeneListStepHandlers, 0x14);

/* retail addresses */

/* Engine helpers this target calls. The implementing bodies live in the
 * battle/battle/03 overlay; the call sites in this target fix the parameter roles
 * named in the prototypes below. */

/* The actor's target slot, signed, moved by one step before the wrap helper clamps it. */
#define ACTOR_TARGET_STEP(delta)           ((s8)g_BattleActorTurn->command.target + (delta))

/* Entry table at D_8014688E with its parallel id byte table at D_8014691A:
 * thirty records of stride 0x98, type 7 marks a live entry
 * (Battle_FindActorEntry, Battle_FindActorByEntry). */
/* Removed BATTLE_ENTRY_STRIDE: use g_Actors[i] directly. */
#define BATTLE_ENTRY_COUNT                 30
/* The type byte of a live entry; the other types are unproven. */
#define BATTLE_ENTRY_TYPE                  7

/* Battle menu UI sprite IDs drawn on the alternate sprite page (UI_SpriteDraw). */
#define BATTLE_SPRITE_COMPARE_RIGHT_EDGE   8
#define BATTLE_SPRITE_COMPARE_MID_LEFT     0x0D
#define BATTLE_SPRITE_COMPARE_MID_EDGE     0x0E
#define BATTLE_SPRITE_COMPARE_MID_RIGHT    0x0F
#define BATTLE_SPRITE_COMPARE_BOTTOM_LEFT  0x10
#define BATTLE_SPRITE_COMPARE_BOTTOM_EDGE  0x11
#define BATTLE_SPRITE_COMPARE_BOTTOM_RIGHT 0x12
#define BATTLE_SPRITE_TITLE_MARK_RIGHT     0x33

/* The hit-chance formula's quantities, in percentage points: the threshold is
 * the seeded roll's fifth over the base, capped at the max; the rate is the
 * base over the seeded roll's fifth, floored at the min. */
#define BATTLE_HIT_THRESHOLD_BASE          50
#define BATTLE_HIT_THRESHOLD_MAX           100
#define BATTLE_HIT_RATE_BASE               125
#define BATTLE_HIT_RATE_MIN                50

/* Pick the battler's step rule entry from the flagged, player and enemy tables.
 * Kept: as an inline the enemy table pointer loads into $a0 before the branch
 * (first instruction differs in both members). */
#define BATTLE_BATTLER_STEP_RULE(flagged, player, enemy)                                                  \
    do {                                                                                                  \
        u32 slot;                                                                                         \
        u8  battler;                                                                                      \
        u8  result;                                                                                       \
        battler = g_Battle.active_battler;                                                                \
        if (battler < 3u) {                                                                               \
            if ((g_Game.members[battler].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) != 0u) { \
                result = flagged[g_Battle.dragon_form];                                                   \
            } else {                                                                                      \
                result = player[g_Game.members[battler].chr.character_id];                                \
            }                                                                                             \
        } else {                                                                                          \
            slot   = (u32)battler - 3u;                                                                   \
            result = enemy[(u32)g_BattleEnemyBattlers[slot].type * 0x88u];                                \
        }                                                                                                 \
        return result;                                                                                    \
    } while (0)

/* The party formation g_SaveData.party.formation: Battle_ApplyFormationStats applies its stat changes. */
typedef enum PartyFormation {
    PARTY_FORMATION_NORMAL  = 0x00,
    PARTY_FORMATION_ATTACK  = 0x01,
    PARTY_FORMATION_DEFENSE = 0x02,
    PARTY_FORMATION_CHAIN   = 0x03,
    PARTY_FORMATION_MAGIC   = 0x04,
    PARTY_FORMATION_REFUGE  = 0x05, /* battle/battle/03 Battle_ApplyTurnDamage tests g_SaveData.party.formation == 5 */
} PartyFormation;

/* The selection byte g_Battle.selection: bit 7 marks an active selection, the low
 * seven bits are its slot. */
typedef enum BattleSelectionFlags {
    BATTLE_SELECTION_ACTIVE = 1 << 7,
} BattleSelectionFlags;

/* Player flag record of the selection table: stride 0x140, flag word at the
 * record's +0x128 (the table's base symbol D_80145FB8). */
typedef volatile struct BattleSelectionPlayer {
    volatile u32 flags; /* +0x128 */
    u8           pad_04[sizeof(PartyMember) - 0x04];
} BattleSelectionPlayer;

ASSERT_PSX_SIZE(BattleSelectionPlayer, 0x140);

typedef struct BattleStatDisplayTemplate {
    s16 max_hp;                                   /* 0x00 */
    s16 power;                                    /* 0x02 */
    s16 defense;                                  /* 0x04 */
    s16 agility;                                  /* 0x06 */
    s16 intelligence;                             /* 0x08 */
    u8  resistances[RES_INDEX_COUNT];             /* 0x0A */
    u8  pad_13[BATTLE_STAT_DISPLAY_PAD_13_BYTES]; /* 0x13 */
} BattleStatDisplayTemplate;

ASSERT_SIZE(BattleStatDisplayTemplate, 0x18);

/* Battle-local work record (stride 0x140 at g_Game.members). Offsets 0x24..0x4B
 * are the g_Self stores in Battle_CommandGridIconStart (retail asm byte/half/word
 * widths, matching its exact twin Battle_GeneListIconStart). +0x120/+0x124/+0x128 alias
 * D_80145FB0 (u8), D_80145FB4[i].flags (u32) and D_80145FB8[i].flags
 * (u32); 0x9F..0xA3 is the element-slot byte run Battle_SumElementDamage reads. */
/* BattlePlayerDamageStatus lives in include/game/state.h. */

/* BattleScrollCorner lives in overlays/battle/battle.h. */

/* Steps of the Dragon Gene menu state machine (g_BattleGeneStepHandlers). */
typedef enum BattleGeneStep {
    BATTLE_GENE_STEP_LOAD       = 0,
    BATTLE_GENE_STEP_OPEN_MENU  = 1,
    BATTLE_GENE_STEP_CHOICE     = 2,
    BATTLE_GENE_STEP_LEFT_LIST  = 3,
    BATTLE_GENE_STEP_GRID       = 4,
    BATTLE_GENE_STEP_RIGHT_LIST = 5,
    BATTLE_GENE_STEP_EDIT       = 6,
    BATTLE_GENE_STEP_COUNT      = 7,
} BattleGeneStep;

/* Sub-modes of each Dragon Gene menu step. */
enum {
    BATTLE_GENE_LOAD_MODE_COUNT       = 2,
    BATTLE_GENE_CHOICE_MODE_COUNT     = 5,
    BATTLE_GENE_LEFT_LIST_MODE_COUNT  = 7,
    BATTLE_GENE_GRID_MODE_COUNT       = 5,
    BATTLE_GENE_RIGHT_LIST_MODE_COUNT = 7,
    BATTLE_GENE_EDIT_MODE_COUNT       = 7,
};

#define BATTLE_DRAGON_BREATH_GROUP_COUNT 7
#define BATTLE_GENE_LIST_SCROLL_COUNT    12

typedef struct BattleLocalOffsets {
    Pos2 values[BATTLE_SCROLL_DIR_COUNT];
} BattleLocalOffsets;

ASSERT_SIZE(BattleLocalOffsets, 0x10);

typedef struct BattleGeneSlotState {
    u8 state;  /* 0x00 */
    u8 pad_01; /* 0x01 */
} BattleGeneSlotState;

ASSERT_SIZE(BattleGeneSlotState, 0x02);

/* Declarations and record types this target owns; the units below carried
 * the same text in their own file-local copies.
 * Evidence: tasks/types-all/decl-census.tsv, tasks/types-all/inventory.tsv. */
typedef struct BattleTargetSelection {
    u8   sel;
    u8   pad_01[BATTLE_TARGET_SELECTION_PAD_01_BYTES];
    s16* record;
} BattleTargetSelection;

ASSERT_PSX_SIZE(BattleTargetSelection, 0x10);

/* What a triggered event packet changes in the enemy (BattleEventPacket.effect_type). Battle_ApplyEnemyEvent
 * applies it, then always copies the packet's choice_ai and eight skills into the enemy, rescales its stats and
 * queues the packet's panel. */
typedef enum BattleEventEffect {
    BATTLE_EVENT_EFFECT_AI_ONLY     = 0, /* nothing more than choice_ai and the skills */
    BATTLE_EVENT_EFFECT_ACTIONS     = 1, /* event_flags (EnemyEventFlags) = selector */
    BATTLE_EVENT_EFFECT_STATUS      = 2, /* Battle_CureStatus with every bit, then the selector's status bits added */
    BATTLE_EVENT_EFFECT_STATS       = 3, /* each selected stat scaled by value (Battle_ScaleEnemyStat) */
    BATTLE_EVENT_EFFECT_RESISTANCES = 4, /* each selected resistance set to value (Battle_SetEnemyResistance) */
    BATTLE_EVENT_EFFECT_ITEM_RATES  = 5, /* selector 0x2: drops[0] (the row Steal takes), 0x1: drops[1]; rate = value */
    BATTLE_EVENT_EFFECT_REWARDS     = 6, /* selector 0x2: exp, 0x1: zenny; scaled by value / 10, capped at 0xFFFF */
    BATTLE_EVENT_EFFECT_BATTLE_FLAG = 7, /* g_Battle.enemy_event_selector = selector; event type 39 tests it for 1 */
} BattleEventEffect;

/* Bit positions (MSB first) of BattleEventPacket.selector for BATTLE_EVENT_EFFECT_RESISTANCES;
 * maps the 8 elemental resistances, skipping RES_INDEX_STATUS. */
typedef enum BattleEventElement {
    BATTLE_EVENT_ELEMENT_FIRE     = 0,
    BATTLE_EVENT_ELEMENT_FROST    = 1,
    BATTLE_EVENT_ELEMENT_ELECTRIC = 2,
    BATTLE_EVENT_ELEMENT_EARTH    = 3,
    BATTLE_EVENT_ELEMENT_WIND     = 4,
    BATTLE_EVENT_ELEMENT_HOLY     = 5,
    BATTLE_EVENT_ELEMENT_PSIONIC  = 6,
    BATTLE_EVENT_ELEMENT_DEATH    = 7,
} BattleEventElement;

/* One battle event packet (0x10 bytes) of the event table at 0x800E407C: the
 * table holds four packets per enemy type record, at the type record's +0x34.
 *
 * Evidence: the retail reads the packet's +0x00 with `lbu` and switches on it
 * (Battle_TriggerEnemyEvents), its +0x01 with `lbu` and switches on it (Battle_ApplyEnemyEvent),
 * its +0x02 and +0x03 with `lbu`, its +0x04 with `lbu`, its +0x06 with `lh`
 * and its +0x08..+0x0F with `lbu` (Battle_ApplyEnemyEvent). */
typedef struct BattleEventPacket {
    u8  type;        /* +0x00 the type Battle_TriggerEnemyEvents switches on to pick the trigger test */
    u8  effect_type; /* +0x01 the BattleEventEffect Battle_ApplyEnemyEvent switches on */
    u8  selector;    /* +0x02 the bits that select the cells the packet updates */
    u8  value;       /* +0x03 the value the selected cells take */
    u8  choice_ai;   /* +0x04 the byte copied to the work record's +0x7E */
    u8  pad_05;
    s16 panel_id;                  /* +0x06 the panel id; Battle_ApplyEnemyEvent stores it in the panel-owner table */
    u8  skills[ENEMY_SKILL_COUNT]; /* +0x08 the eight skill IDs copied to EnemyBattler.skills */
} BattleEventPacket;

ASSERT_OFFSET(BattleEventPacket, type, 0x00);
ASSERT_OFFSET(BattleEventPacket, effect_type, 0x01);
ASSERT_OFFSET(BattleEventPacket, selector, 0x02);
ASSERT_OFFSET(BattleEventPacket, value, 0x03);
ASSERT_OFFSET(BattleEventPacket, choice_ai, 0x04);
ASSERT_OFFSET(BattleEventPacket, panel_id, 0x06);
ASSERT_OFFSET(BattleEventPacket, skills, 0x08);
ASSERT_SIZE(BattleEventPacket, 0x10);

/* What makes an event packet trigger (BattleEventPacket.type). Battle_TriggerEnemyEvents tests the hit
 * types after a hit: the once-only ones trigger at most once per battle and the REPEAT ones at every hit.
 * Battle_RunEnemyEvents tests the state types (11 to 39) for every enemy slot: a packet triggers when its
 * condition turns true and is re-armed when it turns false. Neither tests BATTLE_EVENT_NONE, the type of an
 * unused packet. */
typedef enum BattleEventTrigger {
    BATTLE_EVENT_HIT_FIRE             = 0,
    BATTLE_EVENT_HIT_FROST            = 1,
    BATTLE_EVENT_HIT_ELECTRIC         = 2,
    BATTLE_EVENT_HIT_EARTH            = 3,
    BATTLE_EVENT_HIT_WIND             = 4,
    BATTLE_EVENT_HIT_HOLY             = 5,
    BATTLE_EVENT_HIT_PSIONIC          = 6,
    BATTLE_EVENT_HIT_DEATH            = 7,
    BATTLE_EVENT_HIT_STATUS           = 8,
    BATTLE_EVENT_HIT_BY_ABILITY       = 9,
    BATTLE_EVENT_HIT_BY_ATTACK        = 10,
    BATTLE_EVENT_HP_QUARTER           = 11, /* hp <= max_hp / 4 */
    BATTLE_EVENT_HP_HALF              = 12, /* hp <= max_hp / 2 */
    BATTLE_EVENT_AP_FIFTH             = 13, /* ap <= max_ap / 5 */
    BATTLE_EVENT_ENEMY_LOW_HP         = 14, /* a living enemy, itself included, has STATUS_LOW_HP */
    BATTLE_EVENT_ENEMY_DOWN           = 15, /* fewer enemies alive than at the start */
    BATTLE_EVENT_LAST_ENEMY           = 16, /* one enemy alive */
    BATTLE_EVENT_HP_OVER_HALF         = 17, /* hp > max_hp / 2 */
    BATTLE_EVENT_AP_OVER_HALF         = 18, /* ap > max_ap / 2 */
    BATTLE_EVENT_ROUND_2              = 19,
    BATTLE_EVENT_ROUND_10             = 20,
    BATTLE_EVENT_OUTLEVELED           = 21, /* the first party member is 6 or more levels above the enemy */
    BATTLE_EVENT_BLINDED              = 22,
    BATTLE_EVENT_POISONED             = 23,
    BATTLE_EVENT_NOTHING_TO_STEAL     = 24, /* drops[0], the row Steal takes, has no chance left */
    BATTLE_EVENT_EVEN_ROUND           = 25,
    BATTLE_EVENT_ODD_ROUND            = 26,
    BATTLE_EVENT_THIRD_ROUND          = 27, /* round % 3 == 0 */
    BATTLE_EVENT_NOT_THIRD_ROUND      = 28, /* round % 3 != 0 */
    BATTLE_EVENT_ONE_MEMBER_LEFT      = 29, /* one party member alive */
    BATTLE_EVENT_NOT_ONE_MEMBER_LEFT  = 30,
    BATTLE_EVENT_NO_ENEMY_DOWN        = 31, /* every enemy of the start alive */
    BATTLE_EVENT_NOT_LAST_ENEMY       = 32,
    BATTLE_EVENT_REPEAT_HIT_FIRE      = 33,
    BATTLE_EVENT_REPEAT_HIT_FROST     = 34,
    BATTLE_EVENT_REPEAT_HIT_ELECTRIC  = 35,
    BATTLE_EVENT_REPEAT_HIT_BY_ATTACK = 36,
    BATTLE_EVENT_LETHAL_HIT           = 37,
    BATTLE_EVENT_OTHERS_TRIGGERED     = 38, /* every other packet of the enemy in use and triggered */
    BATTLE_EVENT_NONE                 = 99,
} BattleEventTrigger;

/* The enemy record of the encounter block from its event packets (+0x34) on: ENEMY_AI_COUNT packets, then the rest of
 * the Enemy record. The address view of the cell that Enemy.ai covers; retail addresses it as a constant. */
typedef struct BattleEnemyEvents {
    BattleEventPacket packets[ENEMY_AI_COUNT];
    u8                pad_40[ENEMY_STRIDE - ENEMY_AI_COUNT * sizeof(BattleEventPacket)];
} BattleEnemyEvents;

ASSERT_SIZE(BattleEnemyEvents, ENEMY_STRIDE);

#define BATTLE_ENEMY_EVENTS ((BattleEnemyEvents*)ENCOUNTER_ENEMIES[0].ai)

typedef struct BattleSelectionState {
    volatile u8 active_count; /* +0x00 */
    volatile u8 pad_01[BATTLE_SELECTION_STATE_PAD_01_BYTES];
    volatile u8 selection_index; /* +0xA4 */
} BattleSelectionState;

ASSERT_SIZE(BattleSelectionState, 0xa5);

/* The same cell read without the reload is g_BattleWorkCell: Battle_CureStatus's
 * save/restore keeps the plain word. A second name is the only form that keeps
 * the retail `lui`/`sw` pairs; the address is an `alias:true` row of the image's table in config/symbols/<image>.toml. */
FAKE_ALIAS_DECL(uptr g_BattleWorkCell);

/* D_80096994 */
extern BattleEffectStepHandlers g_BattleGeneIconStepHandlers;
/* D_800969A0 */
extern BattleEffectStepHandlers g_BattleAccessionIconStepHandlers;
/* D_800969AC */
extern BattleEffectStepHandlers g_BattleGeneListIconStepHandlers;
/* D_800969B8 */
extern BattleEffectStepHandlers g_BattleCommandGridIconStepHandlers;

#define BATTLE_SELECTION_EFFECT_GROUP_COUNT 2
/* D_800969C4 */
extern BattleSelectionEffectModeHandlers g_BattleSelectionEffectModeHandlers[BATTLE_SELECTION_EFFECT_GROUP_COUNT];

/* D_800969E4 */
extern BattleChoicePanelModeHandlers g_BattleChoicePanelModeHandlers;
/* D_800969F8 */
extern BattleChoicePanelStepHandlers g_BattleAPPanelStepHandlers;
/* D_80096A04 */
extern volatile u8                   g_BattleFormatAPCost[BATTLE_FORMAT_SHORT_SIZE];
/* D_80096A08 */
extern BattleChoicePanelStepHandlers g_BattleChoiceBoxesStepHandlers;
/* D_80096A14 */
extern BattleGeneListStepHandlers    g_BattleGeneListStepHandlers;
/* Main-executable battle state consumed by target-local lifts. */
/* D_80096A28 */
extern char                          g_BattleFormatCount[BATTLE_FORMAT_SHORT_SIZE];
/* D_80096A2C */
extern char                          g_BattleFormatAP[BATTLE_FORMAT_LONG_SIZE];
/* D_80096A34 */
extern BattleChoicePanelStepHandlers g_BattleCommandListStepHandlers;
/* D_80096A40 */
extern BattleChoicePanelStepHandlers g_BattleCommandGridStepHandlers;
/* D_80096A54 */
extern char                          g_BattleFormatValue[BATTLE_FORMAT_LONG_SIZE];
/* D_800B43B8 */
extern Callback                      g_BattleAttackCommandStepHandlers[BATTLE_ATTACK_COMMAND_STEP_COUNT];
/* D_800B43D4 */
extern Callback                      g_BattleAbilityCommandStepHandlers[BATTLE_ABILITY_COMMAND_STEP_COUNT];
extern Callback                      g_BattleExamineStepHandlers[BATTLE_EXAMINE_STEP_COUNT];
/* D_800B4428 */
extern Callback                      g_BattleItemCommandStepHandlers[BATTLE_ITEM_COMMAND_STEP_COUNT];
/* D_800B4458 */
extern Callback                      g_BattleItemTargetModeHandlers[BATTLE_ITEM_TARGET_MODE_COUNT];
/* D_800B446C */
extern Callback                      g_BattleItemTargetSideModeHandlers[BATTLE_ITEM_TARGET_SIDE_MODE_COUNT];
/* D_800B447C */
extern Callback                      g_BattleEquipChoiceModeHandlers[BATTLE_EQUIP_CHOICE_MODE_COUNT];
/* D_800B448C */
extern Callback                      g_BattleEquipItemModeHandlers[BATTLE_EQUIP_ITEM_MODE_COUNT];
/* D_800B44A0 */
void                                 Effect_ShakeScreen(void);
extern Callback                      g_BattleEquipCommandModeHandlers[BATTLE_EQUIP_COMMAND_MODE_COUNT];
/* D_800B44B0 */
extern u8                            g_BattleEquipSlotCategories[BATTLE_EQUIP_SLOT_CATEGORY_COUNT];
/* D_800B44B8 */
extern u8                            g_BattleUnequipSlotCategories[BATTLE_EQUIP_SLOT_CATEGORY_COUNT];
/* D_800B44C8 */
extern Callback                      g_BattleEscapeCommandStepHandlers[BATTLE_ESCAPE_COMMAND_STEP_COUNT];
/* D_800B44D4 */
extern Callback                      g_BattleEscapeFailModeHandlers[BATTLE_ESCAPE_FAIL_MODE_COUNT];
/* D_800B44E4 */
extern Callback                      g_BattleEscapeScrollModeHandlers[BATTLE_ESCAPE_SCROLL_MODE_COUNT];
/* D_800B44F0 */
extern u8                            g_BattleEscapeThresholds[BATTLE_ESCAPE_THRESHOLD_COUNT];
/* D_800B44F8 */
extern u8                            g_BattleAbilityEffectIds[BATTLE_ACTION_SELECTION_COUNT];
/* D_800B46E4 */
/* D_800B470C */
extern u8*                           g_BattleCategoryEffectIds[ITEM_STANDARD_CATEGORY_COUNT];
/* D_800B471C */
extern Callback                      g_BattleItemEffects[BATTLE_ITEM_EFFECT_COUNT];
/* D_800B4924 */
extern s8                            g_BattleSuperComboWeights[BATTLE_SUPER_COMBO_WEIGHT_COUNT];
/* D_800B492C */
extern u16                           g_BattleDamageRates[BATTLE_DAMAGE_RATE_COUNT];
/* Overlay data and routines the sources use; names are the retail addresses. */
/* D_800B494C */
extern s16                           g_BattleElementHitRates[BATTLE_RESISTANCE_RATE_COUNT];
/* D_800B495C */
extern s16                           g_BattleElementDamageRates[BATTLE_RESISTANCE_RATE_COUNT];
/* D_800B496C */
extern s16                           g_BattleHolyHitRates[BATTLE_RESISTANCE_RATE_COUNT];
/* D_800B497C */
extern s16                           g_BattleHealRates[BATTLE_RESISTANCE_RATE_COUNT];
extern s16                           g_BattleDamageVariance[BATTLE_DAMAGE_VARIANCE_COUNT];
extern u16*                          g_BattleDragonArchives[DRAGON_ARCHIVE_FORM_COUNT][DRAGON_ARCHIVE_FACING_COUNT];
extern u16                           g_BattleDragonArchiveRowsA[DRAGON_ARCHIVE_GROUP_COUNT][DRAGON_ARCHIVE_SLOT_COUNT];
extern u16                           g_BattleDragonArchiveSoloA[DRAGON_ARCHIVE_SOLO_COUNT];
extern u16                           g_BattleDragonArchiveRowB[DRAGON_ARCHIVE_SLOT_COUNT];
extern u16                           g_BattleDragonArchiveSoloB[DRAGON_ARCHIVE_SOLO_COUNT];
extern u16                           g_BattleDragonArchiveRowsC[DRAGON_ARCHIVE_GROUP_COUNT][DRAGON_ARCHIVE_SLOT_COUNT];
extern u8                            g_DragonFormMessageIds[DRAGON_FORM_MESSAGE_COUNT];
/* D_800B4CAC */
extern Callback                      g_BattleGeneStepHandlers[BATTLE_GENE_STEP_COUNT];
/* D_800B4CC8 */
extern Callback                      g_BattleGeneLoadModeHandlers[BATTLE_GENE_LOAD_MODE_COUNT];
/* D_800B4CD0 */
extern Callback                      g_BattleGeneChoiceModeHandlers[BATTLE_GENE_CHOICE_MODE_COUNT];
/* D_800B4CE4 */
extern Callback                      g_BattleGeneLeftListModeHandlers[BATTLE_GENE_LEFT_LIST_MODE_COUNT];
/* D_800B4D00 */
extern Callback                      g_BattleGeneGridModeHandlers[BATTLE_GENE_GRID_MODE_COUNT];
/* D_800B4D14 */
extern Callback                      g_BattleGeneRightListModeHandlers[BATTLE_GENE_RIGHT_LIST_MODE_COUNT];
/* D_800B4D30 */
extern Callback                      g_BattleGeneStep6ModeHandlers[BATTLE_GENE_EDIT_MODE_COUNT];
/* D_800B4D7C */
extern u8                            g_GeneAffinityRows[GENE_ID_COUNT][GENE_AFFINITY_COUNT];
/* D_800B4E78 */
extern u8                            g_DragonBaseMultipliers[DRAGON_BASE_FORM_COUNT][DRAGON_STAT_MULTIPLIER_COUNT];
/* D_800B4E94 */
extern u8                            s_BattleAffinityLevelBonus[GENE_AFFINITY_GROUP_COUNT][GENE_AFFINITY_LEVEL_COUNT];
extern DragonFormStats               g_DragonFormStats[DRAGON_FORM_STATS_COUNT];
/* D_800B5008 */
extern u8                            g_BattleFormAbilityIds[DRAGON_FORM_STATS_COUNT][DRAGON_FORM_ABILITY_SLOTS];
/* D_800B51E8 */
extern ScreenOrigin                  g_BattleEnemyPanelOrigins[BATTLE_SCROLL_DIR_COUNT];

/* D_800B70AC */
extern u8          g_BattleGeneListScrollItems[BATTLE_GENE_LIST_SCROLL_COUNT];
extern PartyMember s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT];
/* D_800B50B0 */
extern Callback    g_BattleJumpAttackModeHandlers[BATTLE_JUMP_ATTACK_MODE_COUNT];
/* D_800B50CC */
extern Callback    g_BattleOverlayActorModeHandlers[BATTLE_OVERLAY_ACTOR_MODE_COUNT];
/* D_800B50D4 */
extern Callback    g_BattleUpdateAfterimageModeHandlers[BATTLE_AFTERIMAGE_MODE_COUNT];
/* D_800B50DC */
extern u8          g_BattleLearnOdds[BATTLE_LEARN_ODDS_COUNT];
/* D_800B50E4 */
extern u8          g_BattleLearnOddsPeco[BATTLE_LEARN_DIFFICULTY_COUNT];
/* D_800B50EC */
extern u16         g_BattleAttackSounds[BATTLE_ATTACK_SOUND_HIT_STATE_COUNT][BATTLE_ATTACK_SOUND_ID_COUNT];
/* D_800B5108 */
extern Callback    g_BattleLoadScriptedEncounterHandlers[BATTLE_ENC_COUNT];
#define BATTLE_STAT_CHANGE_COUNT       4
#define BATTLE_EFFECT_ACTOR_MODE_COUNT 4
#define BATTLE_PANEL_UV_BYTES          36

/* D_800B6BF0 */
extern u8                 g_BattleStatChangeStats[BATTLE_STAT_CHANGE_COUNT];
/* D_800B6BF4 */
extern Callback           g_BattleEffectActorModeHandlers[BATTLE_EFFECT_ACTOR_MODE_COUNT];
/* D_800B6C04 */
extern u8                 g_BattlePanelUV[BATTLE_PANEL_UV_BYTES];
/* D_800B6C28 */
extern u8                 s_BattleCellRowCount[BATTLE_CELL_PALETTE_TYPE_COUNT];
/* D_800B6C30 */
extern u8                 s_BattleCellRowDivisor[BATTLE_CELL_PALETTE_TYPE_COUNT];
/* D_800B6C38 */
extern u8                 s_BattleCellRowScale[BATTLE_CELL_PALETTE_TYPE_COUNT];
/* D_800B6C40 */
extern u8                 g_BattlePlayerStepRules[BATTLE_PLAYER_STEP_RULE_COUNT];
/* D_800B6C4C */
extern u8                 g_BattleDragonStepRules[BATTLE_DRAGON_STEP_RULE_COUNT];
/* D_800B6C68 */
extern u8                 g_BattlePlayerAltStepRules[BATTLE_PLAYER_STEP_RULE_COUNT];
/* D_800B6C74 */
extern u8                 g_BattleDragonAltStepRules[BATTLE_DRAGON_STEP_RULE_COUNT];
/* D_800B6C90 */
extern BattleLocalOffsets g_BattleDragonBreathOffsets[BATTLE_DRAGON_BREATH_GROUP_COUNT];
/* D_800B6D00 */
extern u8                 g_BattleDragonBreathGroups[BATTLE_DRAGON_BREATH_FORM_COUNT];
/* D_800B6D1C */
extern volatile u32       g_BattleAPLabel[BATTLE_AP_LABEL_WORD_COUNT];
extern volatile u16       g_BattleChoiceBoxMarker[BATTLE_CHOICE_MARKER_HALFWORD_COUNT];
extern volatile u16       g_BattleChoiceFixedMarker[BATTLE_CHOICE_MARKER_HALFWORD_COUNT];
extern u8                 g_BattleChoiceLabels[BATTLE_CHOICE_LABEL_COUNT][BATTLE_CHOICE_LABEL_SIZE];
extern SpriteRunPart      s_BattleFrameLeftRun[BATTLE_FRAME_RUN_PART_COUNT];
extern SpriteRunPart      s_BattleFrameRightRun[BATTLE_FRAME_RUN_PART_COUNT];
/* D_800B6D5C */
extern u8                 s_BattleFrameTitles[BATTLE_FRAME_TITLE_COUNT][BATTLE_FRAME_TITLE_SIZE];
/* D_800B6D68 */
extern u8                 s_BattleAbilityIcon[BATTLE_ABILITY_ICON_COUNT];
/* D_800B6D84 */
extern SpriteRunPart      s_BattleAbilityLine1Run[BATTLE_ABILITY_LINE_RUN_PART_COUNT];
/* D_800B6D90 */
extern SpriteRunPart      s_BattleAbilityLine2Run[BATTLE_ABILITY_LINE_RUN_PART_COUNT];
/* D_800B6D9C */
extern SpriteRunPart      s_BattleAbilityLine1FlagRun[BATTLE_ABILITY_LINE_RUN_PART_COUNT];
/* D_800B6DA8 */
extern SpriteRunPart      s_BattleAbilityLine2FlagRun[BATTLE_ABILITY_LINE_RUN_PART_COUNT];
/* The panel slots' palette and sprite blocks; Battle_DrawUseEquipBoxes hands their
 * addresses to func_8014F800 and UI_SpriteDrawRun. */
/* D_800B6DCC */
extern SpriteRunPart      s_BattlePanelSelectedMarker[BATTLE_PANEL_MARKER_PART_COUNT];
/* D_800B6DD4 */
extern SpriteRunPart      s_BattlePanelUnselectedMarker[BATTLE_PANEL_MARKER_PART_COUNT];
/* D_800B6DDC */
extern SpriteRunPart      s_BattlePanelValueRun[BATTLE_PANEL_VALUE_RUN_PART_COUNT];
/* D_800B6E08 */
extern Callback           g_BattlePanelModeHandlers[BATTLE_PANEL_MODE_COUNT];
/* D_800B6E20 */
extern Callback           g_BattleInventoryPanelStepHandlers[BATTLE_INVENTORY_PANEL_STEP_COUNT];
/* D_800B6E34 */
extern Callback           g_BattleAbilityListPanelStepHandlers[BATTLE_ABILITY_LIST_PANEL_STEP_COUNT];
/* D_800B6E40 */
extern Callback           g_BattleEquipComparePanelStepHandlers[BATTLE_EQUIP_COMPARE_PANEL_STEP_COUNT];
/* D_800B6E50 */
extern Callback           g_BattleEquipChoicePanelStepHandlers[BATTLE_EQUIP_CHOICE_PANEL_STEP_COUNT];
/* D_800B6EC4 */
extern char*              g_BattleAbilityTitles[BATTLE_ABILITY_TITLE_COUNT];
/* D_800B6ED4 */
extern char*              g_BattleDragonTitle;

/* The stat labels, slot icons and slot categories inside the panel data block, then the
 * second label block. */
typedef struct BattlePanelEquipTables {
    u8 stat_labels[EQUIP_PREVIEW_STAT_COUNT][MENU_EQUIP_STAT_LABEL_SIZE];
    u8 slot_icons[MENU_EQUIP_SLOT_ICON_BYTES];
    u8 slot_categories[EQUIP_SLOT_COUNT];
    u8 pad_26[BATTLE_PANEL_EQUIP_PAD_26_BYTES];
} BattlePanelEquipTables;

ASSERT_SIZE(BattlePanelEquipTables, 0x28);

extern BattlePanelEquipTables s_BattlePanelEquipTables;
/* D_800B6F3C */
extern char                   s_BattlePanelUseLabel[BATTLE_PANEL_USE_LABEL_SIZE];
/* D_800B6F40 */
extern char                   s_BattlePanelEquipLabel[BATTLE_PANEL_EQUIP_LABEL_SIZE];
/* D_800B6F50 */
extern u8                     s_BattleEquipment[EQUIP_SLOT_COUNT];
/* D_800B6F58 */
extern u8                     g_BattleDragonId;
/* D_800B6F5C */
extern u8                     g_BattleSelectedDragonPalette;
/* D_800B6F60 */
extern s8                     g_BattleGeneAffinity[GENE_AFFINITY_COUNT];
/* D_800B7070 */
extern u8 g_BattleGeneGrid[BATTLE_GENE_GRID_ROW_COUNT]
                          [BATTLE_GENE_GRID_COL_COUNT]; /* Flag bytes read back by the panel: one u8 per table entry. */
/* D_800B7088 */
extern BattleGeneSlotState g_BattleGeneSlotStates[GENE_ID_COUNT]; /* Flag bytes cleared at a two-byte stride. */
/* D_800B70B8 */
extern u8                  g_BattleCommandGridScrollItems[BATTLE_COMMAND_GRID_SCROLL_COUNT];
/* Playable-character records are byte-addressed; each typed record is 0xA4 bytes. */
FAKE_ALIAS_DECL(volatile u32 D_80144F60[BESTIARY_FLAG_WORDS]);
FAKE_ALIAS_DECL(u8 D_801454FD); /* plain: Battle_SelectItem stores it outside the volatile order */
FAKE_ALIAS_DECL(volatile u8 D_801454FE);
FAKE_ALIAS_DECL(volatile u8 D_801454FF);
/* D_80145500 */
/* D_80145FB4 and D_80145FB8 live in include/game/state.h. */
/* FAKE: g_Battle.ui_step as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(volatile u8 g_BattleUIStep);

FAKE_ALIAS_DECL(BattleSelectionState g_BattleSelectionState);
/* FAKE: g_Battle.active_battler as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(volatile u8 g_BattleActiveBattler);
/* Per-access views of a symbol at the same address, named by an `alias = true` row in config/symbols/<image>.toml (this image's
 * table or battle/battle/03's). Units that need retail's separate %hi/%lo pair for one cell use them; a cast of the
 * canonical symbol merges the pair and changes the bytes. */
FAKE_ALIAS_DECL(u8 g_BattleActiveBattler_nv);
/* FAKE: g_Battle.target as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(volatile u8 g_BattleTarget);
FAKE_ALIAS_DECL(u8 g_BattleTarget_nv);
FAKE_ALIAS_DECL(u16 D_801463B4);
/* D_801463D8 */
/* g_BattleChoicePanel and D_80148594..D_801485BE live in include/menu/panel.h. */
FAKE_ALIAS_DECL(s16 D_801485CA);
FAKE_ALIAS_DECL(u8* D_801485D8);
FAKE_ALIAS_DECL(volatile u16 D_801485EC);
FAKE_ALIAS_DECL(s16 D_801485EE);
FAKE_ALIAS_DECL(volatile u8 g_MenuSelectValue);
/* Proven game-RAM base for battle state (0x80140000). Battle_ResetPartyStats already
 * references it through a local extern of this exact type. */
/* Handle ring slot array: one u32 per 8-byte record (Battle_GeneEditPickRow writes
 * g_BattleMessages[(g_BattleMessageWriteIndex - 1) & 0xF].text). */
extern char g_MenuInventoryCountFormat[BATTLE_FORMAT_LONG_SIZE];
/* D_801CAF13: g_Abilities[ABILITY_QUAKE].power as a direct symbol for Battle_UseAngler. */
FAKE_ALIAS_DECL(u8 g_QuakeAbilityPower);
/* D_801EBEF0 */
extern BattleStatDisplayTemplate g_BattleStatDisplayTemplate;
/* D_801EC30C: volatile direct-address view of g_BattleCalcStats[1].power. */
FAKE_ALIAS_DECL(volatile u16 g_BattleCalcAttackerPower);

/* The battle program's handler tables call these functions. */
/* func_80097FE8 */
void Battle_OpenChoicePanel(void);
/* func_80099364 */
void Battle_ChooseEquipAction(void);
/* func_80099568 */
void Battle_SelectEquipSlot(void);
/* func_80099830 */
void Battle_SelectEquipChoice(void);
/* func_80099B74 */
void Battle_SelectEquipItem(void);
/* func_80099E80 */
void Battle_RouteEquipItem(void);
/* func_80099F90 */
void Battle_UpdateEquipItemMode(void);
void Battle_UpdateEquipCommandMode(void);
/* func_8009AF84 */
void Battle_InitItemPanel(void);
/* func_8009B20C */
void Battle_ClearMenuPanels(void);

void        Battle_RunEnemyEvents(void);
/* func_8009C994 */
extern void Battle_ApplyEnemyEvent(EnemyBattler* work_arg, BattleEventPacket* event);
/* func_8009CF80 */
void        Battle_SetEnemyResistance(u8* record, s32 index, s32 new_value);
/* func_8009CFEC */
void        Battle_MergeEnemyPanels(void);
void        Battle_ApplyAbilityDamage(void);
/* func_8009DE18 */
extern void Battle_ApplyHeal(void);
/* func_8009DE8C */
void        Battle_HealFullHP(void);
/* func_8009E500 */
extern void Battle_DrainAP(void);
/* func_8009EA30 */
void        Battle_CastBlind(void);
/* func_8009EA8C */
void        Battle_DealHalfWeaponDamage(void);
/* func_8009EACC */
void        Battle_CastSnap(void);
/* func_8009EB28 */
void        Battle_CastAirRaid(void);
/* func_8009EC48 */
void        Battle_CastShadowwalk(void);
/* func_8009EDB4 */
void        Battle_CastCharge(void);
/* func_8009EECC */
void        Battle_CastChill(void);
/* func_8009EF08 */
void        Battle_ChangeIntelligence(void);
/* func_8009EF28 */
void        Battle_CastRiskyBlow(void);
/* func_8009EFB8 */
void        Battle_DealActionElementDamage(void);
/* func_8009F010 */
void        Battle_CastMindSword(void);
/* func_8009F0A4 */
void        Battle_CastFlyingKick(void);
/* func_8009F1BC */
void        Battle_CastAura(void);
/* func_8009F258 */
void        Battle_InflictSilence(void);
/* func_8009F278 */
void        Battle_CastQuake(void);
/* func_8009F2B0 */
void        Battle_CastTyphoon(void);
/* func_8009F2E8 */
void        Battle_CastLightning(void);
/* func_8009F320 */
void        Battle_HalveDamage(void);
/* func_8009F3DC */
void        Battle_CastMight(void);
/* func_8009F414 */
void        Battle_CastInferno(void);
/* func_8009F44C */
void        Battle_CastBlizzard(void);
/* func_8009F484 */
void        Battle_CastSirocco(void);
/* func_8009F4BC */
void        Battle_CastFlare(void);
/* func_8009F4F4 */
void        Battle_CastProtect(void);
/* func_8009F52C */
void        Battle_CastWeaken(void);
/* func_8009F564 */
void        Battle_CastFireblast(void);
/* func_8009F59C */
void        Battle_CastCyclone(void);
/* func_8009F5D4 */
void        Battle_CastSilence(void);
/* func_8009F60C */
void        Battle_CastJolt(void);
/* func_8009F644 */
void        Battle_CastHeal(void);
/* func_8009F67C */
void        Battle_CastSimoon(void);
/* func_8009F6B4 */
void        Battle_CastBarrier(void);
/* func_8009F6EC */
void        Battle_CastBonebreak(void);
/* func_8009F758 */
void        Battle_DealQuarterWeaponDamage(void);
/* func_8009F7EC */
void        Battle_ThirdHPDamage(void);
/* func_8009F814 */
void        Battle_FullHPDamage(void);
/* func_8009F83C */
void        Battle_HalfHPDamage(void);
/* func_8009F864 */
void        Battle_InflictParalysis(void);
/* func_8009F884 */
void        Battle_CastFrostStrike(void);
/* func_8009F978 */
void        Battle_InflictBlindness(void);
/* func_8009F998 */
void        Battle_InflictPoison(void);
/* func_8009F9B8 */
void        Battle_CastHowling(void);
/* func_8009F9E0 */
void        Battle_CastRest(void);
/* func_8009FA20 */
void        Battle_DealMultiHitDamage(void);
/* func_8009FAE4 */
void        Battle_CastInfluence(void);
/* func_8009FB38 */
void        Battle_CastWeretiger(void);
/* func_8009FE10 */
void        Battle_CastSnooze(void);
/* func_8009FE70 */
void        Battle_Heal1HP(void);
/* func_8009FE84 */
void        Battle_Heal80HP(void);
/* func_8009FE98 */
void        Battle_Heal240HP(void);
/* func_8009FEAC */
void        Battle_Heal5AP(void);
/* func_8009FED0 */
void        Battle_Heal40AP(void);
/* func_8009FEF4 */
void        Battle_UseAngler(void);
/* func_8009FF7C */
void        Battle_CastMyollnir(void);
/* func_8009FFB4 */
void        Battle_FullRestore(void);
/* func_8009FFE4 */
void        Battle_Heal5HP(void);
/* func_8009FFF8 */
void        Battle_DoNothing(void);
/* func_800A0000 */
void        Battle_CastCharm(void);
/* func_800A0188 */
void        Battle_CastBackhand(void);
/* func_800A0244 */
void        Battle_CastTsunami(void);
/* func_800A02E8 */
void        Battle_CastOvum(void);
/* func_800A0378 */
extern void Battle_InflictInstantDeath(void);
/* func_800A042C */
void        Battle_CastJump(void);
/* func_800A0564 */
void        Battle_CastDouse(void);
/* func_800A0660 */
void        Battle_CastTarget(void);
/* func_800A07D0 */
void        Battle_DoubleRewards(void);
/* func_800A0898 */
void        Battle_CastIntimidate(void);
/* func_800A0920 */
void        Battle_StopTurns(void);
/* func_800A0A04 */
void        Battle_CastWardOfLight(void);
/* func_800A0A40 */
void        Battle_CastTimedBlow(void);
/* func_800A0B2C */
void        Battle_CastSacrifice(void);
/* func_800A0BF4 */
void        Battle_CastCure(void);
/* func_800A0C44 */
void        Battle_CastTransfer(void);
/* func_800A0C68 */
void        Battle_CastSuperCombo(void);
/* func_800A0D64 */
void        Battle_CastMagicBall(void);
/* func_800A0E68 */
void        Battle_CastBoneDance(void);
/* func_800A0EC4 */
void        Battle_CastDisembowel(void);
void        Battle_GrantReprisal(void);
/* func_800A14B4 */
void        Battle_CastFocus(void);
/* func_800A15DC */
void        Battle_CastMeditation(void);
void        Battle_GrantAlwaysHits(void);
/* func_800A17A4 */
void        Battle_CastSanctuary(void);
/* func_800A1978 */
void        Battle_CastTornado(void);
void        Battle_GrantDamageImmunity(void);
/* func_800A1AD0 */
void        Battle_CastDepress(void);
/* func_800A1B38 */
void        Battle_CastKyrie(void);
/* func_800A1BE4 */
void        Battle_CastFullHPBreath(void);
/* func_800A1CB4 */
void        Battle_CastMonopolize(void);
/* func_800A1D84 */
void        Battle_UseMandrake(void);
/* func_800A2120 */
void        Battle_CastLastResort(void);
/* func_800A21D0 */
void        Battle_CastGloom(void);
/* func_800A22CC */
void        Battle_CastBerserk(void);
/* func_800A23CC */
void        Battle_CastVenom(void);
/* func_800A2404 */
void        Battle_CastDeath(void);
/* func_800A243C */
void        Battle_CastDragonBreath(void);
/* func_800A250C */
void        Battle_InflictInkBlindness(void);
void        Battle_LeechPowerDrain(void);
/* func_800A2598 */
void        Battle_CastDemonbane(void);
/* func_800A2668 */
void        Battle_CastParalyzer(void);
/* func_800A26F0 */
void        Battle_CastNoting(void);
s16         Battle_RollActionDamage(u8 unused, u8 battler_index, u16 base_value, u8 element_flag);
/* func_800A30E8 */
s32         Battle_CalcHeal(u8 unused, u8 battler_index);
/* func_800A31E0 */
void        Battle_AddStatus(u8 battler_index, u16 status_mask);
/* func_800A36F0 */
u16         Battle_CureStatus(u8 battler_index, u16 status_mask);
extern void Battle_AddStatClamped(s16 delta, u8 stat_index);
u8          Battle_PickAbility(u8 battler_index, u8 selection_type);
/* func_800A3B6C */
extern u8   Battle_RollElementHit(u8 battler_index, u8 selection_type, u16 input_mask);
u8          Battle_RollKyrieHit(u8 battler_index, u8 selection_type);

/* func_800A3DF8 */
u8          Battle_RollStatusHit(u8 battler_index, u8 selection_type);
void        Battle_MarkDamageApplied(void);
/* func_800A403C */
u8          Battle_ApplyStatChange(u8 stat_index);
u8          Battle_AddAbilityStat(u8 stat_index);
/* func_800A41D8 */
u8          Battle_InflictStatus(s32 status_mask);
/* func_800A4238 */
u8          Battle_TryAddStatus(s32 status_mask);
/* func_800A4294 */
s16         Battle_RollHPDamage(s32 divisor);
void        Battle_UpdateMemberActEffect(void);
/* func_800A94A8 */
u8          Battle_PickRandomLivingSlot(void);
/* func_800A99AC */
s32         Battle_AnyDamagePending(void);
/* func_800A9A84 */
s32         Battle_CanUseAbilityOnTarget(void);
/* func_800A9B44 */
s32         Battle_CanUseItemOnTarget(void);
/* func_800ABBE0 */
extern void Battle_LoadScriptedEncounter(void);
/* func_800ABC30 */
extern void Battle_InitEnemies(void);

/* func_800ABCE0 */
void        Battle_InitEnemy(u8 enemy_slot, u16 enemy_index, s32 x, s32 y);
extern void Battle_LoadEncounterEnemies(void);
/* func_800AD044 */
extern u32  Battle_IsEnemyDefeated(u32 bit_index);
/* func_800AD0A8 */
void        Battle_SetEnemyPanelOffset(s32 enemy_slot, s32 enemy_id);
/* func_800ADD44 */
void        Battle_CommandGridIconStart(void);
/* func_800ADE6C */
void        Battle_CommandGridIconUpdate(void);
/* func_800ADF9C */
void        Battle_CommandGridIconEnd(void);
/* func_800AE014 */
void        Battle_UpdateDamageDelay(void);

/* func_800AE108 */
void Battle_StartActionEffect(s32 battler_index, PartyMember* work_ptr);
/* func_800AE9C4 */
void Battle_DrawStatPopup(u8 texture_index);

/* func_800AED5C */
u8 Battle_TryStatChange(s32 stat_index, u32 battler_index);

/* func_800B01F0 */
void Battle_RunAPPanelStep(void);
/* func_800B0250 */
void Battle_APPanelOpen(void);
/* func_800B0398 */
void Battle_APPanelSlideIn(void);
/* func_800B0410 */
void Battle_APPanelSlideOut(void);
/* func_800B09CC */
void Battle_RunChoiceBoxesStep(void);
/* func_800B0A2C */
void Battle_ChoiceBoxesOpen(void);
/* func_800B0A54 */
void Battle_ChoiceBoxesSlideIn(void);
/* func_800B0AB0 */
void Battle_ChoiceBoxesSlideOut(void);
/* func_800B0CE4 */
void Battle_RunGeneListStep(void);
/* func_800B0D54 */
void Battle_GeneListOpen(void);
/* func_800B0E24 */
void Battle_GeneListSlideIn(void);
/* func_800B0E6C */
void Battle_GeneListSlideOut(void);
/* func_800B0EC4 */
void Battle_GeneListSlideLeft(void);
/* func_800B0F30 */
void Battle_GeneListSlideRight(void);
/* func_800B138C */
void Battle_RunCommandListStep(void);
/* func_800B13EC */
void Battle_CommandListOpen(void);
/* func_800B14BC */
void Battle_CommandListSlideIn(void);
/* func_800B1504 */
void Battle_CommandListSlideOut(void);
/* func_800B155C */
void Battle_RunCommandGridStep(void);
/* func_800B15BC */
void Battle_CommandGridOpen(void);
/* func_800B1664 */
void Battle_CommandGridSlideIn(void);
/* func_800B16D0 */
void Battle_CommandGridSlideOut(void);
/* func_800AE574 */
void Battle_StatPopupStart(void);
/* func_800AE640 */
void Battle_StatPopupRise(void);
/* func_800AE6C8 */
void Battle_StatPopupBounce(void);
/* func_800AE728 */
void Battle_StatPopupHold(void);
/* func_800AE82C */
void Battle_SlotStatPopupStart(void);
void func_800C18FC(void);
void func_800C1930(void);
void func_800C1984(void);
void func_800C19C4(void);
void func_800C19C8(void);
void func_800C19DC(void);
void func_800C19F4(void);
void func_800C1A08(void);
void func_800C1A0C(void);
void func_800C1A14(void);
void func_800C1A34(void);
void func_800C1A88(void);
void func_800C1AD0(void);
void func_800C1B40(void);
void func_800C1B4C(void);
void func_800C1B7C(void);
void func_800C1D50(void);
void func_800C1D78(void);
void func_800C1E0C(void);
void func_800C1EA8(void);
void func_800C2114(void);
void func_800C2184(void);
void func_800C2340(void);
/* func_801DB5CC */
u32  Battle_TargetNext(u32 start_slot);
/* func_801DB6F4 */
s32  Battle_WrapTargetIndex(s32 max_index, s32 min_index, s32 index);
/* func_801DD978 */
void Battle_PickTopLevelEnemy(void);
u8   Battle_RestoreItem(u32 counter_index, u32 packed_value);
/* The panel scale helper lives in battle/battle/03 (src/overlays/battle/battle/03/
 * Battle_ScaleStat.c). Its retail body multiplies $a0 by $a1 and reads no other
 * argument, and every call site in this target passes two words, so the
 * helper takes two parameters. */
/* Multiplies a permanent stat by its dragon form percentage. */
/* func_801DE0F8 */
s16  Battle_ScaleByPercent(s32 base, s32 percent);
/* Multiplies its inputs and divides by 100. */
s16  Battle_ScaleRate(s32 base, s32 percent);

void Battle_SetSlotEvent(u32 slot, u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload);
/* func_801DE8C0 */
void Battle_AddMessage(u8 index, u8 record_type, u8* text);
/* PsyQ SDK primitive setup helpers called by this target.
 * SetSprt8 / SetSemiTrans are declared by <libgpu.h> (via common.h);
 * GFX_AddPrim is a game primitive-append helper declared by gfx/prim.h. */
/* func_801DE94C */
/* func_801DEE4C */
u8   Battle_IsPartyMemberBlocked(void);
/* Battle effect overlay entry points referenced by g_BattleSelections. */
void func_801EEC10(void);
void func_801EEC14(void);
void func_801EEC18(void);
void func_801EEC1C(void);
void func_801EEC20(void);
void func_801EEC24(void);
void func_801EEC28(void);
void func_801EEC34(void);
void func_801EEC38(void);
void func_801EEC50(void);
void func_801EEC7C(void);
void func_801EF058(void);
void func_801EF248(void);
void func_801EF384(void);
void func_801EF644(void);
void func_801EF72C(void);
void func_801EFD30(void);
/* func_801AF494 */
/* func_801AF930 */
void UI_ListDrawAbilityRow(s32 x, s32 y, u8 shade, u8 element, u8* name, u8 cost, u8 flags);

FAKE_ALIAS_DECL(u8 g_BattleUIStep_nv);

/* Store half the calculated damage and queue its animation. */
static inline void Battle_ApplyHalfDamageAnim(s32 anim) {
    s32 half;

    half = Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON) / 2;
    g_Battle.target_record->hp_change = half;
    if (half != 0) {
        Battle_TryAddStatus(anim);
    }
}

/* Sets initial side targeting (enemy vs party) and latches the target-selection UI. */
#define BATTLE_INIT_TARGET_SIDE(is_enemy)                             \
    if (is_enemy) {                                                   \
        g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE; \
    } else {                                                          \
        g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE; \
    }                                                                 \
    g_Battle.ui_mode         = 1;                                     \
    g_InputRepeatButtons     = 0;                                     \
    g_Battle.selection_latch = 1

/* Plays the cancel sound, dismisses target panels, and returns to the command menu. */
static inline void Battle_CancelCommandTarget(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    g_UIPanelTasks[3].state = 1u;
    g_UIPanelTasks[2].state = 1u;
    Battle_ShowMessage(g_BattleMessageSlot);
    g_Battle.selection_latch = 0u;
    g_Battle.phase.step      = 2u;
    g_Battle.phase.sub_step  = 0u;
    g_Battle.ui_step         = 0u;
}

/* Copies equipped item slots from a saved character record into a battle party member. */
static inline void Battle_CopyEquipSlots(Character* dst, const Character* src) {
    dst->equip.weapon         = src->equip.weapon;
    dst->equip.shield         = src->equip.shield;
    dst->equip.helmet         = src->equip.helmet;
    dst->equip.armor          = src->equip.armor;
    dst->equip.accessories[0] = src->equip.accessories[0];
    dst->equip.accessories[1] = src->equip.accessories[1];
}

/* Fill the 3x3 slot grid from the queued-slot allocator, then raise the panel.
 * The trailing values differ per member, so each member writes them; the loop
 * is the shared helper. */
static inline void Battle_FillEffectGrid(s32 type) {
    s32 offset;
    s32 slot;
    s32 row;

    for (row = 0; (u32)(row & BYTE_MASK) < 3U; row++) {
        for (slot = 0; (u32)(slot & BYTE_MASK) < 3U; slot++) {
            offset                          = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, type) & BYTE_MASK;
            g_BattleEffects[offset].timer   = slot;
            g_BattleEffects[offset].arg.row = row;
        }
    }
}

/* Report whether the status byte at offset differs from the masked compare
 * value, for the first three battlers. */
static inline s32 Battle_CompareStatusByte(s32 battler_index, s32 compare_value, s32 offset) {
    volatile u8* entry;
    s32          result;

    result = 1;
    if ((u32)(battler_index & BYTE_MASK) < 3U) {
        entry  = (u8*)(g_Game.current);
        result = (*(entry + offset)) != (compare_value & BYTE_MASK);
    }
    return result;
}

/* Steps the active command target across live enemies on left/right D-pad input. */
static inline void Battle_StepEnemyTarget(s32 trigger) {
    if ((trigger & PADLright) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetNext(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((trigger & PADLleft) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetPrev(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* Steps the active command target across party slots on left/right input, optionally allowing KO'd slots when
 * `allow_any` is true. Bare statement-list macro (no do/while) so GCC 2.7.2 keeps the caller's register allocation. */
#define BATTLE_STEP_PARTY_TARGET_COND(trigger, allow_any)                                                \
    if (((trigger) & PADLright) != 0) {                                                                  \
        if (allow_any) {                                                                                 \
            g_BattleActorTurn->command.target =                                                          \
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1));              \
        } else {                                                                                         \
            g_BattleActorTurn->command.target = Battle_TargetNext(                                       \
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1)) & BYTE_MASK); \
        }                                                                                                \
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));                                                       \
    }                                                                                                    \
    if (((trigger) & PADLleft) != 0) {                                                                   \
        if (allow_any) {                                                                                 \
            g_BattleActorTurn->command.target =                                                          \
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1));              \
        } else {                                                                                         \
            g_BattleActorTurn->command.target = Battle_TargetPrev(                                       \
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1)) & BYTE_MASK); \
        }                                                                                                \
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));                                                       \
    }

/* Reset the three selection bytes once the lock at -0x7A8D is clear, then run
 * the selection update. */
static inline void Battle_ResetSelectionState(void) {
    if (g_UIPanelTasks[16].state != 0u) {
        return;
    }

    g_Battle.phase.step     = 1u;
    g_Battle.phase.sub_step = 0u;
    g_Battle.ui_step        = 0u;
    Battle_ClearMenuPanels();
}

/* Roll a hit against the seeded threshold and the caller's rate table.
 *
 * NOTE: the halves are read through a plain (non-volatile) MEM view: a volatile
 * u16 load widened to the signed /5 dividend emits a redundant `andi 0xFFFF`
 * zero-extend the original bytes do not have.
 */
static inline u8 Battle_RollHitForSelection(u8 selection_type, s16 (*hit_rate)(u8, u16)) {
    s32 rate;
    s32 threshold;
    s32 roll_seed;
    s16 temp;
    u8  ret;

    roll_seed = g_BattleCalcStats[1].intelligence;
    threshold = (roll_seed / 5) + BATTLE_HIT_THRESHOLD_BASE;
    if (threshold >= BATTLE_HIT_THRESHOLD_MAX + 1) {
        threshold = BATTLE_HIT_THRESHOLD_MAX;
    }
    rate = g_BattleCalcStats[0].intelligence;
    rate = BATTLE_HIT_RATE_BASE - (rate / 5);
    CLAMP_MIN(rate, BATTLE_HIT_RATE_MIN);
    temp = hit_rate((s32)(selection_type & BYTE_MASK),
                    (s32)((*(u16*)&g_Abilities[g_Battle.action_id].element) & ELEM_ALL));
    if (temp == -1) {
        ret = 0;
    } else {
        ret = (RANDOM_PERCENT()) >= ((threshold * rate * temp) / 10000);
    }
    return ret;
}

/* Write the selected battler's action result from the selection value that the
 * mode selects, clamped at zero. */
static inline void Battle_SelectionDelta(s32 mode) {
    /* FAKE: retail keeps the cell address in $s0 across both selection calls;
     * without the pin GCC rematerialises it after each call and the function
     * measured 0xC short. */
    FAKE_REG(BattleTargetSelection*, ctx, "s0");
    BattleTurn* result;
    u16         value;

    ctx = (BattleTargetSelection*)&g_Battle.target;
    if (ctx->sel < 3u) {
        value = Battle_RollHPDamage(mode);
        (*(volatile BattleTurn**)&g_Battle.target_record)->hp_change =
            (s16)(value - g_Game.members[ctx->sel].chr.stats.defense);
    } else {
        value = Battle_RollHPDamage(mode);
        (*(volatile BattleTurn**)&g_Battle.target_record)->hp_change =
            (s16)(value - ENEMY_COMBATANT(ctx->sel).stats.defense);
    }

    result = g_Battle.target_record;
    CLAMP_MIN(result->hp_change, 0);
}

/* Set the selection flag on the chosen battler or mark the pending record,
 * then run the panel update. */
static inline void Battle_SetSelectionFlag(u32 flag) {
    u32         mode;
    BattleTurn* record;
    u8          one;

    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        mode = g_Battle.target;
        if (mode < 3u) {
            g_Game.members[mode].u.turn.action_flags.value |= flag;
        } else {
            ENEMY_COMBATANT(mode).turn.action_flags.value |= flag;
        }
        Battle_RescaleStats(g_Battle.target);
    } else {
        record               = *(BattleTurn**)&g_Battle.target_record;
        /* FAKE: volatile-drop cell read keeps the constant load ahead of
         * the pointer load, so the branch delay slot takes it. */
        one                  = 1;
        record->target_flags = one;
        Battle_QueueAction(0, g_Battle.target);
    }
    Battle_MarkDamageApplied();
}

static inline void BattleRunHandlerQuad(const BattleSelectionEffectModeHandlers* table) {
    BattleSelectionEffectModeHandlers handlers;
    PartyMember*                      work;

    handlers = *table;
    handlers.modes[SELF(PartyMember)->header.mode]();
    work = SELF(PartyMember);
    if ((work->header.flags != 0u) && (work->header.mode != 0u)) {
        Battle_DrawStatPopup(work->pick.battler);
    }
}

/* Seed the panel task after the queued slot grid is filled. */
static inline void Battle_SeedQueuedSlotPanel(u8 unk14, u8 unk08) {
    g_UIPanelCurrent->u.addr.cells[2] = unk14;
    g_UIPanelCurrent->v.gauge.w       = unk08;
    g_UIPanelCurrent->v.gauge.h       = 0x11;
    g_UIPanelCurrent->state           = (u8)(g_UIPanelCurrent->state + 1);
}

/* Add the queued text message and advance the battle UI state. The member declares temp. */
#define BATTLE_SHOW_COMMAND_MESSAGE()          \
    temp = UI_MessageGetText(GAME_TEXT_BLANK); \
    Battle_AddMessage(2, 0xFF, temp);          \
    g_Battle.ui_mode += 1;

/* Checks cancel/confirm inputs for a target selector and advances g_Battle.field on press. */
#define BATTLE_CHECK_TARGET_CONFIRM_CANCEL(held, field, cancel_val, confirm_val) \
    (held) = g_PadStates[0].pressed;                                             \
    if (((held) & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {                    \
        g_Battle.field = (cancel_val);                                           \
        return;                                                                  \
    }                                                                            \
    if (((held) & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {                   \
        g_Battle.field = (confirm_val);                                          \
        return;                                                                  \
    }

/* Resets the battle command phase and UI cursors back to the main command turn step. */
static inline void Battle_ResetCommandPhase(void) {
    g_Battle.phase.step     = 1;
    g_Battle.phase.sub_step = 0;
    g_Battle.ui_step        = 0;
    g_Battle.ui_mode        = 0;
}

/* Switches party targeting back to the enemy group and plays the cursor move sound. */
#define BATTLE_SWITCH_TARGET_TO_ENEMY()                       \
    g_BattleActorTurn->command.target = Battle_TargetNext(3); \
    g_Battle.ui_mode -= 1u;                                   \
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));                \
    return

/* Initializes the shared sheet page, row, active flags, and CLUT for battle grid/gene icon actors. */
static inline void Battle_InitCommandGridSprite(void) {
    SELF(PartyMember)->sheet_page   = 0x1E;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->active_flags = 0x80;
    SELF(PartyMember)->clut_select  = 0x1B;
}

#endif
