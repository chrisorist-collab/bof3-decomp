#include "area/map.h"
#include "area162_13.h"

/* D_801F3418 */
Callback g_AreaSample5DoorStepHandlers[5] = {Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear,
                                             Area_SlideScreenOffBottom, Area_ActorAdvanceWhenPartyAway,
                                             Area_SlideScreenUp};

/* D_801F342C */
u8 g_AreaSample5DoorCells[8] = {4, 14, 28, 12, 1, 255, 48, 12};

u8 g_AreaExits[60] = {15,  16, 157, 0,  0,  37, 128, 34, 1,  2,  3,   0,  4, 14, 157, 0,  128, 28, 0,   32,
                      0,   2,  1,   0,  28, 12, 157, 0,  0,  32, 128, 30, 1, 2,  7,   0,  36,  15, 157, 0,
                      128, 38, 0,   33, 0,  2,  5,   0,  36, 3,  157, 0,  0, 37, 128, 24, 1,   2,  7,   0};

u8 g_AreaSetupStream[84] = {240, 8,   0,   241, 2,   40,  112, 1,   93, 1, 1,  0,  6,   5,   19,  4,   2,
                            0,   72,  255, 255, 1,   0,   254, 224, 24, 0, 0,  0,  0,   49,  254, 240, 8,
                            1,   241, 2,   41,  112, 1,   147, 1,   1,  5, 31, 0,  12,  4,   2,   0,   72,
                            255, 255, 1,   2,   112, 1,   147, 1,   1,  5, 31, 5,  8,   4,   2,   0,   72,
                            255, 255, 1,   3,   254, 224, 24,  0,   1,  0, 1,  49, 254, 255, 0,   0};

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
                       4,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
