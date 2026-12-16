#include "area/map.h"
#include "area164_13.h"

#define AREA164_SAMPLE_7_DOOR_STEP_HANDLERS_COUNT 5
#define AREA164_SAMPLE_7_DOOR_CELLS_BYTES         4
#define AREA164_EXITS_BYTES                       48
#define AREA164_UNK_2_C_BYTES                     16
#define AREA164_SETUP_STREAM_BYTES                112
#define AREA164_SCRIPT_0_BYTES                    4
#define AREA164_SCRIPT_1_BYTES                    4
#define AREA164_SCRIPTS_COUNT                     2
#define AREA164_SCRIPT_14_0_BYTES                 4
#define AREA164_SCRIPT_14_1_BYTES                 20
#define AREA164_SCRIPT_14_2_BYTES                 16
#define AREA164_SCRIPTS_14_COUNT                  3

/* D_801F3418 */
PORT(const)
Callback g_AreaSample7DoorStepHandlers[AREA164_SAMPLE_7_DOOR_STEP_HANDLERS_COUNT] = {
    Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX, Area_ActorAdvanceWhenPartyAway,
    Area_SlideScreenDown};

/* D_801F342C */
u8 g_AreaSample7DoorCells[AREA164_SAMPLE_7_DOOR_CELLS_BYTES] = {12, 14, 34, 2};

u8 g_AreaExits[AREA164_EXITS_BYTES] = {4,   25, 157, 0,  128, 16, 0,   61, 0,   2,  5,   0,  12,  14, 164, 0,
                                       128, 34, 0,   14, 0,   2,  1,   0,  34,  15, 164, 0,  128, 12, 0,   15,
                                       0,   2,  5,   0,  34,  2,  166, 0,  128, 8,  0,   26, 0,   2,  1,   0};

u8 g_AreaUnk2C[AREA164_UNK_2_C_BYTES] = {4, 25, 5, 2, 1, 128, 1, 0, 34, 15, 5, 2, 1, 128, 1, 0};

u8 g_AreaSetupStream[AREA164_SETUP_STREAM_BYTES] = {
    240, 8,   0,   241, 2, 44,  112, 0,   181, 1, 1, 0,   4,  0,   16,  4, 2, 0,   88,  255, 255, 1, 0,
    112, 0,   181, 1,   1, 5,   6,   0,   17,  4, 2, 0,   88, 255, 255, 1, 1, 112, 0,   181, 1,   1, 0,
    5,   0,   19,  4,   2, 0,   88,  255, 255, 1, 2, 112, 0,  181, 1,   1, 5, 8,   0,   19,  4,   2, 0,
    88,  255, 255, 1,   3, 112, 0,   181, 1,   1, 5, 9,   5,  16,  4,   2, 0, 88,  255, 255, 1,   4, 254,
    224, 24,  0,   0,   0, 0,   51,  254, 240, 8, 1, 224, 24, 0,   1,   0, 0, 51,  254, 255};

u8 g_AreaScript0[AREA164_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA164_SCRIPT_1_BYTES] = {161, 0, 230, 0};

u8* g_AreaScripts[AREA164_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaScript14_0[AREA164_SCRIPT_14_0_BYTES] = {195, 0, 1, 1};

u8 g_AreaScript14_1[AREA164_SCRIPT_14_1_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159,
                                                  88,  162, 161, 10,  95,  160, 0, 239, 0,   0};

u8 g_AreaScript14_2[AREA164_SCRIPT_14_2_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140,
                                                  145, 159, 161, 10,  239, 0,   0, 0};

u8* g_AreaScripts14[AREA164_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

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
                       g_AreaUnk2C,
                       3,
                       1,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
