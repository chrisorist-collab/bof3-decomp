#include "area/map.h"
#include "area163_13.h"

#define AREA163_SAMPLE_6_DOOR_STEP_HANDLERS_COUNT 5
#define AREA163_SAMPLE_6_DOOR_CELLS_BYTES         8
#define AREA163_EXITS_BYTES                       48
#define AREA163_SETUP_STREAM_BYTES                48
#define AREA163_SCRIPT_0_BYTES                    4
#define AREA163_SCRIPT_1_BYTES                    4
#define AREA163_SCRIPTS_COUNT                     2
#define AREA163_SCRIPT_14_0_BYTES                 4
#define AREA163_SCRIPT_14_1_BYTES                 20
#define AREA163_SCRIPT_14_2_BYTES                 16
#define AREA163_SCRIPTS_14_COUNT                  3

/* D_801F3418 */
PORT(const)
Callback g_AreaSample6DoorStepHandlers[AREA163_SAMPLE_6_DOOR_STEP_HANDLERS_COUNT] = {
    Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX, Area_ActorAdvanceWhenPartyAway,
    Area_SlideScreenDown};

/* D_801F342C */
u8 g_AreaSample6DoorCells[AREA163_SAMPLE_6_DOOR_CELLS_BYTES] = {12, 14, 0, 0, 1, 255, 8, 0};

u8 g_AreaExits[AREA163_EXITS_BYTES] = {4,   25, 157, 0,  128, 16, 0,   41, 0,  2,  5,   0,  12,  14, 157, 0,
                                       128, 22, 0,   32, 0,   2,  1,   0,  34, 13, 157, 0,  128, 27, 0,   25,
                                       0,   2,  5,   0,  41,  4,  157, 0,  0,  33, 128, 18, 1,   2,  3,   0};

u8 g_AreaSetupStream[AREA163_SETUP_STREAM_BYTES] = {240, 8, 0,  241, 2,   42, 112, 0,   48,  1,  1, 5, 7, 0,   17, 4,
                                                    2,   0, 88, 255, 255, 1,  0,   254, 224, 24, 0, 0, 0, 0,   50, 254,
                                                    144, 0, 75, 0,   0,   31, 0,   4,   141, 15, 0, 0, 0, 255, 0,  0};

u8 g_AreaScript0[AREA163_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA163_SCRIPT_1_BYTES] = {161, 0, 230, 0};

u8* g_AreaScripts[AREA163_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaScript14_0[AREA163_SCRIPT_14_0_BYTES] = {195, 0, 1, 1};

u8 g_AreaScript14_1[AREA163_SCRIPT_14_1_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159,
                                                  88,  162, 161, 10,  95,  160, 0, 239, 0,   0};

u8 g_AreaScript14_2[AREA163_SCRIPT_14_2_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140,
                                                  145, 159, 161, 10,  239, 0,   0, 0};

u8* g_AreaScripts14[AREA163_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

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
                       3,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
