/* area071: one source file; the bytes show no boundary inside this image. */
#include "area071_13.h"

#define AREA071_EXITS_BYTES           24
#define AREA071_UNK_2_C_BYTES         8
#define AREA071_SETUP_STREAM_BYTES    56
#define AREA071_SCRIPT_0_BYTES        4
#define AREA071_SCRIPT_1_BYTES        76
#define AREA071_SCRIPT_2_BYTES        16
#define AREA071_SCRIPT_3_BYTES        44
#define AREA071_SCRIPTS_COUNT         4
#define AREA071_SCRIPT_14_0_BYTES     8
#define AREA071_SCRIPT_14_1_BYTES     272
#define AREA071_SCRIPT_14_2_BYTES     296
#define AREA071_SCRIPTS_14_COUNT      3
#define AREA071_CAMERA_SCRIPT_0_BYTES 52
#define AREA071_CAMERA_SCRIPTS_COUNT  1
#define AREA071_AREA_SCRIPTS_COUNT    2

/* func_801F2C04 */
MATCH static void Area_SpawnLinkedEffect(void) {
    u8 actor_slot;

    actor_slot                  = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = actor_slot;
    if (actor_slot == GAME_NONE) {
        return;
    }
    g_SpawnedActors[actor_slot].header.flags          = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x3C;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].link = g_CurrentActor - g_Actors;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
}

/* func_801F2CF4 */
MATCH static void Area_BoumoreSpawnEffect25(void) {
    u8 index;

    index                       = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = index;
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags               = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x25;
    }
}

u8 g_AreaExits[AREA071_EXITS_BYTES] = {13, 141, 99, 0, 128, 49, 0, 4,  0, 2, 1, 0,
                                       47, 75,  65, 0, 0,   55, 0, 53, 1, 2, 3, 0};

u8 g_AreaUnk2C[AREA071_UNK_2_C_BYTES] = {25, 119, 131, 3, 1, 128, 1, 0};

u8 g_AreaSetupStream[AREA071_SETUP_STREAM_BYTES] = {
    240, 0, 3,  241, 2,  30, 7, 0, 68,  0, 3, 3, 0,   0,   0,   0, 4,  2, 0, 5,  0, 0,  1,  1,  0, 237, 0, 3,
    3,   1, 36, 1,   72, 4,  2, 0, 137, 0, 0, 3, 254, 254, 144, 0, 79, 0, 0, 30, 0, 97, 28, 25, 0, 16,  1, 255};

u8 g_AreaScript0[AREA071_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA071_SCRIPT_1_BYTES] = {
    161, 2,   13, 16,  0,   92,  0,  24,  235, 161, 3,   242, 1,   14,  162, 227, 4,   242, 1,
    14,  95,  95, 236, 217, 227, 5,  162, 161, 13,  155, 0,   55,  159, 161, 14,  147, 0,   55,
    159, 227, 9,  95,  162, 161, 16, 95,  147, 0,   55,  159, 162, 161, 18,  32,  81,  40,  81,
    14,  8,   0,  0,   227, 10,  95, 95,  162, 157, 0,   55,  159, 161, 22,  227, 11,  162, 255};

u8 g_AreaScript2[AREA071_SCRIPT_2_BYTES] = {198, 50, 20, 0, 201, 2, 195, 2, 0, 20, 0, 20, 2, 250, 9, 230};

u8 g_AreaScript3[AREA071_SCRIPT_3_BYTES] = {201, 2,  161, 20,  235, 161, 25, 222, 0, 161, 26,  222, 0,   161, 27,
                                            222, 0,  90,  162, 192, 0,   0,  0,   1, 193, 2,   2,   2,   2,   252,
                                            14,  95, 95,  196, 2,   0,   2,  0,   2, 2,   250, 95,  205, 230};

u8* g_AreaScripts[AREA071_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3};

u8 g_AreaScript14_0[AREA071_SCRIPT_14_0_BYTES] = {50, 0, 1, 0, 1, 0, 0, 0};

