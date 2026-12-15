#ifndef LOGO_H
#define LOGO_H

/* The logo player's local declarations: its retail entry points, the stream and
 * MDEC state, and the data symbols its units share. Only this executable
 * includes the file. */

#include "game.h"
#include "sys/intr.h"
#include "platform/platform.h"

/* retail addresses */
#define LOGO_WORK_BASE 0x8003B800 /* the work area Logo_Init carves at +0x2D00/+0xA500/+0x10480 */

enum {
    LOGO_VLC_SIZE_HALFWORDS  = 2,
    LOGO_STREAM_OFFSET_COUNT = 884,
    LOGO_CD_MIX_BYTES        = 4,
    LOGO_DISPLAY_BUFFERS     = 2,
};

/* Data, in address order. */
/* D_801D7544 */
extern u16          g_LogoVlcSizeLimit[LOGO_VLC_SIZE_HALFWORDS];   /* the word DecDCTvlcSize swaps */
extern u32          g_LogoStreamOffsets[LOGO_STREAM_OFFSET_COUNT]; /* ascending movie sector offsets, unused in C */
/* D_801D8BB0 */
extern u32          g_LogoMovieLba; /* CAPCOM30.STR base LBA used by the LOGO.EXE scheduler */
extern u32          jtbl_801EB430;  /* start of the BSS __SN_ENTRY_POINT clears */
/* D_801EB440 */
extern u8           g_LogoCDStopMode;
/* D_801EB444 */
extern u32*         g_LogoSliceBuffer;
/* D_801EB448 */
extern s32          g_LogoRingBuffer;
/* D_801EB44C */
extern s32          g_LogoVlcBufferA;
/* D_801EB450 */
extern s32          g_LogoVlcBufferB;
extern s32          D_801EB454;
/* D_801EB458 */
extern s32          g_LogoVlcBufferIndex;
/* D_801EB45C */
extern RECT         g_LogoSliceRect; /* MDEC output window (x, y, w, h) */
/* D_801EB464 */
extern s32          g_LogoCurrentFrame;
/* D_801EB468 */
extern s32          g_LogoNextFrame;
/* D_801EB46C */
extern volatile s32 g_LogoSlicePending; /* polled move flag; Logo_DecodeSlice writes it from the DecDCTout callback */
/* D_801EB470 */
extern u8           s_LogoCDVolume[LOGO_CD_MIX_BYTES];
/* D_801EB474 */
extern s8           g_LogoCDFilterFile;
/* D_801EB475 */
extern s8           g_LogoCDFilterChannel;
/* D_801EB480 */
extern DISPENV      g_LogoDispEnvs[LOGO_DISPLAY_BUFFERS];
/* D_801EB4A8 */
extern s32          g_LogoDisplayBuffer;
/* D_801EB4AC */
extern s8           g_LogoStreamLoc;
/* D_801EB678 */
extern s32          g_LogoStreamCDIntrFlag;
/* D_801ECEC0 */
extern u32          g_LogoBssEnd; /* end of the BSS __SN_ENTRY_POINT clears */

/* Functions, in address order. */
void Logo_Init(s32 work_base, u32 disc_lba);
void Logo_FlipDisplay(void);
s32  Logo_StartStream(u32 disc_lba);
void Logo_DecodeSlice(void);
void Logo_FadeInAudio(void);
void Logo_Main(void);

#endif
