#include "area/map.h"
#include "area165_13.h"

#define AREA165_EXITS_BYTES        48
#define AREA165_UNK2C_BYTES        16
#define AREA165_SETUP_STREAM_BYTES 40
#define AREA165_SCRIPT0_BYTES      4
#define AREA165_SCRIPT1_BYTES      4
#define AREA165_SCRIPT_COUNT       2
#define AREA165_SCRIPT14_0_BYTES   4
#define AREA165_SCRIPT14_1_BYTES   20
#define AREA165_SCRIPT14_2_BYTES   16
#define AREA165_SCRIPTS14_COUNT    3

/* D_801F3594 */
PORT(const)
Callback g_AreaSample9DoorStepHandlers[AREA165_DOOR_STEP_COUNT] = {Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear,
                                                                   Area_SlideScreenX, Area_ActorAdvanceWhenPartyAway,
                                                                   Area_SlideScreenDown};

/* D_801F35A8 */
u8 g_AreaSample9DoorCells[AREA165_DOOR_CELLS_BYTES] = {30, 2, 38, 2, 1, 255, 0, 0};

/* D_801F35B0 */
PORT(const)
Callback g_AreaSample9GateStepHandlers[AREA165_GATE_STEP_COUNT] = {Area_SampleGateStart, Area_ActorAdvanceTimer,
                                                                   Area_SampleGateClose, Area_Update};

/* D_801F35C0 */
Cell2 g_AreaSample9GateTargets[AREA165_GATE_TARGET_COUNT] = {
    {30, 2},
    {38, 2}
};

u8 g_AreaExits[AREA165_EXITS_BYTES] = {15,  16, 157, 0, 0,  47, 128, 18, 1,   2,  3,   0,  4,   25, 165, 0,
                                       128, 38, 0,   3, 0,  2,  5,   0,  38,  2,  165, 0,  128, 4,  0,   24,
                                       0,   2,  1,   0, 30, 2,  166, 0,  128, 38, 0,   12, 0,   2,  1,   0};

u8 g_AreaUnk2C[AREA165_UNK2C_BYTES] = {15, 16, 131, 2, 1, 128, 1, 0, 38, 2, 1, 2, 1, 128, 1, 0};

u8 g_AreaSetupStream[AREA165_SETUP_STREAM_BYTES] = {240, 8, 1,  241, 2,  46,  112, 1, 208, 1,   1,   0,  30, 5,
                                                    7,   4, 2,  0,   72, 255, 255, 1, 0,   254, 224, 24, 0,  0,
                                                    0,   0, 52, 224, 24, 0,   1,   0, 0,   52,  254, 255};

u8 g_AreaScript0[AREA165_SCRIPT0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA165_SCRIPT1_BYTES] = {161, 0, 230, 0};

u8* g_AreaScripts[AREA165_SCRIPT_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaScript14_0[AREA165_SCRIPT14_0_BYTES] = {195, 0, 1, 1};

u8 g_AreaScript14_1[AREA165_SCRIPT14_1_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159,
                                                 88,  162, 161, 10,  95,  160, 0, 239, 0,   0};

u8 g_AreaScript14_2[AREA165_SCRIPT14_2_BYTES] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159, 161, 10, 239, 0, 0, 0};

u8* g_AreaScripts14[AREA165_SCRIPTS14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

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
