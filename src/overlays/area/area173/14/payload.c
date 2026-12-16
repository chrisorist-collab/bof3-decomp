#include "area173_14.h"

#define AREA173_EXITS_BYTES                  48
#define AREA173_SETUP_STREAM_BYTES           248
#define AREA173_SCRIPT_0_BYTES               4
#define AREA173_SCRIPT_1_BYTES               20
#define AREA173_SCRIPT_2_BYTES               20
#define AREA173_SCRIPT_3_BYTES               16
#define AREA173_SCRIPT_4_BYTES               16
#define AREA173_SCRIPT_5_BYTES               8
#define AREA173_SCRIPT_6_BYTES               12
#define AREA173_SCRIPT_7_BYTES               4
#define AREA173_SCRIPT_8_BYTES               16
#define AREA173_SCRIPT_9_BYTES               8
#define AREA173_SCRIPTS_COUNT                10
#define AREA173_SCRIPT_14_0_BYTES            4
#define AREA173_SCRIPT_14_1_BYTES            4
#define AREA173_SCRIPT_14_2_BYTES            4
#define AREA173_SCRIPT_14_3_BYTES            4
#define AREA173_SCRIPT_14_4_BYTES            8
#define AREA173_SCRIPT_14_5_BYTES            8
#define AREA173_SCRIPT_14_6_BYTES            8
#define AREA173_SCRIPT_14_7_BYTES            8
#define AREA173_SCRIPT_14_8_BYTES            8
#define AREA173_SCRIPT_14_9_BYTES            8
#define AREA173_SCRIPT_14_10_BYTES           8
#define AREA173_SCRIPT_14_11_BYTES           16
#define AREA173_SCRIPT_14_12_BYTES           12
#define AREA173_SCRIPT_14_13_BYTES           12
#define AREA173_SCRIPT_14_14_BYTES           24
#define AREA173_SCRIPT_14_15_BYTES           20
#define AREA173_SCRIPT_14_16_BYTES           20
#define AREA173_SCRIPT_14_17_BYTES           24
#define AREA173_SCRIPT_14_18_BYTES           20
#define AREA173_SCRIPT_14_19_BYTES           20
#define AREA173_SCRIPT_14_20_BYTES           52
#define AREA173_SCRIPT_14_21_BYTES           36
#define AREA173_SCRIPT_14_22_BYTES           36
#define AREA173_SCRIPT_14_23_BYTES           12
#define AREA173_SCRIPT_14_24_BYTES           4
#define AREA173_SCRIPT_14_25_BYTES           40
#define AREA173_SCRIPT_14_26_BYTES           32
#define AREA173_SCRIPT_14_27_BYTES           24
#define AREA173_SCRIPT_14_28_BYTES           16
#define AREA173_SCRIPT_14_29_BYTES           12
#define AREA173_SCRIPT_14_30_BYTES           12
#define AREA173_SCRIPT_14_31_BYTES           28
#define AREA173_SCRIPT_14_32_BYTES           24
#define AREA173_SCRIPT_14_33_BYTES           16
#define AREA173_SCRIPTS_14_COUNT             34
#define AREA173_CAMERA_SCRIPT_0_BYTES        32
#define AREA173_CAMERA_SCRIPT_1_BYTES        20
#define AREA173_CAMERA_SCRIPT_2_BYTES        24
#define AREA173_CAMERA_SCRIPTS_COUNT         3
#define AREA173_MYRIA_STATION_DEF_ROWS_COUNT 1
#define AREA173_ROUTE_POINTS_BYTES           24
#define AREA173_AREA_SCRIPTS_COUNT           7

/* D_801F4ED4 */
PORT(const)
Callback g_AreaMyriaStationTileStepHandlers[AREA173_MYRIA_STATION_TILE_STEP_HANDLERS_COUNT] = {
    Area_MyriaStationTilesStart, Area_MyriaStationTilesWait,     Area_MyriaStationTilesStep,
    Area_MyriaStationTilesSet,   Area_MyriaStationTilesCycleOff, Area_MyriaStationTilesCycleOn};

/* D_801F4EEC */
u8 g_AreaMyriaStationTileCycleY[AREA173_MYRIA_STATION_TILE_CYCLE_Y_BYTES] = {0, 144, 96, 144, 192, 144, 96, 144};

