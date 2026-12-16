#include "area169_13.h"

#define AREA169_EXITS_BYTES        96
#define AREA169_SETUP_STREAM_BYTES 64
#define AREA169_SCRIPT_COUNT       1

/* D_801F3A90 */
PORT(const)
Callback g_AreaHealDoorStepHandlers[AREA169_DOOR_STEP_COUNT] = {Area_HealDoorStart, Area_ActorAdvanceWhenPartyNear,
                                                                Area_SlideScreenX, Area_ActorAdvanceWhenPartyAway,
                                                                Area_SlideScreenDown16};

/* D_801F3AA4 */
u8 g_AreaHealDoorSpawns[AREA169_DOOR_SPAWNS_BYTES]          = {128, 255, 128, 255, 5, 28, 1, 31};
/* D_801F3AAC */
u8 g_AreaHealDoorQuadScales[AREA169_DOOR_QUAD_SCALES_BYTES] = {1, 255, 0, 0};
/* D_801F3AB0 */
u8 g_AreaPlantPulseShades[AREA169_PLANT_PULSE_SHADES]       = {0, 1, 2, 1};

u8 g_AreaExits[AREA169_EXITS_BYTES] = {
    31, 8,  168, 0, 0,   15, 128, 3,  1, 2, 3, 0, 3, 12, 169, 0, 128, 5,  0,   29, 0, 2, 5,  0,
    5,  28, 169, 0, 128, 3,  0,   11, 0, 2, 1, 0, 1, 31, 169, 0, 0,   18, 128, 56, 1, 2, 7,  0,
    19, 56, 169, 0, 0,   2,  128, 31, 1, 2, 3, 0, 1, 56, 169, 0, 0,   33, 128, 31, 1, 2, 23, 0,
    34, 31, 169, 0, 0,   2,  128, 56, 1, 2, 3, 0, 4, 60, 170, 0, 128, 44, 0,   3,  0, 2, 5,  0};

u8 g_AreaSetupStream[AREA169_SETUP_STREAM_BYTES] = {
    240, 8,  0, 224, 112, 0,   0,   0,  0, 0, 254, 240, 8,  1,   224, 24,  0,  0, 0,   0,  59, 224,
    24,  0,  1, 0,   1,   59,  224, 24, 0, 0, 0,   0,   84, 254, 144, 0,   75, 0, 0,   28, 0,  29,
    128, 24, 2, 0,   0,   144, 0,   75, 0, 0, 21,  0,   10, 151, 250, 255, 0,  0, 255, 0};

void* g_AreaScripts[AREA169_SCRIPT_COUNT] = {g_AreaScripts};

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
TriggerBox g_AreaHealRoomTriggerBoxes[AREA169_TRIGGER_BOX_COUNT] = {
    {7, 3, 26, 4, 7},
    {7, 7, 26, 8, 3}
};
