#include "area189_13.h"

u16      D_801F6240[48] ALIGNED(4)   = {0x0000, 0x003C, 0x00A0, 0x0104, 0x0140, 0x0000, 0x696E, 0x6966, 0x006E, 0x0000,
                                        0xFF00, 0x0000, 0xFFFF, 0xFE00, 0x00FF, 0xFEFE, 0xFEFF, 0xFFFE, 0xFEFE, 0xFEFE,
                                        0xFEFE, 0xFEFE, 0xFEFD, 0xFDFE, 0xFEFE, 0xFEFC, 0xFCFF, 0xFFFE, 0xFEFB, 0xFBFF,
                                        0xFFFE, 0xFEFA, 0xFAFF, 0x00FE, 0xFFFF, 0x01FF, 0xFF01, 0x0101, 0x0809, 0x0017,
                                        0x4A00, 0x4180, 0x0100, 0x0007, 0x18E0, 0x0000, 0x0000, 0xFF44};
/* D_801F62A0 */
void*    g_AreaScripts[1] ALIGNED(4) = {(void*)g_AreaScripts};
/* D_801F62A4 */
Callback g_AreaSteps[2] ALIGNED(4)   = {(Callback)Area_StartEvent32, (Callback)Area_StartEvent32Step1};
/* D_801F62AC */
AreaLoad g_AreaLoad                  = {
    D_801F6285 + 0x13,
    NULL,
    g_AreaSteps,
    NULL,
    g_AreaScripts,
    NULL,
    NULL,
    NULL,
    D_801F6285 + 0x7,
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
u8 g_AreaReturnFacingJitters[4] ALIGNED(4) = {0xFF, 0x00, 0x01, 0x00};
