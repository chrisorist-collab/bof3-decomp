#include "area/map.h"
#include "sys/emi.h"

#define AREA194_EXITS_BYTES           12
#define AREA194_SETUP_STREAM_BYTES    208
#define AREA194_SCRIPT_0_BYTES        4
#define AREA194_SCRIPT_1_BYTES        20
#define AREA194_SCRIPT_2_BYTES        8
#define AREA194_SCRIPT_3_BYTES        92
#define AREA194_SCRIPT_4_BYTES        60
#define AREA194_SCRIPT_5_BYTES        48
#define AREA194_SCRIPT_6_BYTES        96
#define AREA194_SCRIPT_7_BYTES        36
#define AREA194_SCRIPT_8_BYTES        28
#define AREA194_SCRIPT_9_BYTES        48
#define AREA194_SCRIPT_10_BYTES       72
#define AREA194_SCRIPT_11_BYTES       24
#define AREA194_SCRIPTS_COUNT         12
#define AREA194_SCRIPT_14_0_BYTES     4
#define AREA194_SCRIPT_14_1_BYTES     4
#define AREA194_SCRIPT_14_2_BYTES     4
#define AREA194_SCRIPT_14_3_BYTES     4
#define AREA194_SCRIPT_14_4_BYTES     8
#define AREA194_SCRIPT_14_5_BYTES     4
#define AREA194_SCRIPT_14_6_BYTES     20
#define AREA194_SCRIPT_14_7_BYTES     12
#define AREA194_SCRIPT_14_8_BYTES     48
#define AREA194_SCRIPT_14_9_BYTES     36
#define AREA194_SCRIPT_14_10_BYTES    44
#define AREA194_SCRIPTS_14_COUNT      11
#define AREA194_CAMERA_SCRIPT_0_BYTES 8
#define AREA194_CAMERA_SCRIPT_1_BYTES 24
#define AREA194_CAMERA_SCRIPT_2_BYTES 12
#define AREA194_CAMERA_SCRIPTS_COUNT  3

/* D_801F2C00 */
EMIModuleId g_AreaModuleId = AREA_MODULE_ID(194);

/* D_801F2C04 */
u8 g_AreaExits[AREA194_EXITS_BYTES] = {9, 8, 23, 0, 0, 74, 128, 65, 0, 1, 7, 0};

/* D_801F2C10 */
u8 g_AreaSetupStream[AREA194_SETUP_STREAM_BYTES] = {
    244, 0,   246, 13, 241, 2,   2,   0,   1,  138, 0,   1,   1,   5,   17,  0,   26,  4,   2,   0,   8,
    255, 255, 1,   0,  2,   102, 0,   1,   1,  5,   22,  5,   23,  4,   2,   0,   8,   255, 255, 2,   23,
    0,   204, 0,   1,  1,   5,   22,  0,   26, 6,   0,   0,   0,   255, 255, 253, 241, 2,   3,   16,  1,
    242, 0,   1,   1,  5,   61,  5,   13,  6,  0,   0,   88,  255, 255, 99,  8,   1,   1,   5,   60,  0,
    11,  4,   2,   0,  192, 255, 255, 5,   1,  99,  8,   1,   1,   5,   60,  0,   11,  4,   2,   0,   193,
    255, 255, 6,   2,  253, 241, 2,   4,   0,  1,   138, 0,   1,   1,   5,   17,  0,   26,  4,   2,   0,
    8,   255, 255, 7,  0,   2,   104, 0,   1,  1,   0,   18,  0,   20,  4,   2,   0,   8,   255, 255, 8,
    23,  0,   204, 0,  1,   1,   5,   22,  0,  26,  6,   0,   0,   0,   255, 255, 253, 241, 2,   5,   16,
    1,   242, 0,   1,  1,   5,   61,  5,   13, 6,   0,   0,   88,  255, 255, 99,  8,   1,   1,   5,   60,
    0,   11,  4,   2,  0,   192, 255, 255, 11, 1,   254, 254, 254, 254, 248, 245, 255, 0,   0};

/* D_801F2CE0 */
u8 g_AreaScript0[AREA194_SCRIPT_0_BYTES] = {255, 0, 0, 0};

/* D_801F2CE4 */
u8 g_AreaScript1[AREA194_SCRIPT_1_BYTES] = {160, 0,   218, 227, 1, 14, 3, 0,   0,   253,
                                            95,  227, 2,   14,  1, 0,  0, 238, 162, 255};

/* D_801F2CF8 */
u8 g_AreaScript2[AREA194_SCRIPT_2_BYTES] = {161, 1, 14, 1, 0, 0, 255, 0};

