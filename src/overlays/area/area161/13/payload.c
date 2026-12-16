#include "area/map.h"
#include "area161_13.h"

/* D_801F3424 */
Callback g_AreaSample4DoorStepHandlers[5] = {Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear,
                                             Area_SlideScreenOffBottom, Area_ActorAdvanceWhenPartyAway,
                                             Area_SlideScreenUp};

/* D_801F3438 */
u8 g_AreaSample4DoorCells[8] = {4, 14, 30, 4, 1, 255, 0, 0};

u8 g_AreaExits[48] = {4,  14, 157, 0, 128, 16, 0,   50, 0, 2, 1, 0, 15, 16, 157, 0, 0,   25, 128, 52, 1, 2, 3, 0,
                      30, 4,  157, 0, 0,   24, 128, 42, 1, 2, 7, 0, 35, 15, 157, 0, 128, 28, 0,   51, 0, 2, 5, 0};

u8 g_AreaSetupStream[60] = {240, 8,  0,   224, 24, 0,  0, 0, 0, 48, 254, 240, 8,  1, 241, 2,   39,  112, 2, 30,
                            1,   1,  5,   35,  0,  5,  4, 2, 0, 88, 255, 255, 1,  0, 254, 224, 24,  0,   1, 0,
                            1,   48, 254, 144, 0,  75, 0, 0, 6, 0,  19,  143, 29, 0, 0,   0,   255, 0,   0, 0};

u8 g_AreaScript0[4] = {255, 0, 0, 0};

u8 g_AreaScript1[4] = {161, 0, 230, 0};

u8* g_AreaScripts[2] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaScript14_0[4] = {195, 0, 1, 1};

u8 g_AreaScript14_1[20] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159, 88, 162, 161, 10, 95, 160, 0, 239, 0, 0};

u8 g_AreaScript14_2[16] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159, 161, 10, 239, 0, 0, 0};

u8* g_AreaScripts14[3] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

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
