#ifndef GAME_GENE_H
#define GAME_GENE_H

#include "types.h"
#include "game/enemy.h"

/* Gene slots in the per-gene tables; EMPTY is outside the id range. */
#define GENE_ID_COUNT           18

/* Runtime dragon state: the selected id, the companion byte copied from g_DragonFormPalettes, and the signed affinity accumulator over GENE_AFFINITY_* columns. */
#define BATTLE_DRAGON_COMPANION 0x800B6F5Cu

#define GENE_OBJECT_SIZE        0x01

#define DRAGON_POINTERS_SIZE    0x28

#define DRAGON_FORM_STATS_SIZE  0x0E

/*
 * Dragon-gene and dragon-form tables that ship in BATTLE.EMI entry 15 and are
 * byte-identical in the boss overlays. Load-time RAM addresses; the archive
 * offset is `ram - 0x80096800 + 0x8A000`.
 *
 * See @source: wiki:data/records#area-data for the affinity
 * values and the two rows the accumulation loop never reads.
 */

/* Gene ids as the battle tables index them; the patch-gated Flame area record (0x21) has no slot here. */
typedef enum GeneId {
    GENE_FLAME    = 0,
    GENE_FROST    = 1,
    GENE_THUNDER  = 2,
    GENE_SHADOW   = 3,
    GENE_RADIANCE = 4,
    GENE_FORCE    = 5,
    GENE_DEFENDER = 6,
    GENE_ELDRITCH = 7,
    GENE_MIRACLE  = 8,
    GENE_GROSS    = 9,
    GENE_THORN    = 10,
    GENE_REVERSE  = 11,
    GENE_MUTANT   = 12,
    GENE_UNKNOWN  = 13,
    GENE_TRANCE   = 14,
    GENE_FAILURE  = 15,
    GENE_FUSION   = 16,
    GENE_INFINITY = 17,
    GENE_EMPTY    = 0xFF,
} GeneId;

/* Dragon form ids the predetermined gene rows select: g_DragonFormRecipes row + 4. */
typedef enum DragonForm {
    DRAGON_FORM_TRUE_KAISER    = 4,  /* Infinity, Trance, Radiance */
    DRAGON_FORM_TRYGON         = 5,  /* Flame, Frost, Thunder */
    DRAGON_FORM_WILDFIRE       = 6,  /* Miracle, Reverse, Thorn */
    DRAGON_FORM_FAILURE_KAISER = 7,  /* Infinity, Failure */
    DRAGON_FORM_BERSERK_KAISER = 8,  /* Infinity */
    DRAGON_FORM_WHELP          = 9,  /* Failure */
    DRAGON_FORM_HYBRID         = 10, /* Fusion */
    DRAGON_FORM_TIAMAT         = 11, /* Shadow, Trance */
    DRAGON_FORM_MYRMIDON       = 12, /* Force, Trance */
    DRAGON_FORM_MAMMOTH        = 13, /* Miracle, unnamed gene */
    DRAGON_FORM_PYGMY          = 14, /* Mutant, unnamed gene */
} DragonForm;

/* Affinity columns, in the order the dragon-id selection reads them: five elements, then five stats, then the four form affinities. */
typedef enum GeneAffinity {
    GENE_AFFINITY_FLAME        = 0,
    GENE_AFFINITY_FROST        = 1,
    GENE_AFFINITY_THUNDER      = 2,
    GENE_AFFINITY_SHADOW       = 3,
    GENE_AFFINITY_RADIANCE     = 4,
    GENE_AFFINITY_HP           = 5,
    GENE_AFFINITY_POWER        = 6,
    GENE_AFFINITY_DEFENSE      = 7,
    GENE_AFFINITY_SPEED        = 8,
    GENE_AFFINITY_INTELLIGENCE = 9,
    GENE_AFFINITY_DRAGON       = 10,
    GENE_AFFINITY_WARRIOR      = 11,
    GENE_AFFINITY_COUNTER      = 12,
    GENE_AFFINITY_BEHEMOTH     = 13,
    GENE_AFFINITY_COUNT        = 14
} GeneAffinity;

typedef struct Gene {
    u8 gene_index;
} Gene;

ASSERT_SIZE(Gene, GENE_OBJECT_SIZE);

