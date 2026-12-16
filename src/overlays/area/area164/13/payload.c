#include "area/map.h"
#include "area164_13.h"

/* D_801F3418 */
Callback g_AreaSample7DoorStepHandlers[5] = {Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX,
                                             Area_ActorAdvanceWhenPartyAway, Area_SlideScreenDown};

/* D_801F342C */
u8 g_AreaSample7DoorCells[4] = {12, 14, 34, 2};

u8 g_AreaExits[48] = {4,  25, 157, 0, 128, 16, 0, 61, 0, 2, 5, 0, 12, 14, 164, 0, 128, 34, 0, 14, 0, 2, 1, 0,
                      34, 15, 164, 0, 128, 12, 0, 15, 0, 2, 5, 0, 34, 2,  166, 0, 128, 8,  0, 26, 0, 2, 1, 0};

u8 g_AreaUnk2C[16] = {4, 25, 5, 2, 1, 128, 1, 0, 34, 15, 5, 2, 1, 128, 1, 0};

u8 g_AreaSetupStream[112] = {240, 8,   0,   241, 2,   44,  112, 0, 181, 1,  1,  0,   4,   0,   16,  4,   2,   0,   88,
                             255, 255, 1,   0,   112, 0,   181, 1, 1,   5,  6,  0,   17,  4,   2,   0,   88,  255, 255,
                             1,   1,   112, 0,   181, 1,   1,   0, 5,   0,  19, 4,   2,   0,   88,  255, 255, 1,   2,
                             112, 0,   181, 1,   1,   5,   8,   0, 19,  4,  2,  0,   88,  255, 255, 1,   3,   112, 0,
                             181, 1,   1,   5,   9,   5,   16,  4, 2,   0,  88, 255, 255, 1,   4,   254, 224, 24,  0,
                             0,   0,   0,   51,  254, 240, 8,   1, 224, 24, 0,  1,   0,   0,   51,  254, 255};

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
                       g_AreaUnk2C,
                       3,
                       1,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
