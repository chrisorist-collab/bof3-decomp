#include "logo/logo.h"

static void Logo_InitDisplay(void);

/* func_801CE760 */
MATCH void Logo_Init(s32 work_base, u32 disc_lba) { /* func_801CE760 */

    enum {
        SCRATCH_BYTES = 48
    };

    volatile u8 scratch[SCRATCH_BYTES];

    (void)scratch;
    g_LogoRingBuffer  = work_base + 0x2D00;
    g_LogoSliceBuffer = MEM_PTR(u32, work_base);
    D_801EB454        = 0;
    g_LogoVlcBufferA  = work_base + 0xA500;
    g_LogoVlcBufferB  = work_base + 0x10480;
    CdReadSync(0, 0);
    PadInit(0);
    Logo_InitDisplay();
    Logo_StartStream(disc_lba);
    Logo_FadeInAudio();
}

/* func_801CE7F4 */
MATCH static void Logo_InitDisplay(void) { /* func_801CE7F4 */
    DISPENV* disp;
    RECT     clip;
    s32      height;

    ResetGraph(0);
    SetDispMask(0);
    SetVideoMode(MODE_NTSC);
    height = SCREEN_HEIGHT;
    disp   = g_LogoDispEnvs;
    SetDefDispEnv(disp, 0, 0, SCREEN_WIDTH, height);
    disp++;
    SetDefDispEnv(disp, 0, SCREEN_HEIGHT, SCREEN_WIDTH, height);
    g_LogoDispEnvs[1].isrgb24 = 1;
    g_LogoDispEnvs[0].isrgb24 = 1;
    clip.w                    = 960;
    g_LogoDisplayBuffer       = 0;
    clip.x                    = 0;
    clip.y                    = 0;
    clip.h                    = 480;
    ClearImage(&clip, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    PutDispEnv(disp);
    SetDispMask(1);
}

/* func_801CE8DC */
MATCH void Logo_FlipDisplay(void) { /* func_801CE8DC */
    PutDispEnv(&g_LogoDispEnvs[g_LogoDisplayBuffer]);
    g_LogoDisplayBuffer ^= 1;
}
