#ifndef GAME_CHARACTER_H
#define GAME_CHARACTER_H

/* The eight playable characters' base stats, their level-growth rows and the
 * master bonus tables, as `GAME.EMI` stores them. `Character` is both
 * the save record and the row the menu copies; `LevelGrowth` is one level of
 * one growth table. The save screen, status menu and both battle overlays read
 * `Character`; the menu copies it into the local work row.
 *
 * Layout: @source: wiki:data/records#character-and-master-data (`Character`
 * is 8 records of 0xA4 bytes). */

#include "types.h"
#include "match/match.h"
#include "game/enemy.h"
#include "game/records.h"

#define CHARACTER_BLOCK_RECORDS 0x16
#define CHAR_ID_SLOT_COUNT      12

/* The block at its retail address; an image header declares g_WindowStyle. */
#define CHARACTER_BLOCK         ((CharacterRoster*)&g_WindowStyle)

/* Char_ApplyLevelUps applies the six stat gains and learns both abilities. */
#define LEVEL(exp, hp, ap, power, defense, agility, intelligence, ability, extra_ability)                          \
    {(exp), (hp), (ap), ((power) << 4) | (defense), ((agility) << 4) | (intelligence), (ability), (extra_ability)}

/* The character sprites container at CHARACTER_SPRITES_BASE (PLxxx archives;
 * @source: wiki:formats/character): a table of section offsets relative to the container.
 * Party_MemberLoadSprite stores the selected section's address in the scratchpad work
 * record at +0x4C. A section starts with a count and the offset of its palette
 * table; the table is a list of offsets, each to CHARACTER_PALETTE_COLORS
 * 16-bit colors, which GFX_PaletteLoad copies to two VRAM staging rows. */
#define CHARACTER_SPRITES_BASE          PSX_ARENA_PARTY_SPRITES
#define CHARACTER_SPRITES_SECTION_COUNT 3
#define CHARACTER_PALETTE_COLORS        32

/* The highest fatigue level a character reaches: Char_AddFatigue raises the byte only below it. */
#define CHARACTER_FATIGUE_MAX           9

/* The ailments the engine cures when a battle ends (the game's own strings
 * call status removal "cure"): Battle_ReloadPartySprites and Battle_LoadEndOverlay pass a
 * battler's status & this mask to Battle_CureStatus; STATUS_KO, STATUS_POISONED
 * and STATUS_CONFUSED persist. The (u16) keeps the complement a 16-bit
 * immediate (andi) in Battle_ReloadPartySprites's schedule. */
#define STATUS_CURE_MASK                ((u16) ~(STATUS_KO | STATUS_POISONED | STATUS_CONFUSED))

/* Curable ailment bits tested by status panels and full-ailment cures (excludes KO and low-HP). */
#define STATUS_AILMENT_MASK                                                                                          \
    ((u16)(STATUS_PARALYZED | STATUS_BLIND | STATUS_SILENCED | STATUS_CONFUSED | STATUS_SLEEPING | STATUS_POISONED | \
           STATUS_PETRIFIED | STATUS_UNK_9 | STATUS_EGG))

/* Equipment bits: the characters that may use a weapon or armor record (Item.equipability). */
typedef enum EquipCharacterFlags {
    EQUIP_RYU   = 1 << 0,
    EQUIP_NINA  = 1 << 1,
    EQUIP_GARR  = 1 << 2,
    EQUIP_TEEPO = 1 << 3,
    EQUIP_REI   = 1 << 4,
    EQUIP_MOMO  = 1 << 5,
    EQUIP_PECO  = 1 << 6,
    EQUIP_WHELP = 1 << 7,
} EquipCharacterFlags;

