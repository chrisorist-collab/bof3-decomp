/* area046: one source file; the bytes show no boundary inside this image. */
#include "area046_13.h"

#define AREA046_EXITS_BYTES           72
#define AREA046_UNK_2_C_BYTES         40
#define AREA046_SETUP_STREAM_BYTES    864
#define AREA046_SCRIPT_0_BYTES        4
#define AREA046_SCRIPT_1_BYTES        36
#define AREA046_SCRIPT_2_BYTES        8
#define AREA046_SCRIPT_3_BYTES        68
#define AREA046_SCRIPT_4_BYTES        32
#define AREA046_SCRIPT_5_BYTES        40
#define AREA046_SCRIPT_6_BYTES        40
#define AREA046_SCRIPT_7_BYTES        12
#define AREA046_SCRIPTS_COUNT         8
#define AREA046_SCRIPT_14_0_BYTES     8
#define AREA046_SCRIPT_14_1_BYTES     4
#define AREA046_SCRIPT_14_2_BYTES     4
#define AREA046_SCRIPT_14_3_BYTES     108
#define AREA046_SCRIPT_14_4_BYTES     68
#define AREA046_SCRIPT_14_5_BYTES     76
#define AREA046_SCRIPT_14_6_BYTES     20
#define AREA046_SCRIPT_14_7_BYTES     4
#define AREA046_SCRIPT_14_8_BYTES     28
#define AREA046_SCRIPT_14_9_BYTES     4
#define AREA046_SCRIPTS_14_COUNT      10
#define AREA046_CAMERA_SCRIPT_0_BYTES 20
#define AREA046_CAMERA_SCRIPTS_COUNT  1
#define AREA046_SETUP_CHAIN_0_BYTES   16
#define AREA046_SETUP_CHAIN_1_BYTES   16
#define AREA046_SETUP_CHAIN_2_BYTES   16
#define AREA046_SETUP_CHAIN_3_BYTES   16
#define AREA046_SETUP_CHAIN_4_BYTES   16
#define AREA046_SETUP_CHAIN_5_BYTES   16
#define AREA046_SETUP_CHAIN_6_BYTES   12
#define AREA046_SETUP_CHAIN_7_BYTES   28
#define AREA046_SETUP_CHAIN_8_BYTES   12
#define AREA046_SETUP_LISTS_COUNT     9
#define AREA046_AREA_SCRIPTS_COUNT    1

/* func_801F2C04 */
MATCH void Area_RunCheckpointEvent(void) {
    s8* step = &g_SaveData.scene_event.step;
    u8* script_var;

    switch (*step) {
        case 0:
            *step = 1;
            break;

        case 1:
            script_var = &g_ScriptVars[1];
            if (*script_var != 2) {
                break;
            }
            Game_ClearScriptActive();
            *script_var                 = 0;
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            *step                       = 0;
            break;

        case 10:
            Scene_SetupParty(1);
            *step = 11;
            break;

        case 11:
            if (g_ScriptVars[1] == 0) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *step                       = 0;
            }
            break;
    }
}

/* func_801F2CE4 */
MATCH s32 Area_CheckpointCheckPassport(s32 entry_x, s32 entry_y) {
    if (entry_y <= TO_COORD(33) + COORD_HALF) {
        if ((((entry_x >> 0x10) - 14) < 3U) && (Item_VitalHas(VITAL_ITEM_PASSPORT) == 0)) {
            Game_SetScriptActive();
            g_ScriptVars[1]             = 1;
            g_SaveData.scene_event.mode = 0xB;
            if (g_ScenarioState.scenario_id < SCENARIO_ADULT_DAUNA) {
                g_SaveData.scene_event.step = 0;
                return 1;
            }
            g_SaveData.scene_event.step = 0xA;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Area_SelectionFromMessageChoice */
/* func_801F2D88 */
MATCH static void Area_StartScrollRoute0(void) {
    Area_ScrollStartRoute(0);
}

/* func_801F2DA8 */
MATCH static s32 Area_PressSwitch(void) {
    s32 bit;

    SYS_SetFlag(g_SaveData.scene_event_flags, 112);
    for (bit = 109; bit < 113; bit++) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, bit) == 0) {
            return 0;
        }
    }
    SYS_SetFlag(g_SaveData.scene_event_flags, 113);
    return 0;
}

