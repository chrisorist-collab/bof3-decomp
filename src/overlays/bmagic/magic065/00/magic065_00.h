#ifndef OVERLAY_BMAGIC_MAGIC065_00_H
#define OVERLAY_BMAGIC_MAGIC065_00_H

/* The bmagic/magic065/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8                     D_801EC2E4;
/* D_801EEC04 */
extern BMagicRingStepHandlers g_BMagicOverlayModeHandlers;
/* D_801EEC14 */
/* The drop chance of each rate index. */
extern s8                     g_BMagicPilferOddsScale[];

void func_801DE8C0(s32 index, s32 record_type, u8* text);
u32  func_801E590C(u32 mode, u32 effect_type);

void Effect_SetDuration(void);

void BMagic_PilferStart(void);
void BMagic_PilferWait(void);
void BMagic_PilferReport(void);
void BMagic_PilferEndWhenIdle(void);

#endif
