#include "area141_13.h"

#define AREA141_RYU_DREAM_SCRIPTS_COUNT              10
#define AREA141_RYU_DREAM_SCRIPTS_14_STREAM_BYTES    308
#define AREA141_RYU_DREAM_SCRIPTS_14_COUNT           16
#define AREA141_RYU_DREAM_CAMERA_SCRIPT_STREAM_BYTES 48
#define AREA141_RYU_DREAM_CAMERA_SCRIPTS_COUNT       4
#define AREA141_RYU_DREAM_SETUP_CHAIN_BYTES          60
#define AREA141_RYU_DREAM_SETUP_LISTS_COUNT          4
#define AREA141_RYU_DREAM_STEP_HANDLERS_COUNT        6

/* D_801F47F4 */
s8 g_AreaRyuDreamSetupStream[AREA141_RYU_DREAM_SETUP_STREAM_BYTES] ALIGNED(4) = {
    1,    -1,   1,    48,  61,   9,    -115, 0,    -128, 95,  -128, 50,   1,    4,    4,    0,   40,   9,    -115, 0,
    0,    73,   -128, 10,  1,    4,    7,    0,    33,   49,  -114, 0,    0,    86,   -128, 39,  0,    4,    7,    0,
    33,   50,   -114, 0,   0,    86,   -128, 39,   0,    4,   7,    0,    33,   51,   -114, 0,   0,    86,   -128, 39,
    0,    4,    7,    0,   33,   52,   -114, 0,    0,    86,  -128, 39,   0,    4,    7,    0,   10,   26,   -115, 0,
    -128, 95,   -128, 65,  0,    2,    4,    0,    10,   27,  -115, 0,    -128, 95,   -128, 65,  0,    2,    4,    0,
    63,   38,   -115, 0,   -128, 10,   -128, 11,   0,    4,   4,    0,    63,   39,   -115, 0,   -128, 10,   -128, 11,
    0,    4,    4,    0,   63,   62,   -115, 0,    -128, 10,  -128, 41,   0,    4,    4,    0,   63,   63,   -115, 0,
    -128, 10,   -128, 41,  0,    4,    4,    0,    9,    25,  -115, 0,    -128, 95,   -128, 65,  0,    4,    4,    0,
    9,    26,   -115, 0,   -128, 95,   -128, 65,   0,    4,   4,    0,    9,    27,   -115, 0,   -128, 95,   -128, 65,
    0,    4,    4,    0,   9,    28,   -115, 0,    -128, 95,  -128, 65,   0,    4,    4,    0,   -16,  0,    14,   -15,
    2,    20,   3,    2,   113,  0,    1,    1,    5,    95,  0,    0,    4,    2,    0,    65,  -1,   -1,   1,    -32,
    24,   0,    0,    0,   0,    81,   -3,   -2,   -2,   -16, 8,    0,    48,   0,    24,   0,   3,    3,    5,    56,
    5,    7,    6,    0,   0,    9,    -64,  0,    0,    1,   -2,   -16,  8,    1,    48,   0,   24,   0,    3,    3,
    5,    95,   5,    45,  6,    0,    0,    9,    -64,  1,   0,    1,    48,   0,    24,   0,   3,    3,    5,    63,
    5,    50,   6,    0,   0,    9,    -64,  2,    0,    1,   -15,  12,   122,  -32,  24,   0,   2,    0,    0,    81,
    -2,   -15,  12,   123, -32,  24,   0,    3,    0,    0,   81,   -2,   -15,  12,   124,  -32, 24,   0,    4,    0,
    0,    81,   -2,   -32, 24,   1,    34,   1,    50,   83,  -2,   -16,  8,    2,    48,   0,   24,   0,    3,    3,
    5,    7,    5,    41,  6,    0,    0,    9,    -64,  3,   0,    1,    -32,  24,   0,    1,   0,    0,    81,   -32,
    24,   1,    10,   1,   26,   83,   -2,   -112, 0,    75,  0,    5,    10,   5,    55,   100, 25,   3,    0,    0,
    -112, 0,    75,   0,   5,    64,   5,    36,   -107, 38,  0,    0,    0,    -112, 0,    75,  0,    5,    64,   5,
    64,   -106, 32,   0,   0,    0,    -1,   0,    -1,   0,   0,    0,    -95,  2,    -21,  -29, 10,   63,   62,   -29,
    11,   14,   20,   1,   0,    83,   14,   1,    1,    0,   83,   14,   21,   1,    0,    83,  14,   1,    1,    0,
    83,   -29,  12,   -56, 7,    -126, 88,   -94,  -95,  5,   -56,  5,    2,    -29,  13,   14,  5,    1,    1,    26,
    56,   -28,  -120, -96, 0,    -26,  0,    0,    -64,  5,   5,    5,    0,    -121, -94,  -95, 3,    14,   89,   0,
    0,    -29,  16,   14,  54,   0,    0,    83,   56,   -28, 83,   -120, 13,   70,   -128, 15,  0,    -121, -94,  -95,
    5,    99,   82,   -28, 82,   100,  82,   -28,  82,   -29, 17,   -94,  -95,  8,    -120, -51, -26,  0,    0,    0,
    -64,  5,    5,    5,   0,    -95,  6,    -121, -94,  -29, 18,   -94,  -120, -51,  -26,  0,   -64,  5,    5,    5,
    0,    -121, -29,  19,  -94,  -95,  2,    99,   82,   -28, 82,   100,  82,   -28,  82,   -56, 7,    2,    -29,  20,
    99,   82,   -28,  82,  100,  82,   -28,  82,   2,    -8,  1,    -120, -51,  -96,  0,    -26, 14,   109,  0,    0,
    -64,  5,    5,    5,   0,    -38,  -29,  21,   -94,  -95, 2,    14,   85,   0,    0,    95,  14,   86,   0,    0,
    83,   14,   85,   0,   2,    10,   83,   14,   87,   0,   0,    83,   14,   85,   0,    2,   10,   83,   -29,  23,
    -94,  14,   105,  0,   0,    -120, -51,  -26,  -64,  5,   5,    5,    1,    14,   105,  0,   0,    57,   25,   -95,
    3,    -121, 95,   40,  -28,  -56,  4,    -126, -94,  -29, 24,   -56,  1,    -126, 95,   95,  99,   82,   -28,  82,
    100,  82,   -28,  82,  2,    -8,   1,    -29,  25,   14,  9,    0,    1,    -34,  2,    -96, 0,    -51,  -26,  0,
    -64,  5,    5,    5,   0,    -121, -29,  26,   -94,  -95, 2,    14,   1,    0,    0,    95,  -29,  27,   -94,  -95,
    4,    14,   0,    0,   0,    -29,  28,   -94,  -120, -51, -96,  0,    -26,  0,    0,    0,   -64,  5,    5,    5,
    1,    -95,  3,    14,  5,    1,    1,    57,   -34,  3,   -14,  5,    16,   -28,  42,   -94, -56,  1,    2,    -95,
    5,    -120, -51,  -96, 0,    -26,  0,    0,    -64,  5,   5,    5,    0,    14,   2,    0,   0,    -121, -29,  29,
    -94,  -95,  2,    14,  3,    0,    0,    83,   14,   2,   0,    0,    83,   14,   4,    0,   0,    83,   14,   2,
    0,    0,    83,   2,   -20,  1,    -29,  30,   -120, -51, -96,  0,    -26,  0,    0,    0};
