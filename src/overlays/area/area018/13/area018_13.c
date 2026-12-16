/* area018: one source file; the bytes show no boundary inside this image. */
#include "area018_13.h"

#define AREA018_EXITS_BYTES         36
#define AREA018_UNK_2_C_BYTES       8
#define AREA018_SETUP_STREAM_BYTES  260
#define AREA018_SCRIPT_0_BYTES      4
#define AREA018_SCRIPTS_COUNT       1
#define AREA018_SCRIPT_14_0_BYTES   4
#define AREA018_SCRIPT_14_1_BYTES   32
#define AREA018_SCRIPT_14_2_BYTES   24
#define AREA018_SCRIPTS_14_COUNT    3
#define AREA018_DEF_TARGET_0_COUNT  11
#define AREA018_DEF_ROWS_COUNT      1
#define AREA018_SETUP_CHAIN_0_BYTES 36
#define AREA018_SETUP_CHAIN_1_BYTES 24
#define AREA018_SETUP_CHAIN_2_BYTES 24
#define AREA018_SETUP_LISTS_COUNT   3
#define AREA018_AREA_SCRIPTS_COUNT  2

/* func_801F2C04 */
MATCH static void Area_SetEncounterRateByScenario(void) {
    if (g_ScenarioState.scenario_id == SCENARIO_ADULT_DAUNA) {
        g_EncounterZones[g_GameArea.area_id][0].rate = 0;
    } else {
        g_EncounterZones[g_GameArea.area_id][0].rate = 2;
    }
}

/* func_801F2C68 */
MATCH static void Area_SkipScriptUnlessGarr(void) {
    if (g_Game.current->chr.character_id != CHAR_ID_GARR) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 9);
    }
}

#include "overlays/area/shared/Area_UnblockYraalRoad.inc.c"

u8 g_AreaExits[AREA018_EXITS_BYTES] = {1, 27, 16, 0, 0, 56, 0,  30, 1,  2, 4, 0,  31, 2,  45, 0, 0, 40,
                                       0, 61, 0,  2, 4, 0,  31, 77, 16, 0, 0, 59, 0,  32, 0,  2, 4, 0};

u8 g_AreaUnk2C[AREA018_UNK_2_C_BYTES] = {26, 32, 135, 1, 0, 128, 1, 0};

u8 g_AreaSetupStream[AREA018_SETUP_STREAM_BYTES] = {
    240, 0,  1,   5,   0,   144, 0,   1, 1,   0,   27,  0,  76,  4,   2,   0,  129, 255, 255, 0,  21, 0,   144, 0,
    1,   1,  0,   31,  0,   77,  6,   0, 0,   1,   0,   1,  21,  0,   144, 0,  1,   1,   0,   32, 0,  77,  6,   0,
    0,   1,  0,   1,   21,  0,   144, 0, 1,   1,   0,   31, 0,   2,   6,   0,  0,   1,   0,   42, 21, 0,   144, 0,
    1,   1,  0,   32,  0,   2,   6,   0, 0,   1,   0,   42, 254, 240, 0,   2,  241, 2,   32,  5,  0,  144, 0,   1,
    1,   0,  27,  0,   76,  4,   2,   0, 129, 255, 255, 0,  21,  0,   144, 0,  1,   1,   0,   31, 0,  77,  6,   0,
    0,   1,  0,   1,   21,  0,   144, 0, 1,   1,   0,   32, 0,   77,  6,   0,  0,   1,   0,   1,  21, 0,   144, 0,
    1,   1,  0,   31,  0,   2,   6,   0, 0,   1,   0,   42, 21,  0,   144, 0,  1,   1,   0,   32, 0,  2,   6,   0,
    0,   1,  0,   42,  254, 254, 240, 0, 8,   241, 2,   23, 16,  0,   144, 0,  1,   1,   1,   27, 1,  24,  6,   0,
    0,   24, 128, 1,   16,  0,   144, 0, 1,   1,   1,   35, 1,   25,  6,   0,  0,   24,  128, 2,  16, 0,   172, 0,
    1,   1,  1,   31,  1,   25,  6,   0, 0,   24,  128, 0,  177, 1,   31,  0,  24,  6,   0,   0,  0,  0,   0,   0,
    0,   28, 254, 254, 144, 0,   79,  0, 0,   21,  0,   5,  13,  1,   255, 16, 1,   255, 0,   0};

u8 g_AreaScript0[AREA018_SCRIPT_0_BYTES] = {222, 1, 255, 0};

u8* g_AreaScripts[AREA018_SCRIPTS_COUNT] = {g_AreaScript0};

u8 g_AreaScript14_0[AREA018_SCRIPT_14_0_BYTES] = {194, 0, 1, 0};

