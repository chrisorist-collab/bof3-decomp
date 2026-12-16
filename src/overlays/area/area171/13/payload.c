#include "area171_13.h"

#define AREA171_EXITS_BYTES         168
#define AREA171_UNK_2_C_BYTES       56
#define AREA171_SETUP_STREAM_BYTES  124
#define AREA171_SCRIPT_0_BYTES      4
#define AREA171_SCRIPT_1_BYTES      12
#define AREA171_SCRIPTS_COUNT       2
#define AREA171_SCRIPT_14_0_BYTES   8
#define AREA171_SCRIPT_14_1_BYTES   8
#define AREA171_SCRIPT_14_2_BYTES   4
#define AREA171_SCRIPTS_14_COUNT    3
#define AREA171_SETUP_CHAIN_0_BYTES 20
#define AREA171_SETUP_LISTS_COUNT   1
#define AREA171_STEPS_COUNT         3

/* D_801F3F5C */
PORT(const)
Callback g_AreaPlantRoomDoorStepHandlers[AREA171_PLANT_ROOM_DOOR_STEP_HANDLERS_COUNT] = {
    Area_StartEntryCell, Area_PlantDoorWait, Area_PlantDoorOpen, Area_PlantDoorWaitAway, Area_PlantDoorClose};

/* D_801F3F70 */
u8 g_AreaPlantRoomDoorSpawns[AREA171_PLANT_ROOM_DOOR_SPAWNS_BYTES] = {0, 251, 128, 255, 128, 255, 0,  0,  1, 1,
                                                                      3, 0,   1,   11,  1,   33,  24, 37, 0, 0};

/* D_801F3F84 */
u8 g_AreaPlantRoomDoorSigns[AREA171_PLANT_ROOM_DOOR_SIGNS_BYTES] = {1, 255, 0, 0};
/* D_801F3F88 */
u8 g_AreaPlantPulseShades[AREA171_PLANT_PULSE_SHADES_BYTES]      = {0, 1, 2, 1};

u8 g_AreaExits[AREA171_EXITS_BYTES] = {
    24, 8,  168, 0, 0,   7,  128, 37,  1, 2, 3, 0, 1,  11,  171, 0, 0,   30, 128, 41, 1, 2, 7,  0,
    31, 41, 171, 0, 0,   2,  128, 11,  1, 2, 3, 0, 24, 37,  171, 0, 0,   7,  128, 44, 1, 2, 7,  0,
    8,  44, 171, 0, 0,   25, 128, 37,  1, 2, 3, 0, 1,  33,  171, 0, 0,   61, 128, 95, 1, 2, 7,  0,
    62, 95, 171, 0, 0,   2,  128, 33,  1, 2, 3, 0, 12, 73,  171, 0, 128, 44, 0,   14, 0, 2, 17, 0,
    44, 15, 171, 0, 128, 12, 0,   74,  0, 2, 5, 0, 28, 73,  171, 0, 128, 58, 0,   14, 0, 2, 17, 0,
    58, 15, 171, 0, 128, 28, 0,   74,  0, 2, 5, 0, 1,  115, 171, 0, 0,   59, 128, 46, 1, 2, 23, 0,
    60, 46, 171, 0, 0,   2,  128, 115, 1, 2, 3, 0, 1,  75,  172, 0, 0,   32, 128, 5,  1, 2, 23, 0};

u8 g_AreaUnk2C[AREA171_UNK_2_C_BYTES] = {41, 2, 1,   2,  1, 128, 0, 0,   44, 2,   1,  2,  1, 128, 0,  0,   57, 2,   1,
                                         2,  1, 128, 0,  0, 60,  2, 1,   2,  100, 20, 0,  0, 40,  12, 135, 2,  101, 8,
                                         0,  0, 57,  34, 1, 2,   1, 128, 0,  0,   28, 73, 1, 2,   0,  192, 2,  0};

u8 g_AreaSetupStream[AREA171_SETUP_STREAM_BYTES] = {
    240, 8,  0,   224, 112, 0,   0,   0,   0,   0,   224, 24,  0,  0,   0,  1,   43, 254, 240, 8,  2,
    224, 24, 0,   1,   0,   1,   43,  241, 12,  115, 0,   2,   96, 0,   3,  3,   1,  2,   5,   33, 4,
    2,   0,  8,   255, 255, 1,   254, 254, 240, 8,   3,   224, 24, 0,   2,  0,   1,  43,  224, 24, 0,
    0,   0,  0,   54,  254, 144, 0,   75,  0,   0,   33,  0,   95, 134, 28, 0,   0,  0,   144, 0,  75,
    0,   0,  35,  0,   88,  135, 26,  0,   0,   0,   144, 0,   75, 0,   0,  6,   0,  91,  136, 47, 2,
    0,   0,  144, 0,   75,  0,   0,   54,  0,   34,  137, 53,  1,  0,   0,  255, 0,  0,   0};

u8 g_AreaScript0[AREA171_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA171_SCRIPT_1_BYTES] = {3, 1, 202, 0, 255, 14, 1, 0, 0, 253, 230, 0};

u8* g_AreaScripts[AREA171_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaScript14_0[AREA171_SCRIPT_14_0_BYTES] = {3, 7, 128, 128, 0, 1, 1, 0};

u8 g_AreaScript14_1[AREA171_SCRIPT_14_1_BYTES] = {227, 3, 147, 0, 40, 159, 239, 0};

u8 g_AreaScript14_2[AREA171_SCRIPT_14_2_BYTES] = {239, 0, 0, 0};

u8* g_AreaScripts14[AREA171_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

u8 g_AreaSetupChain0[AREA171_SETUP_CHAIN_0_BYTES] = {241, 11,  4,   208, 0,   0,  5,   253, 208, 0,
                                                     255, 255, 208, 8,   128, 55, 254, 255, 0,   0};

u8* g_AreaSetupLists[AREA171_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PORT(const)
Callback g_AreaSteps[AREA171_STEPS_COUNT] = {Area_AnswerStartInn, Area_PlantRoomCheckMomoOrRyu,
                                             Area_PlantRoomSpawnBarrier};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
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
                       13,
                       6,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[1],
                       Area_ClearCellEventFlag};

/* D_801F4188 */
TriggerBox g_AreaPlantRoomTriggerBoxes[AREA171_PLANT_ROOM_TRIGGER_BOXES_COUNT] = {
    {8, 3, 18, 4, 7},
    {8, 7, 18, 8, 3}
};