/* D_801F4B10 */
void* g_AreaRyuDreamScripts[AREA141_RYU_DREAM_SCRIPTS_COUNT] ALIGNED(4) = {
    (void*)((u8*)g_AreaRyuDreamSetupStream + 0x198), (void*)((u8*)g_AreaRyuDreamSetupStream + 0x19C),
    (void*)((u8*)g_AreaRyuDreamSetupStream + 0x1D4), (void*)((u8*)g_AreaRyuDreamSetupStream + 0x208),
    (void*)((u8*)g_AreaRyuDreamSetupStream + 0x218), (void*)((u8*)g_AreaRyuDreamSetupStream + 0x240),
    (void*)((u8*)g_AreaRyuDreamSetupStream + 0x274), (void*)((u8*)g_AreaRyuDreamSetupStream + 0x2A8),
    (void*)((u8*)g_AreaRyuDreamSetupStream + 0x2CC), (void*)((u8*)g_AreaRyuDreamSetupStream + 0x2EC)};
/* D_801F4B38 */
u8 g_AreaRyuDreamScripts14Stream[AREA141_RYU_DREAM_SCRIPTS_14_STREAM_BYTES] ALIGNED(4) = {
    0x01, 0x07, 0x00, 0x00, 0x01, 0x07, 0x01, 0x00, 0x31, 0x07, 0x02, 0x00, 0x01, 0x07, 0x03, 0x00, 0x01, 0x07, 0x04,
    0x00, 0x01, 0x07, 0x05, 0x00, 0x01, 0x07, 0x06, 0x00, 0x01, 0x07, 0x07, 0x00, 0xA0, 0x00, 0xEB, 0x0D, 0x5F, 0x80,
    0x0A, 0x80, 0x0E, 0x4B, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x01, 0xC6, 0x80, 0x80, 0x80, 0xC5, 0x81, 0xEB, 0xA1,
    0x01, 0xC6, 0x04, 0x04, 0x04, 0x02, 0xFC, 0x0F, 0x03, 0x00, 0x5F, 0x5F, 0x18, 0xE4, 0x54, 0xC8, 0x03, 0x82, 0x64,
    0x57, 0xE4, 0x57, 0x63, 0x57, 0xE4, 0x57, 0x02, 0xF8, 0x01, 0x58, 0xC8, 0x07, 0x02, 0x64, 0x57, 0xE4, 0x57, 0x63,
    0x57, 0xE4, 0x57, 0x02, 0xF8, 0x01, 0x91, 0x00, 0x28, 0x9F, 0xA2, 0xC8, 0x01, 0x82, 0xA1, 0x03, 0xC8, 0x07, 0x02,
    0xA1, 0x04, 0x91, 0x00, 0x28, 0x9F, 0xA1, 0x05, 0xC8, 0x01, 0x82, 0xA1, 0x00, 0xD8, 0x91, 0x00, 0x28, 0xE3, 0x0E,
    0xEF, 0x00, 0x00, 0xA0, 0x00, 0xE8, 0x02, 0xA1, 0x02, 0xDE, 0x01, 0x10, 0xA2, 0xA1, 0x04, 0x94, 0x05, 0x23, 0x9F,
    0xC8, 0x05, 0x82, 0xA2, 0xA1, 0x07, 0x91, 0x00, 0x28, 0x9F, 0xA1, 0x08, 0xC8, 0x01, 0x02, 0x63, 0x52, 0xE4, 0x52,
    0x64, 0x52, 0xE4, 0x52, 0xA0, 0x00, 0xD8, 0x00, 0x00, 0xA0, 0x00, 0xA1, 0x01, 0xC8, 0x03, 0x82, 0xA2, 0xA1, 0x00,
    0xEF, 0x00, 0xA0, 0x00, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x82, 0x48, 0x0D, 0x5F, 0x80, 0x32, 0x80, 0x83, 0xA1, 0x01,
    0x91, 0x00, 0x28, 0x9F, 0xC8, 0x04, 0x82, 0xE3, 0x16, 0xA2, 0x63, 0x52, 0xE4, 0x52, 0x64, 0x52, 0xE4, 0x52, 0x02,
    0xF8, 0x01, 0xA1, 0x03, 0x63, 0x52, 0xE4, 0x52, 0x64, 0x52, 0xE4, 0x52, 0xA1, 0x04, 0x91, 0x00, 0x28, 0x9F, 0xD9,
    0xC8, 0x00, 0x82, 0xA1, 0x00, 0xEF, 0x00, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x00, 0xC1, 0x01, 0x01, 0x01, 0x50,
    0x02, 0xFB, 0x0E, 0xC2, 0x01, 0x01, 0x01, 0x50, 0x02, 0xFB, 0x0E, 0xCD, 0xE3, 0x08, 0xEF, 0x00, 0x00, 0x00, 0xA0,
    0x00, 0xA1, 0x01, 0xC8, 0x05, 0x02, 0xA2, 0xA1, 0x00, 0xEF, 0x00, 0xA0, 0x00, 0xA1, 0x01, 0xC8, 0x03, 0x02, 0xA2,
    0xA1, 0x00, 0xEF, 0x00};