u8 g_AreaExits[AREA046_EXITS_BYTES] = {17,  76, 65, 0, 0,   28, 0,  30, 0,  3, 4,   0,  8,   39, 46, 0, 0,   61,
                                       128, 16, 1,  2, 7,   0,  62, 16, 46, 0, 0,   9,  128, 39, 1,  2, 3,   0,
                                       58,  29, 46, 0, 128, 58, 0,  45, 0,  2, 5,   0,  58,  44, 46, 0, 128, 58,
                                       0,   28, 0,  2, 1,   0,  14, 20, 60, 0, 128, 46, 0,   70, 0,  4, 1,   0};

u8 g_AreaUnk2C[AREA046_UNK_2_C_BYTES] = {52, 45, 1,   2,  1,   128, 0,   0,   52, 26,  135, 2,  50,  10,
                                         0,  0,  52,  15, 135, 2,   1,   128, 0,  0,   52,  17, 135, 2,
                                         51, 5,  255, 0,  52,  19,  135, 2,   1,  128, 0,   0};

u8 g_AreaSetupStream[AREA046_SETUP_STREAM_BYTES] = {
    240, 12,  114, 241, 12,  112, 17,  2,   162, 0,   3,   3,   0,   7,   0,   33,  6,   0,   0,   72,  192, 8,   254,
    254, 244, 8,   246, 0,   244, 0,   246, 3,   246, 4,   246, 5,   17,  1,   39,  0,   3,   3,   5,   16,  5,   35,
    6,   0,   0,   8,   0,   3,   17,  1,   41,  0,   3,   3,   0,   16,  0,   41,  6,   0,   0,   8,   0,   4,   246,
    7,   0,   0,   144, 0,   1,   1,   0,   14,  0,   34,  4,   2,   0,   24,  0,   1,   1,   16,  0,   144, 0,   1,
    1,   0,   17,  0,   34,  6,   0,   0,   24,  128, 0,   16,  1,   42,  0,   3,   3,   0,   11,  0,   45,  6,   0,
    0,   8,   128, 1,   17,  1,   155, 0,   3,   3,   0,   13,  0,   49,  3,   2,   1,   0,   128, 2,   248, 246, 6,
    241, 2,   11,  0,   0,   144, 0,   1,   1,   0,   14,  0,   34,  4,   2,   0,   24,  0,   1,   1,   16,  0,   144,
    0,   1,   1,   0,   17,  0,   34,  6,   0,   0,   24,  128, 0,   16,  0,   33,  0,   3,   3,   0,   15,  0,   38,
    6,   0,   0,   8,   128, 3,   253, 241, 2,   61,  0,   0,   144, 0,   1,   1,   0,   14,  0,   34,  4,   2,   0,
    24,  0,   1,   3,   0,   0,   144, 0,   1,   1,   0,   17,  0,   34,  4,   2,   0,   24,  0,   14,  4,   253, 16,
    0,   144, 0,   1,   1,   0,   14,  0,   34,  6,   0,   0,   24,  0,   1,   16,  0,   144, 0,   1,   1,   0,   17,
    0,   34,  6,   0,   0,   24,  0,   14,  16,  0,   33,  0,   3,   3,   0,   15,  0,   38,  6,   0,   0,   8,   128,
    3,   254, 254, 16,  1,   42,  0,   3,   3,   0,   11,  0,   45,  6,   0,   0,   8,   128, 1,   17,  1,   155, 0,
    3,   3,   0,   13,  0,   49,  3,   2,   1,   0,   128, 2,   248, 246, 9,   241, 2,   35,  0,   0,   144, 0,   1,
    1,   0,   14,  0,   34,  4,   2,   0,   24,  0,   39,  5,   0,   0,   144, 0,   1,   1,   0,   17,  0,   34,  4,
    2,   0,   24,  0,   40,  6,   253, 241, 2,   36,  0,   0,   144, 0,   1,   1,   0,   14,  0,   34,  4,   2,   0,
    24,  0,   39,  7,   0,   0,   144, 0,   1,   1,   0,   17,  0,   34,  4,   2,   0,   24,  0,   40,  7,   253, 16,
    0,   144, 0,   1,   1,   0,   14,  0,   34,  6,   0,   0,   24,  0,   39,  16,  0,   144, 0,   1,   1,   0,   17,
    0,   34,  6,   0,   0,   24,  0,   40,  254, 254, 17,  1,   155, 0,   3,   3,   0,   12,  0,   41,  3,   2,   0,
    0,   0,   41,  16,  0,   33,  0,   3,   3,   5,   20,  5,   43,  6,   0,   0,   8,   0,   42,  248, 246, 10,  246,
    11,  246, 12,  246, 13,  246, 14,  246, 15,  16,  0,   144, 0,   1,   1,   0,   14,  0,   34,  6,   0,   0,   24,
    0,   39,  16,  0,   144, 0,   1,   1,   0,   17,  0,   34,  6,   0,   0,   24,  0,   40,  17,  1,   155, 0,   3,
    3,   0,   12,  0,   41,  3,   2,   0,   0,   0,   41,  16,  0,   33,  0,   3,   3,   5,   20,  5,   43,  6,   0,
    0,   8,   0,   42,  248, 245, 248, 246, 1,   244, 0,   246, 3,   246, 4,   246, 5,   16,  0,   123, 0,   3,   3,
    0,   57,  0,   16,  6,   0,   0,   88,  0,   10,  17,  1,   39,  0,   3,   3,   0,   58,  0,   25,  6,   0,   0,
    24,  0,   12,  16,  0,   150, 0,   3,   3,   0,   55,  0,   24,  6,   0,   0,   72,  128, 4,   16,  0,   32,  0,
    3,   3,   0,   55,  0,   15,  6,   0,   0,   72,  128, 5,   83,  0,   5,   3,   3,   0,   55,  0,   17,  6,   0,
    0,   64,  0,   11,  0,   1,   5,   248, 246, 6,   246, 7,   23,  0,   11,  0,   3,   3,   0,   57,  0,   16,  6,
    0,   0,   64,  0,   20,  16,  0,   150, 0,   3,   3,   0,   55,  0,   24,  6,   0,   0,   72,  128, 4,   16,  0,
    32,  0,   3,   3,   0,   55,  0,   15,  6,   0,   0,   72,  128, 5,   83,  0,   5,   3,   3,   0,   55,  0,   17,
    6,   0,   0,   64,  0,   11,  0,   1,   5,   248, 246, 9,   246, 10,  246, 11,  246, 12,  246, 13,  246, 14,  246,
    15,  83,  0,   5,   3,   3,   0,   55,  0,   17,  6,   0,   0,   64,  0,   43,  0,   1,   5,   80,  0,   32,  3,
    3,   0,   55,  0,   15,  6,   0,   0,   72,  0,   44,  0,   0,   37,  16,  1,   42,  0,   3,   3,   0,   58,  5,
    25,  6,   0,   0,   8,   0,   45,  16,  0,   147, 0,   3,   3,   5,   56,  0,   24,  6,   0,   0,   8,   0,   46,
    248, 245, 248, 246, 2,   244, 0,   246, 6,   246, 7,   16,  1,   156, 0,   3,   3,   1,   57,  0,   48,  6,   0,
    0,   88,  0,   21,  48,  1,   72,  0,   3,   3,   1,   52,  1,   48,  4,   2,   0,   72,  0,   22,  2,   1,   248,
    246, 9,   246, 10,  246, 11,  246, 12,  246, 13,  246, 14,  246, 15,  16,  0,   150, 0,   3,   3,   5,   57,  0,
    48,  6,   0,   0,   72,  0,   47,  248, 245, 248, 245, 255, 0};

