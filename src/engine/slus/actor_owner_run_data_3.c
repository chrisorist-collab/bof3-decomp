#include "engine/slus/slus.h"
#include "audio/bgm.h"
#include "common/facing.h"
#include "common/geometry.h"
#include "sys/cd_format.h"
#include "game/character.h"
#include "game/records.h"
#include "scenario/party.h"
#include "slus/data.h"
#include "sys/loader_tail.h"

/* Route, step and lookup tables of the resident executable. */

/* D_80181AC0 */
const Offset2 g_FacingOffsets[FACING_COUNT] = {
    {-2048, -2048},
    {0,     -2048},
    {1024,  -1024},
    {2048,  0    },
    {2048,  2048 },
    {0,     2048 },
    {-1024, 1024 },
    {-2048, 0    },
};

/* The x and y cell step of each of the eight facings. */
/* D_80181B00 */
const Step2 g_FacingCellSteps[FACING_COUNT] = {
    {-1, -1},
    {0,  -1},
    {1,  -1},
    {1,  0 },
    {1,  1 },
    {0,  1 },
    {-1, 1 },
    {-1, 0 },
};

/* D_80181B10 */
const u8 g_CharSlot[CHAR_ID_SLOT_COUNT] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x00, 0x01, 0x00, 0x07, 0x00,
};

/* D_80181B1C */
const u8 g_CharFootprintFlags[CHAR_ID_SLOT_COUNT] = {
    0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* D_80181B28 */
const u8 g_CharIndicatorHeights[CHAR_ID_SLOT_COUNT] = {
    0x1C, 0x1C, 0x30, 0x1C, 0x30, 0x28, 0x14, 0x2D, 0x2D, 0x1C, 0x1E, 0x00,
};

/* D_80181B34 */
const u8 g_PartyArchiveMembers[PARTY_ARCHIVE_COUNT][PARTY_SLOT_COUNT] = {
    {0, 1, 2 },
    {0, 1, 5 },
    {0, 1, 6 },
    {0, 2, 5 },
    {0, 2, 6 },
    {0, 3, 4 },
    {0, 5, 6 },
    {2, 4, 7 },
    {2, 5, 7 },
    {2, 6, 7 },
    {2, 7, 8 },
    {2, 7, 10},
    {3, 4, 9 },
    {4, 5, 7 },
    {4, 6, 7 },
    {4, 7, 8 },
    {5, 6, 7 },
    {5, 7, 8 },
    {6, 7, 8 },
    {0, 0, 0 },
};

/* D_80181B70 */
const s16 g_AreaClimbHeightOffsets[CHAR_ID_SLOT_COUNT] = {
    128, 192, 448, 128, 384, 384, 128, 384, 384, 128, 128, 0,
};

/* D_80181B88 */
const u8 g_AreaClimbRiseSteps[CHAR_ID_SLOT_COUNT] = {
    0x20, 0x20, 0x30, 0x20, 0x30, 0x30, 0x20, 0x30, 0x30, 0x20, 0x20, 0x00,
};

/* D_80181B94 */
const Offset2 g_FacingStepOffsets[FACING_COUNT] = {
    {-32768, -32768},
    {0,      -32768},
    {32768,  -32768},
    {32768,  0     },
    {32768,  32768 },
    {0,      32768 },
    {-32768, 32768 },
    {-32768, 0     },
};

/* D_80181BD4 */
const u8 g_RouteSpeedScale[ROUTE_SPEED_SCALE_COUNT] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x00, 0x00,
};

/* D_80181BDC */
enum {
    CHAR_SCRIPT_COUNT           = 40,
    AREA_MUSIC_LIST_SHORT_BYTES = 8,
    AREA_MUSIC_LIST_LONG_BYTES  = 12
};

