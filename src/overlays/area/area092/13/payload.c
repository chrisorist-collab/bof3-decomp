#include "area092_13.h"

/* D_801F3A88 */
u8 g_AreaBeydTrainingType3Selections[8] = {28, 28, 48, 28, 48, 48, 28, 0};

/* D_801F3A90 */
u8 g_AreaBeydTrainingType1Selections[8] = {28, 28, 48, 28, 48, 48, 28, 0};

u8 g_AreaExits[72] = {18, 21, 92, 0, 0, 76, 128, 6,  1, 2,  7, 0, 77, 6, 92, 0, 0, 19, 128, 21, 1, 2,  3, 0,
                      1,  1,  65, 0, 0, 43, 0,   55, 0, 41, 4, 0, 1,  2, 65, 0, 0, 43, 0,   55, 1, 39, 4, 0,
                      1,  41, 65, 0, 0, 43, 0,   55, 0, 41, 4, 0, 41, 2, 65, 0, 0, 43, 0,   55, 1, 39, 4, 0};

u8 g_AreaSetupStream[232] = {
    241, 2,   31,  241, 2,   29,  241, 2,   26,  241, 2,   23, 21,  1,  152, 0,   1,  1,  0,   25,  0,   58,
    6,   0,   0,   64,  255, 255, 253, 241, 2,   27,  5,   1,  152, 0,  1,   1,   0,  25, 0,   58,  4,   2,
    0,   64,  0,   21,  0,   253, 5,   1,   152, 0,   1,   1,  0,   25, 0,   58,  4,  2,  0,   64,  0,   21,
    2,   254, 254, 253, 123, 1,   152, 1,   1,   0,   25,  0,  58,  4,  2,   0,   72, 0,  12,  1,   0,   254,
    253, 123, 1,   152, 1,   1,   0,   24,  0,   58,  4,   2,  0,   72, 255, 255, 3,  1,  113, 1,   150, 1,
    1,   0,   24,  0,   64,  4,   2,   0,   64,  255, 255, 4,  2,   3,  1,   143, 0,  1,  1,   0,   20,  0,
    60,  4,   2,   0,   64,  255, 255, 5,   3,   1,   153, 0,  1,   1,  0,   21,  0,  63, 4,   2,   0,   64,
    255, 255, 6,   254, 253, 11,  1,   152, 0,   1,   1,   0,  24,  0,  59,  4,   2,  0,  200, 255, 255, 7,
    3,   1,   143, 0,   1,   1,   0,   21,  0,   58,  4,   2,  0,   64, 255, 255, 8,  1,  1,   150, 0,   1,
    1,   5,   23,  0,   63,  4,   2,   0,   64,  255, 255, 9,  3,   1,  153, 0,   1,  1,  0,   22,  0,   63,
    4,   2,   0,   64,  255, 255, 10,  254, 255, 0,   0,   0};

u8 g_AreaScript0[20] = {161, 1, 147, 0, 44, 159, 227, 22, 177, 6, 162, 161, 3, 227, 23, 160, 4, 255, 0, 0};

u8 g_AreaScript1[4] = {255, 0, 0, 0};

u8 g_AreaScript2[12] = {161, 1, 147, 0, 44, 159, 95, 227, 24, 162, 255, 0};

u8 g_AreaScript3[4] = {201, 1, 255, 0};

u8 g_AreaScript4[20] = {161, 12, 14, 12, 0, 1, 95, 95, 95, 227, 39, 162, 178, 0, 95, 95, 228, 24, 255, 0};

u8 g_AreaScript5[16] = {14, 7, 0, 1, 161, 13, 238, 14, 11, 0, 1, 95, 95, 160, 15, 255};

u8 g_AreaScript6[24] = {95, 95, 95, 95, 227, 36, 14, 8, 0, 1, 227, 37, 228, 40, 162, 161, 15, 14, 8, 0, 1, 255, 0, 0};

u8 g_AreaScript7[60] = {201, 1,   161, 1,   14,  15,  0,  0,   253, 162, 161, 3,  227, 46,  222, 7,  238, 14,  16, 0,
                        1,   227, 47,  238, 162, 161, 5,  227, 48,  14,  17,  0,  0,   253, 227, 49, 162, 161, 12, 14,
                        18,  0,   0,   253, 162, 227, 52, 162, 161, 15,  14,  17, 0,   0,   253, 95, 95,  160, 20, 255};

u8 g_AreaScript8[48] = {14,  11,  0,  1,   95, 95, 95,  160, 0,  227, 44,  162, 161, 2,   228, 232,
                        3,   44,  14, 12,  0,  0,  253, 227, 45, 162, 161, 6,   146, 0,   28,  159,
                        162, 161, 8,  149, 0,  28, 159, 161, 9,  14,  13,  0,   0,   253, 162, 255};

