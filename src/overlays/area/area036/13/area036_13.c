/* area036: one source file; the bytes show no boundary inside this image. */
#include "area036_13.h"

#define AREA036_EXITS_BYTES        60
#define AREA036_UNK_2_C_BYTES      16
#define AREA036_SETUP_STREAM_BYTES 12
#define AREA036_SCRIPTS_COUNT      1
#define AREA036_SCRIPT_14_0_BYTES  4
#define AREA036_SCRIPT_14_1_BYTES  4
#define AREA036_SCRIPT_14_2_BYTES  56
#define AREA036_SCRIPT_14_3_BYTES  48
#define AREA036_SCRIPT_14_4_BYTES  48
#define AREA036_SCRIPT_14_5_BYTES  56
#define AREA036_SCRIPT_14_6_BYTES  52
#define AREA036_SCRIPT_14_7_BYTES  52
#define AREA036_SCRIPTS_14_COUNT   8
#define AREA036_AREA_SCRIPTS_COUNT 2

#include "overlays/area/shared/Area_EnterWyndiaTeleporter.inc.c"

#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

/* func_801F2C64 */
MATCH static s32 Area_TestStepTrigger(s32 x, s32 y) {
    return Area_StepIntoTrigger(x, y, 0x23);
}

/* func_801F2D18 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

static void Area_DrawLightPillar(s32* pos);

#include "overlays/area/shared/Area_DrawLinkedLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"

u8 g_AreaExits[AREA036_EXITS_BYTES] = {18, 21, 36,  0, 0,  74, 128, 6, 1,  2,  7,   0,  75, 6,  36, 0,  0,  19, 128, 21,
                                       1,  2,  3,   0, 72, 3,  36,  0, 0,  67, 128, 31, 1,  2,  3,  0,  66, 31, 36,  0,
                                       0,  71, 128, 3, 1,  2,  7,   0, 19, 28, 16,  0,  0,  46, 0,  53, 0,  2,  4,   0};

u8 g_AreaUnk2C[AREA036_UNK_2_C_BYTES] = {65, 3, 135, 2, 29, 3, 0, 0, 68, 2, 1, 3, 4, 128, 0, 0};

u8 g_AreaSetupStream[AREA036_SETUP_STREAM_BYTES] = {240, 12, 64, 224, 181, 0, 71, 0, 36, 0, 254, 255};

void* g_AreaScripts[AREA036_SCRIPTS_COUNT] = {g_AreaScripts};

u8 g_AreaScript14_0[AREA036_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA036_SCRIPT_14_1_BYTES] = {195, 3, 4, 5};

u8 g_AreaScript14_2[AREA036_SCRIPT_14_2_BYTES] = {130, 40,  13,  71,  128, 36, 0, 131, 95,  95,  95,  192, 0,  0,
                                                  0,   1,   193, 2,   2,   2,  2, 252, 15,  196, 2,   0,   32, 0,
                                                  0,   2,   250, 4,   195, 2,  0, 0,   0,   32,  2,   250, 4,  178,
                                                  0,   178, 1,   244, 6,   0,  8, 235, 222, 0,   239, 0,   0,  0};

u8 g_AreaScript14_3[AREA036_SCRIPT_14_3_BYTES] = {
    130, 40, 13, 70, 128, 35, 0, 131, 95, 95,  95, 87, 192, 0, 0,  0, 1,   193, 2,   2, 2, 2, 252, 15,
    196, 2,  0,  32, 0,   0,  2, 250, 4,  195, 2,  0,  0,   0, 32, 2, 250, 4,   244, 6, 0, 8, 235, 239};

u8 g_AreaScript14_4[AREA036_SCRIPT_14_4_BYTES] = {
    130, 40, 13, 70, 128, 37, 0, 131, 95, 95,  95, 95, 192, 0, 0,  0, 1,   193, 2,   2, 2, 2, 252, 15,
    196, 2,  0,  32, 0,   0,  2, 250, 4,  195, 2,  0,  0,   0, 32, 2, 250, 4,   244, 6, 0, 8, 235, 239};

u8 g_AreaScript14_5[AREA036_SCRIPT_14_5_BYTES] = {13, 71,  128, 36,  0,   244, 6,   0,   0,   40, 192, 0,   0, 0,
                                                  1,  193, 32,  32,  32,  178, 0,   244, 2,   0,  8,   196, 2, 0,
                                                  0,  0,   32,  2,   250, 4,   195, 2,   0,   32, 0,   0,   2, 250,
                                                  4,  193, 254, 254, 254, 2,   252, 15,  222, 1,  239, 0,   0, 0};

u8 g_AreaScript14_6[AREA036_SCRIPT_14_6_BYTES] = {
    13, 70, 128, 35, 0, 244, 6, 0,   0, 40, 192, 0, 0, 0, 1,   193, 32,  32,  32,  84,  244, 2,   0,  8,   196, 2,
    0,  0,  0,   32, 2, 250, 4, 195, 2, 0,  32,  0, 0, 2, 250, 4,   193, 254, 254, 254, 2,   252, 15, 222, 1,   239};

u8 g_AreaScript14_7[AREA036_SCRIPT_14_7_BYTES] = {
    13, 70, 128, 37, 0, 244, 6, 0,   0, 40, 192, 0, 0, 0, 1,   193, 32,  32,  32,  88,  244, 2,   0,  8,   196, 2,
    0,  0,  0,   32, 2, 250, 4, 195, 2, 0,  32,  0, 0, 2, 250, 4,   193, 254, 254, 254, 2,   252, 15, 222, 1,   239};

u8* g_AreaScripts14[AREA036_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3, g_AreaScript14_4, g_AreaScript14_5,
                                                 g_AreaScript14_6, g_AreaScript14_7};

PORT(const)
Callback g_AreaAreaScripts[AREA036_AREA_SCRIPTS_COUNT] = {Area_EnterWyndiaTeleporter, Area_ActorRunAreaStep};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[2],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       4,
                       1,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F3304 */
PORT(const)
Callback g_AreaModeHandlers[AREA036_MODE_HANDLERS_COUNT] = {Area_ActorSnapToGround, Area_DrawLinkedLightPillar};
