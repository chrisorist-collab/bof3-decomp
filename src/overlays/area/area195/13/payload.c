#include "area/map.h"
#include "sys/emi.h"

#define AREA195_EXITS_BYTES         48
#define AREA195_SETUP_STREAM_BYTES  188
#define AREA195_SCRIPT_0_BYTES      4
#define AREA195_SCRIPTS_COUNT       1
#define AREA195_SETUP_CHAIN_0_BYTES 16
#define AREA195_SETUP_CHAIN_1_BYTES 16
#define AREA195_SETUP_LISTS_COUNT   2

/* D_801F2C00 */
EMIModuleId g_AreaModuleId = AREA_MODULE_ID(195);

/* D_801F2C04 */
u8 g_AreaExits[AREA195_EXITS_BYTES] = {19, 34, 88, 0,  0,  52, 0,   58, 1,   5,  4,  0,   40,  87, 87, 0,
                                       0,  55, 0,  30, 0,  4,  4,   0,  34,  58, 98, 0,   128, 5,  0,  20,
                                       0,  4,  1,  0,  25, 12, 102, 0,  128, 6,  0,  110, 0,   2,  1,  0};

/* D_801F2C34 */
u8 g_AreaSetupStream[AREA195_SETUP_STREAM_BYTES] = {
    244, 0,   246, 6,   246, 7,   246, 8,   16,  1,   117, 0,  3,   3,   1,   47,  0,   58,  6,   0,   0,
    24,  255, 255, 16,  1,   116, 0,   3,   3,   0,   40,  0,  59,  6,   0,   0,   24,  255, 255, 16,  1,
    116, 0,   3,   3,   0,   33,  0,   59,  6,   0,   0,   24, 255, 255, 248, 246, 9,   16,  1,   116, 0,
    3,   3,   0,   33,  0,   59,  6,   0,   0,   24,  0,   8,  16,  1,   116, 0,   3,   3,   5,   47,  0,
    58,  6,   0,   0,   24,  0,   9,   248, 246, 10,  16,  1,  116, 0,   3,   3,   0,   33,  0,   59,  6,
    0,   0,   24,  128, 0,   16,  1,   116, 0,   3,   3,   5,  47,  0,   58,  6,   0,   0,   24,  128, 1,
    248, 246, 11,  246, 12,  246, 13,  246, 14,  246, 15,  16, 1,   116, 0,   3,   3,   0,   33,  0,   59,
    6,   0,   0,   24,  0,   12,  16,  1,   116, 0,   3,   3,  5,   47,  0,   58,  6,   0,   0,   24,  0,
    13,  248, 245, 144, 0,   75,  0,   0,   70,  0,   53,  54, 28,  0,   0,   0,   255, 0,   0,   0};

/* D_801F2CF0 */
u8 g_AreaScript0[AREA195_SCRIPT_0_BYTES] = {255, 0, 0, 0};

/* D_801F2CF4 */
u8* g_AreaScripts[AREA195_SCRIPTS_COUNT] = {g_AreaScript0};

/* D_801F2CF8 */
u8 g_AreaSetupChain0[AREA195_SETUP_CHAIN_0_BYTES] = {241, 2, 6, 208, 0, 0, 8, 253, 208, 0, 0, 10, 254, 255, 0, 0};

/* D_801F2D08 */
u8 g_AreaSetupChain1[AREA195_SETUP_CHAIN_1_BYTES] = {241, 2, 6, 208, 0, 0, 9, 253, 208, 0, 0, 11, 254, 255, 0, 0};

/* D_801F2D18 */
u8* g_AreaSetupLists[AREA195_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1};

/* D_801F2D20 */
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
                       3,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