/* Equipment slot: the order of the Character members weapon, shield, helmet, armor and accessories[]. */
typedef enum EquipSlot {
    EQUIP_SLOT_WEAPON      = 0,
    EQUIP_SLOT_SHIELD      = 1,
    EQUIP_SLOT_HELMET      = 2,
    EQUIP_SLOT_ARMOR       = 3,
    EQUIP_SLOT_ACCESSORY_1 = 4,
    EQUIP_SLOT_ACCESSORY_2 = 5,
} EquipSlot;

#define EQUIP_SLOT_COUNT 6

/* The slot groups Char_CountEquipped counts an item id in: the weapon; the shield, helmet and armor; the accessories. */
typedef enum EquipGroup {
    EQUIP_GROUP_WEAPON    = 1,
    EQUIP_GROUP_ARMOR     = 2,
    EQUIP_GROUP_ACCESSORY = 3,
} EquipGroup;

/* The stats Char_PreviewEquip compares, in its order (not the order of Stats). */
typedef enum EquipPreviewStat {
    EQUIP_PREVIEW_POWER        = 0,
    EQUIP_PREVIEW_DEFENSE      = 1,
    EQUIP_PREVIEW_INTELLIGENCE = 2,
    EQUIP_PREVIEW_AGILITY      = 3,
} EquipPreviewStat;

#define EQUIP_PREVIEW_STAT_COUNT 4

/* How a previewed stat compares with the current one; also its text shade. */
typedef enum EquipPreviewChange {
    EQUIP_PREVIEW_SAME   = 0,
    EQUIP_PREVIEW_LOWER  = 2,
    EQUIP_PREVIEW_HIGHER = 3,
} EquipPreviewChange;

/* Which party-order row a call reads: the walking order g_PartyOrders[PARTY_ORDER_FIELD] or the
 * battle order g_PartyOrders[PARTY_ORDER_BATTLE], three character ids each, 0xFF for an empty
 * position. Party_CountOrder and Party_BattlersBuild take it as their mode. */
typedef enum PartyOrder {
    PARTY_ORDER_FIELD  = 0,
    PARTY_ORDER_BATTLE = 1,
    PARTY_ORDER_COUNT  = 2,
} PartyOrder;

/* Playable-character slot: the record's position in the 8-entry base-stat
 * array. Whelp occupies slot 7 but stores 0x0A in its character index field;
 * slot and stored index are different namespaces (@source: wiki:data/records#masks-and-value-ranges). */
typedef enum CharacterIndex {
    CHAR_INDEX_RYU   = 0,
    CHAR_INDEX_NINA  = 1,
    CHAR_INDEX_GARR  = 2,
    CHAR_INDEX_TEEPO = 3,
    CHAR_INDEX_REI   = 4,
    CHAR_INDEX_MOMO  = 5,
    CHAR_INDEX_PECO  = 6,
    CHAR_INDEX_WHELP = 7,
    CHAR_INDEX_COUNT = 8,
} CharacterIndex;

/* Stored character id. The party-order arrays hold these values, not record
 * slots; scenario/party.h owns the map that resolves one to a record slot.
 * ID 10 appears in the save portrait table and in Whelp's record. */
typedef enum CharacterId {
    CHAR_ID_RYU_YOUNG   = 0,
    CHAR_ID_NINA_YOUNG  = 1,
    CHAR_ID_GARR        = 2,
    CHAR_ID_TEEPO       = 3,
    CHAR_ID_REI         = 4,
    CHAR_ID_MOMO        = 5,
    CHAR_ID_PECO        = 6,
    CHAR_ID_RYU_ADULT   = 7,
    CHAR_ID_NINA_ADULT  = 8,
    CHAR_ID_RYU_PAJAMAS = 9,
    CHAR_ID_WHELP       = 10,
    CHAR_ID_BLANK       = 0xFF,
} CharacterId;

/* Status word bits. The code tests and clears these values. Labels: the
 * ailment strings in the game data name the effects (paralysis, blindness,
 * the Silence skill, confusion, sleep, poison); the 0x20 label is
 * unverified: the code only clears and restores that bit, and a battle/battle/15
 * comment calls it magic-defense. */
