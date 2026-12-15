#include "logo/logo.h"

/* func_801CE930 */
MATCH s32 Logo_StartStream(u32 disc_lba) {
    u32* vlc_data;
    u32* frame;
    s32  failures;
    s32  mode;
    g_LogoVlcBufferIndex = 0;
    g_LogoSlicePending   = 0;
    g_LogoCurrentFrame   = 0;
    DecDCTReset(0);
    DecDCToutCallback(Logo_DecodeSlice);
    mode = CdlModeStream | CdlModeSpeed | CdlModeRT | CdlModeSF;
    StSetRing(MEM_PTR(u32, g_LogoRingBuffer), 15);
    StSetStream(1, 1, 0x0FFFFFFF, 0, 0);
    g_LogoCDFilterFile    = 1;
    g_LogoCDFilterChannel = 1;
    CdIntToPos(disc_lba, (CdlLOC*)&g_LogoStreamLoc);
    failures = 0;
    do {
        if (CdControl(CdlSetfilter, &g_LogoCDFilterFile, 0) == 0) {
            failures++;
        }
        if (CdControl(CdlSetloc, &g_LogoStreamLoc, 0) == 0) {
            failures++;
        }
        if (CdRead2(mode) == 0) {
            failures++;
        }
    } while (failures != 0);
    do {
    } while (StGetNext(&vlc_data, &frame) != 0);
    g_LogoNextFrame = frame[2];
    DecDCTvlc(vlc_data, ((u32**)&g_LogoVlcBufferA)[g_LogoVlcBufferIndex]);
    StFreeRing(vlc_data);
    return 0;
}