/* Dimensions and sentinel values for the dragon-form and gene-affinity rows. */
enum {
    DRAGON_BASE_FORM_COUNT       = 4,    /* non-predetermined dragon forms (0..3) */
    DRAGON_FORM_RECIPE_COUNT     = 11,   /* predetermined gene-recipe rows (forms 4..14) */
    DRAGON_GENE_SLOTS            = 3,    /* genes per transformation / abilities per base or combo row */
    DRAGON_GENE_WILDCARD         = 0xFF, /* wildcard gene slot in g_DragonFormRecipes */
    GENE_AFFINITY_ELEMENT_COUNT  = 5,    /* Flame, Frost, Thunder, Shadow, Radiance */
    GENE_AFFINITY_LEVEL_COUNT    = 5,    /* clamped affinity levels (-2..+2) */
    GENE_AFFINITY_BONUS_OFFSET   = 2,    /* shifts signed affinity (-2..+2) into 0..4 */
    GENE_AFFINITY_GROUP_COUNT    = 3,    /* resistance-bonus row groups in s_BattleAffinityLevelBonus */
    DRAGON_STAT_MULTIPLIER_COUNT = 5,    /* HP, Power, Defense, Agility, Intelligence */
    DRAGON_COMBO_ABILITY_COUNT   = 15,   /* rows in g_DragonComboAbilities */
    DRAGON_FORM_STATS_COUNT      = 21,   /* rows in g_DragonFormStats */
    DRAGON_FORM_ABILITY_SLOTS    = 8,    /* ability slots per row in g_BattleFormAbilityIds */
    DRAGON_FORM_MESSAGE_COUNT    = 28,   /* entries in g_DragonFormMessageIds */
    DRAGON_POINTER_COUNT         = 10,   /* entries in DragonPointers.pointer */
    DRAGON_ARCHIVE_FORM_COUNT    = 26,   /* rows in g_BattleDragonArchives (by dragon form id) */
    DRAGON_ARCHIVE_FACING_COUNT  = 2,    /* facing variants per g_BattleDragonArchives row */
    DRAGON_ARCHIVE_GROUP_COUNT   = 6,    /* rows in g_BattleDragonArchiveRowsA / RowsC */
    DRAGON_ARCHIVE_SLOT_COUNT    = 20,   /* archive id entries per full character row */
    DRAGON_ARCHIVE_SOLO_COUNT    = 2,    /* archive id entries per solo row (padded to word) */
};

/* The ten per-gene pointers. Their owner and consumer are unverified. */
typedef struct DragonPointers {
    u32 pointer[DRAGON_POINTER_COUNT];
} DragonPointers;

ASSERT_SIZE(DragonPointers, DRAGON_POINTERS_SIZE);

/* 0x800B4EE0: per-form multipliers plus nine resistances. */
typedef struct DragonFormStats {
    u8 multipliers[DRAGON_STAT_MULTIPLIER_COUNT];
    u8 resistances[RES_INDEX_COUNT];
} DragonFormStats;

ASSERT_OFFSET(DragonFormStats, resistances, 0x05);
ASSERT_SIZE(DragonFormStats, DRAGON_FORM_STATS_SIZE);

/* 0x800B4C7C: per-gene AP cost, 8-bit entries, padded to 0x10 bytes. */
extern u8 g_GeneAPCosts[GENE_ID_COUNT + 2];
/* 0x800B4D4C / 0x800B4D58: predetermined forms; DRAGON_GENE_WILDCARD is a wildcard gene and
 * the dragon id is `row + DRAGON_BASE_FORM_COUNT`. g_DragonFormRecipes is read as [selection id][slot]. */
/* D_800B4D4C */
extern u8 g_DragonFormPalettes[DRAGON_FORM_RECIPE_COUNT];
/* D_800B4D58 */
extern u8 g_DragonFormRecipes[DRAGON_FORM_RECIPE_COUNT][DRAGON_GENE_SLOTS];
/* 0x800B4E8C: affinity-level bonus in ten-point steps, indexed by
 * `clamp(affinity_level + GENE_AFFINITY_BONUS_OFFSET, 0, GENE_AFFINITY_LEVEL_COUNT - 1)`. */
/* D_800B4E8C */
extern s8 g_GeneAffinityStatBonuses[GENE_AFFINITY_LEVEL_COUNT];
/* 0x800B4EA4: base ability ids for the four non-predetermined forms. */
/* D_800B4EA4 */
extern u8 g_DragonBaseAbilities[DRAGON_BASE_FORM_COUNT][DRAGON_GENE_SLOTS];
/* 0x800B4EB0: ability ids per affinity combination, 15 rows of three. */
/* D_800B4EB0 */
extern u8 g_DragonComboAbilities[DRAGON_COMBO_ABILITY_COUNT][DRAGON_GENE_SLOTS];

#endif