typedef enum StatusFlags {
    STATUS_UNK_0     = 1 << 0,
    STATUS_UNK_1     = 1 << 1,
    STATUS_PARALYZED = 1 << 2,
    STATUS_BLIND     = 1 << 3,
    STATUS_SILENCED  = 1 << 4,
    STATUS_CONFUSED  = 1 << 5,
    STATUS_SLEEPING  = 1 << 6,
    STATUS_POISONED  = 1 << 7,
    STATUS_PETRIFIED = 1 << 8,
    STATUS_UNK_9     = 1 << 9,
    STATUS_EGG       = 1 << 11,
    STATUS_LOW_HP    = 1 << 13,
    STATUS_KO        = 1 << 14,
} StatusFlags;

/* Master ids are array indices into the master name, skill, and stat tables;
 * the records carry no explicit id field (@source: wiki:data/records#character-and-master-data). */
typedef enum MasterId {
    MASTER_BUNYAN    = 0,
    MASTER_MYGAS     = 1,
    MASTER_YGGDRASIL = 2,
    MASTER_DLONZO    = 3,
    MASTER_FAHL      = 4,
    MASTER_DURANDAL  = 5,
    MASTER_GIOTTO    = 6,
    MASTER_HONDARA   = 7,
    MASTER_EMITAI    = 8,
    MASTER_DEIS      = 9,
    MASTER_HACHIO    = 10,
    MASTER_BAIS      = 11,
    MASTER_LANG      = 12,
    MASTER_LEE       = 13,
    MASTER_WYNN      = 14,
    MASTER_LADON     = 15,
    MASTER_MERYLEEP  = 16,
} MasterId;

/* The operations of a master's stat modifier script, one (operation, amount) pair each, applied by Char_ApplyMaster. */
typedef enum MasterModifier {
    MASTER_MOD_SURPRISE_CHANCE = 9,
    MASTER_MOD_REPRISAL_CHANCE = 10,
    MASTER_MOD_CRITICAL_CHANCE = 11,
    MASTER_MOD_EVASION         = 12,
    MASTER_MOD_ACCURACY        = 13,
    MASTER_MOD_END             = 14,
} MasterModifier;

/* The 0x20-byte stat block: the live copy at +0x1C holds the equipment and buffs a battle reads; the permanent copy at +0x3C is what level-ups raise. */
#define STATS_PAD_1D_BYTES            3
#define CHARACTER_PAD_8B_BYTES        0x19
#define CHARACTER_ROSTER_PAD_01_BYTES 0x15

typedef struct Stats {
    u16 max_hp;
    u16 max_ap;
    u16 power;
    u16 defense;
    u16 agility;
    u16 intelligence;
    u16 unk_0C;
    u8  willpower;
    u8  resistances[RES_INDEX_COUNT];
    u8  surprise_chance;
    u8  reprisal_chance;
    u8  critical_chance;
    u8  evasion;
    u8  accuracy;
    u8  pad_1D[STATS_PAD_1D_BYTES];
} Stats;

ASSERT_OFFSET(Stats, max_hp, 0x00);
ASSERT_OFFSET(Stats, max_ap, 0x02);
ASSERT_OFFSET(Stats, power, 0x04);
ASSERT_OFFSET(Stats, defense, 0x06);
ASSERT_OFFSET(Stats, agility, 0x08);
ASSERT_OFFSET(Stats, intelligence, 0x0A);
ASSERT_OFFSET(Stats, willpower, 0x0E);
ASSERT_OFFSET(Stats, resistances, 0x0F);
ASSERT_OFFSET(Stats, surprise_chance, 0x18);
ASSERT_OFFSET(Stats, reprisal_chance, 0x19);
ASSERT_OFFSET(Stats, critical_chance, 0x1A);
ASSERT_OFFSET(Stats, evasion, 0x1B);
ASSERT_OFFSET(Stats, accuracy, 0x1C);
ASSERT_SIZE(Stats, 0x20);

