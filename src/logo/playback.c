#include "logo/logo.h"

static void Logo_WaitFrame(void);

static void Logo_FadeOutAudio(void);

/* func_801CEA98 */
MATCH static s32 Logo_DrawFrame(void) { /* func_801CEA98 */
    u32* vlc_data;
    u32* frame;
    u32* next_buf;
    s32  ret;
    s32  y;
    s32  i;
    s32  size;
    s32  next;

    y = (g_LogoDisplayBuffer != 0) ? 0xF0 : 0;
    i = 0x100000;
    while (StGetNext(&vlc_data, &frame) != 0) {
        if (--i == 0) {
            return 1;
        }
    }
    size               = frame[2];
    g_LogoSliceRect.w  = 24;
    g_LogoCurrentFrame = g_LogoNextFrame;
    ret                = ((u32)g_LogoCurrentFrame >= 0xDC);
    g_LogoSliceRect.x  = 0;
    g_LogoSliceRect.y  = y;
    g_LogoSliceRect.h  = 240;
    g_LogoNextFrame    = size;
    DecDCTReset(1);
    DecDCTin(((u32**)&g_LogoVlcBufferA)[g_LogoVlcBufferIndex], 1);
    DecDCTout(g_LogoSliceBuffer, 2880);
    next                 = (g_LogoVlcBufferIndex == 0);
    next_buf             = ((u32**)&g_LogoVlcBufferA)[next];
    g_LogoVlcBufferIndex = next;
    DecDCTvlc(vlc_data, next_buf);
    StFreeRing(vlc_data);
    if (((u32)(g_LogoCurrentFrame - 0xAD)) >= 0x52) {
        Logo_WaitFrame();
    }
    VSync(2);
    Logo_FlipDisplay();
    return ret;
}

/* Unlifted post-main companions; signatures follow their call sites. */

/* func_801CEBFC */
MATCH static void Logo_StopStream(void) { /* func_801CEBFC */
    Logo_FadeOutAudio();
    StUnSetRing();
    CdReady(0, 0);
    CdGetSector(MEM_PTR(void, g_LogoVlcBufferA), 0x200);
    g_LogoCDStopMode = 0x80;
    while (CdControlB(CdlSetmode, &g_LogoCDStopMode, 0) == 0) {
    }
    while (CdControlB(CdlPause, 0, 0) == 0) {
    }
    DecDCToutCallback(0);
}

/* func_801CEC88 */
MATCH static void Logo_WaitFrame(void) { /* func_801CEC88 */
    while (g_LogoSlicePending != 0) {
    }
}

/* func_801CECA4 */
MATCH void Logo_DecodeSlice(void) { /* func_801CECA4 */
    if (g_LogoStreamCDIntrFlag != 0) {
        StCdInterrupt();
        g_LogoStreamCDIntrFlag = 0;
    }
    LoadImage(&g_LogoSliceRect, g_LogoSliceBuffer);
    g_LogoSliceRect.x += 0x18;
    if (g_LogoSliceRect.x < 0x1E0) {
        DecDCTout(g_LogoSliceBuffer, 2880);
        g_LogoSlicePending = 1;
    } else {
        g_LogoSlicePending = 0;
    }
}

/* func_801CED48 */
MATCH void Logo_FadeInAudio(void) { /* func_801CED48 */
    s32 level;

    for (level = 0; level < 129; level += 2) {
        s_LogoCDVolume[0] = level;
        s_LogoCDVolume[1] = 0;
        s_LogoCDVolume[2] = level;
        s_LogoCDVolume[3] = 0;
        CdMix((CdlATV*)s_LogoCDVolume);
    }
}

/* func_801CEDA4 */
MATCH static void Logo_FadeOutAudio(void) { /* func_801CEDA4 */
    s32 level;

    for (level = 0x80; level >= 0; level -= 2) {
        s_LogoCDVolume[0] = level;
        s_LogoCDVolume[1] = 0;
        s_LogoCDVolume[2] = level;
        s_LogoCDVolume[3] = 0;
        CdMix((CdlATV*)s_LogoCDVolume);
    }
}

/* func_801CEDFC */
MATCH void Logo_Main(void) { /* func_801CEDFC */

    enum {
        SCRATCH_BYTES = 24
    };

    volatile u8 scratch[SCRATCH_BYTES];
    u32         pad_state;
    s32         stream_finished;

    (void)scratch;
    __main();
    CdInit();
    Logo_Init(LOGO_WORK_BASE, g_LogoMovieLba);
    do {
        pad_state = PadRead(0);
        if ((pad_state & PADstart) != 0) {
            break;
        }
        stream_finished = Logo_DrawFrame();
    } while (stream_finished == 0);
    Logo_StopStream();
    StopCallback();
    PadStop();
    SetDispMask(0);
}
