#ifndef AREA_MAP_H
#define AREA_MAP_H

#include "common/callback.h"
#include "match/match.h"
#include "common/geometry.h"
#include "gfx/prim.h"
#include "types.h"

/* The first payload word of a world area overlay, at its load address: the module id the
 * loader checks against the archive TOC (@source: wiki:formats/emi#code-overlays). */
#define AREA_MODULE_ID(area) (52 + (area))

typedef enum AreaId {
    AREA_ID_MCNEIL                               = 0,
    AREA_ID_DAUNA_MINE_ADULT                     = 1,
    AREA_ID_DAUNA_MINE_WORKER                    = 2,
    AREA_ID_CEDAR_WOODS_BUNYAN                   = 3,
    AREA_ID_DAUNA_MINE_INTRO                     = 4,
    AREA_ID_CEDAR_WOODS_HOUSE                    = 5,
    AREA_ID_CEDAR_WOODS_RYU_FOUND                = 6,
    AREA_ID_MCNEIL_BEFORE_NUE                    = 7,
    AREA_ID_CEDAR_WOODS_BUNYAN_BEFORE_NUE        = 8,
    AREA_ID_CEDAR_WOODS_BEFORE_NUE               = 9,
    AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE         = 10,
    AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER       = 11,
    AREA_ID_CEDAR_WOODS_HOUSE_AFTER_BALIO_SUNDER = 12,
    AREA_ID_FARM                                 = 13,
    AREA_ID_FARM_BEFORE_NUE                      = 14,
    AREA_ID_MCNEIL_MANOR_AREA                    = 15,
    AREA_ID_YRAAL_WORLD_MAP                      = 16,
    AREA_ID_MCNEIL_MANOR_AREA_BEFORE_NUE         = 17,
    AREA_ID_YRAAL_ROAD                           = 18,
    AREA_ID_YRAAL_ROAD_BEFORE_NUE                = 19,
    AREA_ID_YRAAL_BATTLEFIELD                    = 20,
    AREA_ID_SYN_CITY                             = 21,
    AREA_ID_NUE_CAVE                             = 22,
    AREA_ID_MOUNT_GLAUS                          = 23,
    AREA_ID_DAUNA_MINE_WHELP                     = 24,
    AREA_ID_NO_TEXT_25                           = 25,
    AREA_ID_MCNEIL_MANOR_COURTYARD               = 26,
    AREA_ID_MCNEIL_MANOR                         = 27,
    AREA_ID_MCNEIL_MANOR_ROOF                    = 28,
    AREA_ID_YRAAL_BATTLEFIELD_BEFORE_NUE         = 29,
    AREA_ID_FISHING_YRAAL                        = 30,
    AREA_ID_TITLE_INTRO                          = 31,
    AREA_ID_DAUNA_MINE_GARR                      = 32,
    AREA_ID_YRAAL_WORLD_MAP_BEFORE_NUE           = 33,
    AREA_ID_DAUNA_MINE_BAIS                      = 34,
    AREA_ID_OGRE_ROAD                            = 35,
    AREA_ID_NO_SCRIPT_36                         = 36,
    AREA_ID_WYNDIA_LOWER                         = 37,
    AREA_ID_WYNDIA_UPPER                         = 38,
    AREA_ID_WYNDIA_CASTLE                        = 39,
    AREA_ID_MOMO_TOWER_FIRST_FLOOR               = 40,
    AREA_ID_WYNDIA_CASTLE_BASEMENT               = 41,
    AREA_ID_MOMO_TOWER_OUTSIDE                   = 42,
    AREA_ID_MIKBA_CHECKPOINT                     = 43,
    AREA_ID_MOMO_TOWER_UPPER                     = 44,
    AREA_ID_WYNDIA_WORLD_MAP                     = 45,
    AREA_ID_RHAPALA_CHECKPOINT                   = 46,
    AREA_ID_WYNDIA_HONEY_BALCONY                 = 47,
    AREA_ID_MOMO_TOWER_TOP                       = 48,
    AREA_ID_PLANT                                = 49,
    AREA_ID_GENMEL                               = 50,
    AREA_ID_MOUNT_MYRNEG                         = 51,
    AREA_ID_DUMP                                 = 52,
    AREA_ID_CAMP_BEFORE_ANGEL_TOWER              = 53,
    AREA_ID_ROCKET_LANDING                       = 54,
    AREA_ID_YGGDRASIL_MASTER                     = 55,
    AREA_ID_WYNDIAN_CATACOMBS                    = 56,
    AREA_ID_RHAPALA_ENTRANCE                     = 57,
    AREA_ID_JUNK_TOWN                            = 58,
    AREA_ID_DURANDAL                             = 59,
    AREA_ID_CHECKPOINT_BRIDGE                    = 60,
    AREA_ID_MYGAS                                = 61,
    AREA_ID_BANDIT_HIDEOUT                       = 62,
    AREA_ID_WYNDIA_CENTRAL_BATTLEFIELD           = 63,
    AREA_ID_WYNDIA_EASTERN_BATTLEFIELD           = 64,
    AREA_ID_MOMO_TOWER_WORLD_MAP                 = 65,
    AREA_ID_GARR_DEIS_SCENE                      = 66,
    AREA_ID_MAEKYSS_GORGE                        = 67,
    AREA_ID_CAFE                                 = 68,
    AREA_ID_EYGNOCK_ROAD                         = 69,
    AREA_ID_MOUNT_LEVETT                         = 70,
    AREA_ID_MOUNT_BOUMORE_SECOND                 = 71,
    AREA_ID_RHAPALA_BATTLEFIELD                  = 72,
    AREA_ID_URKAN_BATTLEFIELD                    = 73,
    AREA_ID_URKAN_TAPA                           = 74,
    AREA_ID_STEEL_BEACH                          = 75,
    AREA_ID_LIGHTHOUSE_OUTSIDE                   = 76,
    AREA_ID_LIGHTHOUSE_INSIDE                    = 77,
    AREA_ID_CONTEST_OUTER                        = 78,
    AREA_ID_CONTEST_FIRST_FIGHT                  = 79,
    AREA_ID_CONTEST_GARR_FIGHT                   = 80,
    AREA_ID_CONTEST_EMITAI_FIGHT                 = 81,
    AREA_ID_ANGEL_TOWER_OUTSIDE                  = 82,
    AREA_ID_ANGEL_TOWER_UPPER                    = 83,
    AREA_ID_ANGEL_TOWER_LOWER                    = 84,
    AREA_ID_ANGEL_TOWER_GARR_FIGHT               = 85,
    AREA_ID_STEEL_BEACH_FREIGHTER                = 86,
    AREA_ID_RHAPALA_WORLD_MAP                    = 87,
    AREA_ID_URKAN_TAPA_WORLD_MAP                 = 88,
    AREA_ID_FISHING_RHAPALA                      = 89,
    AREA_ID_CAMP_ANGEL_TOWER                     = 90,
    AREA_ID_SCRAMASAX_WOODS                      = 91,
    AREA_ID_BEYD_TRAINING                        = 92,
    AREA_ID_RHAPALA_HUT                          = 93,
    AREA_ID_RHAPALA_DOCK                         = 94,
    AREA_ID_BEFORE_MOUNT_GLAUS                   = 95,
    AREA_ID_BEFORE_MOUNT_GLAUS_BEFORE_NUE        = 96,
    AREA_ID_MOUNT_ZUBLO_ENTRANCE                 = 97,
    AREA_ID_DEIS_ROOM                            = 98,
    AREA_ID_MOUNT_BOUMORE_FIRST                  = 99,
    AREA_ID_WYNDIA_BASEMENT_TELEPORTER           = 100,
    AREA_ID_LEGENDARY_MARINER_HUT                = 101,
    AREA_ID_MOUNT_ZUBLO_EARLY                    = 102,
    AREA_ID_MOUNT_ZUBLO_GISSHAN                  = 103,
    AREA_ID_TIDAL_CAVES_ENTRANCE                 = 104,
    AREA_ID_TIDAL_CAVES_OUTSIDE                  = 105,
    AREA_ID_TIDAL_CAVES_INNER                    = 106,
    AREA_ID_TIDAL_CAVES_INNER_TIDAL              = 107,
    AREA_ID_DAUNA_MINE_ZOMBIE_DRAGON             = 108,
    AREA_ID_DAUNA_MINE_NO_TEXT                   = 109,
    AREA_ID_DAUNA_HILLS_BATTLEFIELD              = 110,
    AREA_ID_RELAY_POINT_A_PLATFORM               = 111,
    AREA_ID_RELAY_POINT_A_PORTAL                 = 112,
    AREA_ID_GIOTTO                               = 113,
    AREA_ID_MASTER_FISHERMAN_HUT                 = 114,
    AREA_ID_DAUNA_WORLD_MAP                      = 115,
    AREA_ID_EMITAI_HOUSE                         = 116,
    AREA_ID_HIDDEN_FACTORY_ENTRANCE              = 117,
    AREA_ID_HIDDEN_FACTORY_ROOMS                 = 118,
    AREA_ID_HIDDEN_FACTORY_HUGE_SLUG             = 119,
    AREA_ID_CLIFF_GAIST                          = 120,
    AREA_ID_STEEL_BEACH_MAP                      = 121,
    AREA_ID_YGGDRASIL_WYNDIA                     = 122,
    AREA_ID_YGGDRASIL_KOMBINAT                   = 123,
    AREA_ID_LOST_SHORE_BATTLEFIELD               = 124,
    AREA_ID_DESERT_BATTLEFIELD                   = 125,
    AREA_ID_KOMBINAT_ARRIVAL                     = 126,
    AREA_ID_STEEL_GRAVE                          = 127,
    AREA_ID_MACHINE_GUILD_DOCK                   = 128,
    AREA_ID_FISHING_DAUNA                        = 129,
    AREA_ID_PARCH                                = 130,
    AREA_ID_ZIG_BOAT                             = 131,
    AREA_ID_BOAT_FROM_JUNK_TOWN                  = 132,
    AREA_ID_BOAT_AFTER_BLACK_SHIP                = 133,
    AREA_ID_BLACK_SHIP_AMMONITE                  = 134,
    AREA_ID_BLACK_SHIP_EARLY                     = 135,
    AREA_ID_BLACK_SHIP_BOOST_COUNTER             = 136,
    AREA_ID_BLACK_SHIP_NO_TEXT                   = 137,
    AREA_ID_FACTORY_OUTSIDE                      = 138,
    AREA_ID_FACTORY_OUTSIDE_SECOND               = 139,
    AREA_ID_FACTORY_BLOCK_ROOM                   = 140,
    AREA_ID_RYU_DREAM_FIRST                      = 141,
    AREA_ID_RYU_DREAM_LAST                       = 142,
    AREA_ID_DRAGNIER_SURFACE                     = 143,
    AREA_ID_DRAGNIER_ELDER_FIGHT                 = 144,
    AREA_ID_COLONY_OUTSIDE                       = 145,
    AREA_ID_CONTAINER_YARD                       = 146,
    AREA_ID_CAER_XHAN_HONEY_ROOM                 = 147,
    AREA_ID_CAER_XHAN_LIFT_AREA                  = 148,
    AREA_ID_CAER_XHAN_LIFT_RIDE                  = 149,
    AREA_ID_OASIS                                = 150,
    AREA_ID_KOMBINAT_WORLD_MAP                   = 151,
    AREA_ID_DRAGNIER_WORLD_MAP                   = 152,
    AREA_ID_CAMP_MORE                            = 153,
    AREA_ID_CAMP_EVEN_MORE                       = 154,
    AREA_ID_KOMBINAT                             = 155,
    AREA_ID_ZIG_BOAT_ARRIVAL                     = 156,
    AREA_ID_CAER_XHAN_LOCK                       = 157,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_1              = 158,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_2              = 159,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_3              = 160,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_4              = 161,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_5_6            = 162,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_7              = 163,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_8              = 164,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_9              = 165,
    AREA_ID_BOSS_LOOKALIKE_SAMPLE_10_11_12       = 166,
    AREA_ID_MYRIA_STATION_WORKERS                = 167,
    AREA_ID_MYRIA_STATION_MAIN_HALL              = 168,
    AREA_ID_MYRIA_STATION_HEAL                   = 169,
    AREA_ID_MYRIA_STATION_HE_SHELLS              = 170,
    AREA_ID_MYRIA_STATION_PLANT_ROOM             = 171,
    AREA_ID_EDEN_TEEPO_FIGHT                     = 172,
    AREA_ID_MYRIA_STATION_AFTER_SAMPLES          = 173,
    AREA_ID_MYRIA_STATION_MYRIA_ROOM             = 174,
    AREA_ID_FAIRY_VILLAGE_DOLPHIN                = 175,
    AREA_ID_FAIRY_VILLAGE_176                    = 176,
    AREA_ID_FAIRY_VILLAGE_177                    = 177,
    AREA_ID_FAIRY_VILLAGE_178                    = 178,
    AREA_ID_FAIRY_VILLAGE_179                    = 179,
    AREA_ID_FAIRY_VILLAGE_180                    = 180,
    AREA_ID_FAIRY_VILLAGE_181                    = 181,
    AREA_ID_FAIRY_VILLAGE_182                    = 182,
    AREA_ID_FAIRY_VILLAGE_183                    = 183,
    AREA_ID_FAIRY_VILLAGE_184                    = 184,
    AREA_ID_FAIRY_VILLAGE_185                    = 185,
    AREA_ID_LOOP_ELEVATOR                        = 186,
    AREA_ID_ADULT_CAMP                           = 187,
    AREA_ID_BLACK_SHIP                           = 188,
    AREA_ID_DESERT_OF_DEATH_MAP                  = 189,
    AREA_ID_UNUSED_190                           = 190,
    AREA_ID_DESERT_CAMP_FIRST                    = 191,
    AREA_ID_DESERT_CAMP_SECOND                   = 192,
    AREA_ID_DESERT_ENTRANCE_CAMP                 = 193,
    AREA_ID_KOMBINAT_CAMP                        = 194,
    AREA_ID_MOUNT_ZUBLO_ENTRANCE_ADULT           = 195,
    AREA_ID_DESERT_MANMO                         = 196,
    AREA_ID_MYRIA_STATION_CHIMERA                = 197,
    AREA_ID_MYRIA_STATION_MYRIA_FIGHT            = 198,
    AREA_ID_END_GAME_SAVE                        = 199,
} AreaId;