/* D_801F4EF4 */
PORT(const)
Callback g_AreaMyriaStationDoorStepHandlers[AREA173_MYRIA_STATION_DOOR_STEP_HANDLERS_COUNT] = {
    Area_MyriaStationDoorStart,  Area_MyriaStationDoorWait,      Area_MyriaStationDoorSlideOut,
    Area_MyriaStationDoorHold,   Area_MyriaStationDoorSlideWide, Area_MyriaStationDoorLift,
    Area_MyriaStationDoorReopen, Area_MyriaStationDoorClose};

/* D_801F4F14 */
AreaPart g_AreaMyriaStationDoorParts[AREA173_MYRIA_STATION_DOOR_PARTS_COUNT] = {
    {44, 113, {{0, 0, 5}, {1, 0, 6}, {0, 2, 5}, {1, 2, 6}}, {0, 0}, 0x1580012Au},
    {44, 113, {{1, 0, 6}, {2, 0, 6}, {1, 2, 6}, {2, 2, 6}}, {0, 0}, 0x1580011Cu},
    {45, 113, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800110u},
    {45, 113, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000C9u},
    {46, 113, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800112u},
    {46, 113, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000CAu},
    {47, 113, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800113u},
    {47, 113, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000C9u},
    {48, 113, {{2, 2, 2}, {2, 0, 2}, {2, 2, 0}, {2, 0, 0}}, {0, 0}, 0x15800122u},
    {48, 113, {{1, 2, 3}, {1, 0, 3}, {2, 2, 2}, {2, 0, 2}}, {0, 0}, 0x15800121u},
    {48, 113, {{1, 2, 4}, {1, 0, 4}, {1, 2, 3}, {1, 0, 3}}, {0, 0}, 0x1580011Fu},
    {48, 113, {{2, 2, 5}, {2, 0, 5}, {1, 2, 4}, {1, 0, 4}}, {0, 0}, 0x15800128u},
    {48, 113, {{2, 2, 6}, {2, 0, 6}, {2, 2, 5}, {2, 0, 5}}, {0, 0}, 0x1580011Eu},
    {48, 113, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800114u},
    {48, 113, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000CCu},
    {48, 113, {{1, 2, 6}, {2, 2, 6}, {1, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800129u},
    {48, 112, {{1, 4, 4}, {1, 2, 4}, {2, 4, 5}, {2, 2, 5}}, {0, 0}, 0x15800120u},
    {49, 113, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800115u},
    {49, 113, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000CBu},
    {50, 113, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800116u},
    {50, 113, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000C9u},
    {51, 113, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800112u},
    {51, 113, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000CAu},
    {52, 113, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800111u},
    {52, 113, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000C9u},
    {53, 113, {{0, 0, 6}, {1, 0, 6}, {0, 2, 6}, {1, 2, 6}}, {0, 0}, 0x1580011Du},
    {53, 113, {{1, 0, 6}, {2, 0, 5}, {1, 2, 6}, {2, 2, 5}}, {0, 0}, 0x1580012Bu},
    {53, 113, {{2, 2, 5}, {2, 0, 5}, {2, 2, 0}, {2, 0, 0}}, {0, 0}, 0x1580011Bu},
    {44, 112, {{0, 0, 5}, {1, 0, 6}, {0, 2, 5}, {1, 2, 6}}, {0, 0}, 0x1580012Au},
    {44, 112, {{1, 0, 6}, {2, 0, 6}, {1, 2, 6}, {2, 2, 6}}, {0, 0}, 0x1580011Cu},
    {45, 112, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800110u},
    {45, 112, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000C9u},
    {46, 112, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800117u},
    {46, 112, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000CAu},
    {47, 112, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800118u},
    {47, 112, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000C9u},
    {48, 112, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800119u},
    {48, 112, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000CAu},
    {49, 112, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x1580011Au},
    {49, 112, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000CAu},
    {50, 112, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800117u},
    {50, 112, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000C9u},
    {51, 112, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800118u},
    {51, 112, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000CAu},
    {52, 112, {{0, 2, 6}, {2, 2, 6}, {0, 2, 0}, {2, 2, 0}}, {0, 0}, 0x15800111u},
    {52, 112, {{0, 0, 6}, {2, 0, 6}, {0, 2, 6}, {2, 2, 6}}, {0, 0}, 0x158000C9u},
    {53, 112, {{0, 0, 6}, {1, 0, 6}, {0, 2, 6}, {1, 2, 6}}, {0, 0}, 0x1580011Du},
    {53, 112, {{1, 0, 6}, {2, 0, 5}, {1, 2, 6}, {2, 2, 5}}, {0, 0}, 0x1580012Bu},
    {53, 112, {{2, 2, 5}, {2, 0, 5}, {2, 2, 0}, {2, 0, 0}}, {0, 0}, 0x1580011Bu},
};

/* D_801F52E8 */
RangeU8 g_AreaMyriaStationDoorPartRanges[AREA173_MYRIA_STATION_DOOR_PART_RANGES_COUNT] = {
    {0,  15},
    {15, 28},
    {28, 49},
    {0,  0 }
};

/* D_801F52F0 */
PORT(const)
Callback g_AreaMyriaStationPanelStepHandlers[AREA173_MYRIA_STATION_PANEL_STEP_HANDLERS_COUNT] = {
    Area_MyriaStationPanelPlace, Area_MyriaStationPanelWaitNear, Area_MyriaStationPanelOpen,
    Area_MyriaStationPanelWaitAway, Area_MyriaStationPanelClose};

/* D_801F5304 */
Cell2 g_AreaMyriaStationPanelCells[AREA173_MYRIA_STATION_PANEL_CELLS_COUNT] = {
    {48, 96},
    {17, 70}
};

/* D_801F5308 */
u8 g_AreaMyriaStationPanelFlags[AREA173_MYRIA_STATION_PANEL_FLAGS_BYTES] = {134, 135, 0, 0};

/* D_801F530C */
u8 g_AreaMyriaStationPanelShifts[AREA173_MYRIA_STATION_PANEL_SHIFTS_BYTES] = {1, 255, 0, 0};

/* D_801F5310 */
Vec3S16 g_AreaMyriaStationPanelOffsets[AREA173_MYRIA_STATION_PANEL_OFFSETS_ROWS]
                                      [AREA173_MYRIA_STATION_PANEL_OFFSETS_COLS] = {
                                          {{0, 80, 16},   {192, 80, 16}, {0, 80, 384},   {192, 80, 384}},
                                          {{192, 80, 16}, {192, 48, 16}, {192, 80, 384}, {192, 48, 384}},
                                          {{0, 48, 16},   {192, 48, 16}, {0, 80, 16},    {192, 80, 16} },
};

/* D_801F5358 */
u32 g_AreaMyriaStationPanelTiles[AREA173_MYRIA_STATION_PANEL_TILES_ROWS][AREA173_MYRIA_STATION_PANEL_TILES_COLS]
                                [AREA173_MYRIA_STATION_PANEL_TILES_DIM2] = {
                                    {
                                     {0x15800123u, 0x15800125u, 0x15800126u},
                                     {0x15800124u, 0x00000000u, 0x15800127u},
                                     },
                                    {
                                     {0x2880011Bu, 0x2880011Cu, 0x28800118u},
                                     {0x2880011Au, 0x00000000u, 0x28800119u},
                                     },
};

/* D_801F5388 */
PORT(const)
Callback g_AreaMyriaStationGateStepHandlers[AREA173_MYRIA_STATION_GATE_STEP_HANDLERS_COUNT] = {
    Area_MyriaStationGateStart, Area_MyriaStationGateWaitNear, Area_SlideScreenX, Area_MyriaStationGateWaitAway,
    Area_SlideScreenDown16};

/* D_801F539C */
u8 g_AreaMyriaStationGateShifts[AREA173_MYRIA_STATION_GATE_SHIFTS_BYTES] = {1, 255, 0, 0};

u8 g_AreaExits[AREA173_EXITS_BYTES] = {57,  33, 168, 0,  0,  17, 128, 37, 1,   2,   3,   0, 3,   43, 157, 0,
                                       128, 47, 0,   65, 0,  2,  1,   0,  22,  121, 166, 0, 128, 69, 0,   8,
                                       0,   2,  1,   0,  17, 97, 174, 0,  128, 51,  0,   2, 0,   2,  5,   0};

u8 g_AreaSetupStream[AREA173_SETUP_STREAM_BYTES] = {
    240, 0,   15,  240, 8,   1,   241, 2,   1,   1,   2,   244, 0,   1,   1,   5,   17,  5,   90,  4,   2,   0,   89,
    0,   11,  8,   253, 1,   2,   244, 0,   1,   1,   5,   17,  5,   90,  4,   2,   0,   88,  0,   11,  7,   254, 254,
    240, 8,   2,   241, 2,   0,   3,   0,   204, 0,   1,   1,   0,   22,  0,   122, 4,   2,   0,   129, 255, 255, 5,
    254, 241, 12,  129, 1,   0,   204, 0,   1,   1,   5,   48,  0,   116, 4,   2,   0,   128, 255, 255, 6,   254, 240,
    2,   21,  241, 2,   22,  16,  3,   18,  0,   1,   1,   5,   23,  5,   123, 6,   0,   0,   24,  255, 255, 0,   3,
    21,  0,   1,   1,   5,   47,  0,   116, 4,   2,   0,   8,   255, 255, 9,   254, 254, 254, 254, 240, 8,   0,   224,
    24,  0,   3,   0,   43,  94,  254, 240, 8,   1,   241, 12,  88,  181, 0,   18,  0,   67,  4,   2,   0,   0,   0,
    1,   0,   255, 255, 253, 181, 0,   18,  0,   67,  4,   2,   0,   0,   0,   4,   0,   255, 255, 254, 224, 24,  0,
    0,   0,   0,   90,  224, 24,  0,   1,   0,   0,   92,  254, 240, 8,   2,   241, 12,  88,  181, 0,   49,  0,   93,
    4,   2,   0,   0,   0,   2,   0,   255, 255, 253, 181, 0,   49,  0,   93,  4,   2,   0,   0,   0,   3,   0,   255,
    255, 254, 224, 24,  0,   0,   0,   0,   91,  224, 24,  0,   0,   0,   0,   92,  254, 255};

u8 g_AreaScript0[AREA173_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA173_SCRIPT_1_BYTES] = {244, 253, 0,   0,  173, 16, 178, 2,  244, 255,
                                            0,   16,  172, 24, 244, 1,  0,   16, 255, 0};

u8 g_AreaScript2[AREA173_SCRIPT_2_BYTES] = {244, 253, 0,   0,  173, 16,  178, 2,  244, 251,
                                            0,   16,  172, 24, 244, 249, 0,   16, 255, 0};

u8 g_AreaScript3[AREA173_SCRIPT_3_BYTES] = {244, 249, 0, 0, 244, 253, 0, 32, 178, 3, 172, 32, 134, 2, 255, 0};

u8 g_AreaScript4[AREA173_SCRIPT_4_BYTES] = {244, 1, 0, 0, 244, 253, 0, 32, 178, 3, 172, 32, 134, 1, 0, 0};

u8 g_AreaScript5[AREA173_SCRIPT_5_BYTES] = {161, 1, 135, 242, 3, 20, 162, 230};

u8 g_AreaScript6[AREA173_SCRIPT_6_BYTES] = {161, 13, 200, 5, 130, 222, 2, 217, 58, 162, 136, 230};

u8 g_AreaScript7[AREA173_SCRIPT_7_BYTES] = {3, 5, 255, 0};

u8 g_AreaScript8[AREA173_SCRIPT_8_BYTES] = {160, 0, 161, 2, 3, 6, 235, 95, 95, 227, 10, 162, 226, 0, 11, 255};

u8 g_AreaScript9[AREA173_SCRIPT_9_BYTES] = {161, 1, 156, 5, 20, 255, 0, 0};

u8* g_AreaScripts[AREA173_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4,
                                            g_AreaScript5, g_AreaScript6, g_AreaScript7, g_AreaScript8, g_AreaScript9};

u8 g_AreaScript14_0[AREA173_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA173_SCRIPT_14_1_BYTES] = {227, 3, 4, 5};

u8 g_AreaScript14_2[AREA173_SCRIPT_14_2_BYTES] = {227, 6, 7, 8};

u8 g_AreaScript14_3[AREA173_SCRIPT_14_3_BYTES] = {195, 9, 10, 11};

u8 g_AreaScript14_4[AREA173_SCRIPT_14_4_BYTES] = {243, 12, 13, 13, 0, 0, 0, 0};

u8 g_AreaScript14_5[AREA173_SCRIPT_14_5_BYTES] = {3, 7, 5, 128, 14, 15, 16, 0};

u8 g_AreaScript14_6[AREA173_SCRIPT_14_6_BYTES] = {3, 7, 8, 128, 14, 15, 16, 0};

u8 g_AreaScript14_7[AREA173_SCRIPT_14_7_BYTES] = {3, 7, 4, 128, 14, 15, 16, 0};

u8 g_AreaScript14_8[AREA173_SCRIPT_14_8_BYTES] = {3, 7, 2, 128, 14, 15, 16, 0};

u8 g_AreaScript14_9[AREA173_SCRIPT_14_9_BYTES] = {243, 17, 18, 19, 1, 0, 0, 0};

u8 g_AreaScript14_10[AREA173_SCRIPT_14_10_BYTES] = {51, 7, 8, 4, 20, 21, 22, 2};

u8 g_AreaScript14_11[AREA173_SCRIPT_14_11_BYTES] = {24, 248, 7, 0, 0, 32, 56, 172, 8, 222, 0, 95, 95, 172, 16, 255};

u8 g_AreaScript14_12[AREA173_SCRIPT_14_12_BYTES] = {130, 248, 7, 0, 1, 1, 56, 173, 8, 131, 255, 0};

u8 g_AreaScript14_13[AREA173_SCRIPT_14_13_BYTES] = {130, 248, 7, 0, 2, 1, 56, 173, 8, 131, 255, 0};

u8 g_AreaScript14_14[AREA173_SCRIPT_14_14_BYTES] = {248, 7,  0, 0,  1, 56,  173, 36,  248, 4,   247, 18,
                                                    0,   71, 0, 32, 5, 172, 0,   133, 219, 240, 216, 0};

u8 g_AreaScript14_15[AREA173_SCRIPT_14_15_BYTES] = {248, 7,  0, 1,  1, 56, 173, 36,  248, 4,
                                                    247, 18, 0, 71, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_16[AREA173_SCRIPT_14_16_BYTES] = {248, 7,  0, 2,  1, 56, 173, 36,  248, 4,
                                                    247, 18, 0, 71, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_17[AREA173_SCRIPT_14_17_BYTES] = {248, 7,  0, 0,  1, 56,  173, 36,  248, 4,   247, 49,
                                                    0,   97, 0, 32, 5, 172, 0,   133, 219, 240, 216, 0};

u8 g_AreaScript14_18[AREA173_SCRIPT_14_18_BYTES] = {248, 7,  0, 1,  1, 56, 173, 36,  248, 4,
                                                    247, 49, 0, 97, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_19[AREA173_SCRIPT_14_19_BYTES] = {248, 7,  0, 2,  1, 56, 173, 36,  248, 4,
                                                    247, 49, 0, 97, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_20[AREA173_SCRIPT_14_20_BYTES] = {160, 0,   3,   3,   14,  61,  0,  1,  244, 1,   0,   64,  245,
                                                    228, 162, 140, 145, 159, 200, 3,  2,  161, 2,   140, 148, 159,
                                                    200, 5,   130, 162, 60,  60,  3,  4,  57,  161, 5,   200, 3,
                                                    2,   222, 1,   217, 88,  162, 98, 82, 228, 82,  160, 0,   239};

u8 g_AreaScript14_21[AREA173_SCRIPT_14_21_BYTES] = {235, 3,  3,   14,  61,  0,   1,   161, 3,  235, 244, 1,
                                                    0,   64, 245, 228, 200, 5,   130, 162, 60, 3,   4,   57,
                                                    161, 5,  200, 3,   2,   161, 6,   98,  82, 228, 82,  239};

u8 g_AreaScript14_22[AREA173_SCRIPT_14_22_BYTES] = {235, 3,  3,   14,  61,  0,  1,   161, 4,  235, 244, 1,
                                                    0,   64, 245, 228, 200, 5,  130, 3,   4,  57,  162, 80,
                                                    200, 3,  2,   161, 6,   98, 82,  228, 82, 239, 0,   0};

u8 g_AreaScript14_23[AREA173_SCRIPT_14_23_BYTES] = {140, 145, 159, 200, 1, 2, 160, 10, 255, 0, 0, 0};

u8 g_AreaScript14_24[AREA173_SCRIPT_14_24_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript14_25[AREA173_SCRIPT_14_25_BYTES] = {13,  46,  128, 125, 128, 24, 242, 1,   14,  161, 14,  145, 0, 40,
                                                    159, 161, 16,  14,  70,  0,  0,   253, 162, 161, 18,  227, 9, 95,
                                                    95,  162, 161, 21,  228, 82, 162, 161, 0,   133, 240, 216};

u8 g_AreaScript14_26[AREA173_SCRIPT_14_26_BYTES] = {13, 48,  128, 123, 128, 24,  242, 1,   12,  14, 52,
                                                    0,  0,   162, 161, 15,  228, 82,  162, 161, 17, 97,
                                                    82, 161, 20,  140, 148, 159, 161, 0,   239, 0};

u8 g_AreaScript14_27[AREA173_SCRIPT_14_27_BYTES] = {13, 47,  128, 126, 128, 24,  242, 1,   12,  161, 17,  97,
                                                    82, 162, 161, 20,  140, 148, 159, 162, 161, 0,   239, 0};

u8 g_AreaScript14_28[AREA173_SCRIPT_14_28_BYTES] = {162, 140, 145, 161, 2, 13, 17, 128, 73, 128, 56, 161, 0, 216, 0, 0};

u8 g_AreaScript14_29[AREA173_SCRIPT_14_29_BYTES] = {161, 2, 13, 16, 128, 71, 128, 56, 161, 0, 239, 0};

u8 g_AreaScript14_30[AREA173_SCRIPT_14_30_BYTES] = {161, 2, 13, 18, 128, 71, 128, 56, 161, 0, 239, 0};

u8 g_AreaScript14_31[AREA173_SCRIPT_14_31_BYTES] = {172, 24, 248, 7,  0, 3,  1, 56,  232, 2,   173, 36, 248, 4,
                                                    247, 49, 0,   97, 0, 32, 5, 172, 0,   219, 242, 5,  20,  255};

u8 g_AreaScript14_32[AREA173_SCRIPT_14_32_BYTES] = {248, 7,  0, 0,  1, 56, 232, 2,   173, 36, 248, 4,
                                                    247, 49, 0, 96, 0, 32, 5,   219, 242, 5,  20,  255};

u8 g_AreaScript14_33[AREA173_SCRIPT_14_33_BYTES] = {13, 47, 0, 127, 0, 72, 161, 2, 242, 7, 44, 200, 3, 130, 255, 0};

u8* g_AreaScripts14[AREA173_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33};

u8 g_AreaCameraScript0[AREA173_CAMERA_SCRIPT_0_BYTES] = {232, 2,   161, 10, 13, 45,  0,   116, 0,  131, 162,
                                                         232, 1,   243, 3,  7,  0,   128, 95,  95, 162, 161,
                                                         22,  244, 253, 0,  64, 160, 0,   239, 0,  0};

u8 g_AreaCameraScript1[AREA173_CAMERA_SCRIPT_1_BYTES] = {232, 3,  242, 5,  39,  162, 232, 4, 161, 3,
                                                         13,  17, 128, 73, 128, 131, 160, 0, 239, 0};

u8 g_AreaCameraScript2[AREA173_CAMERA_SCRIPT_2_BYTES] = {232, 3,   173, 0, 242, 5,  36, 162, 232, 2, 242, 6,
                                                         18,  162, 242, 7, 22,  95, 95, 162, 239, 0, 0,   0};

u8* g_AreaCameraScripts[AREA173_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

/* D_801F5894 */
AreaDefRow g_AreaMyriaStationDefRows[AREA173_MYRIA_STATION_DEF_ROWS_COUNT] = {
    {{70, 0, 1, 0}, (PanelPiece*)AREA_PANEL_BASE},
};

u8 g_AreaRoutePoints[AREA173_ROUTE_POINTS_BYTES] = {0,  0, 192, 255, 224, 255, 176, 255, 96, 0, 224, 255,
                                                    80, 0, 96,  0,   224, 255, 0,   0,   96, 0, 224, 255};

PORT(const)
Callback g_AreaAreaScripts[AREA173_AREA_SCRIPTS_COUNT] = {Area_SetSceneMode1,
                                                          UI_MessageShowParty,
                                                          Area_MyriaStationShowPartyMessage,
                                                          Area_MyriaStationPlaceSampleActor,
                                                          Area_SkipIfGarr,
                                                          Area_MyriaStationSpawnEffect9DSlot0,
                                                          Area_MyriaStationSpawnEffect9DSlot1};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaMyriaStationDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[11],
                       g_AreaCameraScripts,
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
                       g_AreaAreaScripts,
                       Area_MyriaStationInit};

/* D_801F5914 */
PartyMemberMessages g_PartyMemberMessages[AREA173_PARTY_MEMBER_MESSAGES_COUNT] = {
    {{5, 8, 4, 2}, {1, 2, 3, 4}},
    {{5, 8, 4, 2}, {5, 6, 7, 8}},
};