/* Equipped item ids, in EquipSlot order. */
typedef struct Equipment {
    u8 weapon;
    u8 shield;
    u8 helmet;
    u8 armor;
    u8 accessories[CHARACTER_ACCESSORY_COUNT];
} Equipment;

ASSERT_OFFSET(Equipment, weapon, 0x00);
ASSERT_OFFSET(Equipment, shield, 0x01);
ASSERT_OFFSET(Equipment, helmet, 0x02);
ASSERT_OFFSET(Equipment, armor, 0x03);
ASSERT_OFFSET(Equipment, accessories, 0x04);
ASSERT_SIZE(Equipment, 0x06);

/* The four learned-ability lists, in ability-type order. */
typedef struct AbilitySet {
    u8 healing[CHARACTER_ABILITY_COUNT];
    u8 assist[CHARACTER_ABILITY_COUNT];
    u8 attack[CHARACTER_ABILITY_COUNT];
    u8 skill[CHARACTER_ABILITY_COUNT];
} AbilitySet;

ASSERT_OFFSET(AbilitySet, healing, 0x00);
ASSERT_OFFSET(AbilitySet, assist, 0x0A);
ASSERT_OFFSET(AbilitySet, attack, 0x14);
ASSERT_OFFSET(AbilitySet, skill, 0x1E);
ASSERT_SIZE(AbilitySet, 0x28);

/* Character.party_flags, the party flags: bit 0 marks the rows Party_MemberJoin joins. */
#define PARTY_FLAG_JOINED 0x01

typedef struct Character {
    u8         name[CHARACTER_NAME_LENGTH];
    u8         character_id; /* CharacterId */
    u8         level;
    u8         party_flags; /* bit 0 selects the rows func_801E0F78 lists */
    u32        exp;
    u16        status; /* StatusFlags */
    Equipment  equip;
    u16        hp;
    u16        ap;
    u8         willpower;
    u8         inoculations;
    u8         fatigue;
    u8         master_id; /* MasterId */
    Stats      stats;
    Stats      base;
    AbilitySet abilities;
    u8         master_level; /* the level when the current master was assigned */
    s8         level_up_modifiers[CHARACTER_LEVEL_MODIFIER_COUNT];
    u8         pad_8B[CHARACTER_PAD_8B_BYTES];
} Character;

ASSERT_OFFSET(Character, stats, 0x1C);
ASSERT_OFFSET(Character, base, 0x3C);
ASSERT_SIZE(Character, PARTY_RECORD_STRIDE);
DECOMP_STATIC_ASSERT(Character_stats_power, DECOMP_OFFSETOF(Character, stats.power) == 0x20);
DECOMP_STATIC_ASSERT(Character_stats_resistances, DECOMP_OFFSETOF(Character, stats.resistances) == 0x2B);
DECOMP_STATIC_ASSERT(Character_stats_reprisal_chance, DECOMP_OFFSETOF(Character, stats.reprisal_chance) == 0x35);
DECOMP_STATIC_ASSERT(Character_base_power, DECOMP_OFFSETOF(Character, base.power) == 0x40);
DECOMP_STATIC_ASSERT(Character_base_resistances, DECOMP_OFFSETOF(Character, base.resistances) == 0x4B);
DECOMP_STATIC_ASSERT(Character_base_reprisal_chance, DECOMP_OFFSETOF(Character, base.reprisal_chance) == 0x55);

/* The block from the window-style byte 0x80144952 through the eight character
 * records at 0x80144968. The menu drawers read the style byte and then index a
 * record from the same base address, so the records are byte rows here: the
 * block starts 0x16 bytes before the first record, and a Character
 * member would align to 0x18. Cast a row to Character to read fields.
 *
 * Reader: `emi/etc/shop/00@0x801E1710` loads the style byte through the
 * base register, then adds 0x90 (0x16 plus the skill-ability offset) to it. */