/* D_801F4C6C */
u8* g_AreaRyuDreamScripts14[AREA141_RYU_DREAM_SCRIPTS_14_COUNT] = {
    (u8*)g_AreaRyuDreamScripts14Stream,         (u8*)g_AreaRyuDreamScripts14Stream + 0x4,
    (u8*)g_AreaRyuDreamScripts14Stream + 0x8,   (u8*)g_AreaRyuDreamScripts14Stream + 0xC,
    (u8*)g_AreaRyuDreamScripts14Stream + 0x10,  (u8*)g_AreaRyuDreamScripts14Stream + 0x14,
    (u8*)g_AreaRyuDreamScripts14Stream + 0x18,  (u8*)g_AreaRyuDreamScripts14Stream + 0x1C,
    (u8*)g_AreaRyuDreamScripts14Stream + 0x20,  (u8*)g_AreaRyuDreamScripts14Stream + 0x80,
    (u8*)g_AreaRyuDreamScripts14Stream + 0x88,  (u8*)g_AreaRyuDreamScripts14Stream + 0xB4,
    (u8*)g_AreaRyuDreamScripts14Stream + 0xC0,  (u8*)g_AreaRyuDreamScripts14Stream + 0x100,
    (u8*)g_AreaRyuDreamScripts14Stream + 0x11C, (u8*)g_AreaRyuDreamScripts14Stream + 0x128};