/* D_80181BDC */
static const ScriptEntry s_CharScripts[CHAR_SCRIPT_COUNT] = {
    {0x0040, 0x00, 0x00},
    {0x0040, 0x01, 0x01},
    {0x0040, 0x02, 0x00},
    {0x0041, 0x00, 0x01},
    {0x0040, 0x03, 0x00},
    {0x0056, 0x00, 0x00},
    {0x0056, 0x01, 0x00},
    {0x0040, 0x04, 0x01},
    {0x0056, 0x02, 0x01},
    {0x0056, 0x03, 0x01},
    {0x00F8, 0x00, 0x00},
    {0x00F8, 0x01, 0x00},
    {0x0155, 0x00, 0x00},
    {0x0159, 0x00, 0x00},
    {0x0159, 0x01, 0x00},
    {0x018A, 0x00, 0x01},
    {0x018A, 0x01, 0x01},
    {0x018A, 0x02, 0x01},
    {0x018A, 0x03, 0x01},
    {0x018A, 0x04, 0x01},
    {0x0000, 0x00, 0x00},
    {0x003E, 0x00, 0x00},
    {0x003E, 0x00, 0x01},
    {0x003E, 0x01, 0x00},
    {0x003E, 0x01, 0x01},
    {0x003F, 0x00, 0x01},
    {0x003F, 0x01, 0x01},
    {0x0077, 0x00, 0x00},
    {0x0078, 0x00, 0x00},
    {0x0000, 0x00, 0x00},
    {0x0000, 0x00, 0x00},
    {0x01B0, 0x00, 0x00},
    {0x01B0, 0x01, 0x00},
    {0x01B1, 0x00, 0x01},
    {0x0000, 0x00, 0x00},
    {0x003C, 0x00, 0x01},
    {0x003C, 0x01, 0x01},
    {0x003D, 0x00, 0x00},
    {0x003D, 0x01, 0x00},
    {0x0000, 0x00, 0x00},
};

/* The 0x80181BDC table is declared by the image header; this data unit needs only the record type, so it names the base table it points into. */

/* Start of each list inside s_CharScripts; Script_Begin selects an entry by the scratchpad work index. */

/* D_80181C7C */
const ScriptEntry* const g_CharScriptLists[CHAR_SCRIPT_LIST_COUNT] = {
    &s_CharScripts[0],  &s_CharScripts[10], &s_CharScripts[15], &s_CharScripts[20],
    &s_CharScripts[21], &s_CharScripts[29], &s_CharScripts[30], &s_CharScripts[31],
    &s_CharScripts[34], &s_CharScripts[35], &s_CharScripts[39],
};

/* Formation offsets, byte records and the {list, count} index into the byte records, read by the emi/etc/game/00 consumers. */

/* D_80181CA8 */
const Offset2 g_FormationPartyOffsets[FORMATION_COUNT * PARTY_SLOT_COUNT] = {
    {0,        0       },
    {0,        0       },
    {0,        0       },
    {0,        0x10000 },
    {0,        -0x10000},
    {0,        0       },
    {-0x10000, 0       },
    {0x10000,  0       },
    {0,        0       },
    {-0x10000, 0x10000 },
    {-0x10000, -0x10000},
    {0,        0       },
    {-0x10000, 0x10000 },
    {-0x10000, -0x10000},
    {0x10000,  0       },
    {-0x10000, 0       },
    {0x10000,  0x10000 },
    {0x10000,  -0x10000},
    {0,        0       },
    {0,        0x18000 },
    {0,        -0x18000},
    {-0x18000, 0x18000 },
    {0,        0       },
    {0x18000,  -0x18000},
    {0,        0x18000 },
    {0,        -0x18000},
    {0x10000,  0       },
    {-0x18000, 0       },
    {0,        0x8000  },
    {0x10000,  -0x10000},
};

/* Per-character battle effect screen offsets read by Battle_PartySpawnBattlerEffect. */
/* D_80181D98 */
const Offset2S8 g_BattlePartyEffectOffsets[CHAR_ID_SLOT_COUNT] = {
    {3, 30},
    {3, 30},
    {8, 50},
    {3, 30},
    {3, 50},
    {3, 50},
    {3, 30},
    {3, 50},
    {3, 44},
    {3, 30},
    {3, 30},
    {0, 0 },
};