u8 g_AreaScript0[AREA046_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA046_SCRIPT_1_BYTES] = {10, 0, 80,  4,  1,   4, 64, 1,  64, 0, 10, 1,   145, 0,  40, 159, 14, 0,
                                            0,  0, 227, 13, 226, 0, 1,  14, 0,  1, 0,  166, 1,   64, 0,  0,   0,  0};

u8 g_AreaScript2[AREA046_SCRIPT_2_BYTES] = {244, 1, 240, 0, 255, 0, 0, 0};

u8 g_AreaScript3[AREA046_SCRIPT_3_BYTES] = {
    161, 7,  211, 153, 0,  38,  159, 232, 4,   42,  161, 10,  145, 0,   38, 159, 227, 31,  162, 74,  161, 14, 153,
    0,   42, 159, 14,  0,  0,   0,   253, 227, 32,  162, 161, 19,  153, 0,  42,  159, 161, 22,  148, 0,   34, 159,
    233, 0,  0,   0,   48, 248, 0,   255, 0,   162, 227, 37,  14,  0,   1,  0,   253, 227, 38,  162, 255, 0};

u8 g_AreaScript4[AREA046_SCRIPT_4_BYTES] = {161, 7,   211, 153, 0, 38, 159, 232, 4,  74,  227, 30,  162, 161, 11, 42,
                                            162, 161, 19,  153, 0, 38, 159, 161, 20, 227, 35,  162, 255, 0,   0,  0};