/* Or-ed into the facing of an area request: only the scroll target is placed (Game_SpawnParty) and the map-loading walk flag is set (Game_EnterArea). */
#define AREA_ENTRY_MAP_LOADING 0x80

#define GAME_TABLE_ENTRY_SIZE  0x44

/* AreaLoad.flags, the behaviors the area runs in place of the ordinary field code. */
typedef enum AreaLoadFlags {
    AREA_LOAD_FLAG_WORLD_MAP       = 1 << 0, /* the area runs the world map */
    AREA_LOAD_FLAG_FISHING         = 1 << 3, /* the area runs the fishing minigame */
    AREA_LOAD_FLAG_FAIRY_VILLAGE   = 1 << 4,
    AREA_LOAD_FLAG_NO_ACTOR_SCRIPT = 1 << 5, /* actors keep their own mode and request no talk script */
    AREA_LOAD_FLAG_SHOP            = 1 << 6, /* a travelling shop opens with the area */
} AreaLoadFlags;

/* Maps with a separate EMI panel block load its quads after the four-byte header. */
#define AREA_PANEL_BASE            PSX_ARENA_AREA_PANEL

/* A 3D area model definition: quad count, sort bias, range and draw flags, then its textured quads. */
#define AREA_DEF_ROW_SETUP_BYTES   4
#define AREA_FORMATION_PARTY_COUNT 3