typedef struct CharacterRoster {
    u8 window_style; /* 0x00: the last argument of UI_WindowDraw */
    u8 pad_01[CHARACTER_ROSTER_PAD_01_BYTES];
    u8 records[CHAR_INDEX_COUNT][PARTY_RECORD_STRIDE]; /* 0x16: the Character rows */
} CharacterRoster;

ASSERT_OFFSET(CharacterRoster, records, CHARACTER_BLOCK_RECORDS);
ASSERT_SIZE(CharacterRoster, CHARACTER_BLOCK_RECORDS + CHAR_INDEX_COUNT * PARTY_RECORD_STRIDE);

/* Master skill grant: level threshold and the ability id taught. */
typedef struct MasterSkill {
    u8 level;
    u8 ability;
} MasterSkill;

ASSERT_OFFSET(MasterSkill, ability, 0x01);
ASSERT_SIZE(MasterSkill, MASTER_SKILLS_STRIDE / MASTER_SKILL_COUNT);

typedef struct MasterStats {
    s8 hp_bonus;
    s8 ap_bonus;
    s8 power_bonus;
    s8 defense_bonus;
    s8 agility_bonus;
    s8 intelligence_bonus;
} MasterStats;

ASSERT_OFFSET(MasterStats, hp_bonus, 0x00);
ASSERT_OFFSET(MasterStats, ap_bonus, 0x01);
ASSERT_OFFSET(MasterStats, power_bonus, 0x02);
ASSERT_OFFSET(MasterStats, defense_bonus, 0x03);
ASSERT_OFFSET(MasterStats, agility_bonus, 0x04);
ASSERT_OFFSET(MasterStats, intelligence_bonus, 0x05);
ASSERT_SIZE(MasterStats, MASTER_STATS_STRIDE);

typedef struct LevelGrowth {
    u16 exp;
    u8  hp;
    u8  ap;
    u8  power_defense;
    u8  agility_intelligence;
    u8  ability;
    u8  extra_ability; /* Char_ApplyLevelUps learns both ability bytes through Char_AbilityAdd */
} LevelGrowth;

ASSERT_OFFSET(LevelGrowth, exp, 0x00);
ASSERT_OFFSET(LevelGrowth, hp, 0x02);
ASSERT_OFFSET(LevelGrowth, ap, 0x03);
ASSERT_OFFSET(LevelGrowth, power_defense, 0x04);
ASSERT_OFFSET(LevelGrowth, agility_intelligence, 0x05);
ASSERT_OFFSET(LevelGrowth, ability, 0x06);
ASSERT_OFFSET(LevelGrowth, extra_ability, 0x07);
ASSERT_SIZE(LevelGrowth, LEVEL_STRIDE);

typedef struct CharacterSprites {
    u32 section_offset[CHARACTER_SPRITES_SECTION_COUNT]; /* 0x00 from the container base */
} CharacterSprites;

typedef struct CharacterSpritesSection {
    u32 unk_00;         /* 0x00 16 in the sampled sections; no reader */
    u32 palette_offset; /* 0x04 section-relative offset of the palette table */
} CharacterSpritesSection;

ASSERT_SIZE(CharacterSpritesSection, 0x8);

ASSERT_SIZE(CharacterSprites, 0x0C);
ASSERT_OFFSET(CharacterSpritesSection, palette_offset, 0x04);

/* The party's character records, one per CHAR_INDEX_*. */
/* D_80144968 */
FAKE_ALIAS_DECL(Character g_Characters[CHAR_INDEX_COUNT]);
/* D_801CB8DC */
extern LevelGrowth g_LevelGrowth[LEVEL_GROWTH_CHARACTER_COUNT][LEVEL_GROWTH_LEVEL_COUNT];

#endif