u8 g_AreaScript5[AREA046_SCRIPT_5_BYTES] = {164, 0,  10,  0,   80,  4,  1,   4, 64, 1,   64, 0, 10, 1,
                                            145, 0,  40,  159, 165, 2,  148, 5, 35, 159, 14, 0, 0,  0,
                                            95,  95, 166, 165, 0,   14, 0,   1, 0,  1,   64, 0};

u8 g_AreaScript6[AREA046_SCRIPT_6_BYTES] = {10,  0,   80,  4, 1,   4, 64, 1,   64, 0, 10, 1, 145, 0,
                                            40,  159, 165, 2, 148, 5, 35, 159, 14, 1, 1,  0, 95,  95,
                                            165, 0,   14,  0, 1,   0, 1,  64,  0,  0, 0,  0};

u8 g_AreaScript7[AREA046_SCRIPT_7_BYTES] = {161, 1, 145, 0, 40, 159, 160, 2, 255, 0, 0, 0};

u8* g_AreaScripts[AREA046_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6, g_AreaScript7};

u8 g_AreaScript14_0[AREA046_SCRIPT_14_0_BYTES] = {3, 2, 0, 1, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA046_SCRIPT_14_1_BYTES] = {195, 3, 4, 4};

u8 g_AreaScript14_2[AREA046_SCRIPT_14_2_BYTES] = {131, 5, 6, 6};