typedef struct AreaDefRow {
    u8          setup[AREA_DEF_ROW_SETUP_BYTES]; /* 0x00 */
    PanelPiece* quads;                           /* 0x04 */
} AreaDefRow;

ASSERT_OFFSET(AreaDefRow, setup, 0x00);
ASSERT_PSX_OFFSET(AreaDefRow, quads, 0x04);
ASSERT_PSX_SIZE(AreaDefRow, 8);

/* The area program record g_AreaLoads[area] points to, in the tail of the area's EMI image; every
 * pointer is an absolute address into that tail (docs/area-program.md). */
typedef struct AreaLoad {
    /* 0x00 */ void*     setup_stream;  /* records run by Area_RunSetupStream when the area loads */
    /* 0x04 */ u8**      setup_lists;   /* setup chains, indexed by the message id & 0xFFF */
    /* 0x08 */ void*     def_rows;      /* AreaDefRow[], 8 bytes each */
    /* 0x0C */ u8*       route_points;  /* 6-byte route points: x, y, z as u16 */
    /* 0x10 */ void*     scripts;       /* u8*[]: actor script pointers, by ScriptState.script_index */
    /* 0x14 */ u8**      scripts_14;    /* actor script pointers; no reader, the 0x18 list is a slice of it */
    /* 0x18 */ void*     actor_indices; /* u32[] by SET_RECORD_INDEX operand and by party slot; a slice of scripts_14 */
    /* 0x1C */ u8**      camera_scripts;
    /* 0x20 */ u8*       exits;       /* 12-byte exit records, last_exit + 1 of them */
    /* 0x24 */ u8*       exit_lists;  /* 10-byte conditional exit rows, 10 areas */
    /* 0x28 */ u8*       exit_counts; /* one count per exit list */
    /* 0x2C */ u8*       tile_runs;   /* 8-byte TileRun rows */
    /* 0x30 */ u8        last_exit;
    /* 0x31 */ u8        last_run;
    /* 0x32 */ u8        flags;
    u8                   pad_33;
    /* 0x34 */ Callback* steps;
    /* 0x38 */ void*     matrix;
    /* 0x3C */ void*     area_scripts; /* callbacks of op CALL_AREA_SCRIPT */
    /* 0x40 */ Callback  callback;
} AreaLoad;

