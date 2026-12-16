#include "area/map.h"
#include "area165_13.h"

/* D_801F3594 */
Callback g_AreaSample9DoorStepHandlers[5] = {Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX,
                                             Area_ActorAdvanceWhenPartyAway, Area_SlideScreenDown};

/* D_801F35A8 */
u8 g_AreaSample9DoorCells[8] = {30, 2, 38, 2, 1, 255, 0, 0};

/* D_801F35B0 */
Callback g_AreaSample9GateStepHandlers[4] = {Area_SampleGateStart, Area_ActorAdvanceTimer, Area_SampleGateClose,
                                             Area_Update};

/* D_801F35C0 */
u8 g_AreaSample9GateTargets[4] = {30, 2, 38, 2};

u8 g_AreaExits[48] = {15, 16, 157, 0, 0,   47, 128, 18, 1, 2, 3, 0, 4,  25, 165, 0, 128, 38, 0, 3,  0, 2, 5, 0,
                      38, 2,  165, 0, 128, 4,  0,   24, 0, 2, 1, 0, 30, 2,  166, 0, 128, 38, 0, 12, 0, 2, 1, 0};

u8 g_AreaUnk2C[16] = {15, 16, 131, 2, 1, 128, 1, 0, 38, 2, 1, 2, 1, 128, 1, 0};

u8 g_AreaSetupStream[40] = {240, 8, 1, 241, 2,   46, 112, 1, 208, 1, 1,  0,   30, 5, 7, 4, 2, 0,  72,  255,
                            255, 1, 0, 254, 224, 24, 0,   0, 0,   0, 52, 224, 24, 0, 1, 0, 0, 52, 254, 255};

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