/* D_801F2D00 */
u8 g_AreaScript3[AREA194_SCRIPT_3_BYTES] = {
    14,  93,  0,  0,   161, 1,   14,  103, 0,  0,  161, 2,   227, 3,  228, 88,  162, 178, 0,  145, 0,  40,  161,
    4,   148, 5,  40,  159, 227, 5,   95,  95, 95, 95,  14,  98,  0,  0,   253, 227, 6,   95, 95,  95, 95,  162,
    161, 6,   14, 103, 0,   0,   253, 14,  41, 0,  0,   227, 7,   95, 95,  95,  95,  14,  49, 0,   0,  83,  14,
    5,   0,   0,  83,  14,  41,  0,   0,   83, 14, 5,   0,   0,   83, 2,   236, 1,   227, 8,  95,  95, 162, 255};

/* D_801F2D5C */
u8 g_AreaScript4[AREA194_SCRIPT_4_BYTES] = {192, 0,   0,  0,   1,   197, 128, 161, 3, 235, 60,  200, 1,   130, 95,
                                            95,  227, 4,  162, 161, 5,   14,  45,  0, 0,   83,  14,  1,   0,   0,
                                            83,  14,  37, 0,   0,   83,  14,  1,   0, 0,   83,  2,   236, 1,   95,
                                            95,  95,  95, 162, 161, 7,   228, 178, 0, 28,  160, 0,   230, 0,   0};

/* D_801F2D98 */
u8 g_AreaScript5[AREA194_SCRIPT_5_BYTES] = {14, 84, 0,  0,  161, 1,  14,  85,  0,   0,   227, 10, 95,  95, 14, 84,
                                            0,  0,  95, 95, 227, 11, 162, 178, 0,   146, 0,   30, 161, 3,  14, 86,
                                            0,  0,  95, 95, 95,  95, 227, 14,  162, 161, 0,   14, 84,  0,  0,  255};

/* D_801F2DC8 */
u8 g_AreaScript6[AREA194_SCRIPT_6_BYTES] = {
    192, 0,   0,   0,  1,   197, 128, 14,  84, 0,  0,  161, 2,   235, 14, 53, 0,  0,   83, 228, 83,  44, 200, 7,
    130, 88,  227, 12, 14,  51,  0,   0,   83, 14, 7,  0,   0,   83,  14, 43, 0,  0,   83, 14,  7,   0,  0,   83,
    2,   236, 1,   88, 227, 13,  162, 161, 4,  14, 51, 0,   0,   83,  14, 7,  0,  0,   83, 14,  43,  0,  0,   83,
    14,  7,   0,   0,  83,  2,   236, 1,   14, 97, 0,  0,   253, 227, 15, 95, 95, 160, 0,  228, 255, 0,  0,   0};

/* D_801F2E28 */
u8 g_AreaScript7[AREA194_SCRIPT_7_BYTES] = {161, 1, 95, 95,  95, 95, 14, 3, 0, 0, 253, 88,  227, 16,  95,  95, 162, 14,
                                            1,   0, 0,  238, 95, 95, 14, 0, 0, 0, 88,  227, 17,  162, 255, 0,  0,   0};

/* D_801F2E4C */
u8 g_AreaScript8[AREA194_SCRIPT_8_BYTES] = {14, 0,  0, 0, 87, 14, 1,   0, 0,  87, 14, 0, 0,   0,
                                            87, 14, 2, 0, 0,  87, 161, 2, 14, 3,  0,  0, 255, 0};

/* D_801F2E68 */
u8 g_AreaScript9[AREA194_SCRIPT_9_BYTES] = {14,  96, 0,  0,  161, 4,  14,  94,  0,  0,  162, 178, 0,  145, 0,   30,
                                            161, 6,  14, 96, 0,   0,  162, 161, 8,  14, 94,  0,   0,  95,  95,  95,
                                            95,  14, 99, 0,  0,   95, 95,  227, 20, 95, 95,  95,  95, 162, 255, 0};

/* D_801F2E98 */
u8 g_AreaScript10[AREA194_SCRIPT_10_BYTES] = {
    192, 0, 0,  0,   1,   197, 128, 14,  94,  0, 0,   161, 5,  235, 14, 54,  0,   0,   83, 56,  228, 83, 14,  13,
    0,   1, 28, 56,  228, 83,  14,  81,  0,   0, 253, 227, 18, 228, 95, 95,  162, 161, 7,  147, 0,   40, 159, 14,
    79,  0, 0,  253, 227, 19,  228, 162, 161, 9, 14,  33,  0,  0,   83, 228, 83,  178, 0,  60,  160, 0,  230, 0};