ASSERT_OFFSET(AreaLoad, setup_stream, 0x00);
ASSERT_PSX_OFFSET(AreaLoad, setup_lists, 0x04);
ASSERT_PSX_OFFSET(AreaLoad, def_rows, 0x08);
ASSERT_PSX_OFFSET(AreaLoad, route_points, 0x0C);
ASSERT_PSX_OFFSET(AreaLoad, scripts, 0x10);
ASSERT_PSX_OFFSET(AreaLoad, scripts_14, 0x14);
ASSERT_PSX_OFFSET(AreaLoad, actor_indices, 0x18);
ASSERT_PSX_OFFSET(AreaLoad, camera_scripts, 0x1C);
ASSERT_PSX_OFFSET(AreaLoad, exits, 0x20);
ASSERT_PSX_OFFSET(AreaLoad, exit_lists, 0x24);
ASSERT_PSX_OFFSET(AreaLoad, exit_counts, 0x28);
ASSERT_PSX_OFFSET(AreaLoad, tile_runs, 0x2C);
ASSERT_PSX_OFFSET(AreaLoad, last_exit, 0x30);
ASSERT_PSX_OFFSET(AreaLoad, flags, 0x32);
ASSERT_PSX_OFFSET(AreaLoad, steps, 0x34);
ASSERT_PSX_OFFSET(AreaLoad, matrix, 0x38);
ASSERT_PSX_OFFSET(AreaLoad, area_scripts, 0x3C);
ASSERT_PSX_OFFSET(AreaLoad, callback, 0x40);
ASSERT_PSX_SIZE(AreaLoad, GAME_TABLE_ENTRY_SIZE);