u8 g_AreaScript14_1[AREA071_SCRIPT_14_1_BYTES] = {
    161, 1,   200, 5,   130, 157, 0,   30,  159, 162, 161, 4,   13,  16,  0,   75,  0,   14,  72,  0,   0,   161, 5,
    147, 0,   30,  159, 161, 7,   56,  228, 227, 6,   162, 161, 9,   14,  49,  0,   0,   227, 7,   162, 161, 11,  200,
    3,   2,   162, 227, 8,   162, 155, 0,   30,  159, 95,  95,  95,  95,  14,  31,  0,   0,   82,  14,  3,   0,   0,
    82,  162, 161, 15,  228, 34,  40,  14,  31,  0,   0,   162, 161, 18,  228, 48,  57,  89,  235, 161, 19,  178, 3,
    233, 4,   0,   0,   64,  248, 0,   255, 0,   232, 1,   42,  232, 2,   42,  232, 1,   42,  232, 2,   44,  42,  232,
    3,   46,  232, 2,   47,  47,  232, 1,   42,  34,  25,  162, 161, 23,  14,  77,  0,   0,   253, 196, 2,   0,   128,
    0,   128, 161, 28,  192, 0,   0,   0,   1,   193, 2,   2,   2,   2,   252, 14,  178, 7,   95,  95,  178, 7,   235,
    195, 2,   0,   2,   0,   2,   2,   250, 63,  195, 0,   0,   0,   0,   0,   162, 193, 255, 255, 255, 83,  2,   251,
    28,  162, 161, 31,  200, 5,   2,   95,  14,  33,  0,   0,   83,  14,  5,   0,   0,   83,  2,   246, 2,   161, 32,
    147, 0,   30,  159, 14,  49,  0,   0,   84,  14,  5,   0,   0,   84,  14,  41,  0,   0,   84,  14,  5,   0,   0,
    84,  2,   236, 1,   162, 161, 34,  147, 0,   30,  159, 95,  95,  162, 161, 36,  14,  41,  0,   0,   82,  161, 37,
    228, 80,  227, 20,  14,  33,  0,   0,   82,  14,  5,   0,   0,   82,  162, 133, 205, 239, 0};

u8 g_AreaScript14_2[AREA071_SCRIPT_14_2_BYTES] = {
    147, 0,   30,  159, 227, 2,   95,  95,  181, 81,  180, 72,  227, 3,   162, 200, 5,   130, 157, 0,   30,  159, 161,
    4,   13,  17,  0,   73,  0,   161, 5,   147, 0,   30,  159, 161, 6,   147, 0,   30,  159, 162, 161, 8,   60,  162,
    161, 10,  200, 7,   130, 162, 161, 15,  200, 5,   2,   14,  85,  0,   0,   253, 161, 17,  56,  228, 48,  80,  40,
    80,  162, 238, 95,  14,  128, 0,   1,   161, 19,  238, 233, 4,   0,   0,   64,  248, 0,   255, 0,   178, 0,   232,
    1,   42,  232, 2,   42,  232, 1,   42,  232, 2,   44,  42,  232, 3,   46,  14,  129, 0,   1,   232, 2,   47,  47,
    235, 232, 1,   42,  14,  108, 0,   0,   235, 236, 232, 2,   161, 24,  218, 227, 12,  14,  101, 0,   0,   253, 72,
    228, 217, 14,  51,  0,   0,   82,  14,  7,   0,   0,   82,  14,  43,  0,   0,   82,  14,  7,   0,   0,   82,  2,
    236, 3,   95,  95,  228, 16,  82,  24,  82,  32,  82,  148, 0,   30,  159, 227, 13,  34,  24,  82,  14,  52,  0,
    0,   217, 148, 0,   30,  159, 227, 14,  217, 95,  95,  178, 7,   95,  146, 0,   30,  159, 95,  162, 95,  228, 148,
    0,   30,  159, 227, 15,  14,  9,   0,   1,   58,  24,  228, 217, 236, 162, 95,  95,  162, 161, 30,  145, 0,   30,
    159, 25,  14,  52,  0,   0,   227, 16,  95,  162, 228, 95,  14,  29,  0,   0,   82,  14,  1,   0,   0,   82,  227,
    17,  14,  29,  0,   0,   82,  162, 161, 33,  228, 82,  14,  29,  0,   0,   82,  14,  1,   0,   0,   82,  227, 18,
    162, 161, 35,  14,  93,  0,   0,   253, 162, 227, 19,  95,  228, 82,  162, 161, 38,  162, 216, 0};

u8* g_AreaScripts14[AREA071_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

u8 g_AreaCameraScript0[AREA071_CAMERA_SCRIPT_0_BYTES] = {
    161, 2,  232, 3,  242, 5,  22,  162, 161, 4,  13, 16, 0,  76, 0,  131, 162, 232, 2, 161, 12, 34,  26,  161, 19, 242,
    3,   38, 95,  95, 95,  95, 162, 95,  95,  95, 95, 95, 95, 95, 95, 232, 5,   73,  2, 255, 37, 162, 239, 0,   0,  0};

u8* g_AreaCameraScripts[AREA071_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

PORT(const)
Callback g_AreaAreaScripts[AREA071_AREA_SCRIPTS_COUNT] = {Area_SpawnLinkedEffect, Area_BoumoreSpawnEffect25};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       1,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
