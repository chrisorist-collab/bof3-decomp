/* area035: one source file; the bytes show no boundary inside this image. */
#include "area035_13.h"

#define AREA035_EXITS_BYTES           24
#define AREA035_SETUP_STREAM_BYTES    100
#define AREA035_SCRIPT_0_BYTES        4
#define AREA035_SCRIPT_1_BYTES        4
#define AREA035_SCRIPT_2_BYTES        8
#define AREA035_SCRIPT_3_BYTES        8
#define AREA035_SCRIPT_4_BYTES        8
#define AREA035_SCRIPT_5_BYTES        4
#define AREA035_SCRIPTS_COUNT         6
#define AREA035_SCRIPT_14_0_BYTES     4
#define AREA035_SCRIPT_14_1_BYTES     8
#define AREA035_SCRIPT_14_2_BYTES     12
#define AREA035_SCRIPT_14_3_BYTES     4
#define AREA035_SCRIPT_14_4_BYTES     48
#define AREA035_SCRIPT_14_5_BYTES     12
#define AREA035_SCRIPTS_14_COUNT      6
#define AREA035_CAMERA_SCRIPT_0_BYTES 12
#define AREA035_CAMERA_SCRIPTS_COUNT  1
#define AREA035_AREA_SCRIPTS_COUNT    4

static inline void Area_BeginChoiceScript(u8 choice) {
    ((Actor*)g_CurrentActor)->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    Game_SetScriptActive();
    g_ScriptVars[0]          = choice;
    g_ScenarioState.step     = 4;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 20;
}

/* func_801F2C04 */
MATCH static void Area_StartChoice1(void) {
    Area_BeginChoiceScript(1);
}

/* func_801F2C74 */
MATCH static void Area_StartChoice2(void) {
    Area_BeginChoiceScript(2);
}

/* func_801F2CE4 */
MATCH static void Area_StartChoice3(void) {
    Area_BeginChoiceScript(3);
}

/* func_801F2D54 */
MATCH static void Area_ClearInteractionAndActor(void) {
    ((Actor*)g_CurrentActor)->interaction_flags = (((Actor*)g_CurrentActor)->interaction_flags & 0xFE);
    *SELF(s8)                                   = 0;
}

u8 g_AreaExits[AREA035_EXITS_BYTES] = {2,  13, 115, 0, 0, 55, 0, 41, 1, 3, 4, 0,
                                       80, 55, 16,  0, 0, 25, 0, 59, 1, 3, 4, 0};

u8 g_AreaSetupStream[AREA035_SETUP_STREAM_BYTES] = {
    244, 0,   246, 8,   241, 2, 8,   112, 3,   25,  1, 1,   5, 60, 5, 54, 4,  2,  0,  217, 0,  35, 1, 0, 254,
    248, 246, 11,  241, 2,   6, 253, 254, 248, 245, 0, 0,   2, 0,  1, 1,  0,  22, 0,  54,  4,  2,  0, 9, 0,
    12,  5,   0,   0,   2,   0, 1,   1,   0,   20,  0, 52,  4, 2,  0, 9,  0,  12, 5,  0,   0,  2,  0, 1, 1,
    0,   20,  0,   50,  4,   2, 0,   9,   0,   12,  5, 144, 0, 75, 0, 0,  36, 0,  24, 76,  32, 0,  0, 0, 255};

u8 g_AreaScript0[AREA035_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA035_SCRIPT_1_BYTES] = {161, 3, 235, 255};

u8 g_AreaScript2[AREA035_SCRIPT_2_BYTES] = {202, 0, 161, 1, 160, 0, 230, 0};

u8 g_AreaScript3[AREA035_SCRIPT_3_BYTES] = {202, 1, 161, 2, 160, 0, 230, 0};

u8 g_AreaScript4[AREA035_SCRIPT_4_BYTES] = {202, 2, 161, 3, 160, 0, 230, 0};

u8 g_AreaScript5[AREA035_SCRIPT_5_BYTES] = {202, 3, 255, 0};

u8* g_AreaScripts[AREA035_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2,
                                            g_AreaScript3, g_AreaScript4, g_AreaScript5};

u8 g_AreaScript14_0[AREA035_SCRIPT_14_0_BYTES] = {242, 0, 1, 0};

u8 g_AreaScript14_1[AREA035_SCRIPT_14_1_BYTES] = {2, 7, 2, 2, 3, 0, 0, 0};

u8 g_AreaScript14_2[AREA035_SCRIPT_14_2_BYTES] = {140, 146, 97, 178, 4, 162, 161, 2, 200, 4, 130, 239};

u8 g_AreaScript14_3[AREA035_SCRIPT_14_3_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_4[AREA035_SCRIPT_14_4_BYTES] = {
    56, 161, 4,  178, 0,  145, 0, 40, 200, 7, 130, 227, 6,  156, 5, 35, 159, 14, 51, 0,   0,   82, 14,  7,
    0,  0,   82, 14,  43, 0,   0, 82, 14,  7, 0,   0,   82, 178, 1, 95, 95,  95, 95, 162, 161, 0,  239, 0};

u8 g_AreaScript14_5[AREA035_SCRIPT_14_5_BYTES] = {56, 161, 4, 145, 0, 40, 200, 7, 130, 161, 0, 239};

u8* g_AreaScripts14[AREA035_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3, g_AreaScript14_4, g_AreaScript14_5};

u8 g_AreaCameraScript0[AREA035_CAMERA_SCRIPT_0_BYTES] = {232, 2, 161, 3, 13, 63, 0, 55, 0, 131, 239, 0};

u8* g_AreaCameraScripts[AREA035_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

PORT(const)
Callback g_AreaAreaScripts[AREA035_AREA_SCRIPTS_COUNT] = {Area_StartChoice1, Area_StartChoice2, Area_StartChoice3,
                                                          Area_ClearInteractionAndActor};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[2],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       1,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