u8 g_AreaScript9[8] = {201, 1, 14, 14, 1, 0, 253, 255};

u8 g_AreaScript10[32] = {14, 9,   0,   1,   161, 7,   228, 24, 95, 227, 50, 162, 161, 8,   145, 0,
                         38, 159, 162, 161, 10,  149, 0,   38, 40, 14,  9,  0,   1,   162, 255, 0};

u8* g_AreaScripts[11] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4, g_AreaScript5,
                         g_AreaScript6, g_AreaScript7, g_AreaScript8, g_AreaScript9, g_AreaScript10};

u8 g_AreaScript14_0[4] = {131, 0, 1, 2};

u8 g_AreaScript14_1[4] = {131, 3, 4, 5};

u8 g_AreaScript14_2[4] = {131, 6, 7, 8};

u8 g_AreaScript14_3[4] = {131, 9, 10, 11};

u8 g_AreaScript14_4[8] = {3, 0, 128, 128, 12, 13, 14, 0};

u8 g_AreaScript14_5[4] = {131, 15, 16, 17};

u8 g_AreaScript14_6[4] = {131, 18, 19, 20};

u8 g_AreaScript14_7[4] = {131, 21, 22, 23};

u8 g_AreaScript14_8[4] = {131, 24, 25, 26};

u8 g_AreaScript14_9[4] = {131, 27, 28, 29};

u8 g_AreaScript14_10[4] = {131, 30, 31, 32};

u8 g_AreaScript14_11[4] = {131, 33, 34, 35};

u8 g_AreaScript14_12[4] = {131, 36, 37, 38};

u8 g_AreaScript14_13[4] = {131, 39, 40, 41};

u8 g_AreaScript14_14[4] = {131, 42, 43, 44};