/* D_801F2EE0 */
u8 g_AreaScript11[AREA194_SCRIPT_11_BYTES] = {14,  84, 0, 0,  218, 14, 103, 0,   0,  227, 21,  14,
                                              104, 0,  0, 95, 95,  95, 95,  227, 22, 162, 255, 0};

/* D_801F2EF8 */
u8* g_AreaScripts[AREA194_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2,  g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6,  g_AreaScript7,
                                            g_AreaScript8, g_AreaScript9, g_AreaScript10, g_AreaScript11};

/* D_801F2F28 */
u8 g_AreaScript14_0[AREA194_SCRIPT_14_0_BYTES] = {49, 7, 0, 0};

/* D_801F2F2C */
u8 g_AreaScript14_1[AREA194_SCRIPT_14_1_BYTES] = {1, 7, 1, 0};

/* D_801F2F30 */
u8 g_AreaScript14_2[AREA194_SCRIPT_14_2_BYTES] = {49, 7, 0, 1};

/* D_801F2F34 */
u8 g_AreaScript14_3[AREA194_SCRIPT_14_3_BYTES] = {1, 7, 2, 0};

/* D_801F2F38 */
u8 g_AreaScript14_4[AREA194_SCRIPT_14_4_BYTES] = {51, 0, 1, 2, 3, 4, 5, 2};

/* D_801F2F40 */
u8 g_AreaScript14_5[AREA194_SCRIPT_14_5_BYTES] = {235, 255, 0, 0};

/* D_801F2F44 */
u8 g_AreaScript14_6[AREA194_SCRIPT_14_6_BYTES] = {13,  58, 0,  15, 0, 14, 91, 0,  0,   218,
                                                  227, 9,  14, 79, 0, 0,  95, 95, 162, 255};

/* D_801F2F58 */
u8 g_AreaScript14_7[AREA194_SCRIPT_14_7_BYTES] = {13, 58, 0, 15, 0, 14, 91, 0, 0, 40, 255, 0};

/* D_801F2F64 */
u8 g_AreaScript14_8[AREA194_SCRIPT_14_8_BYTES] = {
    13, 18, 0,   25,  0, 40,  14, 53, 0,   0, 161, 3,   228, 32,  82, 24, 88,  162, 161, 5,  28,  14,  38, 0,
    0,  95, 162, 161, 7, 228, 26, 35, 161, 8, 95,  200, 5,   130, 95, 95, 227, 33,  95,  95, 162, 239, 0,  0};

/* D_801F2F94 */
u8 g_AreaScript14_9[AREA194_SCRIPT_14_9_BYTES] = {13, 0,   0,   0,  0,   56, 130, 161, 2,   13,  19, 128,
                                                  20, 0,   131, 58, 227, 31, 162, 161, 4,   200, 1,  2,
                                                  26, 130, 162, 13, 0,   0,  0,   0,   255, 0,   0,  0};

/* D_801F2FB8 */
u8 g_AreaScript14_10[AREA194_SCRIPT_14_10_BYTES] = {
    13, 20, 0,   23,  0, 14, 128, 0, 0, 161, 1, 227, 29,  14, 131, 0,   0,  253, 227, 30,  95,  95,
    95, 95, 162, 161, 3, 14, 129, 0, 0, 161, 6, 14,  128, 0,  0,   162, 82, 227, 32,  162, 255, 0};

/* D_801F2FE4 */
u8* g_AreaScripts14[AREA194_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3,
                                                 g_AreaScript14_4, g_AreaScript14_5, g_AreaScript14_6, g_AreaScript14_7,
                                                 g_AreaScript14_8, g_AreaScript14_9, g_AreaScript14_10};

/* D_801F3010 */
u8 g_AreaCameraScript0[AREA194_CAMERA_SCRIPT_0_BYTES] = {232, 2, 161, 1, 29, 29, 162, 239};

/* D_801F3018 */
u8 g_AreaCameraScript1[AREA194_CAMERA_SCRIPT_1_BYTES] = {13, 19, 0, 19,  0,   244, 1, 128, 0,   232, 5, 250,
                                                         5,  12, 1, 128, 162, 161, 3, 46,  162, 239, 0, 0};

/* D_801F3030 */
u8 g_AreaCameraScript2[AREA194_CAMERA_SCRIPT_2_BYTES] = {160, 0, 244, 13, 128, 0, 244, 1, 128, 96, 162, 239};

/* D_801F303C */
u8* g_AreaCameraScripts[AREA194_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

/* D_801F3048 */
AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[5],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       0,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