u8 g_AreaScript14_1[AREA018_SCRIPT_14_1_BYTES] = {227, 29,  140, 146, 227, 30,  162, 98,  82, 228, 82,
                                                  227, 31,  162, 222, 0,   200, 3,   130, 14, 64,  0,
                                                  0,   253, 162, 161, 3,   227, 32,  160, 0,  239};

u8 g_AreaScript14_2[AREA018_SCRIPT_14_2_BYTES] = {161, 1,  98, 82, 228, 82,  161, 2,   222, 0,   200, 3,
                                                  130, 14, 64, 0,  0,   253, 162, 161, 0,   239, 0,   0};

u8* g_AreaScripts14[AREA018_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

PanelPiece g_AreaDefTarget0[AREA018_DEF_TARGET_0_COUNT] = {
    {9,
     {{192, -32, 0}, {192, 32, 0}, {192, -16, -160}, {192, 16, -160}},
     {ONE, 0, 0},
     {0xAF77, 0xAF68, 0x9D72, 0x9D6D}},
    {9,
     {{-192, -32, 0}, {-192, -16, -160}, {-192, 32, 0}, {-192, 16, -160}},
     {-ONE, 0, 0},
     {0xAF68, 0x9D6D, 0xAF77, 0x9D72}},
    {9,
     {{80, -32, 0}, {192, -32, 0}, {80, -16, -160}, {192, -16, -160}},
     {0, -4040, -673},
     {0xAF86, 0xAF78, 0x9D86, 0x9D78}},
    {9,
     {{-80, -32, 0}, {-80, -16, -160}, {-192, -32, 0}, {-192, -16, -160}},
     {0, -4040, -673},
     {0xAF99, 0x9D99, 0xAFA7, 0x9DA7}},
    {9,
     {{-80, -32, 0}, {80, -32, 0}, {-80, -16, -160}, {80, -16, -160}},
     {0, -4040, -673},
     {0xAF99, 0xAF86, 0x9D99, 0x9D86}},
    {9,
     {{80, 16, -160}, {80, -16, -160}, {192, 16, -160}, {192, -16, -160}},
     {0, 0, -ONE},
     {0x9686, 0x9A86, 0x9678, 0x9A78}},
    {9,
     {{-80, 16, -160}, {-192, 16, -160}, {-80, -16, -160}, {-192, -16, -160}},
     {0, 0, -ONE},
     {0x9699, 0x96A7, 0x9A99, 0x9AA7}},
    {9,
     {{-80, 16, -160}, {-80, -16, -160}, {80, 16, -160}, {80, -16, -160}},
     {0, 0, -ONE},
     {0x9699, 0x9A99, 0x9686, 0x9A86}},
    {9,
     {{192, 32, 0}, {80, 32, 0}, {192, 16, -160}, {80, 16, -160}},
     {0, 4040, -673},
     {0xAFA7, 0xAF99, 0x9DA7, 0x9D99}},
    {9,
     {{-192, 32, 0}, {-192, 16, -160}, {-80, 32, 0}, {-80, 16, -160}},
     {0, 4040, -673},
     {0xAF78, 0x9D78, 0xAF86, 0x9D86}},
    {9,
     {{-80, 32, 0}, {-80, 16, -160}, {80, 32, 0}, {80, 16, -160}},
     {0, 4040, -673},
     {0xAF86, 0x9D86, 0xAF99, 0x9D99}},
};

AreaDefRow g_AreaDefRows[AREA018_DEF_ROWS_COUNT] = {
    {{11, 0, 0, 128}, g_AreaDefTarget0}
};

u8 g_AreaSetupChain0[AREA018_SETUP_CHAIN_0_BYTES] = {241, 2,   15,  240, 2,   9,   208, 0,   0,   31,  253, 208,
                                                     0,   255, 255, 208, 8,   128, 0,   254, 253, 240, 11,  8,
                                                     208, 0,   0,   37,  253, 208, 0,   0,   34,  254, 254, 255};

u8 g_AreaSetupChain1[AREA018_SETUP_CHAIN_1_BYTES] = {241, 2, 15, 208, 0,   0, 26, 253, 240, 11,  8,   208,
                                                     0,   0, 36, 253, 208, 0, 0,  33,  254, 254, 255, 0};

u8 g_AreaSetupChain2[AREA018_SETUP_CHAIN_2_BYTES] = {241, 2, 15, 208, 0,   0, 27, 253, 240, 11,  8,   208,
                                                     0,   0, 38, 253, 208, 0, 0,  35,  254, 254, 255, 0};

u8* g_AreaSetupLists[AREA018_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2};

PORT(const) Callback g_AreaAreaScripts[AREA018_AREA_SCRIPTS_COUNT] = {Area_SkipScriptUnlessGarr, Area_UnblockYraalRoad};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       2,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       Area_SetEncounterRateByScenario};
