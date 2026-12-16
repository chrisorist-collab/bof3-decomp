#include "area/map.h"
#include "area160_13.h"

#define AREA160_SAMPLE_3_DOOR_STEP_HANDLERS_COUNT 5
#define AREA160_SAMPLE_3_DOOR_CELLS_BYTES         8
#define AREA160_EXITS_BYTES                       48
#define AREA160_SETUP_STREAM_BYTES                52
#define AREA160_SCRIPT_0_BYTES                    4
#define AREA160_SCRIPT_1_BYTES                    4
#define AREA160_SCRIPTS_COUNT                     2
#define AREA160_SCRIPT_14_0_BYTES                 4
#define AREA160_SCRIPT_14_1_BYTES                 20
#define AREA160_SCRIPT_14_2_BYTES                 16
#define AREA160_SCRIPTS_14_COUNT                  3

/* D_801F3418 */
PORT(const)
Callback g_AreaSample3DoorStepHandlers[AREA160_SAMPLE_3_DOOR_STEP_HANDLERS_COUNT] = {
    Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX, Area_ActorAdvanceWhenPartyAway,
    Area_SlideScreenDown};

/* D_801F342C */
u8 g_AreaSample3DoorCells[AREA160_SAMPLE_3_DOOR_CELLS_BYTES] = {38, 2, 0, 0, 1, 255, 148, 8};

u8 g_AreaExits[AREA160_EXITS_BYTES] = {13,  20, 157, 0,  0,  41, 128, 37, 1,   2,  3,   0,  30,  13, 157, 0,
                                       128, 42, 0,   33, 0,  2,  5,   0,  30,  2,  157, 0,  128, 42, 0,   25,
                                       0,   2,  1,   0,  38, 2,  157, 0,  128, 48, 0,   24, 0,   2,  1,   0};

u8 g_AreaSetupStream[AREA160_SETUP_STREAM_BYTES] = {
    240, 8, 1, 241, 2, 37, 112, 1, 189, 1,  1,   5,   31, 0, 4,   4,   2,  0, 88, 255, 255, 1,  0,   112, 1, 189,
    1,   1, 0, 35,  0, 4,  4,   2, 0,   88, 255, 255, 1,  1, 254, 224, 24, 0, 0,  0,   0,   47, 254, 255, 0, 0};

u8 g_AreaScript0[AREA160_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA160_SCRIPT_1_BYTES] = {161, 0, 230, 0};

u8* g_AreaScripts[AREA160_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaScript14_0[AREA160_SCRIPT_14_0_BYTES] = {195, 0, 1, 1};

u8 g_AreaScript14_1[AREA160_SCRIPT_14_1_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159,
                                                  88,  162, 161, 10,  95,  160, 0, 239, 0,   0};

u8 g_AreaScript14_2[AREA160_SCRIPT_14_2_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140,
                                                  145, 159, 161, 10,  239, 0,   0, 0};

u8* g_AreaScripts14[AREA160_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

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
