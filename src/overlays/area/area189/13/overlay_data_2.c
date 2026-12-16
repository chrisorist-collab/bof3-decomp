#include "area189_13.h"

/* D_801F6240 */
u16 g_AreaDesertMapSkyEdgesX[AREA189_SKY_EDGE_COUNT] ALIGNED(4)                        = {0, 60, 160, 260, 320};
/* D_801F624C */
u8  g_AreaDesertMapSkyEdgesY[AREA189_SKY_EDGE_COUNT] ALIGNED(4)                        = {110, 105, 102, 105, 110};
/* D_801F6254 */
s8  g_AreaDesertMapSkyTints[AREA189_SKY_TINT_COUNT][AREA189_SKY_TINT_CHANS] ALIGNED(4) = {
    {0,  -1, 0 },
    {0,  -1, -1},
    {0,  -2, -1},
    {0,  -2, -2},
    {-1, -2, -2},
    {-1, -2, -2},
    {-2, -2, -2},
    {-2, -2, -2},
    {-3, -2, -2},
    {-3, -2, -2},
    {-4, -2, -1},
    {-4, -2, -1},
    {-5, -2, -1},
    {-5, -2, -1},
    {-6, -2, -1},
    {-6, -2, 0 },
};
/* D_801F6284 */
Step2 g_AreaDesertMapTwinkleOffsets[AREA189_TWINKLE_COUNT] ALIGNED(4) = {
    {-1, -1},
    {-1, 1 },
    {1,  -1},
    {1,  1 }
};
/* D_801F628C */
static u8 s_AreaDesertMapExits[AREA189_EXIT_BYTES] ALIGNED(4) = {
    0x09, 0x08, 0x17, 0x00, 0x00, 0x4A, 0x80, 0x41, 0x00, 0x01, 0x07, 0x00,
};
/* D_801F6298 */
static u8 s_AreaDesertMapSetupStream[AREA189_SETUP_BYTES] ALIGNED(4) = {
    0xE0, 0x18, 0x00, 0x00, 0x00, 0x00, 0x44, 0xFF,
};
/* D_801F62A0 */
void* g_AreaScripts[AREA189_SCRIPT_COUNT] ALIGNED(4) = {(void*)g_AreaScripts};
/* D_801F62A4 */
PORT(const)
Callback g_AreaSteps[AREA189_STEP_COUNT] ALIGNED(4) = {(Callback)Area_StartEvent32, (Callback)Area_StartEvent32Step1};
/* D_801F62AC */
AreaLoad g_AreaLoad                                 = {
    s_AreaDesertMapSetupStream,
    NULL,
    g_AreaSteps,
    NULL,
    g_AreaScripts,
    NULL,
    NULL,
    NULL,
    s_AreaDesertMapExits,
    NULL,
    NULL,
    NULL,
    0,
    0,
    0,
    0,
    g_AreaSteps,
    NULL,
    NULL,
    Area_DesertMapInit,
};
/* D_801F62F0 */
u8 g_AreaReturnFacingJitters[AREA189_RETURN_JITTER_COUNT] ALIGNED(4) = {0xFF, 0x00, 0x01, 0x00};
