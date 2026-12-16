#include "area/map.h"

#define AREA097_EXITS_BYTES         36
#define AREA097_SETUP_STREAM_BYTES  64
#define AREA097_SCRIPT_0_BYTES      4
#define AREA097_SCRIPT_1_BYTES      32
#define AREA097_SCRIPTS_COUNT       2
#define AREA097_SETUP_CHAIN_0_BYTES 28
#define AREA097_SETUP_CHAIN_1_BYTES 16
#define AREA097_SETUP_LISTS_COUNT   2

u8 g_AreaExits[AREA097_EXITS_BYTES] = {40, 87, 87, 0, 0, 55, 0,  30, 0,   4, 4,   0, 34, 58,  98, 0, 128, 5,
                                       0,  20, 0,  4, 1, 0,  25, 12, 102, 0, 128, 6, 0,  110, 0,  2, 1,   0};

u8 g_AreaSetupStream[AREA097_SETUP_STREAM_BYTES] = {0, 1,   117, 0,   3, 3, 1,  47, 0,  58, 4,  2, 0, 24, 192, 0,
                                                    1, 16,  1,   116, 0, 3, 3,  0,  40, 0,  59, 6, 0, 0,  24,  128,
                                                    1, 16,  1,   116, 0, 3, 3,  0,  33, 0,  59, 6, 0, 0,  24,  0,
                                                    4, 144, 0,   75,  0, 0, 70, 0,  53, 54, 28, 0, 0, 0,  255, 0};

u8 g_AreaScript0[AREA097_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA097_SCRIPT_1_BYTES] = {10,  0, 80,  4,   1, 6,  64, 1, 64, 0,   10, 1,  14, 0, 0, 0,
                                            227, 1, 226, 192, 0, 14, 0,  1, 0,  174, 1,  64, 0,  0, 0, 0};

u8* g_AreaScripts[AREA097_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaSetupChain0[AREA097_SETUP_CHAIN_0_BYTES] = {240, 13,  5, 240, 12, 35,  208, 0,   0, 6, 253, 208, 0,   0,
                                                     5,   208, 8, 128, 0,  254, 253, 208, 0, 0, 2,   254, 255, 0};

u8 g_AreaSetupChain1[AREA097_SETUP_CHAIN_1_BYTES] = {240, 13, 5, 208, 0, 0, 7, 253, 208, 0, 0, 3, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA097_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       2,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