u8 g_AreaScript14_3[AREA046_SCRIPT_14_3_BYTES] = {
    201, 1,  13,  15,  5,  43,  0,   48,  161, 3,   227, 26,  56,  14,  33,  0,   0,   82, 227, 27,  14,  64,
    0,   0,  253, 162, 14, 49,  0,   0,   82,  161, 5,   228, 64,  72,  16,  24,  162, 28, 28,  28,  28,  161,
    9,   14, 16,  0,   0,  253, 162, 161, 12,  14,  83,  0,   0,   253, 228, 162, 28,  28, 161, 17,  32,  40,
    48,  56, 161, 20,  58, 161, 21,  14,  74,  0,   0,   253, 227, 36,  14,  75,  0,   0,  253, 162, 161, 24,
    228, 64, 72,  16,  24, 28,  162, 31,  31,  161, 26,  162, 31,  31,  161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_4[AREA046_SCRIPT_14_4_BYTES] = {
    13,  15, 5,  45, 0,  24, 161, 6,  28,  28,  28, 28,  161, 8,  148, 0,   20,  159, 161, 13, 28, 28,  162,
    161, 16, 32, 40, 48, 56, 227, 33, 162, 161, 18, 147, 0,   28, 159, 227, 34,  162, 145, 0,  28, 159, 162,
    238, 14, 11, 0,  1,  74, 161, 25, 238, 228, 42, 162, 31,  31, 31,  31,  161, 99,  239, 0,  0,  0};

u8 g_AreaScript14_5[AREA046_SCRIPT_14_5_BYTES] = {
    13,  17,  5,   45,  0,  16,  88,  162, 161, 4,  148, 0,   20,  159, 72,  64,  56,  14, 82,
    0,   0,   253, 227, 28, 162, 228, 161, 6,   76, 28,  28,  28,  162, 161, 8,   148, 0,  20,
    159, 162, 161, 13,  28, 28,  161, 15,  148, 0,  20,  159, 162, 161, 17,  147, 0,   28, 159,
    162, 161, 19,  145, 0,  28,  159, 161, 26,  31, 31,  31,  31,  161, 99,  239, 0,   0,  0};

u8 g_AreaScript14_6[AREA046_SCRIPT_14_6_BYTES] = {24, 227, 50, 98,  82,  228, 95,  95, 166, 165,
                                                  3,  227, 51, 140, 147, 159, 164, 0,  239, 0};

u8 g_AreaScript14_7[AREA046_SCRIPT_14_7_BYTES] = {24, 165, 0, 239};

u8 g_AreaScript14_8[AREA046_SCRIPT_14_8_BYTES] = {161, 2,  24, 227, 54, 98, 83,  96, 80,  14, 16,  0, 0, 253,
                                                  95,  95, 14, 1,   0,  0,  227, 55, 160, 3,  239, 0, 0, 0};

u8 g_AreaScript14_9[AREA046_SCRIPT_14_9_BYTES] = {161, 3, 239, 0};

u8* g_AreaScripts14[AREA046_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3,
                                                 g_AreaScript14_4, g_AreaScript14_5, g_AreaScript14_6, g_AreaScript14_7,
                                                 g_AreaScript14_8, g_AreaScript14_9};

u8 g_AreaCameraScript0[AREA046_CAMERA_SCRIPT_0_BYTES] = {232, 3,  13, 15, 5,  13, 0,   131, 162, 161,
                                                         2,   13, 15, 5,  43, 0,  131, 162, 239, 0};

u8* g_AreaCameraScripts[AREA046_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA046_SETUP_CHAIN_0_BYTES] = {240, 14, 4, 208, 0, 0, 2, 253, 208, 0, 0, 14, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA046_SETUP_CHAIN_1_BYTES] = {240, 14, 5, 208, 0, 0, 5, 253, 208, 0, 0, 15, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA046_SETUP_CHAIN_2_BYTES] = {240, 14, 5, 208, 0, 0, 6, 253, 208, 0, 0, 16, 254, 255, 0, 0};

u8 g_AreaSetupChain3[AREA046_SETUP_CHAIN_3_BYTES] = {240, 14, 5, 208, 0, 0, 7, 253, 208, 0, 0, 17, 254, 255, 0, 0};

u8 g_AreaSetupChain4[AREA046_SETUP_CHAIN_4_BYTES] = {240, 14, 5, 208, 0, 0, 8, 253, 208, 0, 0, 18, 254, 255, 0, 0};

u8 g_AreaSetupChain5[AREA046_SETUP_CHAIN_5_BYTES] = {240, 14, 5, 208, 0, 0, 9, 253, 208, 0, 0, 19, 254, 255, 0, 0};

u8 g_AreaSetupChain6[AREA046_SETUP_CHAIN_6_BYTES] = {208, 8, 128, 14, 208, 0, 0, 19, 255, 0, 0, 0};

u8 g_AreaSetupChain7[AREA046_SETUP_CHAIN_7_BYTES] = {241, 2,   60, 241, 11, 2,   208, 0,   0, 32, 253, 208, 0,   0,
                                                     32,  208, 8,  128, 14, 254, 253, 208, 0, 0,  33,  254, 255, 0};

u8 g_AreaSetupChain8[AREA046_SETUP_CHAIN_8_BYTES] = {208, 0, 0, 53, 208, 8, 128, 54, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA046_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4, g_AreaSetupChain5,
                                                   g_AreaSetupChain6, g_AreaSetupChain7, g_AreaSetupChain8};

Callback g_AreaAreaScripts[AREA046_AREA_SCRIPTS_COUNT] = {Area_StartScrollRoute0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[3],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       5,
                       4,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