#define MAP_ZONE_SIZE 0x08

/* A tile rectangle of a map and what the field code reads once the party stands in it.
 * Area_EncounterFindZoneOf and Area_EncounterFindZone compare the four corners as unsigned bytes against (x, y);
 * `rate` indexes the s_EncounterStepThresholds (Area_EncounterRollThreshold), `type` is returned by Area_GetZoneType, and
 * Area_SelectEntryMusic uses `seed` directly when `pick` is 0, else `seed` indexes the g_AreaMusicChoices picker. */
typedef struct {
    Cell2 min;
    Cell2 max;
    u8    rate;
    u8    type;
    u8    seed;
    u8    pick;
} EncounterZone;

/* The retail linker puts the table in .rodata, but PS1 RAM permits rate updates
 * on area entry. Native builds need writable storage for the same records. */
typedef FAKE(const) EncounterZone StoredEncounterZone;

ASSERT_OFFSET(EncounterZone, min, 0x00);
ASSERT_OFFSET(EncounterZone, max, 0x02);
ASSERT_OFFSET(EncounterZone, rate, 0x04);
ASSERT_OFFSET(EncounterZone, type, 0x05);
ASSERT_OFFSET(EncounterZone, seed, 0x06);
ASSERT_OFFSET(EncounterZone, pick, 0x07);
ASSERT_SIZE(EncounterZone, MAP_ZONE_SIZE);

/* One party member's start position in a field battle, 16.16. */
typedef Coord2 FormationPos;

/* Field-battle placement: the formation origin and one start position per party order slot. */
typedef struct AreaEncounterPlacement {
    /* 0x00 */ Coord2       origin;
    /* 0x08 */ FormationPos party[AREA_FORMATION_PARTY_COUNT];
} AreaEncounterPlacement;

ASSERT_OFFSET(AreaEncounterPlacement, origin, 0x00);
ASSERT_OFFSET(AreaEncounterPlacement, party, 0x08);
ASSERT_SIZE(AreaEncounterPlacement, 0x20);

/* D_80143F24 */
extern AreaEncounterPlacement g_AreaEncounterPlacement;
/* The origin words as their own symbols: the placement, the battle start and the magic151 effect code
 * keep retail's per-access absolute address, and the record base hoists into a register there. */
/* D_80143F24 */
FAKE_ALIAS_DECL(s32 g_EncounterOriginX);
/* D_80143F28 */
FAKE_ALIAS_DECL(s32 g_EncounterOriginY);

/* One 4-byte world map point. */
typedef struct WorldMapPoint {
    u8 x;       /* 0x00 */
    u8 y;       /* 0x01 */
    u8 area_id; /* 0x02 */
    u8 type;    /* 0x03 */
} WorldMapPoint;

ASSERT_OFFSET(WorldMapPoint, x, 0x00);
ASSERT_OFFSET(WorldMapPoint, y, 0x01);
ASSERT_OFFSET(WorldMapPoint, area_id, 0x02);
ASSERT_OFFSET(WorldMapPoint, type, 0x03);
ASSERT_SIZE(WorldMapPoint, 4);

#endif