/* D_801F4CAC */
u8 g_AreaRyuDreamCameraScriptStream[AREA141_RYU_DREAM_CAMERA_SCRIPT_STREAM_BYTES] ALIGNED(4) = {
    0xE8, 0x02, 0xA1, 0x01, 0xDE, 0x01, 0xE3, 0x0F, 0xA2, 0xEF, 0x00, 0x00, 0xEF, 0x00, 0x00, 0x00,
    0xA0, 0x00, 0xE8, 0x04, 0x0D, 0x34, 0x00, 0x32, 0x80, 0x83, 0xA2, 0xD8, 0xA0, 0x00, 0xE8, 0x04,
    0xF2, 0x05, 0x18, 0xA2, 0xA1, 0x02, 0xF2, 0x01, 0x18, 0xA0, 0x00, 0xF0, 0xD8, 0x00, 0x00, 0x00};
/* D_801F4CDC */
u8* g_AreaRyuDreamCameraScripts[AREA141_RYU_DREAM_CAMERA_SCRIPTS_COUNT] = {
    (u8*)g_AreaRyuDreamCameraScriptStream, (u8*)g_AreaRyuDreamCameraScriptStream + 0xC,
    (u8*)g_AreaRyuDreamCameraScriptStream + 0x10, (u8*)g_AreaRyuDreamCameraScriptStream + 0x1C};
/* D_801F4CEC */
u8 g_AreaRyuDreamSetupChain[AREA141_RYU_DREAM_SETUP_CHAIN_BYTES] ALIGNED(4) = {
    0xD0, 0x00, 0x00, 0x00, 0xD0, 0x08, 0x80, 0x39, 0xFF, 0x00, 0x00, 0x00, 0xD0, 0x00, 0x00,
    0x01, 0xD0, 0x08, 0x80, 0x39, 0xFF, 0x00, 0x00, 0x00, 0xF1, 0x0C, 0x7A, 0xD0, 0x00, 0xFF,
    0xFF, 0xD0, 0x08, 0x80, 0x39, 0xFD, 0xD0, 0x00, 0x00, 0x04, 0xFE, 0xFF, 0x00, 0x00, 0xF1,
    0x0C, 0x7D, 0xD0, 0x00, 0x00, 0x02, 0xFD, 0xD0, 0x00, 0x00, 0x07, 0xFE, 0xFF, 0x00, 0x00};
/* D_801F4D28 */
u8* g_AreaRyuDreamSetupLists[AREA141_RYU_DREAM_SETUP_LISTS_COUNT] = {
    (u8*)g_AreaRyuDreamSetupChain, (u8*)g_AreaRyuDreamSetupChain + 0xC, (u8*)g_AreaRyuDreamSetupChain + 0x18,
    (u8*)g_AreaRyuDreamSetupChain + 0x2C};
/* D_801F4D38 */
PORT(const)
Callback g_AreaRyuDreamStepHandlers[AREA141_RYU_DREAM_STEP_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Area_RyuDreamAnswerRoute,     (Callback)UI_MessageClear,
    (Callback)Area_RyuDreamShadeOff,        (Callback)Area_WalkToColumn69,
    (Callback)Area_RyuDreamUpdateShadeDown, (Callback)Area_RyuDreamUpdateShadeUp};
/* D_801F4D50 */
AreaLoad g_AreaLoad = {
    g_AreaRyuDreamSetupStream + 0xC4,
    g_AreaRyuDreamSetupLists,
    g_AreaRyuDreamStepHandlers,
    NULL,
    g_AreaRyuDreamScripts,
    g_AreaRyuDreamScripts14,
    &g_AreaRyuDreamScripts14[8],
    g_AreaRyuDreamCameraScripts,
    g_AreaRyuDreamSetupStream + 0x4,
    NULL,
    NULL,
    NULL,
    15,
    0,
    0,
    0,
    g_AreaRyuDreamStepHandlers,
    NULL,
    &g_AreaRyuDreamStepHandlers[2],
    Area_RyuDreamInitCells,
};
/* D_801F4D94 */
u8 g_AreaRyuDreamCellRuns[AREA141_CELL_RUN_COUNT][AREA141_CELL_RUN_BYTES] ALIGNED(4) = {
    {0x3C, 0x09, 0x04, 0x00, 0xC0},
    {0x3D, 0x09, 0x04, 0x00, 0xA1},
    {0x37, 0x31, 0x04, 0x10, 0x00},
    {0x38, 0x31, 0x04, 0x10, 0x00},
    {0x3F, 0x29, 0x84, 0x10, 0x00},
    {0x3F, 0x29, 0x84, 0x10, 0x00},
    {0x3F, 0x3B, 0x84, 0x10, 0x00},
    {0x3F, 0x3C, 0x84, 0x10, 0x00},
};
/* D_801F4DBC */
u8 g_AreaRyuDreamBridgeCellRun[AREA141_BRIDGE_CELL_RUN_BYTES] ALIGNED(4) = {0x09, 0x2F, 0x84, 0x10,
                                                                            0x00, 0x00, 0x00, 0x00};