u8 g_AreaScript14_15[40] = {13, 25, 0, 60, 0,  24, 161, 1, 227, 9,  14,  29, 0,   0, 84,  14, 1,   0, 0, 82,
                            14, 29, 0, 0,  84, 14, 1,   0, 0,   82, 227, 10, 160, 2, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_16[12] = {13, 24, 0, 61, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_17[12] = {13, 26, 0, 61, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_18[16] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 227, 11, 160, 3, 161, 3, 239};

u8 g_AreaScript14_19[12] = {13, 24, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_20[12] = {13, 26, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_21[16] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 227, 20, 160, 3, 161, 3, 239};

u8 g_AreaScript14_22[12] = {13, 24, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_23[12] = {13, 26, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_24[8] = {161, 2, 222, 0, 159, 160, 3, 239};

u8 g_AreaScript14_25[4] = {239, 0, 0, 0};

u8 g_AreaScript14_26[4] = {239, 0, 0, 0};

u8 g_AreaScript14_27[16] = {130, 162, 161, 2, 13, 25, 0, 64, 0, 131, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_28[4] = {130, 161, 99, 239};

u8 g_AreaScript14_29[4] = {130, 161, 99, 239};

u8 g_AreaScript14_30[16] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 227, 33, 160, 4, 161, 4, 239};

u8 g_AreaScript14_31[12] = {13, 24, 0, 61, 0, 24, 161, 4, 239, 0, 0, 0};

u8 g_AreaScript14_32[12] = {13, 26, 0, 61, 0, 24, 161, 4, 239, 0, 0, 0};

u8 g_AreaScript14_33[8] = {130, 162, 161, 2, 131, 161, 99, 239};

u8 g_AreaScript14_34[8] = {130, 161, 2, 131, 161, 99, 239, 0};

u8 g_AreaScript14_35[12] = {130, 161, 2, 131, 95, 95, 95, 160, 3, 161, 99, 239};

u8 g_AreaScript14_36[16] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 227, 34, 160, 10, 161, 99, 239};

u8 g_AreaScript14_37[12] = {13, 24, 0, 61, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_38[12] = {13, 26, 0, 61, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_39[16] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 160, 3, 161, 3, 239, 0, 0};

u8 g_AreaScript14_40[12] = {13, 24, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_41[12] = {13, 26, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_42[48] = {161, 11, 222, 1,  14, 51, 0,  0,  84, 14, 7, 0,  0,   82, 14,  43,
                            0,   0,  84,  14, 7,  0,  0,  82, 14, 51, 0, 0,  84,  14, 7,   0,
                            0,   82, 14,  43, 0,  0,  84, 14, 7,  0,  0, 82, 161, 99, 239, 0};

u8 g_AreaScript14_43[48] = {161, 11, 222, 2,  14, 51, 0,  0,  84, 14, 7, 0,  0,   82, 14,  43,
                            0,   0,  84,  14, 7,  0,  0,  82, 14, 51, 0, 0,  84,  14, 7,   0,
                            0,   82, 14,  43, 0,  0,  84, 14, 7,  0,  0, 82, 161, 99, 239, 0};

u8 g_AreaScript14_44[52] = {161, 11, 222, 3,  14, 51, 0,  0,  84,  14, 7,   0,   0,  82,  14, 43, 0,  0,
                            84,  14, 7,   0,  0,  82, 14, 51, 0,   0,  84,  14,  7,  0,   0,  82, 14, 43,
                            0,   0,  84,  14, 7,  0,  0,  82, 227, 38, 162, 161, 99, 239, 0,  0};

u8 g_AreaScript14_45[84] = {13,  24,  0,  60,  0,  24,  161, 4,  222, 0,  159, 14, 45,  0,   0,  84, 14,
                            1,   0,   0,  82,  14, 37,  0,   0,  84,  14, 1,   0,  0,   82,  14, 45, 0,
                            0,   84,  14, 1,   0,  0,   82,  14, 37,  0,  0,   84, 14,  1,   0,  0,  82,
                            162, 161, 8,  222, 4,  159, 161, 11, 228, 56, 227, 51, 162, 161, 13, 24, 161,
                            14,  14,  29, 0,   0,  84,  14,  1,  0,   0,  161, 99, 239, 0,   0,  0};

u8 g_AreaScript14_46[32] = {13, 25,  0,  61, 0,  24, 161, 8,  222, 5, 159, 161, 11,  56, 161, 13,
                            24, 161, 14, 14, 29, 0,  0,   84, 14,  1, 0,   0,   161, 99, 239, 0};

u8 g_AreaScript14_47[36] = {13, 23, 0,   61, 0,  24, 161, 8, 222, 6,  159, 161, 11, 56,  222, 3,  159, 161,
                            13, 24, 161, 14, 14, 29, 0,   0, 84,  14, 1,   0,   0,  162, 161, 99, 239, 0};

u8 g_AreaScript14_48[16] = {13, 28, 0, 62, 0, 72, 227, 42, 160, 20, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_49[12] = {13, 29, 0, 64, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_50[12] = {13, 29, 0, 60, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_51[12] = {95, 95, 95, 227, 20, 160, 3, 161, 3, 239, 0, 0};

u8 g_AreaScript14_52[12] = {13, 24, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_53[12] = {13, 26, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_54[16] = {160, 0, 95, 95, 95, 95, 95, 95, 227, 40, 162, 222, 1, 161, 99, 239};

u8 g_AreaScript14_55[8] = {161, 1, 222, 2, 161, 99, 239, 0};

u8 g_AreaScript14_56[16] = {161, 1, 222, 3, 95, 95, 95, 95, 95, 162, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_57[4] = {161, 99, 239, 0};

u8 g_AreaScript14_58[4] = {161, 99, 239, 0};

u8 g_AreaScript14_59[4] = {161, 99, 239, 0};

u8* g_AreaScripts14[60] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51, g_AreaScript14_52, g_AreaScript14_53,
    g_AreaScript14_54, g_AreaScript14_55, g_AreaScript14_56, g_AreaScript14_57, g_AreaScript14_58, g_AreaScript14_59};

u8 g_AreaCameraScript0[8] = {13, 25, 0, 60, 0, 131, 162, 239};

u8 g_AreaCameraScript1[8] = {13, 25, 0, 61, 0, 131, 162, 239};

u8 g_AreaCameraScript2[12] = {161, 1, 13, 25, 0, 61, 0, 131, 162, 239, 0, 0};

u8* g_AreaCameraScripts[3] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

Callback g_AreaSteps[12] = {Area_AnswerSetScenarioStep,   Area_AnswerRunStep0,          Area_AnswerBeydTrainingStart,
                            Area_AnswerRunByFlag27,       Area_BeydSpawnType4AtMember0, Area_BeydSpawnType3AtMember0,
                            Area_BeydSpawnType3AtMember1, Area_BeydSpawnType3AtMember2, Area_BeydSpawnType1AtMember0,
                            Area_BeydSpawnType1AtMember1, Area_BeydSpawnType1AtMember2, Area_BeydPlayBGM3D};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[15],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       5,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[4],
                       NULL};

/* D_801F41B0 */
u16 g_AreaBeydTrainingScenarioMessages[6] = {13, 14, 15, 16, 17, 18};

/* D_801F41BC */
u16 g_AreaBeydTrainingStep0Messages[2] = {65535, 65535};

/* D_801F41C0 */
u16 g_AreaBeydTrainingStartMessages[2] = {19, 65535};

/* D_801F41C4 */
u16 g_AreaBeydTrainingFlag27Messages[2] = {65535, 65535};

/* D_801F41C8 */
u8 g_AreaBeydTrainingType4Selections[7] = {20, 20, 40, 20, 40, 38, 18};
