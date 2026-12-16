#include "area169_13.h"

/* D_801F3A90 */
Callback g_AreaHealDoorStepHandlers[5] = {Area_HealDoorStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX,
                                          Area_ActorAdvanceWhenPartyAway, Area_SlideScreenDown16};

u8 D_801F3AA4[12]            = {128, 255, 128, 255, 5, 28, 1, 31, 1, 255, 0, 0};
/* D_801F3AB0 */
u8 g_AreaPlantPulseShades[4] = {0, 1, 2, 1};

u8 g_AreaExits[96] = {31, 8,  168, 0, 0,   15, 128, 3,  1, 2, 3, 0, 3, 12, 169, 0, 128, 5,  0,   29, 0, 2, 5,  0,
                      5,  28, 169, 0, 128, 3,  0,   11, 0, 2, 1, 0, 1, 31, 169, 0, 0,   18, 128, 56, 1, 2, 7,  0,
                      19, 56, 169, 0, 0,   2,  128, 31, 1, 2, 3, 0, 1, 56, 169, 0, 0,   33, 128, 31, 1, 2, 23, 0,
                      34, 31, 169, 0, 0,   2,  128, 56, 1, 2, 3, 0, 4, 60, 170, 0, 128, 44, 0,   3,  0, 2, 5,  0};

u8 g_AreaSetupStream[64] = {240, 8,   0,  224, 112, 0,   0,  0, 0,  0,   254, 240, 8,   1,  224, 24,
                            0,   0,   0,  0,   59,  224, 24, 0, 1,  0,   1,   59,  224, 24, 0,   0,
                            0,   0,   84, 254, 144, 0,   75, 0, 0,  28,  0,   29,  128, 24, 2,   0,
                            0,   144, 0,  75,  0,   0,   21, 0, 10, 151, 250, 255, 0,   0,  255, 0};

void* g_AreaScripts[1] = {g_AreaScripts};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       7,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       Area_ClearCellEventFlag};

/* D_801F3B9C */
TriggerBox g_AreaHealRoomTriggerBoxes[2] = {
    {7, 3, 26, 4, 7},
    {7, 7, 26, 8, 3}
};