static const u8 s_AreaMusicChoice0[AREA_MUSIC_LIST_LONG_BYTES]   = {0x13, 0x01, 0x03, 0xFF, 0x01, 0x02,
                                                                    0x13, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice1[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x00, 0x01, 0x3A, 0xFF, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice2[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x64, 0x08, 0x01, 0x13, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice3[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x7F, 0x08, 0x01, 0x7E, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice4[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x72, 0x14, 0xF5, 0x62, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice5[AREA_MUSIC_LIST_LONG_BYTES]   = {0x34, 0x08, 0x15, 0x74, 0x08, 0x11,
                                                                    0xFF, 0x08, 0x10, 0x34, 0x00, 0x00};
static const u8 s_AreaMusicChoice6[AREA_MUSIC_LIST_LONG_BYTES]   = {0x0F, 0x08, 0x0C, 0xFF, 0x08, 0x0B,
                                                                    0x0F, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice7[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x6B, 0x08, 0x01, 0x06, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice8[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x6B, 0x08, 0x01, 0xFF, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice9[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x93, 0x0B, 0x0C, 0x92, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice10[AREA_MUSIC_LIST_LONG_BYTES]  = {0x83, 0x0A, 0x3C, 0xFF, 0x0A, 0x39,
                                                                    0x83, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice11[AREA_MUSIC_LIST_LONG_BYTES]  = {0x89, 0x0A, 0x12, 0x42, 0x0A, 0x17,
                                                                    0x88, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice12[AREA_MUSIC_LIST_LONG_BYTES]  = {0x64, 0x08, 0x15, 0x65, 0x08, 0x14,
                                                                    0x64, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice13[AREA_MUSIC_LIST_SHORT_BYTES] = {0xFF, 0x14, 0x77, 0x4D, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice14[AREA_MUSIC_LIST_SHORT_BYTES] = {0xFF, 0x14, 0x77, 0x71, 0x00, 0x00, 0x00, 0x00};

/* D_80181E40 */
const ScriptList g_AreaMusicChoices[AREA_MUSIC_CHOICE_COUNT] = {
    {s_AreaMusicChoice0,  1},
    {s_AreaMusicChoice1,  1},
    {s_AreaMusicChoice2,  1},
    {s_AreaMusicChoice3,  1},
    {s_AreaMusicChoice4,  1},
    {s_AreaMusicChoice5,  3},
    {s_AreaMusicChoice6,  2},
    {s_AreaMusicChoice7,  1},
    {s_AreaMusicChoice8,  1},
    {s_AreaMusicChoice9,  1},
    {s_AreaMusicChoice10, 2},
    {s_AreaMusicChoice11, 2},
    {s_AreaMusicChoice12, 2},
    {s_AreaMusicChoice13, 1},
    {s_AreaMusicChoice14, 1},
};

/* Selection rows indexed by id; SND_BGMRequest compares the halfword and SND_BGMPlay reads the two bytes (g_SelectionSepSlots, g_SelectionSequences). */
/* D_80181EB8 */
const BGMTrack g_BGMTracks[BGM_TRACK_COUNT] = {
    {EMI_SLOT_BGM,      0x00, 0x00},
    {EMI_SLOT_BGM,      0x00, 0x01},
    {EMI_SLOT_BGM + 4,  0x00, 0x01},
    {EMI_SLOT_BGM + 1,  0x00, 0x00},
    {EMI_SLOT_BGM + 2,  0x00, 0x00},
    {EMI_SLOT_BGM + 3,  0x00, 0x00},
    {EMI_SLOT_BGM + 4,  0x00, 0x00},
    {EMI_SLOT_BGM + 5,  0x00, 0x00},
    {EMI_SLOT_BGM + 6,  0x00, 0x00},
    {EMI_SLOT_BGM + 7,  0x00, 0x02},
    {EMI_SLOT_BGM + 7,  0x00, 0x00},
    {EMI_SLOT_BGM + 7,  0x00, 0x01},
    {EMI_SLOT_BGM + 8,  0x00, 0x00},
    {EMI_SLOT_BGM + 8,  0x00, 0x01},
    {EMI_SLOT_BGM + 5,  0x00, 0x01},
    {EMI_SLOT_BGM + 9,  0x00, 0x00},
    {EMI_SLOT_BGM + 10, 0x00, 0x00},
    {EMI_SLOT_BGM + 10, 0x00, 0x01},
    {EMI_SLOT_BGM + 10, 0x00, 0x02},
    {EMI_SLOT_BGM + 11, 0x00, 0x00},
    {EMI_SLOT_BGM + 11, 0x00, 0x01},
    {EMI_SLOT_BGM + 13, 0x00, 0x00},
    {EMI_SLOT_BGM + 13, 0x00, 0x01},
    {EMI_SLOT_BGM + 14, 0x00, 0x00},
    {EMI_SLOT_BGM + 15, 0x00, 0x00},
    {EMI_SLOT_BGM + 15, 0x00, 0x01},
    {EMI_SLOT_BGM + 15, 0x00, 0x02},
    {EMI_SLOT_BGM + 16, 0x00, 0x00},
    {EMI_SLOT_BGM + 16, 0x00, 0x01},
    {EMI_SLOT_BGM + 16, 0x00, 0x02},
    {EMI_SLOT_BGM + 17, 0x00, 0x00},
    {EMI_SLOT_BGM + 17, 0x00, 0x01},
    {EMI_SLOT_BGM + 17, 0x00, 0x02},
    {EMI_SLOT_BGM + 18, 0x00, 0x00},
    {EMI_SLOT_BGM + 18, 0x00, 0x01},
    {EMI_SLOT_BGM + 19, 0x00, 0x00},
    {EMI_SLOT_BGM + 24, 0x00, 0x01},
    {EMI_SLOT_BGM + 19, 0x00, 0x01},
    {EMI_SLOT_BGM + 19, 0x00, 0x02},
    {EMI_SLOT_BGM + 24, 0x00, 0x02},
    {EMI_SLOT_BGM + 20, 0x00, 0x00},
    {EMI_SLOT_BGM + 20, 0x00, 0x01},
    {EMI_SLOT_BGM + 20, 0x00, 0x02},
    {EMI_SLOT_BGM + 21, 0x00, 0x00},
    {EMI_SLOT_BGM + 22, 0x00, 0x00},
    {EMI_SLOT_BGM + 23, 0x00, 0x00},
    {EMI_SLOT_BGM + 24, 0x00, 0x00},
    {EMI_SLOT_BGM + 25, 0x00, 0x00},
    {EMI_SLOT_BGM + 26, 0x00, 0x00},
    {EMI_SLOT_BGM + 28, 0x00, 0x00},
    {EMI_SLOT_BGM + 28, 0x00, 0x01},
    {EMI_SLOT_BGM + 80, 0x00, 0x00},
    {EMI_SLOT_BGM + 30, 0x00, 0x00},
    {EMI_SLOT_BGM + 30, 0x00, 0x01},
    {EMI_SLOT_BGM + 31, 0x00, 0x00},
    {EMI_SLOT_BGM + 31, 0x00, 0x01},
    {EMI_SLOT_BGM + 32, 0x00, 0x00},
    {EMI_SLOT_BGM + 32, 0x00, 0x01},
    {EMI_SLOT_BGM + 38, 0x00, 0x02},
    {EMI_SLOT_BGM + 32, 0x00, 0x02},
    {EMI_SLOT_BGM + 49, 0x00, 0x00},
    {EMI_SLOT_BGM + 49, 0x00, 0x01},
    {EMI_SLOT_BGM + 48, 0x00, 0x00},
    {EMI_SLOT_BGM + 26, 0x00, 0x01},
    {EMI_SLOT_BGM + 26, 0x00, 0x02},
    {EMI_SLOT_BGM + 27, 0x00, 0x00},
    {EMI_SLOT_BGM + 35, 0x00, 0x00},
    {EMI_SLOT_BGM + 50, 0x00, 0x00},
    {EMI_SLOT_BGM + 38, 0x00, 0x00},
    {EMI_SLOT_BGM + 38, 0x00, 0x01},
    {EMI_SLOT_BGM + 46, 0x00, 0x01},
    {EMI_SLOT_BGM + 40, 0x00, 0x00},
    {EMI_SLOT_BGM + 51, 0x00, 0x02},
    {EMI_SLOT_BGM + 51, 0x00, 0x03},
    {EMI_SLOT_BGM + 44, 0x00, 0x00},
    {EMI_SLOT_BGM + 44, 0x00, 0x03},
    {EMI_SLOT_BGM + 34, 0x00, 0x00},
    {EMI_SLOT_BGM + 33, 0x00, 0x00},
    {EMI_SLOT_BGM + 44, 0x00, 0x02},
    {EMI_SLOT_BGM + 44, 0x00, 0x01},
    {EMI_SLOT_BGM + 46, 0x00, 0x00},
    {EMI_SLOT_BGM + 51, 0x00, 0x00},
    {EMI_SLOT_BGM + 51, 0x00, 0x01},
    {EMI_SLOT_BGM + 27, 0x00, 0x01},
    {EMI_SLOT_BGM + 26, 0x00, 0x03},
    {EMI_SLOT_BGM + 28, 0x00, 0x02},
    {EMI_SLOT_BGM + 46, 0x00, 0x02},
    {EMI_SLOT_BGM + 41, 0x00, 0x00},
    {EMI_SLOT_BGM + 41, 0x00, 0x01},
    {EMI_SLOT_BGM + 42, 0x00, 0x00},
    {EMI_SLOT_BGM + 53, 0x00, 0x00},
    {EMI_SLOT_BGM + 43, 0x00, 0x00},
    {EMI_SLOT_BGM + 43, 0x00, 0x01},
    {EMI_SLOT_BGM + 43, 0x00, 0x02},
    {EMI_SLOT_BGM + 53, 0x00, 0x01},
    {EMI_SLOT_BGM + 56, 0x00, 0x00},
    {EMI_SLOT_BGM + 66, 0x00, 0x02},
    {EMI_SLOT_BGM + 57, 0x00, 0x00},
    {EMI_SLOT_BGM + 66, 0x00, 0x00},
    {EMI_SLOT_BGM + 66, 0x00, 0x01},
    {EMI_SLOT_BGM + 12, 0x00, 0x00},
    {EMI_SLOT_BGM + 12, 0x00, 0x01},
    {EMI_SLOT_BGM + 45, 0x00, 0x00},
    {EMI_SLOT_BGM + 35, 0x00, 0x01},
    {EMI_SLOT_BGM + 21, 0x00, 0x01},
    {EMI_SLOT_BGM + 32, 0x00, 0x03},
    {EMI_SLOT_BGM + 45, 0x00, 0x01},
    {EMI_SLOT_BGM + 55, 0x00, 0x00},
    {EMI_SLOT_BGM + 55, 0x00, 0x01},
    {EMI_SLOT_BGM + 55, 0x00, 0x02},
    {EMI_SLOT_BGM + 55, 0x00, 0x03},
    {EMI_SLOT_BGM + 61, 0x00, 0x00},
    {EMI_SLOT_BGM + 64, 0x00, 0x00},
    {EMI_SLOT_BGM + 63, 0x00, 0x00},
    {EMI_SLOT_BGM + 67, 0x00, 0x00},
    {EMI_SLOT_BGM + 9,  0x00, 0x01},
    {EMI_SLOT_BGM + 14, 0x00, 0x01},
    {EMI_SLOT_BGM + 29, 0x00, 0x00},
    {EMI_SLOT_BGM + 29, 0x00, 0x01},
    {EMI_SLOT_BGM + 36, 0x00, 0x00},
    {EMI_SLOT_BGM + 37, 0x00, 0x00},
    {EMI_SLOT_BGM + 48, 0x00, 0x01},
    {EMI_SLOT_BGM + 47, 0x00, 0x00},
    {EMI_SLOT_BGM + 50, 0x00, 0x01},
    {EMI_SLOT_BGM + 39, 0x00, 0x00},
    {EMI_SLOT_BGM + 39, 0x00, 0x01},
    {EMI_SLOT_BGM + 11, 0x00, 0x02},
    {EMI_SLOT_BGM + 12, 0x00, 0x02},
    {EMI_SLOT_BGM + 52, 0x00, 0x00},
    {EMI_SLOT_BGM + 52, 0x00, 0x01},
    {EMI_SLOT_BGM + 65, 0x00, 0x01},
    {EMI_SLOT_BGM + 58, 0x00, 0x00},
    {EMI_SLOT_BGM + 58, 0x00, 0x01},
    {EMI_SLOT_BGM + 58, 0x00, 0x02},
    {EMI_SLOT_BGM + 59, 0x00, 0x00},
    {EMI_SLOT_BGM + 59, 0x00, 0x01},
    {EMI_SLOT_BGM + 59, 0x00, 0x02},
    {EMI_SLOT_BGM + 59, 0x00, 0x03},
    {EMI_SLOT_BGM + 60, 0x00, 0x00},
    {EMI_SLOT_BGM + 60, 0x00, 0x01},
    {EMI_SLOT_BGM + 62, 0x00, 0x00},
    {EMI_SLOT_BGM + 79, 0x00, 0x00},
    {EMI_SLOT_BGM + 65, 0x00, 0x00},
    {EMI_SLOT_BGM + 68, 0x00, 0x00},
    {EMI_SLOT_BGM + 68, 0x00, 0x01},
    {EMI_SLOT_BGM + 69, 0x00, 0x00},
    {EMI_SLOT_BGM + 54, 0x00, 0x00},
    {EMI_SLOT_BGM + 54, 0x00, 0x01},
    {EMI_SLOT_BGM + 54, 0x00, 0x02},
    {EMI_SLOT_BGM + 63, 0x00, 0x01},
    {EMI_SLOT_BGM + 78, 0x00, 0x00},
    {EMI_SLOT_BGM + 71, 0x00, 0x00},
    {EMI_SLOT_BGM + 72, 0x00, 0x00},
    {EMI_SLOT_BGM + 73, 0x00, 0x00},
    {EMI_SLOT_BGM + 74, 0x00, 0x00},
    {EMI_SLOT_BGM + 75, 0x00, 0x00},
    {EMI_SLOT_BGM + 76, 0x00, 0x00},
    {EMI_SLOT_BGM + 77, 0x00, 0x00},
    {EMI_SLOT_BGM + 62, 0x00, 0x01},
    {EMI_SLOT_BGM + 76, 0x00, 0x03},
    {EMI_SLOT_BGM + 78, 0x00, 0x01},
    {EMI_SLOT_BGM + 56, 0x00, 0x01},
    {EMI_SLOT_BGM + 70, 0x00, 0x00},
    {EMI_SLOT_BGM + 24, 0x00, 0x03},
    {EMI_SLOT_BGM + 36, 0x00, 0x01},
};
