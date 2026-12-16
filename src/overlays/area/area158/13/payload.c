#include "area/map.h"
#include "area158_13.h"

#define AREA158_EXITS_BYTES        72
#define AREA158_SETUP_STREAM_BYTES 92
#define AREA158_SCRIPT_0_BYTES     4
#define AREA158_SCRIPT_1_BYTES     4
#define AREA158_SCRIPTS_COUNT      2
#define AREA158_SCRIPT_14_0_BYTES  4
#define AREA158_SCRIPT_14_1_BYTES  20
#define AREA158_SCRIPT_14_2_BYTES  16
#define AREA158_SCRIPTS_14_COUNT   3

/* D_801F3420 */
PORT(const)
Callback g_AreaSample1DoorStepHandlers[AREA158_SAMPLE_1_DOOR_STEP_HANDLERS_COUNT] = {
    Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenOffBottom, Area_ActorAdvanceWhenPartyAway,
    Area_SlideScreenUp};

/* D_801F3434 */
u8 g_AreaSample1DoorCells[AREA158_SAMPLE_1_DOOR_CELLS_BYTES] = {7, 14, 2, 16, 28, 2, 26, 10, 1, 255, 148, 8};

u8 g_AreaExits[AREA158_EXITS_BYTES] = {9,  27, 157, 0, 128, 48, 0,   61, 0,   2, 5, 0,  7,   14, 157, 0, 128, 46,
                                       0,  50, 0,   2, 1,   0,  2,   16, 157, 0, 0, 42, 128, 52, 1,   2, 7,   0,
                                       39, 10, 157, 0, 0,   43, 128, 62, 1,   2, 3, 0,  28,  2,  157, 0, 128, 34,
                                       0,  56, 0,   2, 1,   0,  26,  10, 157, 0, 0, 32, 128, 62, 1,   2, 7,   0};

u8 g_AreaSetupStream[AREA158_SETUP_STREAM_BYTES] = {
    240, 8, 0,  241, 2,   32, 112, 0,   47,  1, 1, 5,   5,   5,   17,  4,  2, 0,   88, 255, 255, 1,   0,
    112, 0, 47, 1,   1,   5,  9,   0,   18,  4, 2, 0,   88,  255, 255, 1,  1, 112, 0,  47,  1,   1,   5,
    7,   5, 19, 4,   2,   0,  88,  255, 255, 1, 2, 254, 224, 24,  0,   0,  0, 0,   46, 224, 24,  0,   1,
    0,   1, 46, 254, 240, 8,  1,   224, 24,  0, 2, 0,   0,   46,  224, 24, 0, 3,   0,  1,   46,  254, 255};

u8 g_AreaScript0[AREA158_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA158_SCRIPT_1_BYTES] = {161, 0, 230, 0};

u8* g_AreaScripts[AREA158_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaScript14_0[AREA158_SCRIPT_14_0_BYTES] = {195, 0, 1, 1};

u8 g_AreaScript14_1[AREA158_SCRIPT_14_1_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159,
                                                  88,  162, 161, 10,  95,  160, 0, 239, 0,   0};

u8 g_AreaScript14_2[AREA158_SCRIPT_14_2_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140,
                                                  145, 159, 161, 10,  239, 0,   0, 0};

u8* g_AreaScripts14[AREA158_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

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
