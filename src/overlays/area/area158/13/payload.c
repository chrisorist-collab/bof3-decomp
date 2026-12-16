#include "area/map.h"
#include "area158_13.h"

/* D_801F3420 */
Callback g_AreaSample1DoorStepHandlers[5] = {Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear,
                                             Area_SlideScreenOffBottom, Area_ActorAdvanceWhenPartyAway,
                                             Area_SlideScreenUp};

/* D_801F3434 */
u8 g_AreaSample1DoorCells[12] = {7, 14, 2, 16, 28, 2, 26, 10, 1, 255, 148, 8};

u8 g_AreaExits[72] = {9,  27, 157, 0, 128, 48, 0,   61, 0, 2, 5, 0, 7,  14, 157, 0, 128, 46, 0,   50, 0, 2, 1, 0,
                      2,  16, 157, 0, 0,   42, 128, 52, 1, 2, 7, 0, 39, 10, 157, 0, 0,   43, 128, 62, 1, 2, 3, 0,
                      28, 2,  157, 0, 128, 34, 0,   56, 0, 2, 1, 0, 26, 10, 157, 0, 0,   32, 128, 62, 1, 2, 7, 0};

u8 g_AreaSetupStream[92] = {240, 8,   0,   241, 2,   32, 112, 0,   47,  1,  1,  5, 5,  5,  17,  4,   2,   0,   88,
                            255, 255, 1,   0,   112, 0,  47,  1,   1,   5,  9,  0, 18, 4,  2,   0,   88,  255, 255,
                            1,   1,   112, 0,   47,  1,  1,   5,   7,   5,  19, 4, 2,  0,  88,  255, 255, 1,   2,
                            254, 224, 24,  0,   0,   0,  0,   46,  224, 24, 0,  1, 0,  1,  46,  254, 240, 8,   1,
                            224, 24,  0,   2,   0,   0,  46,  224, 24,  0,  3,  0, 1,  46, 254, 255};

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
                       5,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
