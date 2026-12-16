#include "area/map.h"
#include "sys/emi.h"

#define AREA017_EXITS_BYTES         48
#define AREA017_TILE_RUNS_BYTES     16
#define AREA017_SETUP_STREAM_BYTES  96
#define AREA017_SCRIPTS_COUNT       1
#define AREA017_SETUP_CHAIN_0_BYTES 24
#define AREA017_SETUP_CHAIN_1_BYTES 24
#define AREA017_SETUP_CHAIN_2_BYTES 24
#define AREA017_SETUP_CHAIN_3_BYTES 24
#define AREA017_SETUP_CHAIN_4_BYTES 24
#define AREA017_SETUP_LISTS_COUNT   5
#define AREA017_DEF_TARGET_0_COUNT  7
#define AREA017_DEF_ROWS_COUNT      1

/* D_801F2C00 */
EMIModuleId g_AreaModuleId = AREA_MODULE_ID(17);

/* D_801F2C04 */
u8 g_AreaExits[AREA017_EXITS_BYTES] = {25,  82, 14, 0, 128, 28, 0,  3, 0,  2,  5,   0,  54, 82, 14,  0,
                                       128, 57, 0,  3, 0,   2,  5,  0, 50, 68, 17,  0,  0,  8,  128, 5,
                                       1,   2,  7,  0, 9,   5,  17, 0, 0,  51, 128, 68, 1,  2,  3,   0};

/* D_801F2C34 */
u8 g_AreaTileRuns[AREA017_TILE_RUNS_BYTES] = {2, 2, 135, 2, 8, 4, 0, 0, 23, 79, 135, 1, 23, 128, 1, 0};

/* D_801F2C44 */
u8 g_AreaSetupStream[AREA017_SETUP_STREAM_BYTES] = {
    163, 0, 14, 1,  62,  6,  0,  0,  0,   0, 0, 0,  255, 255, 19, 0,  58,  0, 1, 1, 0,   38, 0,   28,
    6,   0, 0,  0,  128, 0,  19, 0,  58,  0, 3, 3,  0,   38,  0,  23, 3,   2, 1, 0, 128, 1,  16,  0,
    163, 0, 5,  5,  0,   16, 0,  62, 6,   0, 0, 24, 128, 2,   16, 0,  162, 0, 5, 5, 0,   15, 0,   63,
    6,   0, 0,  24, 128, 3,  17, 0,  225, 0, 1, 1,  0,   6,   0,  3,  0,   2, 1, 0, 128, 4,  255, 0};

/* D_801F2CA4 */
void* g_AreaScripts[AREA017_SCRIPTS_COUNT] = {g_AreaScripts};

/* D_801F2CA8 */
u8 g_AreaSetupChain0[AREA017_SETUP_CHAIN_0_BYTES] = {240, 2, 2, 240, 2,   4,   208, 0, 0, 11,  253, 208,
                                                     0,   0, 6, 254, 253, 208, 0,   0, 1, 254, 255, 0};

/* D_801F2CC0 */
u8 g_AreaSetupChain1[AREA017_SETUP_CHAIN_1_BYTES] = {240, 2, 2, 240, 2,   4,   208, 0, 0, 12,  253, 208,
                                                     0,   0, 7, 254, 253, 208, 0,   0, 2, 254, 255, 0};

/* D_801F2CD8 */
u8 g_AreaSetupChain2[AREA017_SETUP_CHAIN_2_BYTES] = {240, 2, 2, 240, 2,   4,   208, 0, 0, 13,  253, 208,
                                                     0,   0, 8, 254, 253, 208, 0,   0, 3, 254, 255, 0};

/* D_801F2CF0 */
u8 g_AreaSetupChain3[AREA017_SETUP_CHAIN_3_BYTES] = {240, 2, 2, 240, 2,   4,   208, 0, 0, 14,  253, 208,
                                                     0,   0, 9, 254, 253, 208, 0,   0, 4, 254, 255, 0};

/* D_801F2D08 */
u8 g_AreaSetupChain4[AREA017_SETUP_CHAIN_4_BYTES] = {240, 2, 2,  240, 2,   4,   208, 0, 0, 15,  253, 208,
                                                     0,   0, 10, 254, 253, 208, 0,   0, 5, 254, 255, 0};

/* D_801F2D20 */
u8* g_AreaSetupLists[AREA017_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4};

/* D_801F2D34 */
PanelPiece g_AreaDefTarget0[AREA017_DEF_TARGET_0_COUNT] = {
    {1,
     {{-128, -64, -528}, {128, -64, -528}, {-128, -64, -384}, {128, -64, -384}},
     {0, ONE, 0},
     {0xC320, 0xC33F, 0xCF20, 0xCF3F}                                                                                          },
    {15,
     {{-128, -64, -384}, {128, -64, -384}, {-128, -64, 0}, {128, -64, 0}},
     {0, ONE, 0},
     {0xD000, 0xD01F, 0xFE00, 0xFE1F}                                                                                          },
    {15, {{-128, 64, 0}, {-128, -64, 0}, {128, 64, 0}, {128, -64, 0}},           {0, 0, -ONE}, {0xCF4E, 0xDF4E, 0xCF2F, 0xDF2F}},
    {15,
     {{128, 64, -384}, {128, 64, 0}, {128, -64, -384}, {128, -64, 0}},
     {-ONE, 0, 0},
     {0xD02F, 0xFE2F, 0xD01F, 0xFE1F}                                                                                          },
    {15,
     {{-128, 64, -384}, {-128, -64, -384}, {-128, 64, 0}, {-128, -64, 0}},
     {ONE, 0, 0},
     {0xD01F, 0xD02F, 0xFE1F, 0xFE2F}                                                                                          },
    {15,
     {{-128, 64, -384}, {128, 64, -384}, {-128, -64, -384}, {128, -64, -384}},
     {0, 0, ONE},
     {0xD01F, 0xD000, 0xC01F, 0xC000}                                                                                          },
    {15,
     {{128, 64, -384}, {-128, 64, -384}, {128, 64, 0}, {-128, 64, 0}},
     {0, -ONE, 0},
     {0xD000, 0xD01F, 0xFE00, 0xFE1F}                                                                                          },
};

/* D_801F2E4C */
AreaDefRow g_AreaDefRows[AREA017_DEF_ROWS_COUNT] = {
    {{7, 0, 0, 0}, g_AreaDefTarget0}
};

/* D_801F2E54 */
AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaTileRuns,
                       3,
                       1,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
