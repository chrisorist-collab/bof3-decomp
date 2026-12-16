#include "area166_13.h"

/* D_801F3718 */
Callback g_AreaSample10DoorStepHandlers[5] = {Area_SampleDoorStart, Area_ActorAdvanceWhenPartyNear,
                                              Area_SlideScreenOffBottom, Area_ActorAdvanceWhenPartyAway,
                                              Area_SlideScreenUp};

/* D_801F372C */
u8 g_AreaSample10DoorCells[12] = {8, 14, 62, 2, 69, 2, 0, 0, 1, 255, 0, 0};

/* D_801F3738 */
Callback g_AreaSample10GateStepHandlers[4] = {Area_SampleGateStart, Area_ActorAdvanceTimer, Area_SampleGateClose,
                                              Area_Update};

/* D_801F3748 */
Cell2 g_AreaSample10GateTargets[4] = {
    {8,  14 },
    {62, 2  },
    {69, 2  },
    {48, 102}
};

u8 g_AreaExits[120] = {69, 9,  173, 0, 128, 22,  0, 122, 0, 2, 5, 0, 66,  3,  157, 0, 0,   24, 128, 26, 1, 2, 7, 0,
                       8,  14, 166, 0, 128, 63,  0, 12,  0, 2, 1, 0, 30,  13, 166, 0, 128, 69, 0,   3,  0, 2, 5, 0,
                       62, 2,  166, 0, 128, 100, 0, 15,  0, 2, 1, 0, 100, 16, 166, 0, 128, 62, 0,   3,  0, 2, 5, 0,
                       8,  27, 164, 0, 128, 34,  0, 3,   0, 2, 5, 0, 63,  13, 166, 0, 128, 8,  0,   15, 0, 2, 5, 0,
                       69, 2,  166, 0, 128, 30,  0, 12,  0, 2, 1, 0, 38,  13, 165, 0, 128, 30, 0,   3,  0, 2, 5, 0};

u8 g_AreaUnk2C[40] = {8, 27,  5, 2, 1,  128, 1, 0, 38, 13,  5, 2, 1,   128, 1, 0, 63, 13,  5, 2,
                      1, 128, 1, 0, 69, 2,   1, 2, 1,  128, 1, 0, 101, 4,   1, 2, 1,  128, 0, 0};

u8 g_AreaSetupStream[180] = {
    240, 8,  0,   241, 2,  47,  112, 2,   251, 1,  1, 0,   5,   0,   18,  4, 2,   0,   72,  255, 255, 2,  0,
    112, 2,  252, 1,   1,  0,   9,   0,   18,  4,  2, 0,   72,  255, 255, 2, 1,   112, 2,   253, 1,   1,  0,
    7,   0,  16,  4,   2,  0,   72,  255, 255, 2,  2, 254, 224, 24,  0,   0, 0,   0,   53,  254, 240, 8,  2,
    80,  0,  24,  3,   3,  0,   63,  0,   8,   6,  0, 0,   65,  0,   3,   0, 1,   0,   224, 24,  0,   1,  0,
    0,   53, 240, 2,   46, 224, 24,  0,   2,   0,  0, 53,  254, 254, 240, 8, 3,   48,  0,   24,  0,   2,  2,
    5,   95, 5,   7,   4,  2,   0,   9,   0,   2,  1, 1,   48,  0,   24,  0, 2,   2,   5,   95,  5,   10, 4,
    2,   0,  9,   0,   2,  1,   1,   48,  0,   24, 0, 2,   2,   5,   95,  5, 13,  4,   2,   0,   9,   0,  2,
    1,   1,  254, 144, 0,  75,  0,   0,   99,  0,  6, 140, 22,  3,   0,   0, 255, 0,   0};

u8 g_AreaScript0[4] = {255, 0, 0, 0};

u8 g_AreaScript1[8] = {244, 1, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript2[4] = {161, 0, 230, 0};

u8* g_AreaScripts[3] = {g_AreaScript0, g_AreaScript1, g_AreaScript2};

u8 g_AreaScript14_0[4] = {195, 0, 1, 1};

u8 g_AreaScript14_1[20] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159, 88, 162, 161, 10, 95, 160, 0, 239, 0, 0};

u8 g_AreaScript14_2[16] = {198, 128, 128, 128, 131, 161, 2, 140, 145, 159, 161, 10, 239, 0, 0, 0};

u8* g_AreaScripts14[3] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

Callback g_AreaSteps[2] = {UI_MessageClearRequest, Area_AnswerSampleConfirm};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaSteps,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       9,
                       4,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       NULL,
                       NULL};

u8 D_801F3940[10] = {4, 0, 5, 0, 7, 0, 9, 0, 9, 0};
