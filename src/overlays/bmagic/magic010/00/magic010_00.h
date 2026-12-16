#ifndef OVERLAY_BMAGIC_MAGIC010_00_H
#define OVERLAY_BMAGIC_MAGIC010_00_H

/* The bmagic/magic010/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_MAGIC010_PAD_03_BYTES 6

/* The task record of this overlay: the fade row index is the byte at +0x0B, past unk_09. */
typedef struct Magic010Task {
    TaskHeader header;
    u8         pad_03[BMAGIC_MAGIC010_PAD_03_BYTES];
    u8         count;
    u8         pad_0A;
    u8         timer;
} Magic010Task;

ASSERT_SIZE(Magic010Task, 0xc);

/* Battle flag and the request hand-off these overlays toggle. */
/* D_801EEC04 */
extern BMagicCastStepHandlers g_BMagicOverlayModeHandlers;
void                          Effect_StartPaletteFade(void);
void                          Effect_BrightenPalette(void);
void                          Effect_FadePaletteOut(void);
void                          Effect_PlayOnce(void);

#endif
