#include "area/map.h"
#include "sys/emi.h"

#define AREA066_EXITS_BYTES        72
#define AREA066_SETUP_STREAM_BYTES 124
#define AREA066_SCRIPT_0_BYTES     4
#define AREA066_SCRIPT_1_BYTES     104
#define AREA066_SCRIPT_2_BYTES     24
#define AREA066_SCRIPT_3_BYTES     8
#define AREA066_SCRIPT_4_BYTES     4
#define AREA066_SCRIPTS_COUNT      5
#define AREA066_SCRIPT_14_0_BYTES  8
#define AREA066_SCRIPT_14_1_BYTES  120
#define AREA066_SCRIPT_14_2_BYTES  8
#define AREA066_SCRIPT_14_3_BYTES  8
#define AREA066_SCRIPTS_14_COUNT   4

/* D_801F2C00 */
EMIModuleId g_AreaModuleId = AREA_MODULE_ID(66);

/* D_801F2C04 */
u8 g_AreaExits[AREA066_EXITS_BYTES] = {18,  21, 66, 0,  0, 76, 128, 6,  1,  2,  7, 0,  77, 6,  66, 0,  0, 19,
                                       128, 21, 1,  2,  3, 0,  1,   1,  33, 0,  0, 28, 0,  20, 0,  41, 4, 0,
                                       1,   2,  33, 0,  0, 28, 0,   20, 1,  39, 4, 0,  1,  41, 33, 0,  0, 28,
                                       0,   20, 0,  41, 4, 0,  41,  2,  33, 0,  0, 28, 0,  20, 1,  39, 4, 0};

/* D_801F2C4C */
u8 g_AreaSetupStream[AREA066_SETUP_STREAM_BYTES] = {
    244, 0,  246, 10,  240, 8,  0,  240, 2,  4, 241, 2,   5,   7,   1,  233, 0,   3,   3,   0,   34,  5,   18, 4,  2,
    0,   64, 255, 255, 1,   5,  2,  48,  0,  3, 3,   0,   21,  0,   17, 4,   2,   0,   0,   255, 255, 2,   3,  1,  119,
    0,   3,  3,   0,   24,  0,  11, 4,   2,  0, 0,   255, 255, 3,   0,  2,   47,  0,   3,   3,   5,   25,  5,  10, 4,
    2,   0,  8,   255, 255, 4,  0,  2,   47, 0, 3,   3,   5,   23,  5,  20,  4,   2,   0,   8,   255, 255, 4,  1,  0,
    237, 0,  3,   3,   0,   21, 0,  20,  4,  2, 0,   8,   255, 255, 4,  254, 254, 254, 248, 245, 255, 0,   0,  0};

/* D_801F2CC8 */
u8 g_AreaScript0[AREA066_SCRIPT_0_BYTES] = {255, 0, 0, 0};

/* D_801F2CCC */
u8 g_AreaScript1[AREA066_SCRIPT_1_BYTES] = {
    161, 2,   227, 1,   242, 7,  17,  162, 227, 2,  162, 161, 5,  14, 16, 1,  0,   253, 88,  227, 4,
    228, 162, 161, 8,   14,  14, 1,   0,   84,  14, 3,   1,   0,  84, 14, 15, 1,   0,   84,  14,  3,
    1,   0,   84,  228, 61,  64, 73,  14,  14,  1,  0,   84,  14, 3,  1,  0,  84,  14,  15,  1,   0,
    84,  14,  3,   1,   0,   84, 162, 228, 64,  59, 64,  78,  16, 28, 16, 72, 162, 161, 11,  14,  14,
    1,   0,   84,  14,  3,   1,  0,   84,  14,  15, 1,   0,   84, 14, 3,  1,  0,   84,  162, 255};

/* D_801F2D34 */
u8 g_AreaScript2[AREA066_SCRIPT_2_BYTES] = {161, 2,   200, 3,   2,  161, 7, 14,  7,   0,   0, 227,
                                            6,   228, 162, 161, 10, 200, 5, 130, 162, 255, 0, 0};

/* D_801F2D4C */
u8 g_AreaScript3[AREA066_SCRIPT_3_BYTES] = {161, 3, 200, 5, 130, 255, 0, 0};

/* D_801F2D54 */
u8 g_AreaScript4[AREA066_SCRIPT_4_BYTES] = {201, 1, 255, 0};

/* D_801F2D58 */
u8* g_AreaScripts[AREA066_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4};

/* D_801F2D6C */
u8 g_AreaScript14_0[AREA066_SCRIPT_14_0_BYTES] = {3, 2, 7, 128, 0, 1, 2, 0};

/* D_801F2D74 */
u8 g_AreaScript14_1[AREA066_SCRIPT_14_1_BYTES] = {
    160, 0, 13,  24,  0,   18, 128, 56,  178, 1,  95,  178, 0,   95, 95,  178, 2,   95,  95, 162, 84,  218, 14,  64,
    0,   0, 253, 162, 145, 0,  48,  159, 200, 3,  2,   161, 4,   14, 47,  0,   0,   84,  14, 3,   0,   0,   84,  14,
    39,  0, 0,   84,  14,  3,  0,   0,   84,  2,  236, 1,   227, 3,  162, 161, 6,   14,  47, 0,   0,   84,  14,  3,
    0,   0, 84,  14,  39,  0,  0,   84,  14,  3,  0,   0,   84,  2,  236, 1,   236, 227, 5,  14,  47,  0,   0,   84,
    14,  3, 0,   0,   84,  14, 39,  0,   0,   84, 14,  3,   0,   0,  84,  14,  106, 0,   0,  253, 217, 162, 255, 0};

/* D_801F2DEC */
u8 g_AreaScript14_2[AREA066_SCRIPT_14_2_BYTES] = {13, 0, 0, 0, 0, 255, 0, 0};

/* D_801F2DF4 */
u8 g_AreaScript14_3[AREA066_SCRIPT_14_3_BYTES] = {13, 0, 0, 0, 0, 255, 0, 0};

/* D_801F2DFC */
u8* g_AreaScripts14[AREA066_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3};

/* D_801F2E0C */
AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       5,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
